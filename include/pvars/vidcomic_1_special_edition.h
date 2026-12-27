#ifndef PVARS_VIDCOMIC_1_SPECIAL_EDITION_H
#define PVARS_VIDCOMIC_1_SPECIAL_EDITION_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the vidcomic 1 special edition code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by moby_l36_rotate_about_point, vidcomic_body_piece_physics and 3 more. */
struct VidcomicBodyPieceVars {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 vel;
    /* 0x30 */ u8 unk_30[0x16];
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u32 state;
    /* 0x50 */ f32 kind;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 unk_5C;
};

/* Used by vidcomic_body_piece_spawn, vidcomic_boss_body_burst and 4 more. */
struct VidcomicBossBodyVars {
    /* 0x00 */ f32 health;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0xe];
    /* 0x14 */ u8 damage;
    /* 0x15 */ u8 damage2;
    /* 0x16 */ u8 unk_16[0x2a];
    /* 0x40 */ struct ColourPulse pulse;
    /* 0x50 */ vu0_v4 position;
    /* 0x60 */ vu0_v4 velocity;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 timer;
    /* 0x7C */ s32 timer2;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[0x8];
    /* 0x8C */ u8 unk_8C[0x30];
    /* 0xBC */ u8 unk_BC[0x10];
};

/* Used by vidcomic_body_piece_spawn. */
struct VidcomicBodyPieceL36Vars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46[6];
    /* 0x4C */ s32 part;
    /* 0x50 */ u8 unk_50[4];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 spin;
    /* 0x5C */ s32 unk_5C;
};

/* Used by vidcomic_bomb_fly. */
struct VidcomicBombFlyVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18[1];
};

/* Used by vidcomic_boss_damage_update, vidcomic_boss_pick_spot and 3 more. */
struct VidcomicBossVars {
    /* 0x000 */ struct EnemyBlocks blocks;
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xe];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x2b];
    /* 0x070 */ struct ColourPulse pulse;
    /* 0x080 */ u8 unk_80[0x20];
    /* 0x0A0 */ vu0_v4 start_pos;
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ vu0_v4 velocity;
    /* 0x0D0 */ s32 unk_D0;
    /* 0x0D4 */ s32 unk_D4;
    /* 0x0D8 */ s32 unk_D8;
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[4];
    /* 0x0E4 */ s32 unk_E4;
    /* 0x0E8 */ s32 unk_E8;
    /* 0x0EC */ s32 unk_EC;
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ void *unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ void *unk_FC;
    /* 0x100 */ struct Moby *unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ void *unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ struct Moby *body;
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ struct Moby *owner;
    /* 0x134 */ void *unk_134;
    /* 0x138 */ void *unk_138;
    /* 0x13C */ void *unk_13C;
    /* 0x140 */ void *unk_140;
};

/* Used by vidcomic_destructible_emitter_take_damage and vidcomic_destructible_emitter_update. */
struct VidcomicDestructibleEmitterVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x3c];
    /* 0x40 */ struct ColourPulse pulse;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 timer;
    /* 0x58 */ s32 unk_58;
};

/* Used by vidcomic_flying_charger_post_update and vidcomic_flying_charger_update. */
struct VidcomicFlyingChargerVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 damage;
    /* 0x15 */ u8 unk_15[0x3b];
    /* 0x50 */ vu0_v4 velocity;
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ f32 ratchet_yaw;
    /* 0x74 */ f32 rotation_x;
    /* 0x78 */ s32 hits_left;
    /* 0x7C */ s32 timer;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ s32 cuboid_index;
    /* 0x90 */ s32 timer2;
};

/* Used by vidcomic_holo_shield_particles, vidcomic_holo_shield_update and
   vidcomic_holo_shield_wall_animate. */
struct VidcomicHoloShieldVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ f32 angle;
    /* 0x34 */ s32 counter;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ f32 angle2;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 light_slot;
    /* 0x4C */ u8 unk_4C[0xc];
    /* 0x58 */ s32 timer;
    /* 0x5C */ u8 unk_5C[0x4];
    /* 0x60 */ u8 unk_60[0x1C0];
    /* 0x220 */ u8 unk_220[0x70];
    /* 0x290 */ vu0_v4 unk_290;
};

/* Used by vidcomic_particle_jet_emit. */
struct VidcomicParticleJetEmitVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by vidcomic_particle_jet_update. */
struct VidcomicParticleJetVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 timer;
};

#endif
