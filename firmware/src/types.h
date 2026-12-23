#pragma once
// Shared enums. Names are the log tokens (IF-07, decision D-005).

#include <stdint.h>

// Device states. Full transition table: ARCHITECTURE.md.
enum DeviceState : uint8_t {
  STATE_BOOT = 0,
  STATE_IDLE,
  STATE_CALIBRATE,
  STATE_ARMED,
  STATE_ASSIST,
  STATE_HOLD,
  STATE_RETURN,
  STATE_FAULT
};

// Latched faults. Torque reaction is owned by the safety module.
enum FaultCode : uint8_t {
  FAULT_NONE = 0,
  FAULT_ESTOP,         // REQ-12, D-007: pin 2 HIGH. Hardware NC already cut 24 V.
  FAULT_NO_KIT,        // REQ-13
  FAULT_KIT_SHORT,     // REQ-13
  FAULT_KIT_UNKNOWN,   // REQ-13
  FAULT_KIT_CHANGED,   // REQ-13, kit id changed while powered
  FAULT_CAN_TIMEOUT,   // REQ-14, no feedback for >= 20 ms
  // REQ-14. Torque or disable frame was not accepted: bus-off (ESR1
  // FLTCONF / BOFFINT), TX mailbox overflow, a failed write, or
  // no-ACK / error-passive while a frame is still pending. Distinct
  // from CAN_TIMEOUT so a dead transmitter is not logged as link loss.
  FAULT_CAN_TX,
  FAULT_ANGLE_LIMIT,   // REQ-10
  FAULT_OVERSPEED,     // REQ-06
  FAULT_MOTOR_ERR,
  FAULT_TRACKING,
  FAULT_EMG_BAD,       // REQ-08
  FAULT_LOOP_OVERRUN,
  FAULT_POWER_CUT,     // pin 6 cut while ARMED/ASSIST/HOLD/RETURN (D-012)
  // Pin 6 read LOW at boot. The latch must power up cut (HIGH). A LOW
  // read means the readback is stuck. Stays active until the next
  // power cycle, so RESET cannot clear it and ARM stays refused.
  FAULT_POWER_CUT_BOOT,
  // IF-07 tokens. Holdoff / unverified limit / stale-while-idle refuse ARM.
  // BYPASS_OPEN and armed BUS_STALE latch to SAFE. MISMATCH and NO_REPLY
  // wait on the RxSdo 0x004 read-back; the D-019 stub does not emit them.
  FAULT_ARM_HOLDOFF_PRECHARGE,
  FAULT_BYPASS_OPEN,
  FAULT_BUS_STALE,
  FAULT_LIMIT_UNVERIFIED,
  FAULT_LIMIT_MISMATCH,
  FAULT_LIMIT_NO_REPLY,
  // Kit tau_max or mount_play_deg is outside the D-030 / IF-06 ceiling.
  FAULT_LIMIT_KIT,
  FAULT_NO_HEARTBEAT,   // no 0x001 yet, or a gap >= kHeartbeatLossMs
  // IF-08 ZERO has not captured an encoder zero for this kit. Refuses
  // ARM. Not a latched motion fault: the joint is still disarmed.
  FAULT_NOT_ZEROED
};

// IF-03 / REQ-13. Only ELBOW and KNEE may move.
enum KitId : uint8_t {
  KIT_ELBOW = 0,
  KIT_KNEE,
  KIT_NO_KIT,
  KIT_SHORT,
  KIT_UNKNOWN
};

// IF-08 FAULT_INJECT names. Disabled unless BUYN_ENABLE_FAULT_INJECT.
enum FaultInject : uint8_t {
  INJECT_NONE = 0,
  INJECT_CAN_TIMEOUT,
  INJECT_ANGLE,
  INJECT_OVERSPEED,
  INJECT_EMG_BAD,
  INJECT_KIT,
  INJECT_HB_STOP,      // hold the S1 heartbeat static (IF-08 test hook)
  // One fake 0x017 with Vbus sagged. May only move the gate toward SAFE.
  // Never enables the motor. Ignored unless BUYN_ENABLE_FAULT_INJECT.
  INJECT_BUS_SAG,
  // Hold TX frames pending so the kill edge can be captured with
  // mailboxes occupied. Never enables the motor.
  INJECT_TX_HOLD
};

enum CmdId : uint8_t {
  CMD_NONE = 0,
  CMD_HELP,
  CMD_STATUS,
  CMD_LOG_ON,
  CMD_LOG_OFF,
  CMD_CAL_START,
  CMD_ARM,
  CMD_DISARM,
  CMD_SET_TARGET,
  CMD_SET_TIME,
  CMD_SET_HOLD,
  CMD_SET_LIMIT_TAU,
  CMD_SET_STAGE,
  CMD_RESET,
  CMD_FAULT_INJECT,
  CMD_ZERO,
  CMD_CAN_MB,
  CMD_UNKNOWN
};
