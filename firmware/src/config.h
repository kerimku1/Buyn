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
// Scope mark for the bypass bench. Not an IF-04 function. HIGH while a
// fault is latched; the rising edge is SAFE entry. Pin 9 is otherwise free.
constexpr uint8_t PIN_SAFE_SCOPE = 9;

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
// The fault table wins until PM says otherwise. A gap past this latches
// LOOP_OVERRUN.
constexpr uint32_t kLoopOverrunUs = kControlPeriodUs * 2u;

// --- Global limits ---
constexpr float kPi = 3.14159265358979323846f;
constexpr float kDegToRad = kPi / 180.0f;
constexpr float kRadToDeg = 180.0f / kPi;

constexpr float kOmegaMaxRadS = 2.0f;         // REQ-06, both kits
constexpr float kTauHardwarePeakNm = 22.0f;   // REQ-05, actuator absolute limit
constexpr float kTauRateMaxNmPerS = 50.0f;    // safety check 7, no torque jerks
constexpr float kTauBringupNm = 2.0f;         // RIG_BRINGUP torque cap; team safety rule 4
// D-030 / IF-06. 6061 mount, compile-time ceiling 3.0 N·m, proof 6.0 N·m.
// Driver current_lim 1.5 A = 3.0 N·m at Kt 2.0. Ceiling is not a rig setpoint.
constexpr float kMountTorqueCeilingNm = 3.0f;
// Compile-time rig hold. Default ON in every env (teensy41, test, native).
// Lift only in a later reviewed PR after comm loss has passed AND the
// Jan 12 pin/bearing gate has closed (D-027). No runtime command lifts it.
// Turning it off needs an explicit -DBUYN_RIG_HOLD_2NM=0.
#ifndef BUYN_RIG_HOLD_2NM
#define BUYN_RIG_HOLD_2NM 1
#endif
constexpr bool kRigTorqueHoldOn = BUYN_RIG_HOLD_2NM != 0;
constexpr float kRigTorqueHoldNm = 2.0f;
constexpr float kRigCurrentHoldA = 1.0f;
#if !BUYN_RIG_HOLD_2NM
#warning "BUYN_RIG_HOLD_2NM is off: D-027 still gates >2 N·m until comm loss passed AND Jan 12 pin/bearing gate closed"
#endif
static_assert(kRigTorqueHoldOn, "BUYN_RIG_HOLD_2NM stays on until a later gated PR");
static_assert(kRigTorqueHoldNm == 2.0f, "rig hold is 2.0 N·m");
static_assert(kRigCurrentHoldA == 1.0f, "rig hold current is 1.0 A");
constexpr float kCanTimeoutMs = 20.0f;        // REQ-14, torque 0 well inside 50 ms

// D-026 (docs/decisions/D-026.md): 1.5 s after the later of "power restored" and the first 0x001
// after that. Phase 1 restarts on pin 2 HIGH, on Vbus below kVbusFloorV,
// and on a heartbeat gap of kHeartbeatLossMs. Pin 6 is Phase 2 only.
constexpr uint32_t kPrechargeHoldoffMs = 1500;
constexpr uint32_t kPrechargeHoldoffUs = kPrechargeHoldoffMs * 1000u;
// QA S2-1. A gap of 150 ms or more with no 0x001 is comm loss.
constexpr uint32_t kHeartbeatLossMs = 150;
constexpr uint32_t kHeartbeatLossUs = kHeartbeatLossMs * 1000u;

// PROVISIONAL. EE: driver minimum input is 15 V. 18 V is 3 V above that,
// so a fuse or supply dropout on 0x017 restarts precharge before brown-out.
// The coil-switch bench at >= 0.3 A through 10 ohm leaves the driver near 21 V.
constexpr float kVbusFloorV = 18.0f;

// Phase 1 does not fit pin 6 (CUT_READ is behind Usense6, E-A2, Phase 2).
// Define BUYN_PHASE2_CUT_HOLDOFF only after that hardware is on the board.
// While this is false, pin 6 cannot latch POWER_CUT_BOOT and cannot read
// as power present.
#ifdef BUYN_PHASE2_CUT_HOLDOFF
constexpr bool kPhase2CutFitted = true;
#else
constexpr bool kPhase2CutFitted = false;
#endif

// D-028 (docs/decisions/D-028.md) and D-033 (docs/decisions/D-033.md): firmware backstop. The U18 TCO (D-033, replaces EYP2BN082) is primary.
// Thresholds cite D-026/D-028. Poll 0x017 at >= 50 Hz.
// Trip while armed on 2 consecutive bad samples (not one held reading):
//   (I > 0.5 A and (Vref-Vbus)/I > 3 ohm) OR (Vref-Vbus > 2 V).
// Two polls is 40 ms. One lost reply is 60 ms. Both are inside 100 ms.
// The 2 V term stays provisional until the closed-bypass sag measurement.
constexpr uint32_t kBusPollHz = 50;
constexpr uint32_t kBusPollDivider = kControlHz / kBusPollHz;
constexpr uint32_t kBusStaleMs = 3u * (1000u / kBusPollHz); // 60 ms, 3 polls
constexpr uint32_t kBusStaleUs = kBusStaleMs * 1000u;
constexpr float kBypassIMinA = 0.5f;
constexpr float kBypassROpenOhm = 3.0f;
constexpr float kBypassSagV = 2.0f; // PROVISIONAL until the sag-vs-current step
constexpr uint8_t kBypassMinSamples = 2;

constexpr uint32_t kCanCmdHeartbeat = 0x01u;
constexpr uint32_t kCanCmdSetAxisState = 0x07u; // CANSimple idle / closed-loop
constexpr uint32_t kCanCmdGetEncoder = 0x09u;   // pos [rev], vel [rev/s]
// Cyclic 0x009 period. SIM-12 (1 kHz zero-order hold, 1.0 N·m outward)
// stops inside the limits at 1, 2 and 5 ms. The rig sends 0x009 at
// <= 5 ms (>= 200 Hz). Target is 1–2 ms. Slower is not a qualified build.
// P1-11 and P1-14 keep the rig horizontal (gravity about the joint ~ 0).
// Full dummy gravity is above the 3.0 N·m ceiling.
constexpr uint32_t kEncoderFbPeriodMaxMs = 5;
constexpr uint32_t kEncoderFbPeriodTargetMs = 2;
constexpr float kEncoderFbWorstS =
    static_cast<float>(kEncoderFbPeriodMaxMs) * 0.001f;
static_assert(kEncoderFbPeriodMaxMs == 5u, "0x009 period used by SIM-12");
static_assert(kEncoderFbPeriodTargetMs <= kEncoderFbPeriodMaxMs, "target is at least as fast");
constexpr uint32_t kCanCmdSetTorque = 0x0Eu;    // Set_Input_Torque, not Set_Limits
constexpr uint32_t kCanCmdSetLimits = 0x0Fu; // D-019: firmware must never send this
constexpr uint32_t kCanCmdBusVi = 0x17u;     // RTR to (node_id << 5) | 0x17
constexpr uint32_t kAxisStateIdle = 1u;      // disable frame, motor not enabled
constexpr uint32_t kAxisStateClosedLoop = 8u;
// TRA T-06 #8: shipped default node id was not in the manual. 0 is the
// ODrive CAN Simple default. A wrong id fails closed (no 0x017 → no ARM).
constexpr uint32_t kActuatorNodeId = 0u;

constexpr uint32_t can_simple_id(uint32_t cmd) {
  return (kActuatorNodeId << 5) | (cmd & 0x1Fu);
}
constexpr bool can_id_is_set_limits(uint32_t id_or_cmd) {
  // Low 5 bits are the CANSimple command for an 11-bit id and for a
  // 29-bit extended id. Bit 31 is ignored so a stack that tags IDE there
  // still cannot sneak 0x00F through.
  const uint32_t id = id_or_cmd & 0x1FFFFFFFu;
  return (id & 0x1Fu) == kCanCmdSetLimits;
}

// Single send-path predicate. `extended` is the IDE bit. Set_Limits is
// refused for both standard and extended frames.
constexpr bool hal_can_id_blocked(uint32_t id, bool extended) {
  // IDE picks the id width. The CANSimple command is the low 5 bits
  // for a standard frame and for an extended frame. Set_Limits is
  // refused in both cases.
  const uint32_t masked = extended ? (id & 0x1FFFFFFFu) : (id & 0x7FFu);
  return (masked & 0x1Fu) == kCanCmdSetLimits;
}

// FlexCAN_T4::write() is the wrong success test: struct2queueTx is
// declared bool and returns -2 (bus-off) and -1 (queued), and both
// become true. Classify from ESR1/ECR, the TX queue, and pending
// mailboxes instead.
// 0 ok, 1 write failure, 2 queue/mailbox overflow, 3 bus-off,
// 4 no-ACK or error-passive while a TX frame is still unACKed.
// ESR1 FLTCONF is bits 4-5 (00 active, 01 error-passive, 1x bus-off).
// BOFFINT is bit 2. ACKERR is bit 13. ECR TXERRCNT is the low 8 bits.
constexpr int can_link_classify(uint32_t esr1, uint32_t ecr, int write_reported,
                                uint16_t queue_count, uint16_t queue_cap,
                                uint16_t tx_pending = 0) {
  const uint32_t flt = (esr1 >> 4) & 0x3u;
  const uint32_t txerr = ecr & 0xFFu;
  const bool ackerr = (esr1 & 0x2000u) != 0u;
  if (flt >= 2u || (esr1 & 0x4u) != 0u || (txerr >= 255u && flt != 0u)) return 3;
  // A frame that never got an ACK (driver off, e-stop, error-passive)
  // is a transmit fault. Error-passive with an empty TX path is not.
  if (tx_pending > 0u && (flt == 1u || ackerr || txerr >= 128u)) return 4;
  // write() returns 1 for a mailbox accept. A full queue returns 0.
  // A mailbox accept while older frames still fill the queue is not
  // an overflow. -1 means the library queued the frame; that is not a
  // success code here because this image does not use that queue.
  if (write_reported > 0) return 0;
  if (queue_cap != 0 && queue_count >= queue_cap) return 2;
  return 1;
}

static_assert(kBusPollHz >= 50u, "D-028: bus poll >= 50 Hz");
static_assert(kBusStaleMs == 60u, "D-028: stale after 3 poll periods");
static_assert(kBypassMinSamples * (1000u / kBusPollHz) <= 100u,
              "QA: two bad samples to SAFE within 100 ms");
static_assert((kBypassMinSamples + 1u) * (1000u / kBusPollHz) <= 100u,
              "QA: one lost reply still within 100 ms");
static_assert(kVbusFloorV > 15.0f, "floor stays above the 15 V driver minimum");
constexpr float kMinMoveTimeS = 1.5f;         // REQ-06, 90 deg takes at least this
constexpr float kSoftMarginDeg = 5.0f;        // REQ-10, soft stop inside hard stop
constexpr float kAngleFaultExtraDeg = 3.0f;   // past the soft stop → ANGLE_LIMIT
// ZERO rejects a moving joint. The same threshold is "slow" for the
// stopping curve: at or below it, inside [emin, emax], the wall adds 0.
constexpr float kZeroMaxSpeedRadS = 0.05f;
static_assert(kZeroMaxSpeedRadS > 0.0f, "ZERO stillness threshold");
// Position spring at the pulled-in stop (emin/emax), not a static lead.
constexpr float kWallKp = 200.0f;
constexpr float kWallKd = 20.0f;
// Stopping-curve accel, below the net decel of (2.0 − 1.0 N·m) / J so
// braking starts early enough for a 5 ms stale 0x009 sample. The 3.0 N·m
// ceiling does not raise these values; they stay conservative.
// Elbow J = 0.06173, knee J = 0.357. mech_calcs.md §5.4. The curve does
// not oppose a stationary or slow joint inside the D-030 assisted range.
constexpr float kStopCurveAccelElbow = 4.05f;
constexpr float kStopCurveAccelKnee = 0.70f;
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
