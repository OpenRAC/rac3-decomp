#ifndef PVARS_MYLON_H
#define PVARS_MYLON_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the mylon code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by UpdateJobaPulseController. */
struct UpdateJobaPulseControllerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 level;
};

/* Used by floor_button_is_pressed_mylon. */
struct FloorButtonIsPressedMylonVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ s32 level_visited_index;
};

/* Used by homing_projectile_spawn and homing_projectile_update. */
struct HomingProjectileVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u16 timer;
    /* 0x12 */ s16 trail_length;
    /* 0x14 */ s32 owner;
    /* 0x18 */ s32 damage;
    /* 0x1C */ s32 color;
    /* 0x20 */ f32 particle_scale;
    /* 0x24 */ void *target;
    /* 0x28 */ f32 turn_rate;
};

/* Used by joba_pulse_ring_draw. */
struct JobaPulseRingVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by mylon_help_trigger_update. */
struct MylonHelpTriggerVars {
    /* 0x00 */ s32 cuboid_index;
};

/* Used by mylon_turret_init, mylon_turret_update and mylon_turret_warning_flash_draw. */
struct MylonTurretVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ u8 unk_30[0x80];
    /* 0x0B0 */ struct SpringJointLayer layer;
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ s32 fire_delay;
    /* 0x138 */ s32 cuboid_index;
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 unk_140[0x20];
    /* 0x160 */ u8 unk_160[8];
    /* 0x168 */ f32 unk_168;
    /* 0x16C */ u8 unk_16C[4];
    /* 0x170 */ s32 count;
    /* 0x174 */ u8 unk_174[4];
    /* 0x178 */ s32 unk_178;
};

#endif
