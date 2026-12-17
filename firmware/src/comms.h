#pragma once
// Serial log line (IF-07, decision D-005) and command parser (IF-08).
// No heap. The caller owns the line buffer.
//
// D-005 is the superset of the overview contract and the CS role-spec §11
// list. Column order is frozen:
//   t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,
//   emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault
// emg_raw is 12-bit counts. emg_env and emg_thr are volts. effort is 0 or 1.
// t_ms is milliseconds since boot.
// vbus_v and ibus_a are the latest 0x017 sample. A missing or stale sample
// (arm_gate bus_have clear) is NaN, written as "nan", not 0.

#include "config.h"
#include "types.h"

#include <stdint.h>

struct LogFrame {
  uint32_t t_ms;
  DeviceState state;
  KitId kit;
  float angle_deg;
  float vel_dps;
  float q_des_deg;
  float torque_cmd_nm;
  float torque_est_nm;
  uint16_t emg_raw;
  float emg_env;
  float emg_thr;
  uint8_t effort;
  float vbus_v;
  float ibus_a;
  FaultCode fault;
};

struct ParsedCmd {
  CmdId id;
  bool ok;             // false when a required argument is missing or bad
  float number;        // SET TARGET / TIME / HOLD / LIMIT TAU
  FaultInject inject;  // FAULT_INJECT
  TestStage stage;     // SET STAGE
};

const char* comms_log_header(void);
const char* fault_name(FaultCode fault);

// Writes one CSV line without a newline. Returns false if the buffer is
// too small (contents then unspecified, but not written past cap).
bool comms_format_log(const LogFrame& frame, char* buf, int cap);

// Case-sensitive, matching the IF-08 table. Leading/trailing space is
// ignored. Unknown text yields CMD_UNKNOWN.
ParsedCmd comms_parse(const char* line);
