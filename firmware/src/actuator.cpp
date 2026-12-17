#include "actuator.h"

#include "config.h"

#include <cmath>
#include <string.h>

#if defined(BUYN_BOARD_TEENSY41)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wignored-qualifiers"
#include <EEPROM.h>
#pragma GCC diagnostic pop
#endif

namespace {

constexpr int kTauLogCap = 16;
constexpr uint32_t kEncMagic = 0x425A4E31u;  // 'BZN1'
constexpr uint16_t kEncVersion = 1;
#if defined(BUYN_BOARD_TEENSY41)
constexpr int kEncStoreAddr = 64;
#endif
constexpr float kTurn = 6.28318530717958647692f;

struct EncImage {
  uint32_t magic;
  uint16_t version;
  uint8_t kit;
  uint8_t flags;  // bit 0: zero captured
  float zero_turns;
  uint32_t crc;
};

static_assert(sizeof(EncImage) == 16, "encoder image is 16 bytes");

ActState g_state = {};
float g_tau_cmd = 0.0f;
bool g_enabled = false;
bool g_ready = false;
bool g_expecting = false;
bool g_have_rx = false;
uint32_t g_now_us = 0;
uint32_t g_expect_since_us = 0;
float g_tau_log[kTauLogCap] = {};
int g_tau_log_count = 0;
int g_tau_nonzero = 0;
float g_turns = 0.0f;
float g_turns_s = 0.0f;
float g_gear = kEncoderGearRatio;
float g_sign = kEncoderSign;
float g_zero_turns = 0.0f;
bool g_zeroed = false;
KitId g_bound = KIT_UNKNOWN;
bool g_bound_once = false;
FaultCode g_tx_fault = FAULT_NONE;
int g_tx_reason = 0;

#if !defined(BUYN_BOARD_TEENSY41)
EncImage g_image = {};
bool g_image_have = false;
#endif

void remember_tau(float tau) {
  if (g_tau_log_count < kTauLogCap) g_tau_log[g_tau_log_count] = tau;
  ++g_tau_log_count;
  if (tau != 0.0f) ++g_tau_nonzero;
}

float sanitize_tau(float tau) {
  if (!std::isfinite(tau)) return 0.0f;
  if (tau > kMountTorqueCeilingNm) return kMountTorqueCeilingNm;
  if (tau < -kMountTorqueCeilingNm) return -kMountTorqueCeilingNm;
  return tau;
}

void note_tx(bool ok) {
  if (ok) return;
  g_tx_fault = FAULT_CAN_TX;
  g_tx_reason = hal_can_link_fault();
  if (g_tx_reason == 0) g_tx_reason = 1;
}

bool send_torque_frame(float tau) {
  uint8_t raw[8] = {};
  memcpy(raw, &tau, sizeof tau);
  const bool ok = hal_can_send(can_simple_id(kCanCmdSetTorque), raw, 8);
  note_tx(ok);
  return ok;
}

bool send_axis_idle(void) {
  uint8_t raw[8] = {};
  const uint32_t idle = kAxisStateIdle;
  memcpy(raw, &idle, sizeof idle);
  const bool ok = hal_can_send(can_simple_id(kCanCmdSetAxisState), raw, 8);
  note_tx(ok);
  return ok;
}

bool for_us(uint32_t id) { return (id >> 5) == kActuatorNodeId; }

uint32_t crc32_ieee(const uint8_t* data, unsigned n) {
  uint32_t crc = 0xFFFFFFFFu;
  for (unsigned i = 0; i < n; ++i) {
    crc ^= data[i];
    for (int b = 0; b < 8; ++b) {
      const uint32_t mask = 0u - (crc & 1u);
      crc = (crc >> 1) ^ (0xEDB88320u & mask);
    }
  }
  return ~crc;
}

uint32_t image_crc(const EncImage& img) {
  EncImage tmp = img;
  tmp.crc = 0;
  uint8_t raw[sizeof tmp];
  memcpy(raw, &tmp, sizeof tmp);
  return crc32_ieee(raw, sizeof raw - sizeof tmp.crc);
}

bool image_ok(const EncImage& img) {
  if (img.magic != kEncMagic || img.version != kEncVersion) return false;
  if (!std::isfinite(img.zero_turns)) return false;
  return image_crc(img) == img.crc;
}

void image_write(const EncImage& img) {
#if defined(BUYN_BOARD_TEENSY41)
  EEPROM.put(kEncStoreAddr, img);
#else
  g_image = img;
  g_image_have = true;
#endif
}

bool image_read(EncImage* img) {
  if (!img) return false;
#if defined(BUYN_BOARD_TEENSY41)
  EEPROM.get(kEncStoreAddr, *img);
  return true;
#else
  if (!g_image_have) return false;
  *img = g_image;
  return true;
#endif
}

bool map_ok(void) {
  return std::isfinite(g_gear) && g_gear > 0.0f && (g_sign == 1.0f || g_sign == -1.0f);
}

void apply_map(void) {
  if (!map_ok() || !std::isfinite(g_turns) || !std::isfinite(g_turns_s) ||
      !std::isfinite(g_zero_turns)) {
    g_state.valid = false;
    return;
  }
  const float scale = g_sign * (kTurn / g_gear);
  g_state.q_rad = (g_turns - g_zero_turns) * scale;
  g_state.qd_rad_s = g_turns_s * scale;
  g_state.valid = true;
}

void clear_runtime(void) {
  g_state = {};
  g_tau_cmd = 0.0f;
  g_enabled = false;
  g_expecting = false;
  g_have_rx = false;
  g_now_us = 0;
  g_expect_since_us = 0;
  g_tau_log_count = 0;
  g_tau_nonzero = 0;
  g_turns = 0.0f;
  g_turns_s = 0.0f;
  g_gear = kEncoderGearRatio;
  g_sign = kEncoderSign;
  g_zero_turns = 0.0f;
  g_zeroed = false;
  g_bound = KIT_UNKNOWN;
  g_bound_once = false;
  g_tx_fault = FAULT_NONE;
  g_tx_reason = 0;
}

}  // namespace

bool act_init(void) {
  // Treated as a power cycle (QA-T-S08). Never enables the motor.
  // The persisted zero stays. The next act_bind_kit reloads it.
  clear_runtime();
  g_ready = hal_can_begin(1000000u);
  return g_ready;
}

bool act_enable(void) {
  // Flag only. Closed-loop on the wire is not this call: a fault path
  // must not be able to enable the motor by touching the driver.
  g_enabled = true;
  (void)kAxisStateClosedLoop;
  return g_ready;
}

bool act_disable(void) {
  // Disable means zero torque and a free joint (REQ-15, backdrivable).
  g_enabled = false;
  bool ok = true;
  if (g_tau_cmd != 0.0f) {
    g_tau_cmd = 0.0f;
    remember_tau(0.0f);
    if (!send_torque_frame(0.0f)) ok = false;
  }
  g_tau_cmd = 0.0f;
  if (!send_axis_idle()) ok = false;
  return ok;
}

bool act_cmd_torque(float tau_nm) {
  const float tau = sanitize_tau(tau_nm);
  g_tau_cmd = tau;
  remember_tau(tau);
  return send_torque_frame(tau);
}

bool act_cmd_position(float q_rad, float kp, float kd) {
  (void)q_rad;
  (void)kp;
  (void)kd;
  return false;
}

bool act_ingest(uint32_t id, const uint8_t* data, uint8_t len, uint32_t now_us) {
  if (!for_us(id) || (id & 0x1Fu) != kCanCmdGetEncoder || !data || len < 8) return false;
  float turns = 0.0f;
  float turns_s = 0.0f;
  memcpy(&turns, data, sizeof turns);
  memcpy(&turns_s, data + 4, sizeof turns_s);
  g_now_us = now_us;
  if (!std::isfinite(turns) || !std::isfinite(turns_s)) {
    g_state.valid = false;
    return false;
  }
  g_turns = turns;
  g_turns_s = turns_s;
  g_state.t_last_rx_us = now_us;
  g_have_rx = true;
  apply_map();
  return g_state.valid;
}

void act_set_encoder_map(float gear_ratio, float sign) {
  g_gear = gear_ratio;
  g_sign = sign;
  if (g_have_rx) apply_map();
}

float act_encoder_gear_ratio(void) { return g_gear; }

float act_encoder_sign(void) { return g_sign; }

bool act_encoder_zeroed(void) { return g_zeroed; }

void act_bind_kit(KitId kit) {
  if (g_bound_once && kit == g_bound) return;
  g_bound = kit;
  g_bound_once = true;
  g_zeroed = false;
  g_zero_turns = 0.0f;
  EncImage img;
  if (!image_read(&img) || !image_ok(img)) return;
  if (img.kit != static_cast<uint8_t>(kit)) return;
  if ((img.flags & 1u) == 0u) return;
  g_zero_turns = img.zero_turns;
  g_zeroed = true;
  if (g_have_rx) apply_map();
}

ZeroStatus act_cmd_zero(bool disarmed, KitId kit, uint32_t now_us) {
  act_note_time(now_us);
  if (!disarmed) return ZERO_ARMED;
  if (!g_state.valid || !g_have_rx || !std::isfinite(g_turns)) return ZERO_NO_FEEDBACK;
  if (act_feedback_age_ms() >= kCanTimeoutMs) return ZERO_STALE;
  g_zero_turns = g_turns;
  g_zeroed = true;
  g_bound = kit;
  g_bound_once = true;
  apply_map();
  EncImage img = {};
  img.magic = kEncMagic;
  img.version = kEncVersion;
  img.kit = static_cast<uint8_t>(kit);
  img.flags = 1u;
  img.zero_turns = g_zero_turns;
  img.crc = image_crc(img);
  image_write(img);
  return ZERO_OK;
}

FaultCode act_arm_fault(void) {
  if (!g_zeroed) return FAULT_NOT_ZEROED;
  return FAULT_NONE;
}

FaultCode act_consume_tx_fault(void) {
  const FaultCode f = g_tx_fault;
  g_tx_fault = FAULT_NONE;
  return f;
}

int act_tx_reason(void) { return g_tx_reason; }

bool act_read(ActState& state) {
  state = g_state;
  return state.valid;
}

float act_last_tau_cmd(void) { return g_tau_cmd; }

void act_note_time(uint32_t now_us) { g_now_us = now_us; }

void act_set_expecting(bool expecting, uint32_t now_us) {
  g_now_us = now_us;
  if (expecting && !g_expecting) {
    g_expecting = true;
    g_expect_since_us = now_us;
    if (!g_have_rx) g_state.t_last_rx_us = now_us;
  } else if (!expecting) {
    g_expecting = false;
  }
}

bool act_expecting(void) { return g_expecting; }

float act_feedback_age_ms(void) {
  if (!g_have_rx && !g_expecting) return 0.0f;
  const uint32_t stamp = g_have_rx ? g_state.t_last_rx_us : g_expect_since_us;
  return static_cast<float>(g_now_us - stamp) / 1000.0f;
}

bool act_link_lost(void) {
  return g_expecting && act_feedback_age_ms() >= kCanTimeoutMs;
}

bool act_can_ready(void) { return g_ready; }

bool act_is_enabled(void) { return g_enabled; }

int act_torque_cmd_count(void) { return g_tau_log_count; }

float act_torque_cmd_at(int index) {
  if (index < 0 || index >= g_tau_log_count || index >= kTauLogCap) return 0.0f;
  return g_tau_log[index];
}

int act_nonzero_torque_cmd_count(void) { return g_tau_nonzero; }

void act_test_reset(void) {
  clear_runtime();
  g_ready = false;
#if !defined(BUYN_BOARD_TEENSY41)
  g_image = {};
  g_image_have = false;
#endif
}

void act_test_corrupt_store(void) {
#if defined(BUYN_BOARD_TEENSY41)
  EncImage img;
  if (!image_read(&img)) return;
  img.crc ^= 0xFFFFFFFFu;
  image_write(img);
#else
  if (!g_image_have) return;
  g_image.crc ^= 0xFFFFFFFFu;
#endif
}
