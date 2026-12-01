"""Shared parameters for the Buyn module and both kits.

Numbers taken from docs/mech_calcs.md, docs/kit_params.md and cad/M1_concept.md
are marked with the section they come from. Everything else is an assumption;
the full list is in cad/README.md.
"""

from __future__ import annotations

import math

# --- materials (mech_calcs header) ---
AL_DENSITY = 2.70e-6  # kg/mm^3, 6061-T651
STEEL_DENSITY = 7.85e-6
PETG_DENSITY = 1.27e-6
FOAM_DENSITY = 0.10e-6  # closed-cell pad, assumption
PU_DENSITY = 1.20e-6
AL_YIELD_MPA = 276.0

# --- plate and IF-02 (mech_calcs §3–§4, M1) ---
PLATE_T = 6.35  # 1/4" 6061-T651
HUB_OD = 64.0  # minimum plate across the IF-02 pattern
HUB_R = HUB_OD / 2.0
CENTER_BORE_D = 12.0  # M1, cable / axis access, TBD-STEP
IF02_BOLT_X = 20.0  # 4× M4 at (±20, ±20), 40 mm square
IF02_BOLT_CLEAR_D = 4.5  # kit plate
IF02_THREAD_D = 4.2  # steel insert tap drill, module / adapter side (assumption)
IF02_DOWEL_D = 4.0
IF02_DOWEL_SLIP_D = 4.02  # kit plate, Ø4 +0.02
# Asymmetric on purpose (M1): one orientation, so 0° repeats.
IF02_DOWELS = ((20.0, 0.0), (0.0, -20.0))
IF02_BOLTS = ((20.0, 20.0), (20.0, -20.0), (-20.0, 20.0), (-20.0, -20.0))
IF02_TORQUE_NM = 2.5
# Two 6.35 plates = 12.7 mm. BOM lists Ø4×12; modeled length spans both plates
# with the ends 0.35 mm below each face (see README).
DOWEL_LENGTH = 12.0
# M4×16 gives the steel-insert engagement the IF-02 check requires
# (mech_calcs §5.3a). Knee extension still uses it: the head is on the hub,
# the shank crosses the arc slot, and the thread is in the 12 mm block.
M4_BOLT_LENGTH = 16.0
# Integrated 5° stops (elbow both, knee flexion). Head in a 4 mm counterbore
# on the block, shank through the block and the arc slot, ISO 4032 nut and
# washer on the hub outer face. Grip under the head is 8 + 6.35 + 0.8 = 15.15 mm.
# M4×20 leaves a full 3.2 mm nut and 1.65 mm (more than one 0.7 mm thread) past it.
STOP_NUT_BOLT = 20.0
STOP_CB_DEPTH = 4.0
STOP_CB_D = 7.4
NUT_M4_H = 3.2  # ISO 4032
NUT_M4_AF = 7.0
WASHER_M4_T = 0.8  # ISO 7089
WASHER_M4_OD = 9.0
WASHER_M4_ID = 4.3
M4_PITCH = 0.7
# Hub Ø6 hole lets an Ø4 shank sit 1.0 mm off centre. The block's Ø4.5 hole
# adds 0.25 mm. A wrong block still has to miss by more than this.
KEYING_ALLOW_MM = 1.25
# M4 lengths on the mechanical BOM (rows 3 and 3b). The stop check tries each one.
BOM_M4_LENGTHS = (12.0, 16.0, 20.0)
# Knee-extension tap, from the block base toward the distal face.
STOP_TAP_DEPTH = 11.0
# Insert engagement and tip clearance for IF-02 bolts (QA S3). The 6.35 mm
# adapter alone cannot hold 6 mm of thread and still leave 0.5 mm before the
# actuator face, so a spacer we machine takes the protruding tip.
MIN_THREAD_MM = 6.0
MIN_TIP_CLEAR_MM = 0.5
SPACER_T = 4.0
SPACER_OD = 80.0  # covers the IF-02 bolt circle (r ≈ 28.3) and the flange pattern
TIP_POCKET_D = 8.0  # clearance for the M4 tip inside the spacer, not a thread
M4_HEAD_D = 7.0
M4_HEAD_H = 4.0
M4_HEX = 3.0

# --- levers (mech_calcs §2, kit_params) ---
LEVER_H = 25.4  # 1" bar, bending height
LEVER_T = 6.35  # 1/4" thickness
M5_CLEAR_D = 5.5
M5_TAP_D = 4.2
M5_PITCH = 40.0  # centre distance of the 2× M5 couple, mech_calcs §3
# Both holes are outboard of the Ø64 disc so they clear the IF-02 dowel at (20, 0).
LEVER_BOLT_R = (60.0, 100.0)  # pitch 40 mm, outboard of the actuator OD
LEVER_DOWEL_R = 80.0  # midway between the M5s, assumption
# Distal bar starts outside the Ø92 envelope so it can sit on the stator side
# of the output face (see README, A-LEVER).
DISTAL_LEVER_R0 = 50.0
PROX_LEVER_R0 = 42.0
EAR_WIDTH = 28.0  # hub ear under the bar, slightly wider than 25.4
EAR_INNER_R = 36.0
EAR_OUTER_EXTRA = 12.0  # past the outer bolt

# kit_params lever lengths, axis to tip
KITS = {
    "elbow": {
        "proximal_length": 180.0,
        "distal_length": 230.0,
        "hard_min": -5.0,
        "hard_max": 125.0,
        "prox_cuff_r": 120.0,
        "prox_cuff_size": (130.0, 75.0),  # along-limb × pad width
        "dist_cuff_stations": (150.0, 170.0, 190.0),
        "dist_cuff_size": (120.0, 65.0),
        "dist_slider": 10.0,  # ±10 mm at the forearm (ME guide step 5)
        "limb_prox_r": 48.0,  # mech_calcs §5.9
        "limb_dist_r": 40.0,  # mech_calcs §5.9
        "shim_ext": 3.50,  # 0° hole + 5° → −5°, 40·tan 5°
        "shim_flex": 3.50,  # 120° hole family + 5° → 125°
    },
    "knee": {
        "proximal_length": 230.0,
        "distal_length": 350.0,
        "hard_min": 0.0,
        "hard_max": 95.0,
        "prox_cuff_r": 180.0,
        "prox_cuff_size": (120.0, 80.0),
        "dist_cuff_stations": (250.0,),
        "dist_cuff_size": (120.0, 60.0),
        "dist_slider": 20.0,  # ±20 mm shank slider, kit_params
        "limb_prox_r": 55.0,  # assumption, docs give no thigh radius
        "limb_dist_r": 45.0,  # assumption, docs give no shank radius
        "shim_ext": 0.0,  # 0° is on the 10° grid
        "shim_flex": 3.50,  # 90° + 5° → 95°
    },
}

# --- hard stops (mech_calcs §5.2–§5.6, M1) ---
STOP_PIN_D = 5.0
STOP_PIN_L = 16.0  # Ø5 × 16, 6.35 in the lobe + 9.65 in the block
PIN_IN_BLOCK = 9.65
# D-020. Radius at the closed end of the blind bore, where the corrected
# (unbonded) peak sits. The Ø5 diameter and the 9.65 mm depth to the
# bottom are unchanged. All four blocks share this corner.
BORE_END_R = 0.30
LOBE_R = 53.0
INDEX_R = 40.0
INDEX_PITCH_DEG = 10.0
SLOT_R = 47.5
SLOT_WIDTH = 4.5  # 45.25–49.75
SLOT_R_IN = SLOT_R - SLOT_WIDTH / 2.0
SLOT_R_OUT = SLOT_R + SLOT_WIDTH / 2.0
BLOCK_TAN = 30.0
BLOCK_RAD = 21.0
BLOCK_AXIAL = 12.0
TAB_WIDTH = 16.0
TAB_ROOT_R = HUB_R  # root at the Ø64 disc
TAB_TIP_R = 52.0  # r = 32…52
TAB_FILLET_R = 4.0
TAB_HALF_OFFSET = TAB_WIDTH / 2.0  # face is 8 mm off the centreline
BUMPER_L = 20.0
BUMPER_W = 6.35
BUMPER_T = 4.0  # PU Shore A ~90
SHIM_L = 20.0
SHIM_W = 6.35
SHIM_5DEG = 3.50  # 40·tan 5°, machined into the block face. No separate shim.
H_CONTACT = 9.0  # contact-face centroid above the block base, §5.6 assumption
# Tab centreline, degrees from the distal lever (+X). Negative is clockwise
# from the lever when viewed from the output face. Chosen so the stop sectors
# clear the proximal lever (world 180°) and the column bay. See README.
TAB_OFFSET_DEG = -60.0

# Pin and bolt stations inside the 30 × 21 block. The pin is not at the
# geometric centre: it has to stay on the r = 40 index circle while the tab
# face (8 mm off the centreline) and the bumper share a plane. See README.
PIN_FROM_FACE = 6.0  # mm, local +Y is toward the contact face
PIN_FROM_INNER = 8.0  # mm, local +X is outward along the centreline
# One bolt pair per stop, in the block frame. The spacing is different on
# every stop (9.8, 13.2, 16.2, 19.2 mm) and both holes sit on the r = 47.5
# circle. A Ø4 shank in a Ø6 hub hole can be 1 mm off centre and still pass,
# which is less than half the gap between those spacings, so the wrong block
# cannot be bolted in any rotation about the pin.
STOP_BOLTS = {
    ("elbow", "extension"): ((3.0, -8.6), (8.4, -0.4)),
    ("elbow", "flexion"): ((-5.1, -16.4), (4.2, -7.1)),
    ("knee", "extension"): ((-0.1, -13.4), (8.4, 0.4)),
    ("knee", "flexion"): ((-2.4, -14.2), (9.2, 1.1)),
}
# Kept for callers that want a single illustrative pair. The parts use STOP_BOLTS.
BOLT_LOCAL = STOP_BOLTS[("elbow", "extension")]
STOP_HOLE_D = 6.0  # hub clearance on the slot circle. Shank is Ø4.
STOP_PARTS = {
    ("elbow", "extension"): ("SB-ELB-EXT", "ELB-EXT"),
    ("elbow", "flexion"): ("SB-ELB-FLX", "ELB-FLX"),
    ("knee", "extension"): ("SB-KNE-EXT", "KNE-EXT"),
    ("knee", "flexion"): ("SB-KNE-FLX", "KNE-FLX"),
}

# --- actuator envelope (PLACEHOLDER — verify on the seller STEP) ---
# Public GIM8108-8 / GDS68 catalogue envelope is Ø92 × 55 mm with the driver.
# The repo text only says "~Ø96 mm class" and TBD-STEP. These are not design values.
ACTUATOR_OD = 92.0
ACTUATOR_LENGTH = 55.0
ACTUATOR_MASS_KG = 0.396  # catalogue "with driver", placeholder
# Stator face bolt pattern. Invented placeholder, TBD-STEP.
STATOR_BOLT_N = 6
STATOR_BOLT_R = 36.0
STATOR_BOLT_D = 4.5  # M4 clearance
STATOR_BOLT_PHASE_DEG = 15.0  # keeps a bolt off the cable axis
# Output flange bolt pattern, on the rotating adapter. Placeholder, TBD-STEP.
OUTPUT_BOLT_N = 6
OUTPUT_BOLT_R = 22.0
OUTPUT_BOLT_D = 3.4  # M3 clearance
OUTPUT_BOLT_PHASE_DEG = 15.0

# --- IF-01 cable exit ---
CABLE_ANGLE_DEG = 245.0
CABLE_D = 8.0  # bundle diameter, assumption
IF01_CLEARANCE = 15.0  # mm, ME guide step 2
# Notch is wide enough that each side of the Ø8 bundle clears by 15 mm.
CABLE_NOTCH_W = CABLE_D + 2.0 * IF01_CLEARANCE  # 38 mm

# --- module structure ---
MODULE_PLATE = 120.0  # square; ears carry the columns past this
COLUMN_ANGLES = (215.0, 290.0, 325.0)
COLUMN_R = 58.0
COLUMN_RADIAL = 8.0  # inner edge at r = 54, outside the R53 lobe and the Ø92 body
COLUMN_TANGENTIAL = 12.0
COLUMN_BOLT_SPACING = 8.0  # 2× M4
RING_R = 40.0  # covers IF-02 heads (r ≈ 31.8) and stops short of the r = 47.5 slot

# --- axial stack, output face of the actuator at z = 0, +Z toward the distal limb ---
# Distal hub sits on the output adapter. Proximal hub is outboard of it, with
# the stop block bridging back onto the distal tab. See README (A-STACK).
# Spacer occupies 0…SPACER_T against the actuator output face. The adapter
# sits on the spacer, so an M4×16 tip ends inside the spacer, not in the motor.
ADAPTER_Z0 = SPACER_T
ADAPTER_Z1 = ADAPTER_Z0 + PLATE_T  # 10.35
DISTAL_Z0 = ADAPTER_Z1  # 6.35
DISTAL_Z1 = DISTAL_Z0 + PLATE_T  # 12.70
# Bumper centroid at h = 9 mm from the block base lands on the distal-hub midplane.
PROX_Z0 = (DISTAL_Z0 + DISTAL_Z1) / 2.0 + H_CONTACT  # 18.525
PROX_Z1 = PROX_Z0 + PLATE_T  # 24.875
RING_Z0 = PROX_Z1
RING_Z1 = RING_Z0 + PLATE_T
ACTUATOR_Z0 = -ACTUATOR_LENGTH  # stator face
ACTUATOR_Z1 = 0.0
MODULE_Z1 = ACTUATOR_Z0  # inner face against the stator
MODULE_Z0 = MODULE_Z1 - PLATE_T
COLUMN_Z0 = MODULE_Z1  # rises off the stator face, beside the actuator
COLUMN_Z1 = RING_Z0

# Proximal lever points along world 180° (upper arm / thigh). Distal lever
# points along +phi, 0° = +X. Positive phi is CCW when looking at the output face.
PROX_LEVER_ANGLE = 180.0

# Cuffs
CUFF_WALL = 3.0
FOAM_T = 6.0  # mid of the 5–8 mm range
CUFF_CLEAR_TO_LEVER = 6.0  # limb surface past the bar edge
LEVER_HALF_W = LEVER_H / 2.0

# Fastener lengths that the docs leave open
M5_BOLT_LENGTH = 16.0
M5_HEAD_D = 8.5
M5_HEAD_H = 5.0
M5_HEX = 4.0

# Engraving
ENGRAVE_DEPTH = 0.4


def polar(r: float, deg: float) -> tuple[float, float]:
    a = math.radians(deg)
    return (r * math.cos(a), r * math.sin(a))


def vec2(x: float, y: float) -> tuple[float, float]:
    return (x, y)


def add2(a, b):
    return (a[0] + b[0], a[1] + b[1])


def sub2(a, b):
    return (a[0] - b[0], a[1] - b[1])


def mul2(a, s: float):
    return (a[0] * s, a[1] * s)


def dot2(a, b) -> float:
    return a[0] * b[0] + a[1] * b[1]


def hypot2(a) -> float:
    return math.hypot(a[0], a[1])


def norm_deg(a: float) -> float:
    """Wrap to (−180, 180]."""
    x = (a + 180.0) % 360.0 - 180.0
    return 180.0 if x == -180.0 else x


def ang_of(p) -> float:
    return math.degrees(math.atan2(p[1], p[0]))
