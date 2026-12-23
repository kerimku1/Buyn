#include "comms.h"

#include "kit_params.h"
#include "stage.h"
#include "state_machine.h"

#include <string.h>

namespace {

int append_char(char* buf, int cap, int pos, char c) {
  if (pos < 0 || pos >= cap - 1) return -1;
  buf[pos] = c;
  buf[pos + 1] = '\0';
  return pos + 1;
}

int append_str(char* buf, int cap, int pos, const char* text) {
  if (pos < 0 || !text) return -1;
  while (*text) {
    pos = append_char(buf, cap, pos, *text++);
    if (pos < 0) return -1;
  }
  return pos;
}

int append_u32(char* buf, int cap, int pos, uint32_t value) {
  char rev[10];
  int n = 0;
  if (value == 0u) {
    return append_char(buf, cap, pos, '0');
  }
  while (value > 0u && n < 10) {
    rev[n++] = static_cast<char>('0' + (value % 10u));
    value /= 10u;
  }
  while (n > 0) {
    pos = append_char(buf, cap, pos, rev[--n]);
    if (pos < 0) return -1;
  }
  return pos;
}

int append_fixed(char* buf, int cap, int pos, float value, int decimals) {
  if (pos < 0) return -1;
  if (!(value == value)) return append_str(buf, cap, pos, "nan");
  if (value < 0.0f) {
    pos = append_char(buf, cap, pos, '-');
    value = -value;
  }
  if (value > 999999.0f) value = 999999.0f;
  if (decimals < 0) decimals = 0;
  if (decimals > 6) decimals = 6;
  uint32_t scale = 1u;
  for (int i = 0; i < decimals; ++i) scale *= 10u;
  const uint32_t scaled = static_cast<uint32_t>(value * static_cast<float>(scale) + 0.5f);
  const uint32_t ip = (decimals > 0) ? (scaled / scale) : scaled;
  pos = append_u32(buf, cap, pos, ip);
  if (decimals <= 0 || pos < 0) return pos;
  pos = append_char(buf, cap, pos, '.');
  uint32_t frac = scaled % scale;
  char digits[6];
  for (int i = decimals - 1; i >= 0; --i) {
    digits[i] = static_cast<char>('0' + (frac % 10u));
    frac /= 10u;
  }
  for (int i = 0; i < decimals; ++i) {
    pos = append_char(buf, cap, pos, digits[i]);
    if (pos < 0) return -1;
  }
  return pos;
}

void skip_ws(const char*& p) {
  while (*p == ' ' || *p == '\t') ++p;
}

bool take_word(const char*& p, char* out, int cap) {
  skip_ws(p);
  if (*p == '\0') {
    if (cap > 0) out[0] = '\0';
    return false;
  }
  int n = 0;
  while (*p && *p != ' ' && *p != '\t') {
    if (n < cap - 1) out[n++] = *p;
    ++p;
  }
  if (n < cap) out[n] = '\0';
  else if (cap > 0) out[cap - 1] = '\0';
  return true;
}

bool at_end(const char* p) {
  skip_ws(p);
  return *p == '\0';
}

bool parse_float(const char* p, float* out) {
  skip_ws(p);
  float sign = 1.0f;
  if (*p == '+') {
    ++p;
  } else if (*p == '-') {
    sign = -1.0f;
    ++p;
  }
  if (!(*p >= '0' && *p <= '9')) return false;
  float value = 0.0f;
  while (*p >= '0' && *p <= '9') {
    value = value * 10.0f + static_cast<float>(*p - '0');
    ++p;
  }
  if (*p == '.') {
    ++p;
    float place = 0.1f;
    if (!(*p >= '0' && *p <= '9')) return false;
    while (*p >= '0' && *p <= '9') {
      value += place * static_cast<float>(*p - '0');
      place *= 0.1f;
      ++p;
    }
  }
  if (!at_end(p)) return false;
  *out = sign * value;
  return true;
}

bool same(const char* a, const char* b) { return strcmp(a, b) == 0; }

FaultInject parse_inject(const char* name, bool* ok) {
  *ok = true;
  if (same(name, "CAN_TIMEOUT")) return INJECT_CAN_TIMEOUT;
  if (same(name, "ANGLE")) return INJECT_ANGLE;
  if (same(name, "OVERSPEED")) return INJECT_OVERSPEED;
  if (same(name, "EMG_BAD")) return INJECT_EMG_BAD;
  if (same(name, "KIT")) return INJECT_KIT;
  if (same(name, "HB_STOP")) return INJECT_HB_STOP;
  if (same(name, "BUS_SAG")) return INJECT_BUS_SAG;
  if (same(name, "TX_HOLD")) return INJECT_TX_HOLD;
  *ok = false;
  return INJECT_NONE;
}

}  // namespace

const char* comms_log_header(void) {
  // Decision D-005. Do not reorder. tools/serial_logger.py checks this line.
  return "t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,"
         "torque_est_nm,emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault";
}

const char* fault_name(FaultCode fault) {
  switch (fault) {
    case FAULT_NONE: return "none";
    case FAULT_ESTOP: return "ESTOP";
    case FAULT_NO_KIT: return "NO_KIT";
    case FAULT_KIT_SHORT: return "KIT_SHORT";
    case FAULT_KIT_UNKNOWN: return "KIT_UNKNOWN";
    case FAULT_KIT_CHANGED: return "KIT_CHANGED";
    case FAULT_CAN_TIMEOUT: return "CAN_TIMEOUT";
    case FAULT_CAN_TX: return "CAN_TX";
    case FAULT_ANGLE_LIMIT: return "ANGLE_LIMIT";
    case FAULT_OVERSPEED: return "OVERSPEED";
    case FAULT_MOTOR_ERR: return "MOTOR_ERR";
    case FAULT_TRACKING: return "TRACKING";
    case FAULT_EMG_BAD: return "EMG_BAD";
    case FAULT_LOOP_OVERRUN: return "LOOP_OVERRUN";
    case FAULT_POWER_CUT: return "POWER_CUT";
    case FAULT_POWER_CUT_BOOT: return "POWER_CUT_BOOT";
    case FAULT_ARM_HOLDOFF_PRECHARGE: return "ARM_HOLDOFF_PRECHARGE";
    case FAULT_BYPASS_OPEN: return "BYPASS_OPEN";
    case FAULT_BUS_STALE: return "BUS_STALE";
    case FAULT_LIMIT_UNVERIFIED: return "LIMIT_UNVERIFIED";
    case FAULT_LIMIT_MISMATCH: return "LIMIT_MISMATCH";
    case FAULT_LIMIT_NO_REPLY: return "LIMIT_NO_REPLY";
    case FAULT_LIMIT_KIT: return "LIMIT_KIT";
    case FAULT_NO_HEARTBEAT: return "NO_HEARTBEAT";
    case FAULT_NOT_ZEROED: return "NOT_ZEROED";
  }
  return "unknown";
}

bool comms_format_log(const LogFrame& frame, char* buf, int cap) {
  if (!buf || cap <= 1) return false;
  buf[0] = '\0';
  int pos = 0;
  pos = append_u32(buf, cap, pos, frame.t_ms);
  pos = append_char(buf, cap, pos, ',');
  pos = append_str(buf, cap, pos, state_name(frame.state));
  pos = append_char(buf, cap, pos, ',');
  pos = append_str(buf, cap, pos, kit_name(frame.kit));
  pos = append_char(buf, cap, pos, ',');
  pos = append_fixed(buf, cap, pos, frame.angle_deg, 2);
  pos = append_char(buf, cap, pos, ',');
  pos = append_fixed(buf, cap, pos, frame.q_des_deg, 2);
  pos = append_char(buf, cap, pos, ',');
  pos = append_fixed(buf, cap, pos, frame.vel_dps, 2);
  pos = append_char(buf, cap, pos, ',');
  pos = append_fixed(buf, cap, pos, frame.torque_cmd_nm, 3);
  pos = append_char(buf, cap, pos, ',');
  pos = append_fixed(buf, cap, pos, frame.torque_est_nm, 3);
  pos = append_char(buf, cap, pos, ',');
  pos = append_u32(buf, cap, pos, frame.emg_raw);
  pos = append_char(buf, cap, pos, ',');
  pos = append_fixed(buf, cap, pos, frame.emg_env, 3);
  pos = append_char(buf, cap, pos, ',');
  pos = append_fixed(buf, cap, pos, frame.emg_thr, 3);
  pos = append_char(buf, cap, pos, ',');
  pos = append_u32(buf, cap, pos, frame.effort ? 1u : 0u);
  pos = append_char(buf, cap, pos, ',');
  pos = append_fixed(buf, cap, pos, frame.vbus_v, 3);
  pos = append_char(buf, cap, pos, ',');
  pos = append_fixed(buf, cap, pos, frame.ibus_a, 3);
  pos = append_char(buf, cap, pos, ',');
  pos = append_str(buf, cap, pos, fault_name(frame.fault));
  return pos >= 0;
}

ParsedCmd comms_parse(const char* line) {
  ParsedCmd cmd;
  cmd.id = CMD_NONE;
  cmd.ok = false;
  cmd.number = 0.0f;
  cmd.inject = INJECT_NONE;
  cmd.stage = kBootTestStage;
  if (!line) return cmd;

  const char* p = line;
  char w1[24];
  char w2[24];
  char w3[24];
  if (!take_word(p, w1, static_cast<int>(sizeof w1))) return cmd;

  if (same(w1, "HELP") && at_end(p)) {
    cmd.id = CMD_HELP;
    cmd.ok = true;
    return cmd;
  }
  if (same(w1, "STATUS") && at_end(p)) {
    cmd.id = CMD_STATUS;
    cmd.ok = true;
    return cmd;
  }
  if (same(w1, "CAL") && take_word(p, w2, static_cast<int>(sizeof w2)) && same(w2, "START") &&
      at_end(p)) {
    cmd.id = CMD_CAL_START;
    cmd.ok = true;
    return cmd;
  }
  if (same(w1, "ARM") && at_end(p)) {
    cmd.id = CMD_ARM;
    cmd.ok = true;
    return cmd;
  }
  if (same(w1, "DISARM") && at_end(p)) {
    cmd.id = CMD_DISARM;
    cmd.ok = true;
    return cmd;
  }
  if (same(w1, "RESET") && at_end(p)) {
    cmd.id = CMD_RESET;
    cmd.ok = true;
    return cmd;
  }
  if (same(w1, "ZERO") && at_end(p)) {
    cmd.id = CMD_ZERO;
    cmd.ok = true;
    return cmd;
  }
#ifdef BUYN_ENABLE_FAULT_INJECT
  if (same(w1, "CAN") && take_word(p, w2, static_cast<int>(sizeof w2)) && same(w2, "MB") &&
      at_end(p)) {
    cmd.id = CMD_CAN_MB;
    cmd.ok = true;
    return cmd;
  }
#endif
  if (same(w1, "LOG") && take_word(p, w2, static_cast<int>(sizeof w2)) && at_end(p)) {
    if (same(w2, "ON")) {
      cmd.id = CMD_LOG_ON;
      cmd.ok = true;
      return cmd;
    }
    if (same(w2, "OFF")) {
      cmd.id = CMD_LOG_OFF;
      cmd.ok = true;
      return cmd;
    }
  }
  if (same(w1, "FAULT_INJECT")) {
    cmd.id = CMD_FAULT_INJECT;
    if (take_word(p, w2, static_cast<int>(sizeof w2)) && at_end(p)) {
      bool ok = false;
      cmd.inject = parse_inject(w2, &ok);
      cmd.ok = ok;
    }
    return cmd;
  }
  if (same(w1, "SET") && take_word(p, w2, static_cast<int>(sizeof w2))) {
    const char* rest = p;
    if (same(w2, "TARGET")) cmd.id = CMD_SET_TARGET;
    else if (same(w2, "TIME")) cmd.id = CMD_SET_TIME;
    else if (same(w2, "HOLD")) cmd.id = CMD_SET_HOLD;
    else if (same(w2, "LIMIT") && take_word(p, w3, static_cast<int>(sizeof w3)) &&
             same(w3, "TAU")) {
      cmd.id = CMD_SET_LIMIT_TAU;
      rest = p;
    } else if (same(w2, "STAGE")) {
      cmd.id = CMD_SET_STAGE;
      if (take_word(p, w3, static_cast<int>(sizeof w3)) && at_end(p) &&
          stage_from_name(w3, &cmd.stage)) {
        cmd.ok = true;
      }
      return cmd;
    } else {
      cmd.id = CMD_UNKNOWN;
      return cmd;
    }
    float number = 0.0f;
    if (parse_float(rest, &number)) {
      cmd.number = number;
      cmd.ok = true;
    }
    return cmd;
  }

  cmd.id = CMD_UNKNOWN;
  return cmd;
}
