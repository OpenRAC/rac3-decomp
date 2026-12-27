#ifndef STRUCTS_ENEMIES_TYPES_H
#define STRUCTS_ENEMIES_TYPES_H

/* Types that several enemies files use. */

#include "common.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/gameplay_types.h"

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
} BossExplosionSmokeState;

typedef struct {
    /* 0x00 */ u8 pad0[9];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ BossExplosionSmokeState sub;
} BossExplosionSmokeParticle;

typedef struct {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ s32 group;
} CarrierGroupVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 unk_10;
} Sub_AD;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46[2];
    /* 0x48 */ Sub_AD *unk_48;
    /* 0x4C */ Sub_AD *unk_4C;
    /* 0x50 */ u8 unk_50[0x10];
    /* 0x60 */ Sub_AD *unk_60;
    /* 0x64 */ Sub_AD *unk_64;
} Cls_AD;

typedef struct {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ s16 count;
    /* 0x14 */ u8 pad14[0xC];
    /* 0x20 */ s32 *ids;
    /* 0x24 */ u8 unk_24[0xC];
} CuboidArea;

typedef struct {
    /* 0x00 */ void (*unk_00)(void *);
    /* 0x04 */ void (*unk_04)(void *);
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ void (*unk_10)(u8 *);
} SaucerHandlerVtable;

typedef struct {
    /* 0x00 */ void (*unk_00)(void *);
    /* 0x04 */ void (*unk_04)(void *);
} TakeoverClassVtable;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ char p1[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ char p2[0x1c];
    /* 0x44 */ u16 unk_44;
} TyhrranoidClassView;

typedef struct {
    /* 0x00 */ int key;
    /* 0x04 */ int off;
} UnlockLevelRow;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x6E];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x4C];
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ u8 unk_F8[0x78];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 unk_178[0xC];
    /* 0x184 */ s16 unk_184;
    /* 0x186 */ u8 unk_186[0x8A];
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ s32 unk_21C;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ s32 unk_22C;
    /* 0x230 */ f32 vel_x;
    /* 0x234 */ f32 pos_x;
    /* 0x238 */ u8 unk_238[4];
    /* 0x23C */ s32 path_index;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ u8 unk_248[4];
    /* 0x24C */ f32 yaw;
    /* 0x250 */ vu0_v4 goal;
    /* 0x260 */ vu0_v4 pos;
    /* 0x270 */ vu0_v4 position;
    /* 0x280 */ u8 unk_280[0x10];
    /* 0x290 */ vu0_v4 unk_290;
    /* 0x2A0 */ u8 unk_2A0[0x10];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 angle;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
} Vars_AD;

struct FinalBossCutsceneFxCutsceneMoby;
struct MechaTyhrranoidInitMoby;
struct MechaTyhrranoidInitVars;

typedef union FinalBossUpdateView FinalBossUpdateView;

typedef struct {
    /* 0x00 */ u8 b[16];
} ArenaBossDamageBlock;

typedef struct {
    /* 0x00 */ AmoeboidUpdateView pos;
    /* 0x10 */ AmoeboidUpdateView dir;
    /* 0x20 */ f32 unk_20[16];
} Beam;

typedef union {
    u8 b[0x800];
    s8 c[0x800];
    s16 h[0x400];
    u16 uh[0x400];
    s32 i[0x200];
    u32 u[0x200];
    f32 f[0x200];
    void *p[0x200];
    FinalBossUpdateView *mp[0x200];
    f32 *fp[0x200];
    vu0_q q[0x80];
} FinalBossOrbDrawGlowView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x2];
    /* 0x036 */ s16 unk_36;
    /* 0x038 */ u8 unk_38[0xC];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 damage;
    /* 0x046 */ u8 unk_46[0x62];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xB4];
    /* 0x160 */ u8 unk_160[0xD4];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x9A];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x2];
    /* 0x2D6 */ s16 unk_2D6;
    /* 0x2D8 */ u8 unk_2D8[0x10];
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 unk_2F4[0x4];
    /* 0x2F8 */ void *unk_2F8;
    /* 0x2FC */ void *unk_2FC;
    /* 0x300 */ void *unk_300;
    /* 0x304 */ void *unk_304;
    /* 0x308 */ void *unk_308;
    /* 0x30C */ u8 unk_30C[0x10C];
    /* 0x418 */ f32 unk_418;
    /* 0x41C */ u8 unk_41C[0x7C];
    /* 0x498 */ f32 unk_498;
    /* 0x49C */ u8 unk_49C[0x74];
    /* 0x510 */ f32 unk_510;
    /* 0x514 */ f32 unk_514;
    /* 0x518 */ f32 unk_518;
    /* 0x51C */ u8 unk_51C[0x74];
    /* 0x590 */ f32 unk_590;
    /* 0x594 */ u8 unk_594[0x1C];
    /* 0x5B0 */ vu0_q unk_5B0;
    /* 0x5C0 */ s32 unk_5C0;
    /* 0x5C4 */ s32 unk_5C4;
    /* 0x5C8 */ s32 unk_5C8;
    /* 0x5CC */ s32 unk_5CC;
    /* 0x5D0 */ vu0_q unk_5D0;
    /* 0x5E0 */ s32 unk_5E0;
    /* 0x5E4 */ s32 unk_5E4;
    /* 0x5E8 */ s32 unk_5E8;
    /* 0x5EC */ s32 unk_5EC;
    /* 0x5F0 */ f32 unk_5F0;
    /* 0x5F4 */ f32 unk_5F4;
    /* 0x5F8 */ u8 unk_5F8[0x18];
    /* 0x610 */ s32 unk_610;
    /* 0x614 */ u8 unk_614[0x4];
    /* 0x618 */ void *unk_618;
    /* 0x61C */ s32 unk_61C;
    /* 0x620 */ u8 unk_620[0xC];
    /* 0x62C */ s32 unk_62C;
    /* 0x630 */ f32 unk_630;
    /* 0x634 */ s32 unk_634;
    /* 0x638 */ s32 unk_638;
    /* 0x63C */ s32 unk_63C;
    /* 0x640 */ s32 unk_640;
    /* 0x644 */ f32 *unk_644;
    /* 0x648 */ s32 unk_648;
    /* 0x64C */ u8 unk_64C[0x8];
    /* 0x654 */ s32 unk_654;
    /* 0x658 */ s32 unk_658;
    /* 0x65C */ s32 unk_65C;
    /* 0x660 */ s32 unk_660;
    /* 0x664 */ u8 unk_664[0xC];
    /* 0x670 */ s32 unk_670;
    /* 0x674 */ s32 unk_674;
    /* 0x678 */ u8 unk_678[0x4];
    /* 0x67C */ void *unk_67C;
    /* 0x680 */ u8 unk_680[0x9C];
    /* 0x71C */ s32 unk_71C;
    /* 0x720 */ s32 unk_720;
    /* 0x724 */ u8 unk_724[0xDC];
} FinalBossOrbDrawGlowRecord;

union FinalBossUpdateView {
    long d[0x20];
    u8 b[0x100];
    s8 c[0x100];
    s16 h[0x80];
    u16 uh[0x80];
    s32 i[0x40];
    u32 u[0x40];
    f32 f[0x40];
    void *p[0x40];
    FinalBossOrbDrawGlowView *pv[0x40];
    union FinalBossUpdateView *mp[0x40];
    vu0_q q[0x10];
};

typedef struct {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[4];
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x10];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[4];
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ u8 unk_4C[0xF8];
    /* 0x144 */ FinalBossUpdateView *moby;
    /* 0x148 */ s32 unk_148;
} Boss;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[0x14];
} __attribute__((aligned(16))) BossBeamUpdateView;

typedef struct {
    /* 0x00 */ s32 (*unk_00)(u8 *, s32);
    /* 0x04 */ s32 (*unk_04)(u8 *);
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ void (*unk_14)(u8 *, s32);
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 (*unk_1C)(u8 *);
    /* 0x20 */ u8 pad20[0x10];
    /* 0x30 */ s32 (*unk_30)(u8 *);
    /* 0x34 */ u8 unk_34[0xC];
    /* 0x40 */ s32 (*unk_40)(u8 *);
} BossFightMethods;

typedef struct {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
} BossLandingDustParticle;

typedef struct {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
} BossStepDustParticle;

typedef struct {
    /* 0x000 */ u8 pad0[0xC44];
    /* 0xC44 */ f32 strength;
    /* 0xC48 */ u8 unk_C48[0xB8];
    /* 0xD00 */ f32 a;
    /* 0xD04 */ f32 b;
    /* 0xD08 */ f32 c;
} CarrierHoverState;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45[0x13];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[9];
    /* 0x064 */ u8 unk_64;
    /* 0x065 */ u8 unk_65;
    /* 0x066 */ s16 unk_66;
    /* 0x068 */ u8 unk_68[8];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xC4];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172;
    /* 0x173 */ u8 unk_173[9];
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 unk_184[0xC];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2E];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0xF4];
    /* 0x2D0 */ f32 angle;
    /* 0x2D4 */ u8 unk_2D4[0x1C];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s16 unk_2F4;
    /* 0x2F6 */ u8 unk_2F6[0x1A];
    /* 0x310 */ vu0_v4 pos;
    /* 0x320 */ vu0_v4 rot;
    /* 0x330 */ u8 unk_330[0x14];
    /* 0x344 */ s32 unk_344;
    /* 0x348 */ s32 map_path_index;
    /* 0x34C */ s32 unk_34C;
    /* 0x350 */ s32 unk_350;
} CarrierInitVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[0x37];
    /* 0x68 */ u8 *pvars;
    /* 0x6C */ u8 unk_6C[0x10];
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ u8 unk_7E[0x1A];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 unk_A0[0x50];
    /* 0xF0 */ vu0_v4 rot;
} CarrierMoby;

typedef struct {
    /* 0x000 */ u8 pad0[0xC80];
    /* 0xC80 */ s32 unk_C80[4];
    /* 0xC90 */ u8 unk_C90[0x10];
    /* 0xCA0 */ s32 unk_CA0[4];
    /* 0xCB0 */ u8 unk_CB0[0x5C];
    /* 0xD0C */ s32 unk_D0C;
} CarrierMoveState;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 unk_04[12];
    /* 0x10 */ Vec4 pts[1];
} CarrierPath;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 pad[12];
    /* 0x10 */ Vec4 a[1];
    /* 0x20 */ Vec4 b[1];
} CarrierPathPoints;

typedef struct {
    /* 0x00 */ u8 pad[0x64];
    /* 0x64 */ u8 *unk_64;
} CarrierRiderVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x31];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x36];
    /* 0x68 */ u8 *pvars;
    /* 0x6C */ u8 unk_6C[0x29];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u16 unk_96;
} CarrierUpdateView;

typedef struct {
    /* 0x000 */ u8 pad0[0xC90];
    /* 0xC90 */ s32 unk_C90[8];
    /* 0xCB0 */ s32 unk_CB0[4];
    /* 0xCC0 */ s32 unk_CC0[4];
    /* 0xCD0 */ s32 unk_CD0[4];
    /* 0xCE0 */ s32 unk_CE0[5];
    /* 0xCF4 */ s32 unk_CF4;
    /* 0xCF8 */ s32 unk_CF8;
    /* 0xCFC */ u8 unk_CFC[0x10];
    /* 0xD0C */ s32 unk_D0C;
} CarrierWaypointTimers;

typedef struct {
    /* 0x000 */ u8 unk_00[0x1F0];
    /* 0x1F0 */ u8 unk_1F0[0x10];
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ char p1[0x1D4];
    /* 0x3D8 */ s32 unk_3D8;
    /* 0x3DC */ f32 unk_3DC;
} DormantTyhrranoidVars;

typedef struct {
    /* 0x000 */ char p[0x444];
    /* 0x444 */ int unk_444;
    /* 0x448 */ char q[0x28];
    /* 0x470 */ vu0_q v;
} EnemyAwaitsLaunchView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} EnemyPairClass;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ EnemyPairClass *unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[2];
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ u8 *pvars;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x16];
    /* 0xB2 */ s16 unk_B2;
} EnemyPairMoby;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[1];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x15];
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
    /* 0x0B0 */ u8 unk_B0[0xC0];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[0x1F];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2E];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x64];
    /* 0x240 */ void *child2;
    /* 0x244 */ u8 unk_244[0xA8];
    /* 0x2EC */ EnemyPairMoby *child;
    /* 0x2F0 */ u8 unk_2F0[8];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x14];
    /* 0x310 */ s32 unk_310;
} EnemyPairPvars;

typedef struct {
    vu0_v4 pos;
    union {
        vu0_v4 v;
        struct {
            s32 pad10[2];
            u8 type;
            u8 pad19;
            u16 class_id;
            s32 pad1C;
        } record;
    } unk_10;
    union {
        vu0_v4 v;
        struct {
            s32 flags;
            s32 pad24[3];
        } record;
    } unk_20;
} EnemySpawnerTrackedValueView;

typedef struct {
    /* 0x00 */ f32 v[4];
} __attribute__((aligned(16))) EnemyWaveSetView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[0x1F];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ u8 unk_3A[0x2];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad40[0x8];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49[0x97];
} WaveEnemyHitBlock;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x30];
} WaveEnemyJointLayer;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x3A];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ s32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xB4];
    /* 0x160 */ WaveEnemyHitBlock unk_160;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ f32 unk_254;
    /* 0x258 */ u8 unk_258[0x4];
    /* 0x25C */ f32 unk_25C;
    /* 0x260 */ WaveEnemyJointLayer layer;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[0x4];
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ u8 unk_2B0[16];
    /* 0x2C0 */ f32 unk_2C0[4];
    /* 0x2D0 */ u8 unk_2D0[16];
} EnemyWaveSetWaveEnemyVars;

typedef struct FinalBossCutsceneFxCutsceneMoby {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ struct FinalBossCutsceneFxCutsceneMoby *unk_24;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[0xE];
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46[0x1D];
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ s16 id;
} FinalBossCutsceneFxCutsceneMoby;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ u8 unk_38[0xC];
    /* 0x044 */ s16 n;
    /* 0x046 */ u8 unk_46[0x15A];
    /* 0x1A0 */ FinalBossCutsceneFxCutsceneMoby *list[2];
    /* 0x1A8 */ FinalBossCutsceneFxCutsceneMoby *unk_1A8;
    /* 0x1AC */ FinalBossCutsceneFxCutsceneMoby *moby;
    /* 0x1B0 */ FinalBossCutsceneFxCutsceneMoby *owner;
    /* 0x1B4 */ u8 unk_1B4[8];
    /* 0x1BC */ FinalBossCutsceneFxCutsceneMoby *unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[4];
    /* 0x1C4 */ FinalBossCutsceneFxCutsceneMoby *moby2;
} FinalBossCutsceneFxPlayingScene;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 scale;
    /* 0x28 */ s16 n1max;
    /* 0x2A */ s16 n1min;
    /* 0x2C */ s16 n2max;
    /* 0x2E */ s16 n2min;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 unk_38[0x8];
    /* 0x40 */ s32 start_color;
    /* 0x44 */ s32 color;
    /* 0x48 */ u8 unk_48[0x4];
    /* 0x4C */ s16 chance;
    /* 0x4E */ u8 unk_4E[2];
    /* 0x50 */ s16 timer;
} FinalBossExplosionSpawnFinalBossExplosionParams;

struct FinalBossSpawnUpdateView {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 scale;
};

typedef union {
    s32 path_index;
    vu0_v4 goal;
} FloranaPathEntry;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 push;
    /* 0x20 */ vu0_v4 v2;
    /* 0x30 */ f32 pad[2];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u16 oclass;
} FloranaProjectileTraceScratch;

typedef struct {
    /* 0x00 */ char pad0[0x10];
    /* 0x10 */ char pos[0x21];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ char unk_32[0x36];
    /* 0x68 */ s32 vars;
    /* 0x6C */ char unk_6C[0x3];
    /* 0x6F */ u8 state;
    /* 0x70 */ char unk_70[0x26];
    /* 0x96 */ u16 timer;
} FlyingEnemyMoby;

typedef union {
    u8 b[0x3000];
    s16 h[0x1800];
    s32 i[0xC00];
    f32 f[0xC00];
} GBig;

typedef struct {
    /* 0x00 */ s32 (*unk_00)(void *);
    /* 0x04 */ u8 pad[4];
    /* 0x08 */ s32 (*unk_08)(void *);
} HatchMemberMethods;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} I2_T;

typedef struct {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x3B];
    /* 0x080 */ vu0_v4 point;
    /* 0x090 */ u8 unk_90[0x28A];
    /* 0x31A */ s16 unk_31A;
    /* 0x31C */ u8 pad31C;
    /* 0x31D */ u8 unk_31D;
} JumpingBossAimVars;

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ void *source;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 damage;
} KerwanBossHit;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
} KerwanBossShotUpdateKerwanBossShotVars;

typedef struct {
    /* 0x000 */ u8 pad[0x144];
    /* 0x144 */ void *owner;
    /* 0x148 */ s32 timer;
} KerwanBossUpkeepKerwanBossHealthBar;

typedef struct {
    /* 0x000 */ u8 pad30[48];
    /* 0x030 */ s16 unk_30;
    /* 0x032 */ u8 unk_32[5];
    /* 0x037 */ u8 unk_37;
    /* 0x038 */ u8 pad40[8];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ s16 unk_44;
    /* 0x046 */ u8 unk_46[17];
    /* 0x057 */ u8 unk_57;
    /* 0x058 */ u8 unk_58[176];
    /* 0x108 */ void *unk_108;
    /* 0x10C */ u8 unk_10C[116];
    /* 0x180 */ s32 body_moby;
    /* 0x184 */ s16 unk_184;
    /* 0x186 */ u8 unk_186[10];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 unk_194[8];
    /* 0x19C */ s32 f19c;
    /* 0x1A0 */ f32 f1a0;
    /* 0x1A4 */ void * f1a4;
    /* 0x1A8 */ void * f1a8;
    /* 0x1AC */ s32 f1ac;
    /* 0x1B0 */ u8 unk_1B0[12];
    /* 0x1BC */ s32 f1bc;
    /* 0x1C0 */ u8 unk_1C0[36];
    /* 0x1E4 */ s32 f1e4;
    /* 0x1E8 */ u8 unk_1E8[8];
    /* 0x1F0 */ s32 f1f0[3];
    /* 0x1FC */ s32 f1fc[3];
    /* 0x208 */ u8 unk_208[4];
    /* 0x20C */ s32 colour;
    /* 0x210 */ s16 unk_210;
    /* 0x212 */ s16 best_index2;
    /* 0x214 */ s16 unk_214;
    /* 0x216 */ s16 unk_216;
    /* 0x218 */ s16 unk_218;
    /* 0x21A */ s16 best_index;
    /* 0x21C */ u8 unk_21C[4];
    /* 0x220 */ s32 health;
    /* 0x224 */ s32 unk_224;
} KerwanBossUpkeepVarsData;

typedef struct {
    f32 r, g, b;
    s32 on;
    union {
        vu0_q pos;
        struct {
            f32 x, y, z, w;
        } v;
    } u;
} Light;

typedef struct {
    /* 0x00 */ float pad[10];
    /* 0x28 */ float unk_28;
    /* 0x2C */ float pad2c;
    /* 0x30 */ vu0_v4 pos;
} LobberEnemyApproachView;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0xA];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x1F];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 pad5F;
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 unk_61[0xF];
    /* 0x070 */ u8 unk_70[0xC0];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 unk_138[0xF0];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x44];
    /* 0x270 */ u8 layer[0x68];
    /* 0x2D8 */ f32 aim_angle;
    /* 0x2DC */ u8 unk_2DC[0x24];
    /* 0x300 */ u8 *unk_300;
    /* 0x304 */ u8 unk_304[0xE];
    /* 0x312 */ u8 timer;
} LobberTickVars;

typedef struct {
    /* 0x00 */ f32 pad[10];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 f2c;
    /* 0x30 */ vu0_v4 position;
} LungerGroundRing;

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ f32 speed;
    /* 0x24 */ f32 acceleration;
    /* 0x28 */ f32 limit;
    /* 0x2C */ u8 unk_2C[0xC];
    /* 0x38 */ s32 flags;
} LungerMoveParams;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0xA];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x1F];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 pad5F;
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 unk_61[0xF];
    /* 0x070 */ u8 unk_70[0xC0];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 unk_138[0x50];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x9C];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x44];
    /* 0x270 */ u8 unk_270[0x68];
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ u8 unk_2DC[0x14];
    /* 0x2F0 */ u8 unk_2F0[0x160];
    /* 0x450 */ u8 *unk_450;
    /* 0x454 */ u8 unk_454[0x7];
    /* 0x45B */ u8 unk_45B;
} LungerTickVars;

typedef struct {
    /* 0x000 */ u8 pad[0x150];
    /* 0x150 */ LungerMoveParams move;
    /* 0x18C */ u8 unk_18C[0x164];
    /* 0x2F0 */ u8 list[0x150];
    /* 0x440 */ vu0_v4 destination;
    /* 0x450 */ u8 unk_450[0xA];
    /* 0x45A */ u8 flag;
} LungerVars;

typedef struct {
    /* 0x00 */ u8 pad[0x1A];
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 tail[0x14];
} MechaBeamDamageInfo;

typedef struct {
    /* 0x00 */ u8 p[0x24];
    /* 0x24 */ f32 scale;
} MechaTyhrranoidClass;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ char p1[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ char p2[0x1c];
    /* 0x44 */ u16 unk_44;
} MechaTyhrranoidClassView;

struct MechaTyhrranoidInitVars {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x2];
    /* 0x038 */ u8 unk_38;
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[0x4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45[0x13];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59[0x1];
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x3];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x10];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0x18];
    /* 0x0BC */ u8 *unk_BC;
    /* 0x0C0 */ u8 unk_C0[0xB0];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172;
    /* 0x173 */ u8 unk_173[0x3];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ u8 unk_177[0x19];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[0x4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[0x4];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ s16 unk_1AA;
    /* 0x1AC */ u8 unk_1AC[0x2B];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0x30];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ u8 unk_214[0x2C];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0xA];
    /* 0x24E */ u8 unk_24E;
    /* 0x24F */ u8 unk_24F;
    /* 0x250 */ u8 unk_250[0x90];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ s16 unk_2E4;
    /* 0x2E6 */ s16 unk_2E6;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 unk_2EC[0x4];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x4];
    /* 0x300 */ u8 unk_300[0x80];
    /* 0x380 */ vu0_q unk_380;
    /* 0x390 */ u8 unk_390[0x14];
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ u8 unk_3A8[0x4];
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ u8 unk_3B0[0x4];
    /* 0x3B4 */ s32 unk_3B4;
    /* 0x3B8 */ u8 unk_3B8[0x8];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ u8 unk_3C4[0x14];
    /* 0x3D8 */ s32 unk_3D8;
    /* 0x3DC */ s32 unk_3DC;
    /* 0x3E0 */ u8 unk_3E0[0x10];
    /* 0x3F0 */ struct MechaTyhrranoidInitMoby *unk_3F0[8];
    /* 0x410 */ u8 unk_410[0x8];
    /* 0x418 */ s32 unk_418;
    /* 0x41C */ s32 unk_41C;
    /* 0x420 */ f32 unk_420;
    /* 0x424 */ u8 unk_424[0xC];
};

struct MechaTyhrranoidInitMoby {
    u8 pad0[0x10];
    union {
        vu0_q q;
        struct {
            f32 x, y, z, w;
        } f;
    } position;
    u8 pad20[0x4];
    MechaTyhrranoidClass *pTbl;
    u8 pad28[0x4];
    f32 scale;
    u8 pad30[0x4];
    u16 mode_flags;
    u8 pad36[0xD];
    u8 cur_seq;
    u8 pad44[0x24];
    struct MechaTyhrranoidInitVars *pCtx;
    u8 pad6C[0x10];
    s16 bangles;
    u8 pad7E[0x1A];
    s32 collision;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0x4];
    u8 mission;
    u8 padB1[0x1];
    u16 uid;
    u8 padB4[0x44];
    f32 unk_F8;
    u8 padFC[0x4];
};

typedef struct {
    /* 0x000 */ char unk_00[0xC0];
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ char unk_D0[0x28];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ char unk_104[0xC];
    /* 0x110 */ char unk_110[8];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ char unk_11C[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ char unk_124[0x24];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ char unk_14C[0x26C];
    /* 0x3B8 */ s32 launcher;
    /* 0x3BC */ f32 unk_3BC;
} MechaTyhrranoidLaunchPvars;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ char unk_20[4];
    /* 0x24 */ MechaTyhrranoidClassView *unk_24;
    /* 0x28 */ char unk_28[4];
    /* 0x2C */ f32 f2c;
    /* 0x30 */ char unk_30[4];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ char unk_36[0x32];
    /* 0x68 */ MechaTyhrranoidLaunchPvars *pvars;
    /* 0x6C */ char p6c[0x24];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ char unk_94[4];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ char p9c[0x24];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ char unk_D0[0x20];
    /* 0xF0 */ vu0_v4 rotation;
} MechaTyhrranoidLaunchMoby;

typedef struct {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ u8 unk_20;
    /* 0x021 */ u8 unk_21;
    /* 0x022 */ u8 unk_22[0x1];
    /* 0x023 */ u8 unk_23;
    /* 0x024 */ u8 *unk_24;
    /* 0x028 */ u8 unk_28[0x4];
    /* 0x02C */ f32 unk_2C;
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u16 unk_34;
    /* 0x036 */ u8 unk_36[0xC];
    /* 0x042 */ u8 unk_42;
    /* 0x043 */ u8 unk_43;
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x3];
    /* 0x048 */ f32 unk_48;
    /* 0x04C */ u8 unk_4C[0x13];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 unk_61[0x7];
    /* 0x068 */ u8 *unk_68;
    /* 0x06C */ u8 unk_6C[0x29];
    /* 0x095 */ u8 unk_95;
    /* 0x096 */ u8 unk_96[0x2];
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ u8 unk_A0[0xA];
    /* 0x0AA */ s16 unk_AA;
    /* 0x0AC */ u8 unk_AC[0x6];
    /* 0x0B2 */ s16 unk_B2;
    /* 0x0B4 */ u8 unk_B4[0x8];
    /* 0x0BC */ u8 unk_BC;
    /* 0x0BD */ u8 unk_BD[0x33];
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ u8 unk_F4[0x4];
    /* 0x0F8 */ f32 unk_F8;
    /* 0x0FC */ u8 unk_FC[0x14];
    /* 0x110 */ u8 unk_110;
    /* 0x111 */ u8 unk_111[0x7];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 unk_124[0x3C];
    /* 0x160 */ u8 unk_160;
    /* 0x161 */ u8 unk_161[0x57];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0x28];
    /* 0x1E8 */ f32 unk_1E8;
    /* 0x1EC */ u8 unk_1EC[0x34];
    /* 0x220 */ u8 unk_220;
    /* 0x221 */ u8 unk_221[0x3];
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ u8 unk_228[0x8];
    /* 0x230 */ u8 *unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xAA];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ u8 unk_2E4[0x2];
    /* 0x2E6 */ s16 unk_2E6;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ s32 zone;
    /* 0x300 */ u8 pad_300[0x68];
    /* 0x368 */ f32 unk_368;
    /* 0x36C */ u8 unk_36C[0x14];
    /* 0x380 */ u8 unk_380;
    /* 0x381 */ u8 unk_381[0xF];
    /* 0x390 */ u8 unk_390;
    /* 0x391 */ u8 unk_391[0x3];
    /* 0x394 */ f32 unk_394;
    /* 0x398 */ u8 unk_398[0x8];
    /* 0x3A0 */ u8 unk_3A0;
    /* 0x3A1 */ u8 unk_3A1[0x3];
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ s32 unk_3B0;
    /* 0x3B4 */ s32 unk_3B4;
    /* 0x3B8 */ u8 *unk_3B8;
    /* 0x3BC */ f32 unk_3BC;
    /* 0x3C0 */ s32 variant;
    /* 0x3C4 */ s32 unk_3C4;
    /* 0x3C8 */ s32 unk_3C8;
    /* 0x3CC */ s32 unk_3CC;
    /* 0x3D0 */ s32 unk_3D0;
    /* 0x3D4 */ s32 unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[0x4];
    /* 0x3DC */ u8 *unk_3DC;
    /* 0x3E0 */ u8 unk_3E0;
    /* 0x3E1 */ u8 unk_3E1[0x33];
    /* 0x414 */ s32 unk_414;
    /* 0x418 */ s32 unk_418;
    /* 0x41C */ u8 unk_41C[0xC];
    /* 0x428 */ s32 unk_428;
    /* 0x42C */ s32 unk_42C;
    /* 0x430 */ u8 goal;
    /* 0x431 */ u8 unk_431[0x3F];
    /* 0x470 */ s32 unk_470;
    /* 0x474 */ u8 unk_474[0xC];
    /* 0x480 */ u8 *unk_480;
    /* 0x484 */ u8 unk_484[0x7C];
} MechaTyhrranoidUpdateView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x30];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x18];
    /* 0x68 */ s32 wanted;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0x64];
    /* 0xD4 */ s32 unk_D4;
} MobyMoverVars;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ u8 *unk_10;
    /* 0x14 */ u8 pad14[0x1C];
} ObaniArea;

typedef struct {
    /* 0x00 */ u8 hdr[0x30];
    /* 0x30 */ ObaniArea e[1];
} ObaniAreaTable;

typedef union {
    s32 n;
    vu0_v4 v;
} PathEnt_T;

typedef struct {
    /* 0x00 */ u8 pad0[0xAA];
    /* 0xAA */ s16 unk_AA;
} Ptr_T;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ u8 pad40[0x30];
    /* 0x70 */ vu0_v4 angles;
} Rec80_T;

typedef struct {
    /* 0x00 */ u8 b[0x30];
    /* 0x30 */ vu0_v4 pos;
    /* 0x40 */ u8 unk_40[0x40];
} SaucerCuboid;

typedef struct {
    /* 0x00 */ void (*unk_00)(u8 *, void *);
} SaucerDropVtable;

typedef struct {
    /* 0x00 */ s16 c80;
    /* 0x02 */ s16 c82;
    /* 0x04 */ f32 c84;
    /* 0x08 */ f32 c88;
    /* 0x0C */ f32 c8C;
    /* 0x10 */ f32 c90;
    /* 0x14 */ s32 color;
    /* 0x18 */ s32 c98;
    /* 0x1C */ s32 c9C;
} SparkBurstParams;

typedef struct {
    /* 0x00 */ float pad[10];
    /* 0x28 */ float unk_28;
    /* 0x2C */ float pad2c;
    /* 0x30 */ vu0_v4 pos;
} SprayerGroundRing;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0xA];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x1F];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 pad5F;
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 unk_61[0xF];
    /* 0x070 */ u8 unk_70[0xC0];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 unk_138[0xF0];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x44];
    /* 0x270 */ u8 layer[0x68];
    /* 0x2D8 */ f32 aim_angle;
    /* 0x2DC */ u8 unk_2DC[0x24];
    /* 0x300 */ u8 *unk_300;
    /* 0x304 */ u8 unk_304[4];
    /* 0x308 */ u8 timer;
} SprayerTickVars;

typedef struct {
    /* 0x00 */ s32 n;
    /* 0x04 */ s32 pad[3];
    /* 0x10 */ vu0_v4 pt[1];
} TwoPostEnemyPath;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[9];
    /* 0x064 */ u8 unk_64;
    /* 0x065 */ u8 unk_65[0xB];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xCC];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172[4];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ u8 unk_177[0x19];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2E];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x3C];
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ u8 unk_21C[0xA4];
    /* 0x2C0 */ vu0_v4 pos;
    /* 0x2D0 */ u8 unk_2D0[0x10];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ u8 unk_2E4[0x14];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x24];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ s32 unk_324;
} TwoPostEnemyVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x98];
    /* 0x98 */ s32 unk_98;
} TyhrranoidAttachedPart;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[0x14];
} TyhrranoidDamageInfo;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[4];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad14[0x14];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 pad29;
    /* 0x2A */ u8 unk_2A;
} TyhrranoidDamageRecord;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ char p1[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ char p2[0x1c];
    /* 0x44 */ u16 unk_44;
} TyhrranoidDeployClass;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ char p1[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ char p2[0x20];
    /* 0xF0 */ vu0_v4 angles;
} TyhrranoidDeployTransform;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ char p1[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ char p2[0x20];
    /* 0xF0 */ vu0_v4 rotation;
} TyhrranoidFindDormantView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x10];
    /* 0x24 */ f32 scale;
    /* 0x28 */ u8 unk_28[0x1C];
    /* 0x44 */ u16 unk_44;
} TyhrranoidMobyClass;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xE];
    /* 0x044 */ u8 type;
    /* 0x045 */ u8 type2;
    /* 0x046 */ u8 type22;
    /* 0x047 */ u8 unk_47[0x18];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0xD0];
    /* 0x130 */ f32 tx;
    /* 0x134 */ f32 ty;
    /* 0x138 */ u8 unk_138[0x44];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ u8 unk_180[0x8];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x78];
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ u8 unk_208[0xC];
    /* 0x214 */ s32 *path;
    /* 0x218 */ s16 unk_218;
    /* 0x21A */ s16 unk_21A;
    /* 0x21C */ u8 unk_21C[0x164];
    /* 0x380 */ s32 path_index;
    /* 0x384 */ s32 path_index2;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ s32 area_index;
    /* 0x390 */ s32 area_index2;
    /* 0x394 */ s32 area_index3;
    /* 0x398 */ u8 unk_398[0x8];
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ f32 unk_3A4;
    /* 0x3A8 */ s16 unk_3A8;
    /* 0x3AA */ u8 unk_3AA[0x1];
    /* 0x3AB */ u8 unk_3AB;
    /* 0x3AC */ u8 unk_3AC[0x1];
    /* 0x3AD */ u8 unk_3AD;
    /* 0x3AE */ u8 unk_3AE;
    /* 0x3AF */ u8 unk_3AF;
    /* 0x3B0 */ u8 unk_3B0[0x8];
    /* 0x3B8 */ f32 *tgt;
    /* 0x3BC */ s16 unk_3BC;
    /* 0x3BE */ s16 unk_3BE;
    /* 0x3C0 */ u8 unk_3C0[0x4];
    /* 0x3C4 */ f32 unk_3C4;
    /* 0x3C8 */ f32 unk_3C8;
    /* 0x3CC */ s32 unk_3CC;
    /* 0x3D0 */ u8 unk_3D0[0xC];
    /* 0x3DC */ f32 unk_3DC;
    /* 0x3E0 */ u8 unk_3E0[0xC];
    /* 0x3EC */ s32 unk_3EC;
} __attribute__((aligned(8))) TyhrranoidFourEyedUpdateTyhrranoidFourEyedVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x2];
    /* 0x23 */ u8 alpha;
    /* 0x24 */ TyhrranoidMobyClass *cls;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 pad30[0x4];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[0xC];
    /* 0x42 */ u8 anim;
    /* 0x43 */ u8 anim2;
    /* 0x44 */ u8 unk_44[0x4];
    /* 0x48 */ f32 anim_speed;
    /* 0x4C */ u8 unk_4C[0x14];
    /* 0x60 */ u8 anim_flags;
    /* 0x61 */ u8 unk_61[0x7];
    /* 0x68 */ TyhrranoidFourEyedUpdateTyhrranoidFourEyedVars *pvars;
    /* 0x6C */ u8 unk_6C[0x28];
    /* 0x94 */ u8 prev;
    /* 0x95 */ u8 behavior;
    /* 0x96 */ u16 counter;
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ u16 oclass;
    /* 0xAC */ u8 unk_AC[0x14];
    /* 0xC0 */ vu0_v4 vel;
    /* 0xD0 */ u8 unk_D0[0x20];
    /* 0xF0 */ f32 unk_F0;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 unk_F8;
} TyhrranoidFourEyedMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[0x1F];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad40[8];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad49;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ u8 unk_4C[0x2B];
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78[0x38];
    /* 0xB0 */ f32 unk_B0;
} TyhrranoidHitReaction;

typedef struct {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ vu0_v4 d;
    /* 0x20 */ vu0_v4 a;
    /* 0x30 */ vu0_v4 b;
} TyhrranoidLedgeProbe;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x8];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x1F];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x10];
    /* 0x070 */ u8 unk_70[0x58];
    /* 0x0C8 */ f32 unk_C8;
    /* 0x0CC */ f32 unk_CC;
    /* 0x0D0 */ u8 unk_D0[0x1A0];
    /* 0x270 */ u8 unk_270[0x80];
    /* 0x2F0 */ u8 unk_2F0[0x80];
    /* 0x370 */ s32 unk_370;
    /* 0x374 */ f32 unk_374;
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ u8 unk_380[0x44];
    /* 0x3C4 */ f32 unk_3C4;
    /* 0x3C8 */ u8 unk_3C8[0x8];
    /* 0x3D0 */ s32 unk_3D0;
    /* 0x3D4 */ u8 unk_3D4[0xC];
    /* 0x3E0 */ u8 *unk_3E0;
    /* 0x3E4 */ s32 unk_3E4;
    /* 0x3E8 */ s32 unk_3E8;
} TyhrranoidPerceiveVars;

typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[3];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 pad3[0x62];
    /* 0x98 */ int unk_98;
} TyhrranoidSaucerUpdateView;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad14[0x18];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 unk_38[0xB4];
    /* 0xEC */ s32 unk_EC;
} TyhrranoidWalker;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ EnemyWaveSetView pos;
    /* 0x40 */ u8 pad40[0x40];
} WaveSpawnCuboid;

typedef struct {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ s16 count;
    /* 0x14 */ u8 pad14[0xC];
    /* 0x20 */ s32 *ids;
    /* 0x24 */ u8 unk_24[0xC];
} WaveSpawnPath;

typedef struct {
    /* 0x00 */ f32 rate;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 phase;
    /* 0x10 */ u8 pad10[0x10];
} WheeledBossExhaustCameraShake;

typedef struct {
    /* 0x000 */ u8 unk_00[0x340];
    /* 0x340 */ s32 unk_340;
} AmbushEnemyUpdatePvars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ u8 *unk_170;
} BossExplosionUpdateData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ s32 unk_58;
} BossFightControllerRecordUnk68;

typedef struct {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ vu0_v4 unk_20;
    /* 0x030 */ u8 unk_30[0x140];
    /* 0x170 */ u8 *unk_170;
} DataView2View2View2;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
} EnemyL09HatchUpdateVars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ u8 *unk_184;
} FinalBossExplosionSpawnData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} FloranaEnemyProjectileRecord2Unk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
} FloranaEnemyProjectileUpdateData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ s32 unk_98;
} MechaTyhrranoidDieSlot;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} MechaTyhrranoidUpdateData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[0xC];
    /* 0x40 */ s32 *unk_40;
} MechaTyhrranoidUpdateDataView2;

typedef struct {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ s16 unk_32;
} ObaniTrooperUpdateData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ u8 *arr;
} ObaniTrooperUpdateEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ u8 *arr;
} ObaniTrooperUpdateLevelAreas;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} TyhrranoidEnterStartStatePath;

typedef struct {
    /* 0x00 */ u8 unk_00[0xB4];
    /* 0xB4 */ f32 unk_B4;
} TyhrranoidFourEyedUpdateData;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ char p1[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ char p2[0x20];
    /* 0xF0 */ vu0_v4 rotation;
} TyhrranoidLeapTransform;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} TyhrranoidMissileUpdateTrailPoint;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 dir;
} TyhrranoidPerceiveVarsUnk3E0;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} TyhrranoidThreeEyedRecordUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedReinstateAlertArea;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} TyhrranoidTwoEyedUpdateNode;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
} WaveEnemyUpdateVars;

#endif
