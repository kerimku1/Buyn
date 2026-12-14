#include "arm_gate.h"

#include "hal.h"

#include <string.h>

namespace {

bool finite_f(float v) { return v == v && v < 1.0e6f && v > -1.0e6f; }

bool for_us(uint32_t id) {
  if (id <= 0x1Fu) return true;
  return (id >> 5) == kActuatorNodeId;
}

void note_time(ArmGate* g, uint32_t now_us) {
  if (!g->hb_have) return;
  if ((now_us - g->hb_last_us) >= kHeartbeatLossUs) g->hb_down = true;
}

void on_hb(ArmGate* g, uint32_t now_us) {
  const bool gap = g->hb_have && ((now_us - g->hb_last_us) >= kHeartbeatLossUs);
  if (!g->hb_have || g->hb_down || gap) {
    g->hb_first_us = now_us;
    g->vref_have = false;
    g->bad_us = 0;
  }
  g->hb_have = true;
  g->hb_down = false;
  g->hb_last_us = now_us;
}

float load_f32(const uint8_t* p) {
  float v;
  memcpy(&v, p, sizeof v);
  return v;
}

}  // namespace

FaultCode fault_from_limit(LimitReadback status) {
  switch (status) {
    case LIMIT_MATCH: return FAULT_NONE;
    case LIMIT_MISMATCH: return FAULT_LIMIT_MISMATCH;
    case LIMIT_NO_REPLY: return FAULT_LIMIT_NO_REPLY;
    case LIMIT_UNVERIFIED: return FAULT_LIMIT_UNVERIFIED;
  }
  return FAULT_LIMIT_UNVERIFIED;
}

void arm_gate_init(ArmGate* g) {
  if (!g) return;
  memset(g, 0, sizeof *g);
  g->hb_down = true;
}

bool arm_gate_ingest(ArmGate* g, uint32_t id, const uint8_t* data, uint8_t len,
                     uint32_t now_us) {
  if (!g || !for_us(id)) return false;
  const uint32_t cmd = id & 0x1Fu;
  if (cmd == kCanCmdHeartbeat) {
    on_hb(g, now_us);
    return true;
  }
  if (cmd != kCanCmdBusVi || !data || len < 8) return false;
  const float v = load_f32(data);
  const float i = load_f32(data + 4);
  if (!finite_f(v) || !finite_f(i)) return false;
  g->v_bus = v;
  g->i_bus = i;
  g->bus_us = now_us;
  g->bus_have = true;
  return true;
}

bool arm_gate_holdoff_clear(ArmGate* g, uint32_t now_us) {
  if (!g) return false;
  note_time(g, now_us);
  if (!g->hb_have || g->hb_down) return false;
  return (now_us - g->hb_first_us) >= kPrechargeHoldoffUs;
}

bool arm_gate_bus_fresh(const ArmGate* g, uint32_t now_us) {
  if (!g || !g->bus_have) return false;
  return (now_us - g->bus_us) <= kBusStaleUs;
}

FaultCode arm_gate_refuse(ArmGate* g, uint32_t now_us) {
  if (!g) return FAULT_LIMIT_UNVERIFIED;
  if (!arm_gate_holdoff_clear(g, now_us)) return FAULT_ARM_HOLDOFF_PRECHARGE;
  if (!arm_gate_bus_fresh(g, now_us)) return FAULT_BUS_STALE;
  return fault_from_limit(limit_readback_status());
}

bool arm_gate_capture_vref(ArmGate* g, uint32_t now_us) {
  if (!arm_gate_holdoff_clear(g, now_us) || !arm_gate_bus_fresh(g, now_us)) return false;
  g->v_ref = g->v_bus;
  g->vref_have = true;
  return true;
}

FaultCode arm_gate_step(ArmGate* g, uint32_t now_us, bool armed, float dt_ms) {
  if (!g) return FAULT_NONE;
  note_time(g, now_us);
  if (!armed) {
    g->bad_us = 0;
    return FAULT_NONE;
  }
  if (!arm_gate_bus_fresh(g, now_us) || !g->vref_have || !finite_f(g->v_bus) ||
      !finite_f(g->i_bus) || !finite_f(g->v_ref)) {
    g->bad_us = 0;
    return FAULT_BUS_STALE;
  }
  const float sag = g->v_ref - g->v_bus;
  bool open = sag > kBypassSagV;
  if (!open && g->i_bus > kBypassIMinA) {
    if ((sag / g->i_bus) > kBypassROpenOhm) open = true;
  }
  if (!open) {
    g->bad_us = 0;
    return FAULT_NONE;
  }
  if (!(dt_ms == dt_ms) || dt_ms < 0.0f) dt_ms = 0.0f;
  if (dt_ms > 1000.0f) dt_ms = 1000.0f;
  const uint32_t add = static_cast<uint32_t>(dt_ms * 1000.0f + 0.5f);
  g->bad_us += add;
  if (g->bad_us >= kBypassDebounceUs) return FAULT_BYPASS_OPEN;
  return FAULT_NONE;
}

void arm_gate_on_reset(ArmGate* g) {
  if (!g) return;
  g->bad_us = 0;
  g->vref_have = false;
}

CanTxResult can_simple_send(uint32_t id_or_cmd, const uint8_t* data, uint8_t len) {
  if (can_id_is_set_limits(id_or_cmd)) return CAN_TX_REFUSED;
  const uint32_t id = (id_or_cmd <= 0x1Fu) ? can_simple_id(id_or_cmd) : id_or_cmd;
  if (can_id_is_set_limits(id)) return CAN_TX_REFUSED;
  if (len > 0 && !data) return CAN_TX_REFUSED;
  if (!hal_can_send(id, data, len)) return CAN_TX_HAL_FAIL;
  return CAN_TX_OK;
}

CanTxResult can_simple_request_bus(void) {
  const uint32_t id = can_simple_id(kCanCmdBusVi);
  if (can_id_is_set_limits(id)) return CAN_TX_REFUSED;
  if (!hal_can_send_rtr(id)) return CAN_TX_HAL_FAIL;
  return CAN_TX_OK;
}
