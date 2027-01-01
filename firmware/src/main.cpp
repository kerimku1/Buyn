#include "actuator.h"
#include "arm_button.h"
#include "arm_gate.h"
#include "comms.h"
#include "config.h"
#include "controller.h"
#include "emg.h"
#include "hal.h"
#include "kit_params.h"
#include "kit_watch.h"
#include "s1.h"
#include "safety.h"
#include "stage.h"
#include "state_machine.h"
#include "status_led.h"
#include "trajectory.h"

#include <Arduino.h>

#include <cmath>

// 1 kHz scheduler. No delay(). Only safety_command() talks to the actuator.

namespace {

uint32_t g_last_us = 0;
uint32_t g_tick = 0;
DeviceState g_state = STATE_BOOT;
FaultCode g_latched = FAULT_NONE;
bool g_log_on = false;
bool g_reset_pulse = false;
bool g_arm_pulse = false;
bool g_disarm_pulse = false;
bool g_cal_request = false;
bool g_inject_event = false;
bool g_hb_level = false;
bool g_hb_hold = false;
// Pin 6 must read cut (HIGH) at power-up. A LOW read is latched for
// the rest of the power cycle.
bool g_boot_cut_missing = false;
ArmGate g_gate;
ArmRefusalHold g_arm_hold = {};
EmgOutput g_emg = {};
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
float g_home_q = 0.0f;
float g_traj_q0 = 0.0f;
float g_traj_qf = 0.0f;
float g_traj_T = 0.0f;
float g_traj_t = 0.0f;
float g_hold_t = 0.0f;
bool g_traj_on = false;
bool g_ramp_down = false;

char g_line[96];
uint8_t g_line_len = 0;
bool g_line_overflow = false;

void reply_ok(bool ok) { hal_serial_print(ok ? "OK\n" : "ERR\n"); }

FaultCode arm_block_reason(uint32_t now_us) {
  const FaultCode kit_why = kit_arm_fault(kit_params_for(g_kit));
  if (kit_why != FAULT_NONE) return kit_why;
  const FaultCode zero_why = act_arm_fault();
  if (zero_why != FAULT_NONE) return zero_why;
  return arm_gate_refuse(&g_gate, now_us);
}

void print_fixed3(float value) {
  char buf[16];
  int p = 0;
  if (value < 0.0f) {
    buf[p++] = '-';
    value = -value;
  }
  if (value > 9999.0f) value = 9999.0f;
  const uint32_t scaled = static_cast<uint32_t>(value * 1000.0f + 0.5f);
  uint32_t ip = scaled / 1000u;
  const uint32_t frac = scaled % 1000u;
  if (ip == 0u) {
    buf[p++] = '0';
  } else {
    char rev[8];
    int n = 0;
    while (ip > 0u && n < 8) {
      rev[n++] = static_cast<char>('0' + (ip % 10u));
      ip /= 10u;
    }
    while (n > 0) buf[p++] = rev[--n];
  }
  buf[p++] = '.';
  buf[p++] = static_cast<char>('0' + (frac / 100u) % 10u);
  buf[p++] = static_cast<char>('0' + (frac / 10u) % 10u);
  buf[p++] = static_cast<char>('0' + (frac % 10u));
  buf[p] = '\0';
  hal_serial_print(buf);
}

void print_emg_note(const EmgOutput& emg) {
  switch (emg.note) {
    case EMG_NOTE_MVC_1: hal_serial_print("CAL MVC 1\n"); break;
    case EMG_NOTE_MVC_2: hal_serial_print("CAL MVC 2\n"); break;
    case EMG_NOTE_MVC_3: hal_serial_print("CAL MVC 3\n"); break;
    case EMG_NOTE_GAP: hal_serial_print("CAL REST\n"); break;
    case EMG_NOTE_OK:
      hal_serial_print("CAL OK rest=");
      print_fixed3(emg.rest_mean);
      hal_serial_print(" std=");
      print_fixed3(emg.rest_std);
      hal_serial_print(" mvc=");
      print_fixed3(emg.mvc);
      hal_serial_print(" thr_on=");
      print_fixed3(emg.thr_on);
      hal_serial_print(" thr_off=");
      print_fixed3(emg.thr_off);
      hal_serial_print("\n");
      break;
    case EMG_NOTE_BAD_SAT: hal_serial_print("CAL FAIL saturated\n"); break;
    case EMG_NOTE_BAD_FLAT: hal_serial_print("CAL FAIL flat\n"); break;
    case EMG_NOTE_BAD_SPAN:
      hal_serial_print("CAL FAIL span rest=");
      print_fixed3(emg.rest_mean);
      hal_serial_print(" mvc=");
      print_fixed3(emg.mvc);
      hal_serial_print("\n");
      break;
    case EMG_NOTE_FAIL_THR: hal_serial_print("CAL FAIL thr\n"); break;
    case EMG_NOTE_NONE:
    default: break;
  }
}

void handle_cmd(const ParsedCmd& cmd) {
  switch (cmd.id) {
    case CMD_HELP:
      hal_serial_print(
          "HELP | STATUS | LOG ON | LOG OFF | CAL START | ARM | DISARM\n"
          "SET TARGET <deg> | SET TIME <s> | SET HOLD <s> | SET LIMIT TAU <nm>\n"
          "SET STAGE <RIG_BRINGUP|RIG_FULL|HUMAN_FIRST|HUMAN_VOLUNTEER>\n"
          "RESET | FAULT_INJECT <CAN_TIMEOUT|ANGLE|OVERSPEED|EMG_BAD|KIT|HB_STOP|BUS_SAG|TX_HOLD> | ZERO"
#ifdef BUYN_ENABLE_FAULT_INJECT
          " | CAN MB"
#endif
          "\n");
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
      hal_serial_print(" cal=");
      if (g_emg.cal_state == EMG_CAL_RUNNING) hal_serial_print("run");
      else if (g_emg.cal_state == EMG_CAL_OK) hal_serial_print("ok");
      else if (g_emg.cal_state == EMG_CAL_BAD) hal_serial_print("bad");
      else hal_serial_print("no");
      if (g_emg.cal_ok) {
        hal_serial_print(" rest=");
        print_fixed3(g_emg.rest_mean);
        hal_serial_print(" std=");
        print_fixed3(g_emg.rest_std);
        hal_serial_print(" mvc=");
        print_fixed3(g_emg.mvc);
        hal_serial_print(" thr_on=");
        print_fixed3(g_emg.thr_on);
        hal_serial_print(" thr_off=");
        print_fixed3(g_emg.thr_off);
      }
      hal_serial_print(act_encoder_zeroed() ? " zero=yes\n" : " zero=no\n");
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
    case CMD_ARM: {
      // Never print OK here. The gate answers, and only an ARMED edge prints OK.
      if (g_state != STATE_IDLE) {
        hal_serial_print("ERR ARM state\n");
        break;
      }
      const uint32_t t_us = hal_micros();
      arm_gate_note_power(&g_gate, hal_estop_fault(), hal_cut_pin_high(), kPhase2CutFitted, t_us);
      const FaultCode why = arm_block_reason(t_us);
      if (why != FAULT_NONE) {
        char line[48];
        arm_format_refuse(why, line, static_cast<int>(sizeof line));
        hal_serial_print(line);
        arm_refusal_set(&g_arm_hold, why);
        break;
      }
      g_arm_pulse = true;
      break;
    }
    case CMD_CAL_START:
      if (!emg_cal_allowed(g_state)) {
        hal_serial_print("ERR cal state\n");
        break;
      }
      g_cal_request = true;
      break;
    case CMD_DISARM:
      // Kill path: leave ARMED / motion so the next tick sets motor_disable
      // and the kill edge can abort pending TX.
      if (g_state == STATE_ARMED || g_state == STATE_ASSIST || g_state == STATE_HOLD ||
          g_state == STATE_RETURN) {
        g_disarm_pulse = true;
        reply_ok(true);
      } else {
        hal_serial_print("ERR DISARM state\n");
      }
      break;
    case CMD_ZERO: {
      // IF-08: rig setup, IDLE only, and only on a fresh encoder sample.
      const bool disarmed = g_state == STATE_IDLE;
      const ZeroStatus z = act_cmd_zero(disarmed, g_kit, hal_micros());
      if (z == ZERO_OK) {
        reply_ok(true);
      } else if (z == ZERO_ARMED) {
        hal_serial_print("ERR ZERO armed\n");
      } else if (z == ZERO_STALE) {
        hal_serial_print("ERR ZERO stale\n");
      } else if (z == ZERO_BAD_KIT) {
        hal_serial_print("ERR ZERO kit\n");
      } else if (z == ZERO_MOVING) {
        hal_serial_print("ERR ZERO moving\n");
      } else {
        hal_serial_print("ERR ZERO no feedback\n");
      }
      break;
    }
#ifdef BUYN_ENABLE_FAULT_INJECT
    case CMD_CAN_MB:
      {
        const int n = hal_can_mailbox_n();
        for (int i = 0; i < n; ++i) {
          // CODE and IFLAG for every mailbox. Last torque follows.
          hal_serial_print("MB ");
          char num[8];
          num[0] = static_cast<char>('0' + (i / 10));
          num[1] = static_cast<char>('0' + (i % 10));
          num[2] = '\0';
          hal_serial_print(num);
          hal_serial_print(" code=");
          const int code = hal_can_mailbox_code(i);
          num[0] = static_cast<char>('0' + ((code / 10) % 10));
          num[1] = static_cast<char>('0' + (code % 10));
          hal_serial_print(num);
          hal_serial_print(hal_can_mailbox_iflag(i) ? " iflag=1\n" : " iflag=0\n");
        }
        hal_serial_print("tau=");
        print_fixed3(act_last_tau_cmd());
        hal_serial_print(" fault=");
        hal_serial_print(fault_name(g_latched));
        hal_serial_print("\n");
      }
      break;
#endif
    case CMD_FAULT_INJECT:
#ifdef BUYN_ENABLE_FAULT_INJECT
      if (cmd.ok) {
        // One rising edge on pin 13, consumed by the LED step. QA-T-S06.
        // HB_STOP also holds pin 5 static until RESET.
        g_inject_event = true;
        if (cmd.inject == INJECT_HB_STOP) g_hb_hold = true;
        // BUS_SAG only lowers a fake 0x017 sample. It does not enable the motor.
        if (cmd.inject == INJECT_BUS_SAG) arm_gate_inject_sag(&g_gate, hal_micros());
        // TX_HOLD keeps frames pending so P1-11 row 13 can fire the kill
        // edge with mailboxes occupied. It does not enable the motor.
        if (cmd.inject == INJECT_TX_HOLD) hal_can_set_tx_hold(true);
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
  frame.vbus_v = arm_gate_vbus(&g_gate);
  frame.ibus_a = arm_gate_ibus(&g_gate);
  const bool pending = arm_refusal_pending(&g_arm_hold);
  // Hold the refusal until one IF-07 line carries it. Force that line
  // even off the 100 Hz grid, including when LOG is off.
  if (!g_log_on && !pending) return;
  if (!pending && (g_tick % kLogDivider) != 0u) return;
  frame.fault = arm_refusal_for_frame(&g_arm_hold, g_latched);
  char line[192];
  if (!comms_format_log(frame, line, static_cast<int>(sizeof line))) return;
  hal_serial_print(line);
  hal_serial_print("\n");
  if (pending && frame.fault == g_arm_hold.token) arm_refusal_mark_logged(&g_arm_hold);
}

}  // namespace

void setup() {
  hal_init();
  arm_gate_init(&g_gate);
  act_init();
  emg_init();
  // Phase 1: pin 6 is not fitted. A floating pin must not latch POWER_CUT_BOOT.
  g_boot_cut_missing =
      kPhase2CutFitted && !cut_readback_is_cut(hal_cut_pin_high());
  arm_button_reset(&g_arm_button);
  kit_watch_init(&g_kit_watch);
  status_led_init(&g_status_led);
  g_kit = kit_id_from_adc(hal_adc_read(PIN_KIT_ID));
  act_bind_kit(g_kit);
  g_last_us = hal_micros();
}

void loop() {
  poll_serial();

  const uint32_t now = hal_micros();
  if (static_cast<uint32_t>(now - g_last_us) < kControlPeriodUs) {
    // Keep an ARM refusal until an IF-07 line has carried it.
    return;
  }
  const uint32_t gap = static_cast<uint32_t>(now - g_last_us);
  g_last_us = now;
  const bool overrun = gap > kLoopOverrunUs;

  const float dt_ms = static_cast<float>(gap) / 1000.0f;
  uint8_t rx[8];
  uint32_t rx_id = 0;
  for (int ntry = 0; ntry < 4; ++ntry) {
    const int n = hal_can_recv(&rx_id, rx, 8);
    if (n <= 0) break;
    act_ingest(rx_id, rx, static_cast<uint8_t>(n), now);
    arm_gate_ingest(&g_gate, rx_id, rx, static_cast<uint8_t>(n), now);
  }
  if ((g_tick % kBusPollDivider) == 0u) (void)can_simple_request_bus();
  arm_gate_note_power(&g_gate, hal_estop_fault(), hal_cut_pin_high(), kPhase2CutFitted, now);
  // Kit ID every tick so a 20 ms change can be told from a glitch (REQ-13).
  const KitId kit_sample = kit_id_from_adc(hal_adc_read(PIN_KIT_ID));
  const KitWatchOut watched = kit_watch_step(&g_kit_watch, kit_sample, dt_ms, g_state);
  if (watched.have_limits) g_kit = watched.limits_kit;
  act_bind_kit(g_kit);

  // The begin tick does not count a sample. State is still IDLE until
  // sm_step, and a restart from CALIBRATE waits one tick the same way.
  const bool want_cal = g_cal_request;
  g_cal_request = false;
  bool cal_began = false;
  if (want_cal && emg_cal_allowed(g_state)) {
    emg_cal_begin();
    cal_began = true;
    hal_serial_print("CAL REST\n");
  }
  const bool in_cal = (g_state == STATE_CALIBRATE) && !cal_began;
  g_emg = emg_update(hal_adc_read(PIN_EMG_ENV), hal_adc_read(PIN_EMG_RAW), kControlDtS, in_cal);
  const EmgOutput& emg = g_emg;

  ActState act;
  act_read(act);
  const float q = act.valid ? act.q_rad : 0.0f;
  const float qd = act.valid ? act.qd_rad_s : 0.0f;

  // Limits come from the captured kit while armed or in KIT_CHANGED.
  const KitId limits_kit = watched.have_limits ? watched.limits_kit : KIT_UNKNOWN;
  const MotionLimits lim = stage_limits(g_stage, limits_kit, g_tau_limit);
  const float q_target = deg_to_rad(g_target_deg);
  // D-024: knee commands stay at or below 0.585 rad/s. The knee OVERSPEED
  // trip is 0.65 rad/s at every stage, including the rig.
  float plan_omega = lim.omega_rad_s;
  if (limits_kit == KIT_KNEE) plan_omega = knee_clamp_cmd_speed(plan_omega);
  const float move_T = stage_clamp_move_time(g_move_time_s, q_target - q, plan_omega);
  TrajSample des = traj_eval(q, q, (move_T > 0.0f) ? move_T : g_move_time_s, 0.0f);
  if (g_traj_on && (g_state == STATE_ASSIST || g_state == STATE_RETURN)) {
    g_traj_t += kControlDtS;
    des = traj_eval(g_traj_q0, g_traj_qf, g_traj_T, g_traj_t);
  } else if (g_state == STATE_HOLD) {
    des.q = g_traj_qf;
    des.qd = 0.0f;
    g_hold_t += kControlDtS;
  } else if (g_state == STATE_RETURN) {
    des.q = g_home_q;
    des.qd = 0.0f;
  }
  float qd_cmd = (limits_kit == KIT_KNEE) ? knee_clamp_cmd_speed(des.qd) : des.qd;
  const KitParams* kit = kit_params_for(limits_kit);

  CtrlInput ctrl = {};
  ctrl.q = q;
  ctrl.qd = qd;
  ctrl.q_des = des.q;
  ctrl.qd_des = qd_cmd;
  ctrl.q_target = q_target;
  ctrl.move_time_s = move_T;
  ctrl.hold_s = g_hold_s;
  ctrl.assist_ratio = kit ? kit->assist_ratio_max : 0.0f;
  ctrl.dt_s = kControlDtS;
  ctrl.state = g_state;
  if (g_state == STATE_RETURN && std::fabs(q - g_home_q) <= deg_to_rad(2.0f) &&
      std::fabs(qd) <= 0.15f) {
    g_ramp_down = true;
  }
  ctrl.ramp_down = g_ramp_down;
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
  if (g_disarm_pulse) {
    g_disarm_pulse = false;
    if (g_state == STATE_ARMED || g_state == STATE_ASSIST || g_state == STATE_HOLD ||
        g_state == STATE_RETURN) {
      g_state = STATE_IDLE;
      arm_request = false;
      g_arm_pulse = false;
    }
  }
  if (arm_request && g_state == STATE_IDLE) {
    const FaultCode why = arm_block_reason(now);
    if (why != FAULT_NONE) {
      arm_request = false;
      char line[48];
      if (arm_format_refuse(why, line, static_cast<int>(sizeof line))) hal_serial_print(line);
      arm_refusal_set(&g_arm_hold, why);
    }
  }

  // Pin 6 cut is not an active cause once the state is FAULT, so RESET
  // can restart the heartbeat before the latch closes. E-stop still blocks
  // it. Feedback is expected only while armed and the CAN driver is up.
  // Phase 1 ignores pin 6. Unfitted/floating must not read as power present.
  const bool power_cut =
      kPhase2CutFitted && cut_readback_is_cut(hal_cut_pin_high());
  act_note_time(now);
  const bool link_active = g_state == STATE_ARMED || g_state == STATE_ASSIST ||
                           g_state == STATE_HOLD || g_state == STATE_RETURN;
  act_set_expecting(act_can_ready() && link_active, now);
  SafetyInput sin = {};
  sin.estop_fault = hal_estop_fault();
  sin.can_timeout = act_link_lost();
  sin.can_expecting = act_expecting();
  sin.feedback_age_ms = act_feedback_age_ms();
  sin.other_fault = s1_reported_fault(g_state, power_cut, g_boot_cut_missing, kPhase2CutFitted);
  sin.reset_request = reset_request;
  sin.loop_overrun = overrun;
  sin.latched_fault = g_latched;
  sin.tau_request_nm = tau_req;
  sin.tau_limit_nm = lim.tau_nm;
  sin.overspeed_rad_s = lim.overspeed_rad_s;
  sin.q_rad = q;
  sin.qd_rad_s = qd;
  sin.feedback_valid = act.valid;
  if (kit) {
    sin.q_soft_min = kit->q_soft_min;
    sin.q_soft_max = kit->q_soft_max;
    sin.mount_play_deg = kit->mount_play_deg;
  }
  sin.kit_changed = watched.kit_changed ||
                    (g_latched == FAULT_KIT_CHANGED && !watched.reset_kit_ok);
  sin.emg_bad = emg_fault_is_active(g_state, g_latched, emg.quality_bad);
  sin.state = g_state;
  sin.stage = g_stage;
  const bool armed = g_state == STATE_ARMED || g_state == STATE_ASSIST ||
                     g_state == STATE_HOLD || g_state == STATE_RETURN;
  const FaultCode bus_fault = arm_gate_step(&g_gate, now, armed, dt_ms);
  if (sin.other_fault == FAULT_NONE && bus_fault != FAULT_NONE) sin.other_fault = bus_fault;
  const SafetyOutput sout = safety_evaluate(sin);
  // Re-init (and never enable) happens inside safety_command when
  // RESET was accepted. QA-T-S08.
  safety_command(sout);
  const FaultCode prev_latch = g_latched;
  g_latched = sout.fault;
  // QA S3: a latched EMG_BAD drops the accepted calibration. RESET can
  // return to IDLE, but ARM stays refused until CAL START passes again.
  if (g_latched == FAULT_EMG_BAD && prev_latch != FAULT_EMG_BAD) emg_clear_cal();
  if (sout.reset_accepted) {
    arm_button_reset(&g_arm_button);
    kit_watch_release(&g_kit_watch);
    g_hb_hold = false;
    hal_can_set_tx_hold(false);
    arm_gate_on_reset(&g_gate, now);
  }

  SmInput sm = {};
  sm.self_test_ok = !g_boot_cut_missing;
  sm.fault = sout.fault;
  sm.reset_accepted = sout.reset_accepted;
  sm.arm_request = arm_request;
  sm.kit_valid = lim.motion_allowed;
  sm.calibrated = emg.cal_ok;
  sm.cal_request = cal_began;
  sm.cal_done = emg.cal_finished;
  sm.effort = emg.effort;
  sm.power_cut = power_cut;
  const float near = deg_to_rad(3.0f);
  if (kit) {
    const float lo = kit->q_soft_min + deg_to_rad(3.0f);
    const float hi = kit->q_soft_max - deg_to_rad(3.0f);
    const bool at_stop = (g_traj_qf >= q && q >= hi - near) || (g_traj_qf <= q && q <= lo + near);
    sm.at_target = (std::fabs(q - g_traj_qf) <= near) || at_stop;
  }
  sm.hold_done = !emg.effort || g_hold_t >= g_hold_s;
  // Leave RETURN only after the request has slewed to 0, so IDLE does not
  // step the command. A fault still steps to 0 in safety_command().
  sm.return_done = g_ramp_down && std::fabs(tau_req) <= 1.0e-4f;
  const DeviceState prev_state = g_state;
  g_state = sm_step(g_state, sm);
  if (g_state == STATE_ASSIST && prev_state != STATE_ASSIST) {
    g_home_q = q;
    g_traj_q0 = q;
    g_traj_qf = q_target;
    g_traj_T = (move_T > 0.0f) ? move_T : g_move_time_s;
    g_traj_t = 0.0f;
    g_traj_on = true;
    g_ramp_down = false;
  } else if (g_state == STATE_HOLD && prev_state != STATE_HOLD) {
    g_hold_t = 0.0f;
    g_traj_on = false;
  } else if (g_state == STATE_RETURN && prev_state != STATE_RETURN) {
    g_traj_q0 = q;
    g_traj_qf = g_home_q;
    g_traj_T = stage_clamp_move_time(g_move_time_s, g_home_q - q, plan_omega);
    if (!(g_traj_T > 0.0f)) g_traj_T = g_move_time_s;
    g_traj_t = 0.0f;
    g_traj_on = true;
    g_ramp_down = false;
  } else if (g_state != STATE_ASSIST && g_state != STATE_HOLD && g_state != STATE_RETURN) {
    g_traj_on = false;
    g_ramp_down = false;
    if (g_state == STATE_FAULT) ctrl_reset();
  }
  if (prev_state == STATE_CALIBRATE && g_state != STATE_CALIBRATE && !emg.cal_finished) {
    emg_cal_abort();
  } else if (cal_began && g_state != STATE_CALIBRATE) {
    emg_cal_abort();
  }
  print_emg_note(emg);
  if (g_state == STATE_ARMED && prev_state != STATE_ARMED) {
    arm_gate_capture_vref(&g_gate, now);
    // A refusal that already happened must not ride onto this ARM line.
    arm_refusal_clear(&g_arm_hold);
    hal_serial_print("OK\n");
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

  // Pin 5. Edges only while the supervisor is healthy. A fault, e-stop,
  // missed loop, CAN timeout, or HB_STOP holds the last level.
  S1Input hb = {};
  hb.level = g_hb_level;
  hb.estop_fault = hal_estop_fault();
  hb.latched = g_latched;
  hb.loop_overrun = overrun;
  hb.can_timeout = act_link_lost();
  hb.hb_hold = g_hb_hold;
  const S1Step hb_step = s1_heartbeat_step(hb);
  g_hb_level = hb_step.level;
  hal_heartbeat_set(g_hb_level);
  hal_safe_scope_set(g_latched != FAULT_NONE);

  ActState sensed;
  act_read(sensed);
  maybe_log(emg, q, qd, des.q, sout.tau_final_nm, sensed.tau_est_nm);

  ++g_tick;
}
