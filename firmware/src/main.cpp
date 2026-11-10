#include "actuator.h"
#include "arm_button.h"
#include "comms.h"
#include "config.h"
#include "controller.h"
#include "emg.h"
#include "hal.h"
#include "kit_params.h"
#include "kit_watch.h"
#include "safety.h"
#include "stage.h"
#include "state_machine.h"
#include "status_led.h"
#include "trajectory.h"

#include <Arduino.h>

// 1 kHz scheduler. No delay(). Only safety_command() talks to the actuator.

namespace {

uint32_t g_last_us = 0;
uint32_t g_tick = 0;
DeviceState g_state = STATE_BOOT;
FaultCode g_latched = FAULT_NONE;
bool g_log_on = false;
bool g_reset_pulse = false;
bool g_arm_pulse = false;
bool g_cal_ok = false;  // CAL START is week 4. ARM stays in IDLE until then.
bool g_inject_event = false;
KitId g_kit = KIT_UNKNOWN;
ArmButton g_arm_button;
KitWatch g_kit_watch;
StatusLed g_status_led;
float g_target_deg = 90.0f;
float g_move_time_s = kMinMoveTimeS;
float g_hold_s = 1.0f;
TestStage g_stage = kBootTestStage;
// SET LIMIT only lowers this. It starts at the actuator peak so the stage
// cap is what binds at boot (RIG_BRINGUP = 2 Nm). A power cycle restores it.
float g_tau_limit = kTauHardwarePeakNm;

char g_line[96];
uint8_t g_line_len = 0;
bool g_line_overflow = false;

void reply_ok(bool ok) { hal_serial_print(ok ? "OK\n" : "ERR\n"); }

void handle_cmd(const ParsedCmd& cmd) {
  switch (cmd.id) {
    case CMD_HELP:
      hal_serial_print(
          "HELP | STATUS | LOG ON | LOG OFF | CAL START | ARM | DISARM\n"
          "SET TARGET <deg> | SET TIME <s> | SET HOLD <s> | SET LIMIT TAU <nm>\n"
          "SET STAGE <RIG_BRINGUP|RIG_FULL|HUMAN_FIRST|HUMAN_VOLUNTEER>\n"
          "RESET | FAULT_INJECT <CAN_TIMEOUT|ANGLE|OVERSPEED|EMG_BAD|KIT> | ZERO\n");
      break;
    case CMD_STATUS:
      hal_serial_print("state=");
      hal_serial_print(state_name(g_state));
      hal_serial_print(" kit=");
      hal_serial_print(kit_name(g_kit));
      hal_serial_print(" fault=");
      hal_serial_print(fault_name(g_latched));
      hal_serial_print(" stage=");
      hal_serial_print(stage_name(g_stage));
      hal_serial_print("\n");
      break;
    case CMD_LOG_ON:
      g_log_on = true;
      hal_serial_print(comms_log_header());
      hal_serial_print("\n");
      break;
    case CMD_LOG_OFF:
      g_log_on = false;
      reply_ok(true);
      break;
    case CMD_SET_TARGET:
      if (cmd.ok) {
        // Clamp to the usable range (REQ-01/02), not the soft stop, so a
        // later QA-T-S01 trial can still aim past the soft wall.
        float deg = cmd.number;
        const KitParams* kit = kit_params_for(g_kit);
        if (kit) {
          const float lo = rad_to_deg(kit->q_min);
          const float hi = rad_to_deg(kit->q_max);
          if (deg < lo) deg = lo;
          if (deg > hi) deg = hi;
        }
        g_target_deg = deg;
      }
      reply_ok(cmd.ok);
      break;
    case CMD_SET_TIME:
      // T >= 1.5 s is required for a 90 deg move (REQ-06). Distance-aware
      // clamping arrives with the exercise runner. Reject only non-positive.
      if (cmd.ok && cmd.number > 0.0f) g_move_time_s = cmd.number;
      reply_ok(cmd.ok && cmd.number > 0.0f);
      break;
    case CMD_SET_HOLD:
      if (cmd.ok && cmd.number >= 0.0f) g_hold_s = cmd.number;
      reply_ok(cmd.ok && cmd.number >= 0.0f);
      break;
    case CMD_SET_LIMIT_TAU:
      // Lowers the stored ceiling only. Effective torque is still
      // min(kit, stage, this ceiling). A higher number is refused.
      if (cmd.ok && stage_try_lower_tau(&g_tau_limit, cmd.number)) {
        hal_serial_print("LIMIT lowered\n");
      } else {
        reply_ok(false);
      }
      break;
    case CMD_SET_STAGE:
      if (!cmd.ok) {
        reply_ok(false);
        break;
      }
      {
        TestStage next = g_stage;
        // Human stages stay locked until QA signs the Human-Test Gate.
        const char* err = stage_command_result(g_state, cmd.stage, human_stages_compiled());
        if (err) {
          hal_serial_print(err);
          hal_serial_print("\n");
          break;
        }
        if (!stage_try_set(g_state, cmd.stage, &next, human_stages_compiled())) {
          hal_serial_print("ERR\n");
          break;
        }
        // Explicit command, logged. Raising the stage is not silent.
        hal_serial_print("STAGE ");
        hal_serial_print(stage_name(g_stage));
        hal_serial_print(" -> ");
        hal_serial_print(stage_name(next));
        hal_serial_print("\n");
        g_stage = next;
      }
      break;
    case CMD_RESET:
      g_reset_pulse = true;
      reply_ok(true);
      break;
    case CMD_ARM:
      // Request only. Accepted from IDLE with a valid kit and calibration.
      // Ignored in FAULT, including the tick that RESET returns to IDLE
      // (QA-T-S08: that tick stops at IDLE, motor stays disabled).
      g_arm_pulse = true;
      reply_ok(true);
      break;
    case CMD_CAL_START:
    case CMD_DISARM:
    case CMD_ZERO:
      // EMG calibration, disarm, and encoder zero are later weeks.
      hal_serial_print("ERR not implemented\n");
      break;
    case CMD_FAULT_INJECT:
#ifdef BUYN_ENABLE_FAULT_INJECT
      if (cmd.ok) {
        // One rising edge on pin 13, consumed by the LED step. QA-T-S06.
        g_inject_event = true;
        hal_serial_print("INJECT\n");
      } else {
        reply_ok(false);
      }
#else
      // Release builds leave the symbol undefined (IF-08).
      hal_serial_print("ERR FAULT_INJECT disabled\n");
#endif
      break;
    case CMD_NONE:
      break;
    case CMD_UNKNOWN:
    default:
      hal_serial_print("ERR\n");
      break;
  }
}

void poll_serial(void) {
  while (hal_serial_available() > 0) {
    const int ch = hal_serial_read();
    if (ch < 0) break;
    if (ch == '\r') continue;
    if (ch == '\n') {
      if (!g_line_overflow && g_line_len > 0) {
        g_line[g_line_len] = '\0';
        handle_cmd(comms_parse(g_line));
      }
      g_line_len = 0;
      g_line_overflow = false;
      continue;
    }
    if (g_line_overflow) continue;
    if (static_cast<size_t>(g_line_len) + 1u < sizeof g_line) {
      g_line[g_line_len++] = static_cast<char>(ch);
    } else {
      g_line_overflow = true;
    }
  }
}

void maybe_log(const EmgOutput& emg, float q, float qd, float q_des, float tau_cmd,
               float tau_est) {
  if (!g_log_on) return;
  if ((g_tick % kLogDivider) != 0u) return;
  LogFrame frame;
  frame.t_ms = hal_millis();
  frame.state = g_state;
  frame.kit = g_kit;
  frame.angle_deg = rad_to_deg(q);
  frame.vel_dps = rad_to_deg(qd);
  frame.q_des_deg = rad_to_deg(q_des);
  frame.torque_cmd_nm = tau_cmd;
  frame.torque_est_nm = tau_est;
  frame.emg_raw = emg.raw_counts;
  frame.emg_env = emg.env_f;
  frame.emg_thr = emg.thr_on;
  frame.effort = emg.effort ? 1u : 0u;
  frame.fault = g_latched;
  char line[192];
  if (!comms_format_log(frame, line, static_cast<int>(sizeof line))) return;
  hal_serial_print(line);
  hal_serial_print("\n");
}

}  // namespace

void setup() {
  hal_init();
  act_init();
  arm_button_reset(&g_arm_button);
  kit_watch_init(&g_kit_watch);
  status_led_init(&g_status_led);
  g_kit = kit_id_from_adc(hal_adc_read(PIN_KIT_ID));
  g_last_us = hal_micros();
}

void loop() {
  poll_serial();

  const uint32_t now = hal_micros();
  if (static_cast<uint32_t>(now - g_last_us) < kControlPeriodUs) return;
  const uint32_t gap = static_cast<uint32_t>(now - g_last_us);
  g_last_us = now;
  const bool overrun = gap > kLoopOverrunUs;

  const float dt_ms = static_cast<float>(gap) / 1000.0f;
  // Kit ID every tick so a 20 ms change can be told from a glitch (REQ-13).
  const KitId kit_sample = kit_id_from_adc(hal_adc_read(PIN_KIT_ID));
  const KitWatchOut watched = kit_watch_step(&g_kit_watch, kit_sample, dt_ms, g_state);
  if (watched.have_limits) g_kit = watched.limits_kit;

  const EmgOutput emg =
      emg_update(hal_adc_read(PIN_EMG_ENV), hal_adc_read(PIN_EMG_RAW), kControlDtS);

  ActState act;
  act_read(act);
  const float q = act.valid ? act.q_rad : 0.0f;
  const float qd = act.valid ? act.qd_rad_s : 0.0f;

  // Limits come from the captured kit while armed or in KIT_CHANGED.
  const KitId limits_kit = watched.have_limits ? watched.limits_kit : KIT_UNKNOWN;
  const MotionLimits lim = stage_limits(g_stage, limits_kit, g_tau_limit);
  const float q_target = deg_to_rad(g_target_deg);
  const float move_T = stage_clamp_move_time(g_move_time_s, q_target - q, lim.omega_rad_s);
  const TrajSample des = traj_eval(q, q, (move_T > 0.0f) ? move_T : g_move_time_s, 0.0f);
  const KitParams* kit = kit_params_for(limits_kit);

  CtrlInput ctrl = {};
  ctrl.q = q;
  ctrl.qd = qd;
  ctrl.q_des = des.q;
  ctrl.qd_des = des.qd;
  ctrl.q_target = q_target;
  ctrl.move_time_s = move_T;
  ctrl.hold_s = g_hold_s;
  ctrl.assist_ratio = kit ? kit->assist_ratio_max : 0.0f;
  ctrl.kit = kit;
  const float tau_req = ctrl_torque_request(ctrl);

  const bool reset_request = g_reset_pulse;
  g_reset_pulse = false;
  // Pin 4 must be released for 50 ms after boot/RESET, then pressed again.
  bool arm_request = arm_button_step(&g_arm_button, hal_arm_pressed(), dt_ms);
  if (g_arm_pulse) {
    arm_request = true;
    g_arm_pulse = false;
  }

  FaultCode kit_fault = FAULT_NONE;
  if (watched.kit_changed) {
    kit_fault = FAULT_KIT_CHANGED;
  } else if (g_latched == FAULT_KIT_CHANGED && !watched.reset_kit_ok) {
    kit_fault = FAULT_KIT_CHANGED;
  }

  SafetyInput sin = {};
  sin.estop_fault = hal_estop_fault();
  sin.can_timeout = act_link_lost();
  sin.other_fault = kit_fault;
  sin.reset_request = reset_request;
  sin.loop_overrun = overrun;
  sin.latched_fault = g_latched;
  sin.tau_request_nm = tau_req;
  sin.overspeed_rad_s = lim.overspeed_rad_s;
  const SafetyOutput sout = safety_evaluate(sin);
  // Re-init (and never enable) happens inside safety_command when
  // RESET was accepted. QA-T-S08.
  safety_command(sout);
  g_latched = sout.fault;
  if (sout.reset_accepted) {
    arm_button_reset(&g_arm_button);
    kit_watch_release(&g_kit_watch);
  }

  SmInput sm = {};
  sm.self_test_ok = true;
  sm.fault = sout.fault;
  sm.reset_accepted = sout.reset_accepted;
  sm.arm_request = arm_request;
  sm.kit_valid = lim.motion_allowed;
  sm.calibrated = g_cal_ok;
  const DeviceState prev_state = g_state;
  g_state = sm_step(g_state, sm);
  if (g_state == STATE_ARMED && prev_state != STATE_ARMED) {
    kit_watch_capture(&g_kit_watch);
    if (g_kit_watch.has_capture) g_kit = g_kit_watch.captured;
  }

  // Heartbeat is suppressed while fault injection is compiled in. The
  // only pin-13 edge then is the rising edge at injection (QA-T-S06).
  const bool heartbeat_on = ((g_tick / 250u) % 2u) == 0u;
#ifdef BUYN_ENABLE_FAULT_INJECT
  const bool inject_enabled = true;
#else
  const bool inject_enabled = false;
#endif
  status_led_step(&g_status_led, inject_enabled, g_inject_event, heartbeat_on);
  g_inject_event = false;

  ActState sensed;
  act_read(sensed);
  maybe_log(emg, q, qd, des.q, sout.tau_final_nm, sensed.tau_est_nm);

  ++g_tick;
}
