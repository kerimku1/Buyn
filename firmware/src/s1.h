#pragma once
// S1 heartbeat (pin 5) and cut-state readback (pin 6), D-012 / QA S1.
//
// Pin 5 toggles from the 1 kHz loop only while the supervisor is healthy.
// Electronics block_diagram §13: stop toggling on any fault, on CAN
// timeout (20 ms), or when a loop is missed. An e-stop is a latched
// fault; the sense is also checked so the pin freezes on the same tick.
// The hardware monostable (about 10 ms, RC TBD in E2) is retriggered by
// each edge. This file does not pick that RC.
//
// Pin 6 is the logic-side latch. HIGH = cut (Electrical, PR #41).
// It powers up cut, never self-recloses, and can close only after pin 5
// is toggling and a person presses hardware RESET/START.
//
// Firmware re-arm, in that order: e-stop released, RESET accepted (even
// while pin 6 still reads cut) so the fault clears and pin 5 toggles,
// then the person closes the latch. ARM stays refused while pin 6 is HIGH.
// A cut in ARMED/ASSIST/HOLD/RETURN latches POWER_CUT. That cause is not
// held after the state has left those four, so RESET in FAULT is not
// deadlocked by the cut it just caused.
// A LOW read at boot is POWER_CUT_BOOT and stays active until power cycle.

#include "types.h"

#include <stdbool.h>

struct S1Input {
  bool level;             // pin 5 level currently driven
  bool estop_fault;       // pin 2, D-007
  FaultCode latched;      // supervisor latch, including this tick
  bool loop_overrun;      // tick gap > 2 periods (a missed loop)
  bool can_timeout;       // no feedback for 20 ms
  bool hb_hold;           // FAULT_INJECT HB_STOP
};

struct S1Step {
  bool level;             // level to drive this tick
  bool toggled;
};

// Healthy: toggle. Otherwise hold the pin static.
S1Step s1_heartbeat_step(const S1Input& in);

// True in the states where a cut readback must latch POWER_CUT.
bool s1_cut_latches(DeviceState state, bool power_cut);

// Phase 1 (phase2_fitted false): pin 6 is not fitted. This returns NONE.
// An unfitted or floating pin is never power-present and never
// POWER_CUT_BOOT. Phase 2 (flag true): POWER_CUT in the four motion
// states, and POWER_CUT_BOOT if the pin was LOW at boot.
FaultCode s1_reported_fault(DeviceState state, bool power_cut, bool boot_cut_missing,
                            bool phase2_fitted);

// True only when Phase 2 is fitted AND the pin reads power-present (LOW).
// Phase 1 always returns false, for both pin levels.
bool s1_pin6_power_present(bool pin_high, bool phase2_fitted);
