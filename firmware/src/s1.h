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
// Pin 6 is the logic-side latch (powers up off). Polarity is
// kCutStateHighIsCut. PROVISIONAL: D-012 does not name the level.
// A cut in ARMED/ASSIST/HOLD/RETURN latches POWER_CUT. A cut refuses ARM.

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
