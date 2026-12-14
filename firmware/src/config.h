#pragma once
// Pins, rates, and global limits.
// IF-04 pinout confirmed by EE (D-012; docs/requirements.md).
// IF-03 kit-ID thresholds and IF-06 numeric kit values live in kit_params.h.
//
// No Teensy 4.1 pin is 5 V tolerant. Do not drive any pin above 3.3 V.

#include <stdint.h>

// --- IF-04 Teensy 4.1 pins (numeric, so this header builds natively) ---
// Arduino names: A0 = 14, A1 = 15, A2 = 16.

constexpr uint8_t PIN_CAN_TX = 22;       // CAN1 TX, CTX1, to transceiver TXD (IF-05)
constexpr uint8_t PIN_CAN_RX = 23;       // CAN1 RX, CRX1, from transceiver RXD
constexpr uint8_t PIN_EMG_ENV = 14;      // A0, MyoWare ENV, 0–3.3 V
constexpr uint8_t PIN_KIT_ID = 15;       // A1, kit resistor divider (IF-03)
constexpr uint8_t PIN_EMG_RAW = 16;      // A2, optional MyoWare RAW, debug/plots
constexpr uint8_t PIN_ESTOP = 2;         // E-stop sense, INPUT_PULLUP. See kEstopNcSense.
constexpr uint8_t PIN_BUZZER = 3;        // buzzer, output
constexpr uint8_t PIN_ARM_BUTTON = 4;    // START/ARM, INPUT_PULLUP, active LOW
constexpr uint8_t PIN_S1_HEARTBEAT = 5;  // S1 heartbeat out. Toggled from the 1 kHz loop (D-012, QA S1).
constexpr uint8_t PIN_CUT_STATE = 6;     // Cut-state readback in. Logic-side latch (D-012).
constexpr uint8_t PIN_LED = 13;          // onboard status LED, output

// Electrical confirmed HIGH = cut (PR #41). The latch powers up off, so
// pin 6 must read HIGH at boot. INPUT_PULLUP makes an open wire look cut.
// LOW = the hardware RESET/START has closed the latch (power available).
constexpr bool kCutStateHighIsCut = true;

constexpr bool cut_readback_is_cut(bool pin_high) {
  return kCutStateHighIsCut ? pin_high : !pin_high;
}

// E-stop sense polarity. One constant. Final per D-007.
//
// The e-stop is a 2NC latching button.
//   NC contact 1 stays in series with 24 V motor power and cuts the actuator
//   with no software in the path (REQ-12). Firmware must never be the only stop.
//   NC contact 2 is the logic-side sense, wired to logic GND with no bridge
//   across the isolation barrier (D-003), into Teensy pin 2 (INPUT_PULLUP).
//
// kEstopNcSense true (the D-007 wiring):
//   LOW  = contact closed = released = OK
//   HIGH = contact open   = pressed, OR the sense wire is broken
//   → latch ESTOP. An open wire fails safe (QA-T-H01 "sense wire open").
// kEstopNcSense false is the old NO-contact polarity (LOW = pressed). It is
// not the product decision. D-007 is final.
constexpr bool kEstopNcSense = true;

// True when this pin reading means "stop" (pressed or, in NC mode, wire open).
constexpr bool estop_sense_is_fault(bool pin_high) {
  return kEstopNcSense ? pin_high : !pin_high;
}

constexpr uint32_t kSerialBaud = 115200;

// --- Rates (firmware/ARCHITECTURE.md) ---
// Control loop is 1 kHz. 500 Hz is the documented fallback if CAN cannot
// keep up; this skeleton stays at 1 kHz until that measurement exists.
constexpr uint32_t kControlHz = 1000;
constexpr uint32_t kControlPeriodUs = 1000000u / kControlHz;
constexpr float kControlDtS = 1.0f / static_cast<float>(kControlHz);
constexpr uint32_t kEmgHz = 1000;          // analogReadResolution(12), averaging 4
constexpr uint32_t kLogHz = 100;           // REQ-19, every 10th control tick
constexpr uint32_t kLogDivider = kControlHz / kLogHz;
constexpr uint32_t kKitIdHz = 10;          // IF-03 / REQ-13
constexpr uint32_t kKitIdDivider = kControlHz / kKitIdHz;

// Safety check 12 uses a gap longer than two periods (role spec §8).
// The timing note in §3 says "> period"; the fault table says "period ×2".
// The fault table wins until PM says otherwise. Not latched until safety W6.
constexpr uint32_t kLoopOverrunUs = kControlPeriodUs * 2u;

// --- Global limits ---
constexpr float kPi = 3.14159265358979323846f;
constexpr float kDegToRad = kPi / 180.0f;
constexpr float kRadToDeg = 180.0f / kPi;

constexpr float kOmegaMaxRadS = 2.0f;         // REQ-06, both kits
constexpr float kTauHardwarePeakNm = 22.0f;   // REQ-05, actuator absolute limit
constexpr float kTauRateMaxNmPerS = 50.0f;    // safety check 7, no torque jerks
constexpr float kTauBringupNm = 2.0f;         // RIG_BRINGUP torque cap; team safety rule 4
constexpr float kCanTimeoutMs = 20.0f;        // REQ-14, torque 0 well inside 50 ms

// D-026: after the first heartbeat 0x001 that follows silence or comm loss,
// refuse ARM until this precharge holdoff has elapsed.
constexpr uint32_t kPrechargeHoldoffMs = 1500;
constexpr uint32_t kPrechargeHoldoffUs = kPrechargeHoldoffMs * 1000u;
// ODrive CAN Simple default heartbeat is 100 ms. Three missed periods is
// "no heartbeat" / comm loss; the next 0x001 starts a new holdoff.
constexpr uint32_t kHeartbeatLossMs = 300;
constexpr uint32_t kHeartbeatLossUs = kHeartbeatLossMs * 1000u;

// D-028: firmware backstop for a stuck-open precharge bypass. The hardware
// thermal cutoff is primary. Thresholds below cite D-026/D-028.
// Poll Get_Bus_Voltage_Current (CMD 0x017) at >= 50 Hz. While armed, trip
// if (I > 0.5 A and (Vref-Vbus)/I > 3 ohm) OR (Vref-Vbus > 2 V), for 20 ms.
// One poll period + debounce is inside the 100 ms QA SAFE budget.
// Vref is the pre-ARM bus voltage, taken at ARM only after the holdoff.
constexpr uint32_t kBusPollHz = 50;
constexpr uint32_t kBusPollDivider = kControlHz / kBusPollHz;
constexpr uint32_t kBusStaleMs = 3u * (1000u / kBusPollHz); // 60 ms, 3 polls
constexpr uint32_t kBusStaleUs = kBusStaleMs * 1000u;
constexpr float kBypassIMinA = 0.5f;
constexpr float kBypassROpenOhm = 3.0f;
constexpr float kBypassSagV = 2.0f;
constexpr uint32_t kBypassDebounceMs = 20;
constexpr uint32_t kBypassDebounceUs = kBypassDebounceMs * 1000u;

constexpr uint32_t kCanCmdHeartbeat = 0x01u;
constexpr uint32_t kCanCmdSetLimits = 0x0Fu; // D-019: firmware must never send this
constexpr uint32_t kCanCmdBusVi = 0x17u;     // RTR to (node_id << 5) | 0x17
// TRA T-06 #8: shipped default node id was not in the manual. 0 is the
// ODrive CAN Simple default. A wrong id fails closed (no 0x017 → no ARM).
constexpr uint32_t kActuatorNodeId = 0u;

constexpr uint32_t can_simple_id(uint32_t cmd) {
  return (kActuatorNodeId << 5) | (cmd & 0x1Fu);
}
constexpr bool can_id_is_set_limits(uint32_t id_or_cmd) {
  return (id_or_cmd & 0x1Fu) == kCanCmdSetLimits;
}

static_assert(kBusPollHz >= 50u, "D-028: bus poll >= 50 Hz");
static_assert(kBusStaleMs == 60u, "D-028: stale after 3 poll periods");
static_assert((1000u / kBusPollHz) + kBypassDebounceMs <= 100u,
              "QA: bypass detection to SAFE within 100 ms");
constexpr float kMinMoveTimeS = 1.5f;         // REQ-06, 90 deg takes at least this
constexpr float kSoftMarginDeg = 5.0f;        // REQ-10, soft stop inside hard stop
constexpr float kAngleFaultExtraDeg = 3.0f;   // past the soft stop → ANGLE_LIMIT
constexpr float kTrackErrDeg = 25.0f;         // safety check 10
constexpr float kTrackErrTimeS = 0.5f;

constexpr uint16_t kAdcBits = 12;
constexpr uint16_t kAdcFullScale = 4095;
constexpr float kAdcVref = 3.3f;

constexpr float deg_to_rad(float deg) { return deg * kDegToRad; }
constexpr float rad_to_deg(float rad) { return rad * kRadToDeg; }

// Test stage (provisional). Medical advice relayed by PM. Not a frozen
// requirement: no D-number yet, and the QA Human-Test Gate has not been
// signed. Caps can change. See firmware/ARCHITECTURE.md.
//
// Boot stage is RIG_BRINGUP. A later rig stage is selected only with
// SET STAGE while IDLE. SET LIMIT TAU only lowers.
//
// HUMAN_FIRST and HUMAN_VOLUNTEER are refused unless the translation unit
// is built with BUYN_ENABLE_HUMAN_STAGES. That flag is not in
// platformio.ini. It may be enabled only after QA signs the Human-Test Gate.
enum TestStage : uint8_t {
  STAGE_RIG_BRINGUP = 0,  // tau <= 2 Nm, omega <= 2.0 rad/s
  STAGE_RIG_FULL,         // tau = kit tau_max, omega <= 2.0 rad/s
  STAGE_HUMAN_FIRST,      // tau <= 1 Nm, omega <= 0.5 rad/s (~30 deg/s)
  STAGE_HUMAN_VOLUNTEER   // elbow tau <= 3 Nm, omega <= 1.0 rad/s
};

constexpr TestStage kBootTestStage = STAGE_RIG_BRINGUP;

constexpr float kStageHumanFirstTauNm = 1.0f;
constexpr float kStageHumanFirstOmega = 0.5f;       // ~28.6 deg/s, called ~30
constexpr float kStageHumanVolunteerTauNm = 3.0f;   // elbow only
constexpr float kStageHumanVolunteerOmega = 1.0f;
constexpr float kOverspeedRatio = 1.3f;              // check 8, times effective omega
// Trip is min(1.3 * effective omega, REQ-06 2.0 rad/s). Planned moves
// stay at or below 0.8 of that trip so a normal trajectory does not trip.
constexpr float kPlanPeakFraction = 0.8f;
constexpr float kArmReleaseQualifyMs = 50.0f;        // HIGH before a new press counts
constexpr float kArmPressDebounceMs = 20.0f;
constexpr float kKitChangeDebounceMs = 20.0f;        // REQ-13 kit-change filter
