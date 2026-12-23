#include "arm_gate.h"

#include "comms.h"
#include "hal.h"

#include <cmath>
#include <string.h>

namespace {

bool finite_f(float v) { return std::isfinite(v) && v < 1.0e6f && v > -1.0e6f; }

bool for_us(uint32_t id) { return (id >> 5) == kActuatorNodeId; }

bool power_is_blocked(const ArmGate* g) {
  return g->estop_high || g->vbus_low || (g->phase2_cut && g->cut_high);
}

void apply_block(ArmGate* g, bool blocked, uint32_t now_us) {
  if (blocked) {
    g->power_blocked = true;
    g->holdoff_done = false;
    g->hb_since_restore = false;
    g->vref_have = false;
    g->bad_samples = 0;
    return;
  }
  if (!g->power_blocked) return;
  g->power_blocked = false;
  g->restored_us = now_us;
  g->hb_since_restore = false;
  g->holdoff_done = false;
}

void observe_clock(ArmGate* g, uint32_t now_us) {
  if (g->hb_have && (now_us - g->hb_last_us) >= kHeartbeatLossUs) {
    g->hb_down = true;
    g->holdoff_done = false;
    g->hb_since_restore = false;
  }
  // Once stale, stay stale until a new frame. A wrapped micros() stamp
  // cannot make an old sample look fresh again.
  if (g->bus_have && (now_us - g->bus_us) > kBusStaleUs) {
    g->bus_have = false;
    g->bad_samples = 0;
  }
  if (g->hb_since_restore && !g->power_blocked && !g->holdoff_done) {
    const uint32_t age = now_us - g->hb_anchor_us;
    if (age >= kPrechargeHoldoffUs) g->holdoff_done = true;
  }
}

void on_hb(ArmGate* g, uint32_t now_us) {
  const bool gap = g->hb_have && ((now_us - g->hb_last_us) >= kHeartbeatLossUs);
  g->hb_have = true;
  g->hb_last_us = now_us;
  if (g->power_blocked) {
    g->hb_down = false;
    return;
  }
  if (gap || g->hb_down || !g->hb_since_restore) {
    g->hb_since_restore = true;
    g->hb_anchor_us = now_us;
    g->holdoff_done = false;
    g->vref_have = false;
    g->bad_samples = 0;
  }
  g->hb_down = false;
}

float load_f32(const uint8_t* p) {
  float v;
  memcpy(&v, p, sizeof v);
  return v;
}

float missing_sample(void) {
  float n;
  const uint32_t bits = 0x7fc00000u;
  memcpy(&n, &bits, sizeof n);
  return n;
}

void post_sag(ArmGate* g, uint32_t now_us) {
  if (!g || g->sag_hold == 0) return;
  // Unsigned micros() wraps. A future deadline is a negative int32 delta.
  if (static_cast<int32_t>(now_us - g->sag_next_us) < 0) return;
  g->v_bus = g->sag_v;
  g->i_bus = g->sag_i;
  // A fake sample must not satisfy the idle BUS_STALE check. A bus that
  // was already fresh keeps its flag; this inject does not create one.
  if (g->bus_have) g->bus_us = now_us;
  g->sag_hold--;
  g->sag_next_us = now_us + (1000000u / kBusPollHz);
}

}  // namespace

#if !defined(BUYN_BOARD_TEENSY41) && !defined(ARDUINO_TEENSY41) && !defined(TEENSYDUINO)
namespace {
bool g_lim_have = false;
float g_lim_amps = 0.0f;
}  // namespace
#endif

void limit_readback_test_inject(bool have, float amps) {
#if defined(BUYN_BOARD_TEENSY41) || defined(ARDUINO_TEENSY41) || defined(TEENSYDUINO)
  (void)have;
  (void)amps;
#else
  g_lim_have = have;
  g_lim_amps = amps;
#endif
}

LimitReadback limit_readback_status(void) {
#if defined(BUYN_BOARD_TEENSY41) || defined(ARDUINO_TEENSY41) || defined(TEENSYDUINO)
  return LIMIT_UNVERIFIED;
#else
  if (!g_lim_have) {
#if defined(BUYN_TEST_INJECT_LIMIT_MATCH)
    return LIMIT_MATCH;
#else
    return LIMIT_UNVERIFIED;
#endif
  }
  if (!std::isfinite(g_lim_amps) || g_lim_amps < 0.0f) return LIMIT_MISMATCH;
  const float expect = kRigTorqueHoldOn ? kRigCurrentHoldA : 1.5f;
  if (g_lim_amps > expect + 1.0e-3f) return LIMIT_MISMATCH;
  return LIMIT_MATCH;
#endif
}

FaultCode fault_from_limit(LimitReadback status) {
  switch (status) {
    case LIMIT_MATCH: return FAULT_NONE;
    case LIMIT_MISMATCH: return FAULT_LIMIT_MISMATCH;
    case LIMIT_NO_REPLY: return FAULT_LIMIT_NO_REPLY;
    case LIMIT_UNVERIFIED: return FAULT_LIMIT_UNVERIFIED;
  }
  return FAULT_LIMIT_UNVERIFIED;
}

void arm_gate_init(ArmGate* g) {
  if (!g) return;
  memset(g, 0, sizeof *g);
  g->hb_down = true;
}

void arm_gate_note_power(ArmGate* g, bool estop_high, bool cut_high, bool phase2_cut,
                         uint32_t now_us) {
  if (!g) return;
  g->estop_high = estop_high;
  g->cut_high = cut_high;
  g->phase2_cut = phase2_cut;
  apply_block(g, power_is_blocked(g), now_us);
  observe_clock(g, now_us);
}

bool arm_gate_ingest(ArmGate* g, uint32_t id, const uint8_t* data, uint8_t len,
                     uint32_t now_us) {
  if (!g || !for_us(id)) return false;
  const uint32_t cmd = id & 0x1Fu;
  if (cmd == kCanCmdHeartbeat) {
    on_hb(g, now_us);
    return true;
  }
  if (cmd != kCanCmdBusVi || !data || len < 8) return false;
  float v = load_f32(data);
  float i = load_f32(data + 4);
  // A held BUS_SAG replaces a live sample so one good frame cannot clear it.
  if (g->sag_hold > 0) {
    v = g->sag_v;
    i = g->sag_i;
  }
  if (!finite_f(v) || !finite_f(i)) return false;
  g->v_bus = v;
  g->i_bus = i;
  // While BUS_SAG is holding, the numbers are the inject. Do not let
  // that fake sample become the first fresh 0x017.
  if (g->sag_hold == 0) {
    g->bus_us = now_us;
    g->bus_have = true;
  } else if (g->bus_have) {
    g->bus_us = now_us;
  }
  const bool was_low = g->vbus_low;
  g->vbus_low = v < kVbusFloorV;
  if (g->vbus_low || was_low) apply_block(g, power_is_blocked(g), now_us);
  return true;
}

bool arm_gate_holdoff_clear(ArmGate* g, uint32_t now_us) {
  if (!g) return false;
  observe_clock(g, now_us);
  if (g->power_blocked || !g->hb_have || g->hb_down || !g->hb_since_restore) return false;
  return g->holdoff_done;
}

bool arm_gate_bus_fresh(ArmGate* g, uint32_t now_us) {
  if (!g) return false;
  observe_clock(g, now_us);
  return g->bus_have;
}

FaultCode arm_gate_refuse(ArmGate* g, uint32_t now_us) {
  if (!g) return FAULT_LIMIT_UNVERIFIED;
  observe_clock(g, now_us);
  if (!g->hb_have || g->hb_down) return FAULT_NO_HEARTBEAT;
  if (!arm_gate_holdoff_clear(g, now_us)) return FAULT_ARM_HOLDOFF_PRECHARGE;
  if (!g->bus_have) return FAULT_BUS_STALE;
  return fault_from_limit(limit_readback_status());
}

bool arm_gate_capture_vref(ArmGate* g, uint32_t now_us) {
  if (!g) return false;
  g->vref_have = false;
  if (!arm_gate_holdoff_clear(g, now_us) || !g->bus_have) return false;
  g->v_ref = g->v_bus;
  g->vref_have = true;
  return true;
}

FaultCode arm_gate_step(ArmGate* g, uint32_t now_us, bool armed, float dt_ms) {
  (void)dt_ms;
  if (!g) return FAULT_NONE;
  post_sag(g, now_us);
  observe_clock(g, now_us);
  if (!armed) {
    g->bad_samples = 0;
    return FAULT_NONE;
  }
  if (!g->bus_have || !g->vref_have || !finite_f(g->v_bus) || !finite_f(g->i_bus) ||
      !finite_f(g->v_ref)) {
    g->bad_samples = 0;
    return FAULT_BUS_STALE;
  }
  const float sag = g->v_ref - g->v_bus;
  bool open = sag > kBypassSagV;
  if (!open && g->i_bus > kBypassIMinA) {
    if ((sag / g->i_bus) > kBypassROpenOhm) open = true;
  }
  if (!open) {
    g->bad_samples = 0;
    return FAULT_NONE;
  }
  if (g->bus_us != g->bad_sample_us) {
    if (g->bad_samples < 255) g->bad_samples++;
    g->bad_sample_us = g->bus_us;
  }
  if (g->bad_samples >= kBypassMinSamples) return FAULT_BYPASS_OPEN;
  return FAULT_NONE;
}

void arm_gate_on_reset(ArmGate* g, uint32_t now_us) {
  if (!g) return;
  g->vref_have = false;
  g->bus_have = false;
  g->bad_samples = 0;
  g->holdoff_done = false;
  g->hb_since_restore = false;
  g->restored_us = now_us;
  g->power_blocked = false;
  apply_block(g, power_is_blocked(g), now_us);
}

void arm_gate_inject_sag(ArmGate* g, uint32_t now_us) {
  if (!g) return;
  float base = 24.0f;
  if (g->vref_have) base = g->v_ref;
  else if (g->bus_have) base = g->v_bus;
  g->sag_v = base - (kBypassSagV + 1.0f);
  g->sag_i = 0.30f;
  // Two poll periods. The first sample is posted now; step posts the next.
  g->sag_hold = 2;
  g->sag_next_us = now_us;
  post_sag(g, now_us);
}

float arm_gate_vbus(const ArmGate* g) {
  if (!g || !g->bus_have) return missing_sample();
  return g->v_bus;
}

float arm_gate_ibus(const ArmGate* g) {
  if (!g || !g->bus_have) return missing_sample();
  return g->i_bus;
}

void arm_refusal_set(ArmRefusalHold* h, FaultCode why) {
  if (!h || why == FAULT_NONE) return;
  h->token = why;
  h->logged = false;
}

FaultCode arm_refusal_for_frame(const ArmRefusalHold* h, FaultCode latched) {
  if (latched != FAULT_NONE) return latched;
  if (!h || h->logged || h->token == FAULT_NONE) return latched;
  return h->token;
}

bool arm_refusal_pending(const ArmRefusalHold* h) {
  return h && !h->logged && h->token != FAULT_NONE;
}

void arm_refusal_mark_logged(ArmRefusalHold* h) {
  if (!h) return;
  h->token = FAULT_NONE;
  h->logged = true;
}

void arm_refusal_clear(ArmRefusalHold* h) {
  if (!h) return;
  h->token = FAULT_NONE;
  h->logged = true;
}

bool arm_format_refuse(FaultCode why, char* buf, int cap) {
  if (!buf || cap < 12 || why == FAULT_NONE) return false;
  const char* name = fault_name(why);
  int n = 0;
  const char* prefix = "ERR ARM ";
  while (*prefix && n < cap - 1) buf[n++] = *prefix++;
  while (name && *name && n < cap - 1) buf[n++] = *name++;
  if (n < cap - 1) buf[n++] = '\n';
  buf[n] = '\0';
  return true;
}

CanTxResult can_simple_send(uint32_t id_or_cmd, const uint8_t* data, uint8_t len) {
  if (can_id_is_set_limits(id_or_cmd)) return CAN_TX_REFUSED;
  const uint32_t id = (id_or_cmd <= 0x1Fu) ? can_simple_id(id_or_cmd) : id_or_cmd;
  if (can_id_is_set_limits(id)) return CAN_TX_REFUSED;
  if (len > 0 && !data) return CAN_TX_REFUSED;
  if (!hal_can_send(id, data, len)) return CAN_TX_HAL_FAIL;
  return CAN_TX_OK;
}

CanTxResult can_simple_request_bus(void) {
  const uint32_t id = can_simple_id(kCanCmdBusVi);
  if (can_id_is_set_limits(id)) return CAN_TX_REFUSED;
  if (!hal_can_send_rtr(id)) return CAN_TX_HAL_FAIL;
  return CAN_TX_OK;
}
