#ifndef PVARS_KERWAN_H
#define PVARS_KERWAN_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the kerwan code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by attached_moby_update. */
struct AttachedMobyVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angle2;
    /* 0x18 */ f32 angle3;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by beam_burst_draw, beam_burst_draw_pulse and beam_burst_draw_steady. */
struct BeamBurstVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ vu0_v4 axis;
    /* 0x50 */ u8 axis2[0x10];
    /* 0x60 */ f32 radius;
    /* 0x64 */ f32 length;
    /* 0x68 */ s32 tint;
    /* 0x6C */ u8 unk_6C[0x2];
    /* 0x6E */ u8 unk_6E;
    /* 0x6F */ u8 texture;
    /* 0x70 */ vu0_v4 center_70;
    /* 0x80 */ vu0_v4 center_80;
};

/* Used by kerwan_boss_aim_point, kerwan_boss_init and 8 more. */
struct KerwanBossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct ColourPulse pulse;
    /* 0x040 */ f32 health;
    /* 0x044 */ s16 max_health;
    /* 0x046 */ u8 unk_46[2];
    /* 0x048 */ u8 unk_48;
    /* 0x049 */ u8 unk_49;
    /* 0x04A */ u8 unk_4A[4];
    /* 0x04E */ u8 unk_4E;
    /* 0x04F */ u8 unk_4F;
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ u8 unk_54;
    /* 0x055 */ u8 damage_55;
    /* 0x056 */ u8 damage_56;
    /* 0x057 */ u8 unk_57;
    /* 0x058 */ u8 unk_58[0x10];
    /* 0x068 */ u8 unk_68;
    /* 0x069 */ u8 unk_69[1];
    /* 0x06A */ u8 unk_6A;
    /* 0x06B */ u8 unk_6B[3];
    /* 0x06E */ u8 unk_6E;
    /* 0x06F */ u8 unk_6F;
    /* 0x070 */ u8 unk_70[3];
    /* 0x073 */ u8 unk_73;
    /* 0x074 */ u8 unk_74;
    /* 0x075 */ u8 unk_75[0xb];
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ f32 unk_84;
    /* 0x088 */ f32 unk_88;
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ f32 unk_90;
    /* 0x094 */ u8 unk_94[0x18];
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[8];
    /* 0x0B8 */ s32 unk_B8;
    /* 0x0BC */ u8 unk_BC[0x4c];
    /* 0x108 */ void *unk_108;
    /* 0x10C */ u8 unk_10C[0x74];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ s16 unk_184;
    /* 0x186 */ u8 unk_186[0xa];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 unk_194[4];
    /* 0x198 */ f32 unk_198;
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ void *unk_1A4;
    /* 0x1A8 */ void *unk_1A8;
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ void *unk_1C0;
    /* 0x1C4 */ void *unk_1C4;
    /* 0x1C8 */ void *unk_1C8;
    /* 0x1CC */ void *unk_1CC;
    /* 0x1D0 */ s32 throw_four;
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ s32 unk_1D8;
    /* 0x1DC */ s32 timer;
    /* 0x1E0 */ s32 timer2;
    /* 0x1E4 */ s32 unk_1E4;
    /* 0x1E8 */ s32 unk_1E8;
    /* 0x1EC */ f32 unk_1EC;
    /* 0x1F0 */ s32 first_anchors[3];   /* moby numbers of the places that it moves between */
    /* 0x1FC */ s32 second_anchors[3];
    /* 0x208 */ s32 sound_slot;
    /* 0x20C */ s32 colour;
    /* 0x210 */ s16 unk_210;
    /* 0x212 */ s16 unk_212;
    /* 0x214 */ s16 unk_214;
    /* 0x216 */ s16 unk_216;
    /* 0x218 */ s16 best_group;
    /* 0x21A */ s16 best_index;
    /* 0x21C */ u8 unk_21C[4];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ s32 unk_224;
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ void *node_moby;
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ vu0_v4 drift;
    /* 0x250 */ vu0_v4 unk_250;
    /* 0x260 */ vu0_v4 goal_in;
    /* 0x270 */ u8 unk_270[0x60];
    /* 0x2D0 */ vu0_v4 unk_2D0;
    /* 0x2E0 */ u8 unk_2E0[0x70];
    /* 0x350 */ vu0_v4 unk_350;
};

/* Used by kerwan_boss_arena_set_visible and kerwan_boss_fight_update. */
struct KerwanBossL16Vars {
    /* 0x00 */ s32 moby_index;
    /* 0x04 */ s32 moby_index2;
    /* 0x08 */ s32 moby_index3;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 moby_group_index;
    /* 0x14 */ s32 flag;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 cuboid_index;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 timer;
    /* 0x30 */ void *target;
    /* 0x34 */ u8 unk_34[8];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 moby_group_index2;
};

/* Used by kerwan_boss_shot_spawn and kerwan_boss_shot_update. */
struct KerwanBossShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ void *owner;
    /* 0x24 */ s32 counter;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 angle;
    /* 0x30 */ f32 damage;
};

/* Used by kerwan_boss_timers_update. */
struct KerwanBossTimersVars {
    /* 0x000 */ u8 unk_00[0x1ac];
    /* 0x1AC */ u32 counter;
    /* 0x1B0 */ u8 unk_1B0[0x24];
    /* 0x1D4 */ u8 unk_1D4[4];
    /* 0x1D8 */ u8 unk_1D8[0xc];
    /* 0x1E4 */ u8 unk_1E4[0x8c];
    /* 0x270 */ struct SpringJointLayer layer_270;
    /* 0x2F0 */ struct SpringJointLayer layer_2F0;
};

/* Used by kerwan_boss_upkeep_us. */
struct KerwanBossUpkeepVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ s16 unk_30;
    /* 0x032 */ u8 unk_32[5];
    /* 0x037 */ u8 unk_37;
    /* 0x038 */ u8 unk_38[8];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ s16 unk_44;
    /* 0x046 */ u8 unk_46[0x11];
    /* 0x057 */ u8 unk_57;
    /* 0x058 */ u8 unk_58[0xb0];
    /* 0x108 */ void *unk_108;
    /* 0x10C */ u8 unk_10C[0x74];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ s16 unk_184;
    /* 0x186 */ u8 unk_186[0xa];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 unk_194[8];
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ void *unk_1A4;
    /* 0x1A8 */ void *unk_1A8;
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ u8 unk_1B0[0xc];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0x24];
    /* 0x1E4 */ s32 unk_1E4;
    /* 0x1E8 */ u8 unk_1E8[0x24];
    /* 0x20C */ s32 unk_20C;
    /* 0x210 */ s16 unk_210;
    /* 0x212 */ s16 unk_212;
    /* 0x214 */ s16 unk_214;
    /* 0x216 */ s16 unk_216;
    /* 0x218 */ s16 unk_218;
    /* 0x21A */ s16 unk_21A;
    /* 0x21C */ u8 unk_21C[4];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ s32 unk_224;
    /* 0x228 */ u8 unk_228[0x18];
    /* 0x240 */ vu0_v4 unk_240;
    /* 0x250 */ u8 unk_250[0x10];
    /* 0x260 */ vu0_v4 unk_260;
    /* 0x270 */ u8 unk_270[0x60];
    /* 0x2D0 */ vu0_v4 unk_2D0;
    /* 0x2E0 */ u8 unk_2E0[0x70];
    /* 0x350 */ vu0_v4 unk_350;
};

/* Used by kerwan_breakable_beam_alt_update, kerwan_breakable_beam_small_update and
   kerwan_breakable_beam_update. */
struct KerwanBreakableBeamVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by kerwan_breakable_part_remove and kerwan_breakable_parts_update. */
struct KerwanBreakableVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0x30];
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u8 unk_38[8];
    /* 0x40 */ u16 unk_40;
};

/* Used by kerwan_energy_ball_arcs_update, kerwan_energy_ball_draw and 3 more. */
struct KerwanEnergyBallVars {
    /* 0x00 */ f32 size2;
    /* 0x04 */ s32 owner;
    /* 0x08 */ s32 shrink_start_frame;
    /* 0x0C */ f32 length;
    /* 0x10 */ void *boss_moby;
    /* 0x14 */ f32 damage;
    /* 0x18 */ f32 size;
    /* 0x1C */ s32 first;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 delta;
};

/* Used by kerwan_particle_vent_emit. */
struct KerwanParticleVentEmitVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by path_vehicle_move. */
struct PathVehicleVars {
    /* 0x00 */ u8 unk_00[0x74];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ u8 unk_78[4];
    /* 0x7C */ f32 gap;
    /* 0x80 */ f32 target;
    /* 0x84 */ f32 distance;
    /* 0x88 */ f32 position;
    /* 0x8C */ f32 side_offset;
};

/* Used by path_vehicle_set_running. */
struct PathVehicleSetRunningVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x40];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ s32 leader_index;
    /* 0x78 */ s32 path_index;
    /* 0x7C */ u8 unk_7C[0x14];
    /* 0x90 */ vu0_v4 position;
    /* 0xA0 */ vu0_v4 rotation;
};

#endif
