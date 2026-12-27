#ifndef PVARS_SHARED_NETWORK_H
#define PVARS_SHARED_NETWORK_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared network code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by ball_bot_init_state. */
struct BallBot2Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xa];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x2c];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[8];
    /* 0x0AC */ s32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[0xc0];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[0x1f];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2e];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8[4];
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0xf4];
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ f32 scale;
};

/* Used by ball_bot_net_create, ball_bot_net_messages and ball_bot_net_think. */
struct BallBotNetVars {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[8];
    /* 0x00C */ void *unk_0C;
    /* 0x010 */ void *unk_10;
    /* 0x014 */ u8 unk_14[8];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x1e];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x69];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x174];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ s32 target_moby;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ u8 unk_250[0x5c];
    /* 0x2AC */ s32 team_2AC;
    /* 0x2B0 */ s32 target_uid;
    /* 0x2B4 */ s32 uid;
    /* 0x2B8 */ s32 team_2B8;
    /* 0x2BC */ u8 unk_2BC[4];
    /* 0x2C0 */ vu0_v4 unk_2C0;
};

/* Used by base_core_net_event. */
struct BaseCoreNetEventVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 clamped;
    /* 0x34 */ u8 unk_34[0x4c];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ s32 now;
};

/* Used by droid_spawner_find_free_slot and droid_spawner_net_think. */
struct DroidSpawnerNetThinkVars {
    /* 0x000 */ u8 unk_00[0x290];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[8];
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ u8 unk_2A0[4];
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ u8 unk_2AC[0xc];
    /* 0x2B8 */ f32 current_target;
    /* 0x2BC */ u8 unk_2BC[8];
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 unk_2C8[0x18];
    /* 0x2E0 */ vu0_v4 position;
    /* 0x2F0 */ u8 unk_2F0[0x50];
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ u8 unk_344[0x108];
    /* 0x44C */ s32 unk_44C;
    /* 0x450 */ u8 unk_450[4];
    /* 0x454 */ s32 unk_454;
    /* 0x458 */ u8 unk_458[4];
    /* 0x45C */ s32 unk_45C;
    /* 0x460 */ u8 unk_460[8];
    /* 0x468 */ s32 unk_468;
};

/* Used by morph_beam_draw and morph_beam_nozzle_draw. */
struct MorphBeamVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 half_width;
    /* 0x2C */ u8 unk_2C[0x10];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x14];
    /* 0x54 */ void *player;
};

/* Used by morph_beam_reset. */
struct MorphBeamResetVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[0x14];
    /* 0x54 */ void *unk_54;
    /* 0x58 */ u8 unk_58;
};

/* Used by morph_creature_spawn. */
struct MorphCreatureVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ void *victim;
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[4];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[4];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 player;
};

/* Used by mp_morph_creature_remove. */
struct MpMorphCreatureVars {
    /* 0x00 */ u8 unk_00[0x9c];
    /* 0x9C */ s32 unk_9C;
};

/* Used by net_msg_moby_pvar_set_mp. */
struct NetMsgMobyPvarVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by shock_droid_hover_step, shock_droid_net_create and 5 more. */
struct ShockDroidNetVars {
    /* 0x000 */ void *health;
    /* 0x004 */ u8 unk_04[0x1c];
    /* 0x020 */ void *hit_block;
    /* 0x024 */ u8 unk_24[0xc];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[5];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x19];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59[1];
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0xd5];
    /* 0x130 */ struct ColourPulse pulse;
    /* 0x140 */ u8 unk_140[0xb0];
    /* 0x1F0 */ vu0_v4 unk_1F0;
    /* 0x200 */ u8 unk_200[4];
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ f32 unk_208;
    /* 0x20C */ f32 unk_20C;
    /* 0x210 */ u8 unk_210[4];
    /* 0x214 */ f32 unk_214;
    /* 0x218 */ f32 unk_218;
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ f32 angle;
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ f32 angle2;
    /* 0x240 */ u8 damping[6];
    /* 0x246 */ s16 unk_246;
    /* 0x248 */ u8 unk_248[8];
    /* 0x250 */ u8 unk_250[0x10];
    /* 0x260 */ u8 node[0x40];
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[4];
    /* 0x2AC */ s32 saved_team;
    /* 0x2B0 */ vu0_v4 unk_2B0;
    /* 0x2C0 */ s32 uid2;
    /* 0x2C4 */ u8 unk_2C4[4];
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ s32 sound_slot;
    /* 0x2D0 */ vu0_v4 home;
    /* 0x2E0 */ s32 uid;
    /* 0x2E4 */ s32 counter;
    /* 0x2E8 */ u8 unk_2E8[0x18];
    /* 0x300 */ f32 unk_300;
    /* 0x304 */ f32 damage;
};

/* Used by vehicle_type2_reset. */
struct VehicleType2ResetVars {
    /* 0x000 */ u8 unk_00[0x1e0];
    /* 0x1E0 */ s32 unk_1E0;
    /* 0x1E4 */ u8 unk_1E4[0xc];
    /* 0x1F0 */ s32 unk_1F0;
    /* 0x1F4 */ u8 unk_1F4[4];
    /* 0x1F8 */ void *source;
};

#endif
