#ifndef PVARS_ZELDRIN_STARPORT_H
#define PVARS_ZELDRIN_STARPORT_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the zeldrin starport code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by armed_walker_anim_blend, armed_walker_common_update and 5 more. */
struct ArmedWalkerVars {
    /* 0x000 */ void *health;
    /* 0x004 */ u8 unk_04[0x1c];
    /* 0x020 */ void *bangles;
    /* 0x024 */ u8 unk_24[0xc];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xbc];
    /* 0x160 */ u8 knock[0x10];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172;
    /* 0x173 */ u8 unk_173[9];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ s16 unk_198;
    /* 0x19A */ u8 unk_19A[2];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0xf];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0xc];
    /* 0x1CC */ u8 unk_1CC;
    /* 0x1CD */ u8 unk_1CD;
    /* 0x1CE */ u8 unk_1CE;
    /* 0x1CF */ u8 unk_1CF;
    /* 0x1D0 */ u8 unk_1D0[7];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x44];
    /* 0x220 */ vu0_v4 target_point;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ u8 unk_234[0xc];
    /* 0x240 */ u8 layer[0x80];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 scale_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 scale_2CC;
    /* 0x2D0 */ u8 unk_2D0[4];
    /* 0x2D4 */ u8 unk_2D4[8];
    /* 0x2DC */ struct Moby *held_moby;
    /* 0x2E0 */ u8 unk_2E0[0xc];
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ u8 unk_2F0[0xc];
    /* 0x2FC */ f32 rotation_z;
    /* 0x300 */ vu0_v4 start_position;
    /* 0x310 */ s32 level_spline_index;
    /* 0x314 */ u8 unk_314[0x14];
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ u8 unk_32C[8];
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ u8 phase[4];
    /* 0x344 */ u8 offset[8];
    /* 0x34C */ s32 sound_slot;
};

/* Used by breakable_prop_spray_downward. */
struct BreakablePropSprayDownwardVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by breakable_prop_spray_first_axis. */
struct BreakablePropSprayFirstAxisVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by breakable_vent_update and moby_emit_jet. */
struct BreakableVentVars {
    /* 0x00 */ s32 frames_left;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 playing_slot;
};

/* Used by cuboid_platform_update and path_platform_hero_side. */
struct CuboidPlatformVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x3c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ vu0_v4 from_position;
    /* 0x80 */ vu0_v4 from_angles;
    /* 0x90 */ s32 cuboid;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ s32 cuboid_index;
    /* 0x9C */ u8 unk_9C;
    /* 0x9D */ u8 unk_9D;
    /* 0x9E */ u8 unk_9E;
    /* 0x9F */ u8 timer;
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ s32 group;
    /* 0xA8 */ u8 unk_A8;
    /* 0xA9 */ u8 unk_A9;
    /* 0xAA */ u8 unk_AA;
    /* 0xAB */ u8 unk_AB[1];
    /* 0xAC */ s32 sound_slot;
};

/* Used by escape_alarm_update and func_L10_003BA8E0. */
struct EscapeAlarmVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 timer2;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 timer;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 sound;
    /* 0x28 */ u8 unk_28[0x58];
    /* 0x80 */ s32 unk_80;
};

/* Used by escape_explosions_update. */
struct EscapeExplosionsVars {
    /* 0x00 */ s32 period;
    /* 0x04 */ f32 strength;
    /* 0x08 */ s32 chance;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 count;
    /* 0x14 */ s32 dist;
};

/* Used by lift_group_cleared, lift_init and lift_update. */
struct LiftL10Vars {
    /* 0x00 */ s32 mode;
    /* 0x04 */ f32 top_height;
    /* 0x08 */ s32 raise_cuboid;
    /* 0x0C */ s32 lower_cuboid;
    /* 0x10 */ s32 group;
    /* 0x14 */ s32 sound_slot;
};

/* Used by linked_breakable_update. */
struct LinkedBreakableVars {
    /* 0x00 */ s32 linked_index;
};

/* Used by particle_burst_pair_emit. */
struct ParticleBurstPairEmitVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by spinning_breakable_forward_update and spinning_breakable_reverse_update. */
struct SpinningBreakableVars {
    /* 0x00 */ s32 sound_slot;
};

/* Used by spinning_debris_forward_update and spinning_debris_reverse_update. */
struct SpinningVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 timer2;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 duration;
};

/* Used by spinning_wreck_throw_sparks. */
struct SpinningWreckThrowSparksVars {
    /* 0x00 */ vu0_v4 unk_00;
};

/* Used by spraying_breakable_update. */
struct SprayingBreakableVars {
    /* 0x00 */ vu0_v4 base_velocity;
    /* 0x10 */ s32 lifetime;
    /* 0x14 */ f32 unk_14;
};

/* Used by sprite_jet_update. */
struct SpriteJetVars {
    /* 0x00 */ vu0_v4 base_velocity;
    /* 0x10 */ s32 lifetime;
    /* 0x14 */ f32 reach;
};

/* Used by starport_weapon_character_update. */
struct StarportWeaponCharacterVars {
    /* 0x000 */ u8 unk_00[0x120];
    /* 0x120 */ struct SpringJointLayer layer_120;
    /* 0x1A0 */ struct SpringJointLayer layer_1A0;
    /* 0x220 */ vu0_v4 look_target;
    /* 0x230 */ u8 unk_230[4];
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ s32 timer_238;
    /* 0x23C */ s32 timer_23C;
    /* 0x240 */ u8 unk_240[8];
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 moby_index;
};

#endif
