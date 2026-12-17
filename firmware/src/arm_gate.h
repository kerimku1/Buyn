#pragma once
// ARM gates. Does not command torque. D-026 holdoff, D-028 bypass backstop,
// D-019 limit stub. Real read-back is RxSdo 0x004
// (axis0.motor.config.current_lim) and stays blocked until SteadyWin
// confirms the GIM8108-8 manual. The stub never reports a match.

#include "config.h"
#include "types.h"

enum LimitReadback : uint8_t {
  LIMIT_UNVERIFIED = 0,
  LIMIT_MISMATCH,
  LIMIT_NO_REPLY,
  LIMIT_MATCH
};

#if defined(BUYN_TEST_INJECT_LIMIT_MATCH) && \
    (defined(BUYN_BOARD_TEENSY41) || defined(ARDUINO_TEENSY41) || defined(TEENSYDUINO))
#error BUYN_TEST_INJECT_LIMIT_MATCH is native-test only and cannot be set on teensy41
#endif

constexpr LimitReadback limit_readback_status(void) {
#if defined(BUYN_TEST_INJECT_LIMIT_MATCH) && !defined(BUYN_BOARD_TEENSY41) && \
    !defined(ARDUINO_TEENSY41) && !defined(TEENSYDUINO)
  return LIMIT_MATCH;
#else
  return LIMIT_UNVERIFIED;
#endif
}

#if !defined(BUYN_TEST_INJECT_LIMIT_MATCH) || defined(BUYN_BOARD_TEENSY41) || \
    defined(ARDUINO_TEENSY41) || defined(TEENSYDUINO)
static_assert(limit_readback_status() == LIMIT_UNVERIFIED,
              "D-019: current-limit read-back fails closed");
#endif

FaultCode fault_from_limit(LimitReadback status);

enum CanTxResult : uint8_t { CAN_TX_REFUSED = 0, CAN_TX_OK = 1, CAN_TX_HAL_FAIL = 2 };

struct ArmGate {
  bool hb_have;
  bool hb_down;
  uint32_t hb_last_us;
  bool estop_high;
  bool cut_high;
  bool phase2_cut;
  bool vbus_low;
  bool power_blocked;
  uint32_t restored_us;
  bool hb_since_restore;
  uint32_t hb_anchor_us;
  bool holdoff_done;
  bool bus_have;
  float v_bus;
  float i_bus;
  uint32_t bus_us;
  bool vref_have;
  float v_ref;
  uint8_t bad_samples;
  uint32_t bad_sample_us;
};

void arm_gate_init(ArmGate* g);
// Phase 1: estop_high is pin 2 (HIGH = pressed or open wire). cut_high is
// ignored unless phase2_cut. Vbus under the floor is tracked from 0x017.
void arm_gate_note_power(ArmGate* g, bool estop_high, bool cut_high, bool phase2_cut,
                         uint32_t now_us);
bool arm_gate_ingest(ArmGate* g, uint32_t id, const uint8_t* data, uint8_t len,
                     uint32_t now_us);
bool arm_gate_holdoff_clear(ArmGate* g, uint32_t now_us);
bool arm_gate_bus_fresh(ArmGate* g, uint32_t now_us);
FaultCode arm_gate_refuse(ArmGate* g, uint32_t now_us);
bool arm_gate_capture_vref(ArmGate* g, uint32_t now_us);
FaultCode arm_gate_step(ArmGate* g, uint32_t now_us, bool armed, float dt_ms);
// New precharge and a fresh 0x017. Does not enable the motor.
void arm_gate_on_reset(ArmGate* g, uint32_t now_us);
// One lower 0x017 sample. Cannot enable the motor.
void arm_gate_inject_sag(ArmGate* g, uint32_t now_us);
float arm_gate_vbus(const ArmGate* g);
float arm_gate_ibus(const ArmGate* g);
// "ERR ARM <TOKEN>\n" for a refusal. False when why is NONE.
bool arm_format_refuse(FaultCode why, char* buf, int cap);

CanTxResult can_simple_send(uint32_t id_or_cmd, const uint8_t* data, uint8_t len);
CanTxResult can_simple_request_bus(void);
