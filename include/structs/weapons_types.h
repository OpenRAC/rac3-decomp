#ifndef STRUCTS_WEAPONS_TYPES_H
#define STRUCTS_WEAPONS_TYPES_H

/* Types that several weapons files use. */

#include "common.h"
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/vector.h"

struct Moby;

typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 pad[5];
} AmmoPickupRow;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
} BombGamePlayerClass;

typedef struct {
    /* 0x00 */ f32 a[3];
    /* 0x0C */ f32 b[3];
} GuiTweenTangents;

typedef struct {
    /* 0x00 */ s32 st;
    /* 0x04 */ s32 t;
    /* 0x08 */ u8 *moby;
    /* 0x0C */ s32 time;
} LaserBeamHitState;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ s32 st;
    /* 0x24 */ s32 t;
    /* 0x28 */ u8 unk_28[8];
} LaserBeamSegment;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 pad19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[0x14];
} LaserDamageRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ struct Moby *unk_18;
    /* 0x1C */ s16 unk_1C;
} LaserMobyDamageRecord;

typedef struct {
    /* 0x00 */ u32 *dst;
    /* 0x04 */ u32 size;
    /* 0x08 */ u32 pad8;
    /* 0x0C */ u32 entry;
} LauncherPayloadRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x21];
    /* 0x21 */ s8 weapon_id;
    /* 0x22 */ u8 unk_22[2];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0x58];
} MpRocketSpeedRow;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ s32 damage;
    /* 0x1C */ u8 unk_1C[0x10];
    /* 0x2C */ f32 damage_radius;
} MpShotExplosionVars;

typedef struct {
    /* 0x000 */ s32 team;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ u8 pad8[0xC30];
    /* 0xC38 */ s32 unk_C38;
} RocketPlayerInfo;

typedef struct {
    /* 0x00 */ s32 v[6];
} SmallBlastColors;

typedef struct {
    /* 0x000 */ u8 pad0[0x140];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 unk_144[0x1C];
    /* 0x160 */ u8 layer[0x68];
    /* 0x1C8 */ f32 angle;
    /* 0x1CC */ u8 unk_1CC[0x14];
    /* 0x1E0 */ u8 layer2[0x60];
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ u8 unk_244[0x30];
    /* 0x274 */ f32 angle2;
    /* 0x278 */ f32 unk_278;
} TurretAimVars;

typedef struct {
    /* 0x000 */ u8 pad[0x70];
    /* 0x070 */ u8 pulse[0x100];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[0x18];
    /* 0x18C */ struct Moby *unk_18C;
} TurretHitVars;

struct GadgetEvent;
struct LaserL16BeamTraceLaserHitMoby;
struct MineGuber;
struct MineTargetUnit;
struct MpHero;
struct RocketMoby;
struct ShotEvent;
struct TwinGunPlayer;
struct WeaponOverrideIntView;

typedef struct RocketMoby RocketMoby;

typedef struct {
    /* 0x00 */ u8 pad0[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0xEE];
} AmmoCrateGunAllowedView;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} AmmoPadCipher;

typedef union {
    vu0_q q;
    f32 f[4];
} ArcingShotImpactBurstView;

typedef union {
    vu0_q q;
    f32 offsets[4];
} BeamEffectSpawnView;

typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ f32 unk_48;
} BeamEmitterLinkVars;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 angle;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 unk_38[0x10];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[0x4];
    /* 0x54 */ f32 damage;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 map_path_index;
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 pad61;
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 unk_65[0xB];
    /* 0x70 */ s32 sound;
} BeamEmitterVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[0x18];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 unk_68;
} BeamFollowerWalkParams;

typedef struct {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03[5];
    /* 0x08 */ u8 frame;
} BeamHitParticle;

typedef struct {
    /* 0x00 */ f32 value;
    /* 0x04 */ s32 pad;
} BeamPieceCorner;

typedef struct {
    /* 0x00 */ u8 pad[0x38];
    /* 0x38 */ f32 r0;
    /* 0x3C */ f32 r1;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 corners_b;
    /* 0x48 */ s32 corners_a;
} BeamPieceParams;

typedef struct {
    /* 0x00 */ f32 *unk_00;
    /* 0x04 */ f32 *p1;
    /* 0x08 */ f32 *dir;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 lo;
    /* 0x14 */ f32 hi;
    /* 0x18 */ f32 *scroll_a;
    /* 0x1C */ f32 *scroll_b;
    /* 0x20 */ f32 *scroll_a2;
    /* 0x24 */ f32 *scroll_b2;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u32 c2c;
} BeamPieceSegment;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ f32 unk_14;
} BeamRingParams;

typedef struct {
    /* 0x00 */ f32 origin[4];
    /* 0x10 */ void *owner;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 enabled;
    /* 0x1A */ u16 uid;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 reserved;
} BlastDamageRecord;

typedef struct {
    /* 0x00 */ u8 b[8];
} BlastDebrisRange;

typedef struct {
    /* 0x00 */ f32 vector[4];
    /* 0x10 */ f32 random[4];
} BlastDebrisVectors;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 color;
} BlastEffectBurstBlastEffectVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ f32 r;
    /* 0x24 */ f32 g;
    /* 0x28 */ f32 b;
} BlastPiecesSpawnSmallBlastLight;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
} BlastPuffData;

typedef struct {
    /* 0x00 */ u8 unk_00[0xA];
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ BlastPuffData puff_data;
} BlastPuff;

typedef struct {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ u8 pad20[0xE0];
    /* 0x100 */ u8 big[16];
} BombAimScratch;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} __attribute__((aligned(8))) BombGameBombUpdateView;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ u32 held;
    /* 0x1A4 */ u32 pressed;
    /* 0x1A8 */ u8 unk_1A8[0x418];
} BombGamePad;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q position;
    /* 0x20 */ u8 pad20[0x4];
    /* 0x24 */ u8 *pclass;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 pad30[0x4];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 collision;
} BombGamePlayer1Moby;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[0x6];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 pad59;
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
    /* 0x0A4 */ u8 unk_A4[0x838];
    /* 0x8DC */ BombGamePlayer1Moby *unk_8DC;
    /* 0x8E0 */ u8 unk_8E0[0x4];
    /* 0x8E4 */ f32 unk_8E4;
    /* 0x8E8 */ f32 unk_8E8;
    /* 0x8EC */ u8 unk_8EC[0x4];
    /* 0x8F0 */ s32 unk_8F0;
    /* 0x8F4 */ s32 unk_8F4;
    /* 0x8F8 */ u8 unk_8F8[0x14];
    /* 0x90C */ s32 unk_90C;
    /* 0x910 */ u8 unk_910[0x20];
    /* 0x930 */ f32 unk_930;
    /* 0x934 */ u8 unk_934[0xC];
    /* 0x940 */ vu0_q unk_940;
} BombGamePlayer1InitBombGamePlayer1Vars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x18];
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 unk_60;
    /* 0x064 */ u8 unk_64[0xC0];
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ f32 unk_128;
} BombGamePlayer2InitBombGamePlayer2Vars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} BombGamePlayer3Class;

typedef struct {
    /* 0x000 */ u8 pad0[0x70];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0x25c];
    /* 0x300 */ vu0_v4 unk_300;
    /* 0x310 */ u8 unk_310[0x62c];
    /* 0x93C */ s32 unk_93C;
    /* 0x940 */ u8 unk_940[0x20];
    /* 0x960 */ f32 unk_960;
} BombGamePlayer3InitBombGamePlayer3Vars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x70];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xC4];
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ f32 unk_16C;
} BombGamePlayer4InitBombGamePlayer4Vars;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A4];
    /* 0x1A4 */ s32 unk_1A4;
} BombHeroPad;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x32];
    /* 0x46 */ u8 unk_46;
} BombHitClass;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} BombHitFilter;

typedef struct {
    /* 0x0000 */ u8 pad0[0x2D8];
    /* 0x02D8 */ s16 magnet_mode;
    /* 0x02DA */ u8 unk_2DA[0x32];
    /* 0x030C */ s32 unk_30C;
    /* 0x0310 */ u8 unk_310[0xA0];
    /* 0x03B0 */ f32 aim_dir[4];
    /* 0x03C0 */ u8 unk_3C0[0x20];
    /* 0x03E0 */ struct Moby *speed;
    /* 0x03E4 */ u8 unk_3E4[0x7C];
    /* 0x0460 */ s32 fire_button;
    /* 0x0464 */ u8 unk_464[0xEAC];
    /* 0x1310 */ s32 look_cam_mode;
    /* 0x1314 */ u8 unk_1314[0x6D0];
    /* 0x19E4 */ u8 state;
    /* 0x19E5 */ u8 unk_19E5[0x22];
    /* 0x1A07 */ u8 firing;
    /* 0x1A08 */ u8 unk_1A08[0xC];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[0x2B];
    /* 0x1A40 */ u8 owned_items[1];
    /* 0x1A41 */ u8 unk_1A41[0xABD];
    /* 0x24FE */ u8 unk_24FE;
    /* 0x24FF */ u8 pad24FF;
    /* 0x2500 */ u8 unk_2500;
    /* 0x2501 */ u8 unk_2501[0x23];
    /* 0x2524 */ s32 body_moby;
    /* 0x2528 */ u8 unk_2528[0xC];
    /* 0x2534 */ BombHeroPad *unk_2534;
    /* 0x2538 */ u8 unk_2538[0xC];
    /* 0x2544 */ s32 player_index;
} BombLauncherHero;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x4];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ BombLauncherHero *unk_40;
    /* 0x44 */ void *speed;
} BombLauncherUpdateBombLauncherVars;

typedef struct {
    /* 0x00 */ s32 a[5];
} BombLauncherUpdateView;

typedef struct {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angle2;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ vu0_v4 velocity;
    /* 0x30 */ vu0_v4 normal;
    /* 0x40 */ u8 pad40[0x4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 damage;
    /* 0x4C */ struct Moby *unk_4C;
    /* 0x50 */ struct MpHero *unk_50;
} BombUpdateBombVars;

typedef union {
    u8 b[16];
    u32 w[4];
    f32 f[4];
} BombScratchBuffer;

typedef struct {
    /* 0x00 */ u8 pad0[0x26];
    /* 0x26 */ u8 b86;
    /* 0x27 */ u8 unk_27[0x5];
    /* 0x2C */ u32 uid;
    /* 0x30 */ f32 f90;
    /* 0x34 */ f32 f94;
    /* 0x38 */ f32 f98;
    /* 0x3C */ f32 f9C;
    /* 0x40 */ f32 fA0;
    /* 0x44 */ f32 fA4;
    /* 0x48 */ u8 unk_48[0x8];
} BombShotData;

typedef struct {
    /* 0x00 */ vu0_v4 start;
    /* 0x10 */ vu0_v4 end;
    /* 0x20 */ vu0_v4 vel;
    /* 0x30 */ struct Moby *hit;
    /* 0x34 */ BombHitFilter *filter;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 bomb_bounce_damping;
    /* 0x44 */ f32 bomb_bounce_max_up_dot;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x8];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad5C[0x4];
} BombSweep;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ void *(*fn10)(void *);
} BombTargetVtable;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ BombTargetVtable *vt;
} BombTargetGuber;

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ s32 w;
    /* 0x10 */ s32 x;
} BombTargetPoint;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q unk_10;
} BombTargetPosition;

typedef struct {
    /* 0x00 */ u8 b[8];
} BouncerCanisterUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0;
    /* 0x01 */ u8 level;
    /* 0x02 */ u8 unk_02[0x4E];
    /* 0x50 */ f32 cooldown;
    /* 0x54 */ u8 unk_54[0x9C];
} BouncerWeaponRow;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ f32 shake;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 x2c;
} CameraShakeView;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 state;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x14];
} CampaignEmberDamage;

typedef struct {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ s32 unk_98;
} CampaignEmberShooter;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x10];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ u8 *pvars;
    /* 0x6C */ u8 unk_6C[0x2A];
    /* 0x96 */ u16 counter;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ u16 unk_AA;
} CampaignEmberShotMoby;

typedef struct {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 counter;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ CampaignEmberShooter *unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ f32 damage;
    /* 0x28 */ s32 flags;
} CampaignEmberShotVars;

typedef struct {
    /* 0x00 */ vu0_v4 verts[4];
    /* 0x40 */ u32 colors[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ unsigned long zero;
    /* 0x78 */ unsigned long texture;
    /* 0x80 */ unsigned long alpha;
    /* 0x88 */ unsigned long prim;
} ChargeOrbQuadPacket;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ vu0_v4 pos;
} ChargeShotLight;

typedef struct {
    /* 0x00 */ u8 on;
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ s32 color;
    /* 0x08 */ long unk_08;
} ChargeShotUpdateChargeShotScreenTint;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ void *moby;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 unk_20;
} __attribute__((aligned(16))) Coll;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ u8 unk_10[0x8];
    /* 0x18 */ s8 kind;
    /* 0x19 */ u8 one;
    /* 0x1A */ u16 type;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
} CometHitRecord;

typedef struct {
    /* 0x000 */ u8 pad[0x16C];
    /* 0x16C */ u8 *colors;
} Config;

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ f32 unk_24;
} DebrisChunkClass;

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ DebrisChunkClass *unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 unk_2C;
} DebrisChunk;

typedef struct {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 z;
    /* 0x0C */ s32 w;
} DebrisChunkTint;

typedef struct {
    /* 0x00 */ u32 q[8];
} __attribute__((aligned(16))) DelayedBlastPropUpdateView;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x14];
} DiscDamageRecord;

typedef struct {
    /* 0x000 */ u8 pad0[0x2D4];
    /* 0x2D4 */ s32 level;
} DiscSmokeVars;

typedef struct {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
} DreadBlastHitRecord;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
} DreadBlastUpdateView;

typedef struct {
    /* 0x00 */ void *owner;
    /* 0x04 */ u8 pad[8];
    /* 0x0C */ u8 counts[7];
    /* 0x13 */ u8 unk_13[13];
    /* 0x20 */ u8 *group[4];
    /* 0x30 */ u8 *special[4];
} EnemySpawnerReleaseEnemySpawnerVars;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x14];
} EnergyShotDamage;

typedef struct {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 unk_14;
} EnergyShotTrailEnergyShotVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0xC];
} Ent40A;

typedef union {
    f32 f[4];
    vu0_q q;
} EruptorBlastUpdateView;

typedef struct {
    /* 0x00 */ EruptorBlastUpdateView v;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xC];
} EruptorHit;

typedef struct {
    /* 0x000 */ u8 pad[0x5C];
    /* 0x05C */ u8 *unk_5C;
    /* 0x060 */ u8 unk_60[0x124];
    /* 0x184 */ s32 unk_184;
} EruptorParticleTextures;

typedef struct {
    /* 0x00 */ f32 m[4][4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ long unk_78;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
    /* 0x90 */ vu0_v4 axis;
    /* 0xA0 */ vu0_v4 r[6];
} ExplosionFlashQuad;

typedef struct {
    /* 0x00 */ f32 vel[4];
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ u8 timer[4];
    /* 0x18 */ s32 sound;
} FireballProjectileUpdateFireballProjectileVars;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x144];
    /* 0x0144 */ u16 unk_144;
    /* 0x0146 */ u8 unk_146[0xF2E];
    /* 0x1074 */ u16 unk_1074;
} FluxScopeUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ s16 trail;
    /* 0x1A */ s16 slot;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s16 points;
} FluxShotTrailFluxShotVars;

typedef struct {
    /* 0x000 */ u8 pad[0x160];
    /* 0x160 */ u8 *unk_160;
    /* 0x164 */ u8 unk_164[8];
    /* 0x16C */ u8 *unk_16C;
} FluxSparkTextureTable;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 pos[4];
    /* 0x20 */ f32 angle;
    /* 0x24 */ f32 width;
    /* 0x28 */ f32 spin;
    /* 0x2C */ f32 drift;
} FluxTrailPoint;

typedef struct {
    /* 0x00 */ vu0_v4 pos[4];
    /* 0x40 */ u32 colour[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ u8 unk_70[0x20];
} FxQuad;

typedef struct {
    /* 0x00 */ s16 gadget_id;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 type;
    /* 0x04 */ s32 time;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u8 unk_0C[0x18];
} GadgetEventData;

typedef struct GadgetEvent {
    /* 0x00 */ s16 gadget_id;
    /* 0x02 */ u8 slot;
    /* 0x03 */ u8 type;
    /* 0x04 */ s32 time;
    /* 0x08 */ u8 pad8[0x18];
    /* 0x20 */ struct GadgetEvent *next;
    /* 0x24 */ GadgetEventData sub;
    /* 0x48 */ u8 unk_48[0x8];
} GadgetEvent;

typedef struct {
    /* 0x00 */ u8 pad0[0xAA];
    /* 0xAA */ s16 unk_AA;
} GadgetEventAddView;

typedef struct {
    /* 0x000 */ u8 pad0[0xC31];
    /* 0xC31 */ u8 unk_C31;
    /* 0xC32 */ u8 unk_C32[2];
    /* 0xC34 */ s32 unk_C34;
} GadgetEventPeekView;

typedef struct {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x24];
} GadgetEventTakeSlot;

typedef struct {
    /* 0x00 */ s16 gadget_id;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x18];
    /* 0x20 */ void *event;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ u8 subframe;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E[0x22];
} GadgetEventTakeView;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 time;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C;
} GadgetEventsUpdateView;

typedef struct {
    /* 0x00 */ GatlingVec4 a;
    /* 0x10 */ GatlingVec4 dir;
    /* 0x20 */ GatlingVec4 c;
    /* 0x30 */ GatlingVec4 pos;
} GatlingBarrelFrame;

typedef struct {
    /* 0x00 */ GatlingVec4 dir;
    /* 0x10 */ GatlingVec4 start;
    /* 0x20 */ GatlingVec4 end;
} GatlingShotRay;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s8 unk_28;
    /* 0x29 */ u8 unk_29[3];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x50];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
} GuiTween;

typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ f32 m[4][4];
    /* 0x70 */ f32 v[4];
} GuiTweenKeys;

typedef struct {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ void *obj;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 b8;
    /* 0x19 */ u8 b9;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 one;
} GuidedRocketHit;

typedef struct {
    /* 0x00 */ u8 pad0[0x3C];
    /* 0x3C */ f32 x;
    /* 0x40 */ f32 y;
    /* 0x44 */ f32 z;
    /* 0x48 */ u8 unk_48[0x8];
} Held10A5AnimEventData;

typedef struct {
    u8 pad0[0x20];
    Vec4f unk_20;
    u8 pad30[0x70];
    Vec4f unk_A0;
    u8 padB0[0x240];
    s32 unk_2F0;
    u8 pad2F4[0x18];
    s32 unk_30C;
    u8 pad310[0x150];
    s32 unk_460;
    u8 pad464[0x2CC];
    vu0_q unk_730;
    u8 pad740[0x11B0];
    union {
        vu0_q q;
        f32 f;
    } unk_18F0;
    u8 pad1900[0xE4];
    u8 unk_19E4;
    u8 pad19E5[0x22];
    u8 unk_1A07;
    u8 pad1A08[0x5];
    u8 unk_1A0D;
    u8 pad1A0E[0x6];
    u8 unk_1A14;
    u8 pad1A15[0x2B];
    u8 unk_1A40[0xA30];
    s32 unk_2470;
    u8 pad2474[0x8B];
    u8 unk_24FF;
    u8 pad2500[0x34];
    s32 unk_2534;
    u8 pad2538[0xC];
    s32 player;
} Held10A5HeroView;

typedef union {
    u8 b[8];
    u32 w[2];
} Held10A5ScrambleBuffer;

typedef struct {
    /* 0x00 */ GadgetEventAddView *o;
    /* 0x04 */ u8 unk_04[0x24];
    /* 0x28 */ u16 gadget_id;
    /* 0x2A */ u8 unk_2A[0x26];
} HeroGadgetSlot;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
} HitInfo;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x70];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x68];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x20];
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ u8 unk_140[0x30];
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ u8 unk_180[4];
    /* 0x184 */ s16 unk_184;
    /* 0x186 */ u8 unk_186[0x17A];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ s32 path_index;
    /* 0x314 */ u8 unk_314[8];
    /* 0x31C */ s32 unk_31C;
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ f32 unk_324;
    /* 0x328 */ f32 unk_328;
    /* 0x32C */ f32 unk_32C;
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ f32 unk_338;
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ u8 unk_340[4];
    /* 0x344 */ f32 unk_344;
    /* 0x348 */ s32 unk_348;
    /* 0x34C */ f32 unk_34C;
    /* 0x350 */ u8 unk_350[0x10];
    /* 0x360 */ vu0_v4 target;
    /* 0x370 */ vu0_v4 unk_370;
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ f32 angle;
    /* 0x388 */ u8 unk_388[4];
    /* 0x38C */ s32 counter;
    /* 0x390 */ u8 unk_390[8];
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ f32 unk_39C;
} HolostarBossUpdateVars;

typedef struct {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} HolostarBreakableUpdateAView;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ char unk_20[4];
    /* 0x24 */ HolostarBreakableUpdateAView *unk_24;
    /* 0x28 */ char unk_28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ char unk_30[0x90];
    /* 0xC0 */ vu0_v4 unk_C0;
} HolostarBreakableUpdateBView;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 counter;
    /* 0x28 */ s32 snd;
    /* 0x2C */ u8 *target;
    /* 0x30 */ vu0_v4 hist[4];
} HomingMissileUpdateHomingMissileVars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ u8 *unk_170;
} HomingRocketBlastParticlesParticleTextureLists;

typedef struct {
    /* 0x00 */ char pad0[0x30];
    /* 0x30 */ unsigned char b48;
    /* 0x31 */ char unk_31[0x1];
    /* 0x32 */ short h50;
} HomingRocketSpawnView;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ void *moby;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
} HomingShotDamageInfo;

typedef struct {
    /* 0x00 */ u8 pad0[0x1A];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x14];
} ImpactDamageRecord;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 radius;
    /* 0x18 */ u8 unk_18[0xC];
    /* 0x24 */ s32 unk_24;
} ImpactProjectileVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 landing[0x10];
    /* 0x20 */ f32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 rumble;
} InfectorGunVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 phase;
    /* 0x21 */ u8 unk_21[0x21];
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x1C];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0x7];
    /* 0x68 */ InfectorGunVars *vars;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ u8 matrix[0x10];
    /* 0xD0 */ u8 forward[0x10];
} InfectorGunMoby;

typedef struct {
    /* 0x000 */ u8 unk_00[0x40];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ s16 unk_44;
    /* 0x046 */ u8 unk_46[0x1A2];
    /* 0x1E8 */ s32 unk_1E8;
} KerwanBossFightUpdateKerwanBossVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
} KerwanGroupMobyClass;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 boss_pos;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ KerwanGroupMobyClass *unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ void *boss_pvars;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x5C];
    /* 0xF8 */ f32 angle;
    /* 0xFC */ u8 unk_FC[4];
} KerwanFightMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x17];
    /* 0x17 */ u8 unk_17;
} KillDamageRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 pos[3];
    /* 0x1C */ u8 unk_1C[0x8];
    /* 0x24 */ u8 *cls;
    /* 0x28 */ u8 unk_28[0x57];
    /* 0x7F */ u8 hits;
    /* 0x80 */ u8 unk_80[0x30];
    /* 0xB0 */ u8 kind;
    /* 0xB1 */ u8 flags;
    /* 0xB2 */ s16 uid;
    /* 0xB4 */ s16 b4;
    /* 0xB6 */ u16 b6;
} KillRewardMoby;

typedef struct {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ u8 *moby;
    /* 0x008 */ u8 *target;
    /* 0x00C */ u8 unk_0C[0x10];
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ u8 pad20[4];
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ u8 unk_2C[4];
    /* 0x030 */ u8 *tgt;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ u8 unk_38[0x18];
    /* 0x050 */ LaserBeamSegment seg[4];
    /* 0x110 */ LaserBeamHitState slot[4];
} LaserBeamTraceLaserEmitterVars;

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
    /* 0x49 */ u8 unk_49[0xF];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 unk_60[0x17];
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78[0x38];
    /* 0xB0 */ f32 unk_B0;
} LaserBotMoveTuning;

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
} LaserBotWalkerTuning;

typedef struct {
    /* 0x00 */ s32 st;
    /* 0x04 */ s32 t;
    /* 0x08 */ u8 *moby;
    /* 0x0C */ s32 time;
} LaserHitMoby;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ s32 owner;
    /* 0x14 */ s32 mode;
    /* 0x18 */ u8 first;
    /* 0x19 */ u8 second;
    /* 0x1A */ u16 cls;
    /* 0x1C */ f32 dist;
    /* 0x20 */ s32 enabled;
} LaserL06BeamTraceLaserDamageRecord;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
    /* 0x20 */ vu0_v4 c;
} LaserL16BeamTraceLaserBeamSegment;

typedef struct LaserL16BeamTraceLaserHitMoby {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 *unk_20;
    /* 0x24 */ struct LaserL16BeamTraceLaserHitMoby *unk_24;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x10];
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 unk_47[0x21];
    /* 0x68 */ u8 *unk_68;
    /* 0x6C */ u8 unk_6C[0x3E];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 unk_AC[4];
    /* 0xB0 */ u8 unk_B0;
    /* 0xB1 */ u8 unk_B1[7];
    /* 0xB8 */ struct LaserL16BeamTraceLaserHitMoby *unk_B8;
} LaserL16BeamTraceLaserHitMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ LaserL16BeamTraceLaserHitMoby *unk_18;
    /* 0x1C */ s16 unk_1C;
} LaserL16BeamTraceLaserMobyDamageRecord;

typedef struct {
    /* 0x00 */ s32 st;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ s32 unk_0C;
} LaserL22BeamTraceLaserBeamHitState;

typedef struct {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ struct Moby *relay;
    /* 0x008 */ struct Moby *unk_08;
    /* 0x00C */ u8 unk_0C[0x10];
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ u8 pad20[4];
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ u8 unk_2C[4];
    /* 0x030 */ struct Moby *unk_30;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ u8 unk_38[0x18];
    /* 0x050 */ LaserL16BeamTraceLaserBeamSegment ent[4];
    /* 0x110 */ LaserL22BeamTraceLaserBeamHitState inf[4];
} LaserL22BeamTraceLaserEmitterVars;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ s32 c;
} LaserRefractorStyleRow;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
} LavaGunHit;

typedef union {
    u8 b[8];
    u32 w[2];
} LavaScrambleBuffer;

typedef struct {
    /* 0x00 */ u8 pad0[0xD0];
    /* 0xD0 */ u8 unk_D0;
    /* 0xD1 */ u8 unk_D1[0xB];
    /* 0xDC */ u8 *unk_DC;
} LavaSoundSlot;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 pad10[0x8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 oclass;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
} LavaSprayDamage;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
} LavaStreamEntry;

typedef struct {
    /* 0x000 */ s32 sector;
    /* 0x004 */ s32 size;
    /* 0x008 */ u8 pad8[0x144];
} LevelWadEntry;

typedef struct {
    /* 0x0000 */ u8 pad0[0x921C];
    /* 0x921C */ s32 base;
    /* 0x9220 */ u8 unk_9220[0x30];
    /* 0x9250 */ LevelWadEntry levels[1];
} LevelWadTable;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 damage;
    /* 0x1C */ s32 damage_flags;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24;
} LobbedBombSpawnLobbedBombVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0xF];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ LobbedBombSpawnLobbedBombVars *pvars;
    /* 0x6C */ u8 unk_6C[0x4C];
    /* 0xB8 */ void *unk_B8;
    /* 0xBC */ u8 unk_BC[0x34];
    /* 0xF0 */ f32 unk_F0;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 unk_F8;
    /* 0xFC */ s32 unk_FC;
} LobbedBombMoby;

typedef struct {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 cuboid_index2;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 level_spline_index;
    /* 0x10 */ s32 unk_10;
} LureFollowerPathLinkVars;

typedef struct {
    /* 0x000 */ u8 pad0[0x130];
    /* 0x130 */ vu0_v4 radius;
    /* 0x140 */ u8 unk_140[0xC];
    /* 0x14C */ s16 unk_14C;
    /* 0x14E */ u8 unk_14E[0x26];
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ u8 unk_178[0x4];
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ u8 unk_180[0x10];
    /* 0x190 */ f32 angle;
    /* 0x194 */ f32 angle2;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ f32 damage;
    /* 0x1A0 */ u8 unk_1A0[0x80];
    /* 0x220 */ u8 layer[0x64];
    /* 0x284 */ f32 unk_284;
} MachineGunTurretUpdateVars;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ char pad10[0x90];
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ s16 unk_AC;
    /* 0xAE */ s16 life;
    /* 0xB0 */ char unk_B0[4];
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ u8 unk_BC;
    /* 0xBD */ u8 unk_BD;
    /* 0xBE */ u8 unk_BE;
} MineBlastVars;

typedef union {
    u8 b[8];
    u32 w[2];
} MineDecodeBufferMp;

typedef struct {
    /* 0x00 */ u8 pad0[16];
    /* 0x10 */ u8 *(*fn)(struct MineGuber *);
} MineGuberVtable;

struct MineGuber {
    /* 0x00 */ u8 pad0[20];
    /* 0x14 */ MineGuberVtable *vt;
};

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 pad10[9];
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u8 unk_1A[0x16];
} MineHomingDamageRecord;

typedef struct {
    /* 0x00 */ u8 unk_00[0x26];
    /* 0x26 */ u8 player_index;
    /* 0x27 */ u8 unk_27[7];
    /* 0x2E */ u16 unk_2E;
    /* 0x30 */ f32 shot_id;
    /* 0x34 */ u8 unk_34[0x1C];
} MineLauncherAnimEvent;

typedef union {
    u8 b[8];
    u32 w[2];
} MineLauncherUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x10];
    /* 0x24 */ f32 unk_24;
} MineMobyClass;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u32 type;
    /* 0x14 */ s32 uid;
    /* 0x18 */ u32 key;
} MineNetEvent;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ s32 a;
    /* 0x14 */ u32 b;
    /* 0x18 */ s32 c;
    /* 0x1C */ u8 d;
} MineNetMessage;

typedef struct MineTargetUnit {
    /* 0x0000 */ u8 pad0[3];
    /* 0x0003 */ u8 unk_03;
    /* 0x0004 */ u8 unk_04[0x2D4];
    /* 0x02D8 */ struct MineTargetUnit *unk_2D8;
    /* 0x02DC */ u8 unk_2DC[0x1708];
    /* 0x19E4 */ u8 unk_19E4;
    /* 0x19E5 */ u8 pad19E5;
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x1F];
    /* 0x1A06 */ u8 unk_1A06;
    /* 0x1A07 */ u8 unk_1A07[0xD];
    /* 0x1A14 */ u8 unk_1A14;
} MineTargetUnit;

typedef union {
    u8 b[8];
    u32 w[2];
} MineThrownUpdateView;

typedef struct {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[4];
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 pad30[0x430];
} MpBlastCameraShake;

typedef struct {
    /* 0x00 */ s32 c[6];
} MpBlastColorTable;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
} MpBlastDamage;

typedef struct {
    s32 values[2];
} __attribute__((packed)) MpBlastDomeOuterDrawPair;

typedef struct {
    /* 0x0000 */ u8 pad0[0x2524];
    /* 0x2524 */ void *unk_2524;
    /* 0x2528 */ u8 unk_2528[0x1C];
    /* 0x2544 */ s32 unk_2544;
} MpBlastOwnerHero;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 timer;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 slot;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ MpBlastOwnerHero *unk_30;
    /* 0x34 */ u8 unk_34[0xC];
    /* 0x40 */ vu0_v4 unk_40;
} MpBlastUpdateMpBlastVars;

typedef struct {
    /* 0x000 */ u8 pad[0x20];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x430];
} MpDomeBlastCameraShake;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 damage;
    /* 0x2C */ s32 unk_2C;
} MpDomeBlastDamage;

typedef struct {
    /* 0x00 */ s32 v[6];
} MpDomeBlastEffectsView;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ u8 unk_20;
} MpHomingShotTarget;

typedef struct {
    /* 0x00 */ f32 v[4];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 timer;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ s32 damage;
    /* 0x1C */ s32 color;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ MpHomingShotTarget *target;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
} MpHomingShotVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 pos[4];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x13];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ MpHomingShotVars *pvars;
    /* 0x6C */ u8 unk_6C[0x2A];
    /* 0x96 */ u16 counter;
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0x1C];
    /* 0xB8 */ void *parent;
    /* 0xBC */ u8 unk_BC[4];
    /* 0xC0 */ f32 m[3][4];
} MpHomingShotMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ u8 *unk_1C;
} MpHomingShotPlayerGlobals;

typedef struct {
    /* 0x00 */ u8 pad0[0xD0];
    /* 0xD0 */ u8 unk_D0;
    /* 0xD1 */ u8 unk_D1[0xB];
    /* 0xDC */ void *unk_DC;
} MpHomingShotSoundSlot;

typedef struct {
    /* 0x00 */ u8 pad0[0x21];
    /* 0x21 */ s8 weapon_id;
    /* 0x22 */ u8 unk_22[0xE];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0x4C];
} MpRocketDamageRow;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ f32 b;
    /* 0x08 */ s32 c;
} MpTrailProjectileTurn;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
    /* 0x10 */ void *owner;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 pad24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 pad2C;
} __attribute__((aligned(16))) MpTrailProjectileUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x1B];
    /* 0x21 */ s8 unk_21;
    /* 0x22 */ u8 unk_22[0x4E];
    /* 0x70 */ void (*unk_70)(GadgetEventAddView *, GadgetEventData *);
    /* 0x74 */ u8 unk_74[0xC];
} MpWeaponRow;

typedef struct {
    /* 0x00 */ u8 pad0[0x1E];
    /* 0x1E */ s16 stat;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ f32 unk_30[2];
    /* 0x38 */ u8 unk_38[0x48];
} MpWeaponStatRow;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ unsigned long unk_30;
    /* 0x038 */ u8 unk_38[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 unk_46[0x15A];
    /* 0x1A0 */ u8 *mobys[3];
} MylonSceneUpdatePlayingScene;

typedef struct {
    /* 0x00 */ int id;
    /* 0x04 */ int unk_04;
    /* 0x08 */ int unk_08;
    /* 0x0C */ unsigned bit_or_list;
    /* 0x10 */ int kind;
    /* 0x14 */ unsigned char flag;
} MylonUnlockListRefreshUnlockListEntry;

typedef struct {
    /* 0x00 */ vu0_v4 vec;
    /* 0x10 */ u8 *attacker;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 source_class;
    /* 0x1C */ s32 pad1C;
    /* 0x20 */ s32 flag;
    /* 0x24 */ u8 unk_24[0x0C];
} NitroBlastDamageInfo;

typedef struct {
    /* 0x00 */ s32 val;
} NitroBlastUpdateView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 landing[0x10];
    /* 0x20 */ f32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 rumble;
} NitroGunVars;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x1D8];
    /* 0x01D8 */ s32 unk_1D8;
    /* 0x01DC */ u8 unk_1DC[0x514];
    /* 0x06F0 */ vu0_v4 aim;
    /* 0x0700 */ u8 unk_700[0xB10];
    /* 0x1210 */ s32 fire_button;
    /* 0x1214 */ u8 unk_1214[0xC];
    /* 0x1220 */ s32 unk_1220;
    /* 0x1224 */ u8 unk_1224[0x20C];
    /* 0x1430 */ u8 *lockon_target;
    /* 0x1434 */ u8 unk_1434[0x118C];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x21];
    /* 0x25E9 */ u8 unk_25E9;
    /* 0x25EA */ u8 unk_25EA[0x3];
    /* 0x25ED */ u8 no_firing;
    /* 0x25EE */ u8 unk_25EE[0x2CE];
    /* 0x28BC */ s32 aim_fire_wait;
} NitroHero;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x30];
    /* 0x44 */ u16 unk_44;
} NodeTurretClass;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
} NodeTurretResetHead;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x1CA];
    /* 0x200 */ u32 unk_200;
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ s32 unk_208;
    /* 0x20C */ u8 unk_20C[0x14];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ s32 next_think;
    /* 0x228 */ u8 unk_228[0x24];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 unk_250[0x8];
    /* 0x258 */ NodeTurretResetHead *moby;
} NodeTurretResetVars;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} NodeTurretTargetSlot;

typedef struct {
    /* 0x0000 */ u8 pad[0x2524];
    /* 0x2524 */ u8 *target;
} OwnA;

typedef struct {
    /* 0x000 */ u8 pad[0x2D0];
    /* 0x2D0 */ u8 *target;
} OwnB;

typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ u8 *target;
} OwnC;

typedef struct {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 *moby;
} ProjectileCurve;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad14[0xC];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
} ProjectileGlowPvars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0xE0];
} ProjectileGravityBody;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} ProjectileTrailEmberView;

typedef struct {
    vu0_v4 pos;
    union {
        vu0_v4 v;
        struct {
            s32 pad10[2];
            u8 b18;
            u8 pad19;
            s16 h1A;
            s32 pad1C;
        } r;
    } unk_10;
    union {
        vu0_v4 v;
        struct {
            s32 flags;
            s32 pad24[3];
        } r;
    } unk_20;
} ProjectileUpdateTrailImpactView;

typedef union {
    vu0_q q;
    f32 f[4];
} QuadwordVector;

typedef struct {
    /* 0x00 */ vu0_v4 vec;
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 dmg;
    /* 0x20 */ s32 unk_20;
} RayDamageRecord;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ RocketMoby *launcher;
    /* 0x10 */ RocketMoby *target;
    /* 0x14 */ f32 target_height;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 counter;
    /* 0x28 */ f32 angle;
    /* 0x2C */ s32 slot;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ s32 gravity;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 *owner;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 turn_scale;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 team;
    /* 0x6C */ u8 state;
    /* 0x6D */ u8 unk_6D;
    /* 0x6E */ u8 unk_6E;
    /* 0x6F */ u8 unk_6F;
} RocketVars;

struct RocketMoby {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0xB];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ s16 draw_dist;
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ RocketVars *vars;
    /* 0x6C */ u8 unk_6C[0x24];
    /* 0x90 */ s32 collector_uid;
    /* 0x94 */ u8 unk_94[0x16];
    /* 0xAA */ u16 oclass;
    /* 0xAC */ u8 unk_AC[0xc];
    /* 0xB8 */ struct RocketMoby *parent;
    /* 0xBC */ u8 hitpos;
    /* 0xBD */ u8 unk_BD[3];
    /* 0xC0 */ vu0_v4 mat[3];
};

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ RocketMoby *rocket;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} RocketDamageRecord;

typedef struct {
    /* 0x00 */ f32 r;
    /* 0x04 */ f32 g;
    /* 0x08 */ f32 b;
    /* 0x0C */ f32 pad;
    /* 0x10 */ vu0_v4 pos;
} RocketDynamicLight;

typedef struct {
    /* 0x0000 */ s32 collector_uid;
    /* 0x0004 */ u8 unk_04[0x9C];
    /* 0x00A0 */ vu0_v4 pos;
    /* 0x00B0 */ u8 unk_B0[0x2F0];
    /* 0x03A0 */ vu0_v4 unk_3A0;
    /* 0x03B0 */ u8 unk_3B0[0xF60];
    /* 0x1310 */ s32 look_cam_mode;
    /* 0x1314 */ u8 unk_1314[0x6D0];
    /* 0x19E4 */ u8 chk;
    /* 0x19E5 */ u8 unk_19E5[0x23];
    /* 0x1A08 */ u8 wading;
    /* 0x1A09 */ u8 unk_1A09[0xB];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[0xB0F];
    /* 0x2524 */ u8 *body_moby;
    /* 0x2528 */ u8 unk_2528[0x1C];
    /* 0x2544 */ s32 player_index;
    /* 0x2548 */ s32 team;
    /* 0x254C */ u8 unk_254C[0xC];
    /* 0x2558 */ RocketPlayerInfo *info;
} RocketHero;

typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 t;
} RocketIdReservation;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ void *unk_2524;
} RocketIncomingOwner;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 scale;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x8];
    /* 0x58 */ RocketIncomingOwner *unk_58;
    /* 0x5C */ u8 unk_5C[0x8];
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 unk_65[3];
    /* 0x68 */ u8 unk_68;
    /* 0x69 */ u8 unk_69[3];
    /* 0x6C */ u8 unk_6C;
    /* 0x6D */ u8 unk_6D;
} RocketIncomingVars;

typedef struct {
    /* 0x00 */ u8 pad[0x50];
} RocketShotData;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
} RocketStatusMessage;

typedef struct {
    /* 0x00 */ u8 pad0[0x58];
    /* 0x58 */ u8 *ratchet;
    /* 0x5C */ f32 unk_5C;
} RocketTrailVarsMp;

typedef struct {
    /* 0x00 */ u8 pad0[0x21];
    /* 0x21 */ s8 mp_weapon_index;
    /* 0x22 */ u8 unk_22[2];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0x58];
} RocketTrailWeaponRowMp;

typedef struct {
    /* 0x00 */ u32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
} S220;

typedef struct {
    /* 0x00 */ vu0_v4 vec;
    /* 0x10 */ u8 *owner;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 unk_20;
} ShockBlasterDamage;

typedef struct {
    /* 0x00 */ s32 w[6];
} ShockBlasterUpdateSkip;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 point;
} ShockCannonUpdateView;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 strength;
    /* 0x14 */ f32 strength2;
    /* 0x18 */ f32 strength3;
    /* 0x1C */ ShockCannonUpdateView *unk_1C;
} ShockBlasterUpdateView;

typedef struct {
    /* 0x000 */ u8 pad0[0x184];
    /* 0x184 */ u8 *unk_184;
    /* 0x188 */ u8 unk_188[0x18];
    /* 0x1A0 */ u8 *unk_1A0;
} ShockCannonUpdateParticleTextureTable;

typedef struct {
    /* 0x000 */ u8 pad[0x1A0];
    /* 0x1A0 */ u8 *unk_1A0;
} ShockChargeTextures;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[15];
    /* 0x30 */ u8 opacity;
    /* 0x31 */ u8 mode;
    /* 0x32 */ u16 distance;
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ void *data;
} ShockRayMoby;

typedef struct {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_q velocity;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 arg;
    /* 0x38 */ s32 time;
    /* 0x3C */ f32 step;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ vu0_q target;
    /* 0x60 */ f32 value;
} ShockRayVars;

typedef struct {
    /* 0x00 */ vu0_v4 old;
    /* 0x10 */ vu0_v4 normal;
    /* 0x20 */ vu0_v4 copy;
    /* 0x30 */ vu0_v4 center;
    /* 0x40 */ vu0_v4 spawn;
} ShockRayWork;

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 unk_20;
} ShotEventReplayView;

typedef struct ShotEvent {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ struct ShotEvent *next;
    /* 0x28 */ ShotEventReplayView *src;
    /* 0x2C */ u8 unk_2C[0xA];
    /* 0x36 */ s16 state;
    /* 0x38 */ s32 timer;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ OwnA *ownA;
    /* 0x44 */ OwnB *ownB;
    /* 0x48 */ OwnC *ownC;
    /* 0x4C */ u8 *moby;
    /* 0x50 */ u8 unk_50[0x14];
    /* 0x64 */ s32 spawned;
} ShotEvent;

typedef struct {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ s32 unk_28;
} ShotEventPoolInitView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *ratchet;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ s32 kind;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ vu0_v4 unk_50;
} ShotTracerVars;

typedef struct {
    /* 0x00 */ s32 w[5];
} Skip;

typedef struct {
    /* 0x00 */ s32 w[6];
} Skip2;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} SmallCarrierClass;

typedef struct {
    /* 0x00 */ void (*unk_00)(void *);
} SmallCarrierInitIface;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ SmallCarrierClass *unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x13];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x24];
    /* 0x68 */ u8 *pvars;
    /* 0x6C */ u8 unk_6C[0x10];
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ u8 unk_7E[0x72];
    /* 0xF0 */ vu0_v4 rot;
} SmallCarrierInitMoby;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[2];
    /* 0x038 */ u8 unk_38;
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[3];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[4];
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
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xC4];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172;
    /* 0x173 */ u8 unk_173[0x1D];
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
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0xA];
    /* 0x24E */ u8 unk_24E;
    /* 0x24F */ u8 unk_24F;
    /* 0x250 */ u8 unk_250[0xB0];
    /* 0x300 */ f32 angle;
    /* 0x304 */ u8 unk_304[0xC];
    /* 0x310 */ vu0_v4 rot;
    /* 0x320 */ s32 map_path_index;
    /* 0x324 */ u8 unk_324[8];
    /* 0x32C */ s16 unk_32C;
    /* 0x32E */ s16 unk_32E;
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ f32 unk_334;
    /* 0x338 */ f32 unk_338;
} SmallCarrierInitVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x43];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x54];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ s16 state;
} SmallCarrierRider;

typedef struct {
    /* 0x000 */ u8 unk_00[0x324];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ s32 moby_group_index;
} SmallCarrierRiderLinks;

typedef struct {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ float unk_18;
    /* 0x1C */ char p1[4];
    /* 0x20 */ unsigned char unk_20;
    /* 0x21 */ char p2[0x47];
    /* 0x68 */ char *pvars;
    /* 0x6C */ char p3[0x29];
    /* 0x95 */ unsigned char unk_95;
} SmallCarrierUpdateView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x31];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x36];
    /* 0x68 */ u8 *pvars;
    /* 0x6C */ u8 unk_6C[0x29];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u16 unk_96;
} SmallCarrierUpdateVisualsView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x32];
    /* 0x066 */ s16 point_count;
    /* 0x068 */ u8 unk_68[0xBC];
    /* 0x124 */ u8 top[4];
    /* 0x128 */ u8 unk_128[0x38];
    /* 0x160 */ u8 hit_block[0xC0];
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ u8 unk_22C[8];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x9E];
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ u8 unk_2D8[0x40];
    /* 0x318 */ f32 rate;
    /* 0x31C */ u8 unk_31C[4];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ u8 unk_324[8];
    /* 0x32C */ s16 unk_32C;
    /* 0x32E */ u8 unk_32E[2];
    /* 0x330 */ f32 vel_x;
    /* 0x334 */ f32 unk_334;
    /* 0x338 */ f32 unk_338;
    /* 0x33C */ u8 unk_33C[0];
    /* 0x33C */ s16 h33C;
    /* 0x33E */ s16 unk_33E;
} SmallCarrierVars;

typedef struct {
    /* 0x00 */ f32 unk_00;
} SmallMissileDrawView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x10C];
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ u8 unk_110[0x24];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 unk_138[0x4];
    /* 0x13C */ f32 unk_13C;
} SniperRiflePad;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x14];
    /* 0x0014 */ void **vt;
    /* 0x0018 */ u8 unk_18[0x158];
    /* 0x0170 */ vu0_q unk_170;
    /* 0x0180 */ u8 unk_180[0xf0];
    /* 0x0270 */ vu0_v4 unk_270;
    /* 0x0280 */ u8 unk_280[0x130];
    /* 0x03B0 */ vu0_v4 unk_3B0;
    /* 0x03C0 */ u8 unk_3C0[0x20];
    /* 0x03E0 */ s32 unk_3E0;
    /* 0x03E4 */ u8 unk_3E4[0x90];
    /* 0x0474 */ s32 unk_474;
    /* 0x0478 */ u8 unk_478[0xC00];
    /* 0x1078 */ s32 unk_1078;
    /* 0x107C */ u8 unk_107C[0x1B0];
    /* 0x122C */ s32 unk_122C;
    /* 0x1230 */ u8 unk_1230[0x20];
    /* 0x1250 */ f32 unk_1250;
    /* 0x1254 */ u8 unk_1254[0x2C];
    /* 0x1280 */ u16 unk_1280;
    /* 0x1282 */ u8 unk_1282[0x3E];
    /* 0x12C0 */ f32 unk_12C0;
    /* 0x12C4 */ u8 unk_12C4[0x74];
    /* 0x1338 */ s32 unk_1338;
    /* 0x133C */ s32 unk_133C;
    /* 0x1340 */ u8 unk_1340[0x6A4];
    /* 0x19E4 */ u8 unk_19E4;
    /* 0x19E5 */ u8 unk_19E5;
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x20];
    /* 0x1A07 */ u8 unk_1A07;
    /* 0x1A08 */ u8 unk_1A08;
    /* 0x1A09 */ u8 unk_1A09[0x4];
    /* 0x1A0D */ u8 unk_1A0D;
    /* 0x1A0E */ u8 unk_1A0E[0x6];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x2B];
    /* 0x1A40 */ u8 unk_1A40[0xA30];
    /* 0x2470 */ s32 unk_2470;
    /* 0x2474 */ u8 unk_2474[0x55];
    /* 0x24C9 */ u8 player;
    /* 0x24CA */ u8 unk_24CA[0x34];
    /* 0x24FE */ u8 unk_24FE;
    /* 0x24FF */ u8 unk_24FF;
    /* 0x2500 */ u8 unk_2500;
    /* 0x2501 */ u8 unk_2501[0x33];
    /* 0x2534 */ SniperRiflePad *pad;
    /* 0x2538 */ u8 unk_2538[0xC];
    /* 0x2544 */ s32 unk_2544;
} SniperRifleHero;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 fov;
    /* 0x0C */ f32 fov2;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ s32 snd;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 counter;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x8];
    /* 0x3C */ SniperRifleHero *o;
    /* 0x40 */ vu0_v4 unk_40;
} SniperRifleVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x26];
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27[0x5];
    /* 0x2C */ u32 uid;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 y30;
    /* 0x38 */ f32 z30;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 y3C;
    /* 0x44 */ f32 z3C;
    /* 0x48 */ u8 unk_48[0x8];
} SniperShotEvent;

typedef struct {
    /* 0x00 */ vu0_q a;
    /* 0x10 */ vu0_v4 b;
} __attribute__((aligned(16))) SniperShotImpactView;

typedef struct {
    /* 0x00 */ vu0_v4 p[4];
    /* 0x40 */ s32 c[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long unk_78;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} SpriteQuad;

typedef struct {
    /* 0x00 */ s32 val;
} SuckCannonReelInView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} SweepIgnoreClasses;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 damage;
    /* 0x20 */ void *owner;
    /* 0x24 */ s32 full_push;
} ThranShotVars;

typedef union {
    vu0_q q;
    f32 velocity[4];
} TrailSparkVector;

typedef struct {
    /* 0x00 */ void (*unk_00)(u8 *);
    /* 0x04 */ void (*unk_04)(u8 *);
} TurretHandlerIface;

typedef struct {
    /* 0x00 */ vu0_v4 r[4];
} TurretJointMatrix;

typedef struct {
    /* 0x000 */ u8 pad[0x160];
    /* 0x160 */ f32 scale;
    /* 0x164 */ s32 zone;
    /* 0x168 */ f32 scale2;
    /* 0x16C */ s32 zone2;
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ u8 unk_178[0x8];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ s32 unk_184;
} TurretSightVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ struct Moby *(*object)(void *);
    /* 0x14 */ u8 pad14[0x20];
    /* 0x34 */ void (*set)(void *,s32,s32,s32,s32);
} TwinGunObjectVTable;

struct TwinGunPlayer {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ TwinGunObjectVTable *vtable;
    /* 0x0018 */ u8 unk_18[0x2F4];
    /* 0x030C */ s32 unk_30C;
    /* 0x0310 */ u8 unk_310[0xA0];
    /* 0x03B0 */ vu0_v4 direction;
    /* 0x03C0 */ u8 unk_3C0[0x64];
    /* 0x0424 */ s32 unk_424;
    /* 0x0428 */ u8 unk_428[0x48];
    /* 0x0470 */ s32 unk_470;
    /* 0x0474 */ u8 unk_474[0xDB8];
    /* 0x122C */ struct Moby *target;
    /* 0x1230 */ u8 unk_1230[0x10];
    /* 0x1240 */ vu0_v4 unk_1240;
    /* 0x1250 */ f32 unk_1250;
    /* 0x1254 */ u8 unk_1254[0x5C];
    /* 0x12B0 */ vu0_v4 unk_12B0;
    /* 0x12C0 */ u8 unk_12C0[0x50];
    /* 0x1310 */ s32 unk_1310;
    /* 0x1314 */ u8 unk_1314[0x24];
    /* 0x1338 */ s32 unk_1338;
    /* 0x133C */ s32 unk_133C;
    /* 0x1340 */ u8 unk_1340[0x6A4];
    /* 0x19E4 */ u8 key;
    /* 0x19E5 */ u8 unk_19E5[0x22];
    /* 0x1A07 */ u8 unk_1A07;
    /* 0x1A08 */ u8 unk_1A08;
    /* 0x1A09 */ u8 unk_1A09[0xB];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x2B];
    /* 0x1A40 */ u8 unk_1A40[0x10];
    /* 0x1A50 */ u8 unk_1A50[0xA79];
    /* 0x24C9 */ u8 unk_24C9;
    /* 0x24CA */ u8 unk_24CA[0x66];
    /* 0x2530 */ u8 *camera;
    /* 0x2534 */ void *sound;
};

typedef union {
    vu0_v4 v;
    u32 w[4];
    u8 b[16];
} TwinGunScratchBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x2C];
    /* 0x2C */ u32 target_id;
    /* 0x30 */ f32 point[3];
    /* 0x3C */ f32 normal[3];
    /* 0x48 */ u8 unk_48[8];
} TwinGunShotEvent;

typedef struct {
    /* 0x00 */ vu0_v4 origin[2];
    /* 0x20 */ vu0_v4 direction;
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ vu0_v4 target_pos;
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ s32 sound;
    /* 0x58 */ struct TwinGunPlayer *player;
    /* 0x5C */ u32 target_id;
    /* 0x60 */ s16 unk_60;
    /* 0x62 */ s16 unk_62;
    /* 0x64 */ s16 unk_64;
    /* 0x66 */ s16 unk_66;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 counter;
    /* 0x70 */ struct Moby *target;
} TwinGunVars;

typedef struct {
    /* 0x000 */ vu0_v4 velocity;
    /* 0x010 */ vu0_v4 directionA;
    /* 0x020 */ vu0_v4 directionB;
    /* 0x030 */ u8 pad30[4];
    /* 0x034 */ s32 timer;
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ u8 unk_3C[8];
    /* 0x044 */ f32 crossScale;
    /* 0x048 */ u8 unk_48[4];
    /* 0x04C */ f32 rotation;
    /* 0x050 */ u8 unk_50[4];
    /* 0x054 */ u8 *target;
    /* 0x058 */ u8 rate[0xC];
    /* 0x064 */ s32 sound;
    /* 0x068 */ f32 scale;
    /* 0x06C */ s32 entry;
    /* 0x070 */ u8 unk_70[0x10];
    /* 0x080 */ f32 intensity;
    /* 0x084 */ u8 unk_84[8];
    /* 0x08C */ void *effect;
    /* 0x090 */ f32 unk_90;
    /* 0x094 */ s32 counter;
    /* 0x098 */ u8 rate2[8];
    /* 0x0A0 */ vu0_v4 base[24];
    /* 0x220 */ vu0_v4 vectors[24];
    /* 0x3A0 */ f32 phase[24];
} UpdateState;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q pos;
    /* 0x30 */ struct Moby *moby;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ f32 length;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48[0x14];
    /* 0x5C */ f32 damage;
    /* 0x60 */ s32 unk_60;
} VehicleShotUpdateVars;

typedef struct {
    /* 0x00 */ void *a;
    /* 0x04 */ void *b;
    /* 0x08 */ void *cross;
    /* 0x0C */ f32 length;
    /* 0x10 */ f32 width;
    /* 0x14 */ f32 other;
    /* 0x18 */ f32 *f0;
    /* 0x1C */ f32 *f1;
    /* 0x20 */ f32 *f2;
    /* 0x24 */ f32 *f3;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 b2c;
} W16Draw;

typedef struct {
    /* 0x00 */ vu0_v4 from;
    /* 0x10 */ vu0_v4 to;
    /* 0x20 */ s32 state;
    /* 0x24 */ s32 time;
} W16Line;

typedef struct {
    /* 0x00 */ s32 fadein;
    /* 0x04 */ s32 fadeout;
    /* 0x08 */ f32 fade;
    /* 0x0C */ s32 a;
    /* 0x10 */ s32 b;
    /* 0x14 */ f32 width;
    /* 0x18 */ f32 widthScale;
    /* 0x1C */ f32 first;
    /* 0x20 */ f32 p0;
    /* 0x24 */ f32 p1;
    /* 0x28 */ f32 p2;
    /* 0x2C */ f32 p3;
    /* 0x30 */ f32 step;
    /* 0x34 */ s32 count;
    /* 0x38 */ u8 pad[8];
    /* 0x40 */ void *unk_40;
    /* 0x44 */ void *unk_44;
    /* 0x48 */ void *unk_48;
    /* 0x4C */ s32 texture;
} W16Params;

typedef struct {
    /* 0x00 */ f32 v[4];
} W16Vals;

typedef struct WeaponOverrideIntView {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 state;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[0x18];
    /* 0x20 */ struct WeaponOverrideIntView *event;
} WeaponOverrideIntView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ s8 state;
    /* 0x21 */ u8 unk_21[2];
    /* 0x23 */ u8 opacity;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 pad31;
    /* 0x32 */ s16 draw_dist;
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ u8 *pvar;
    /* 0x6C */ u8 unk_6C[0xC];
    /* 0x78 */ u32 colour;
} WeaponUpgradeFxDrawView;

typedef struct {
    /* 0x00 */ u8 pad;
    /* 0x01 */ u8 type;
    /* 0x02 */ u8 rest[0xEE];
} WeaponUpgradeRowType;

typedef struct {
    /* 0x00 */ u8 b[16];
} WheeledBossDamageData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x39];
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 unk_3A;
} BlastEffectBurstPvars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
} BombGamePlayerPadControlItem;

typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ f32 unk_2C;
} ChargeShotUpdateData;

typedef struct {
    /* 0x00 */ u8 unk_00[0xAA];
    /* 0xAA */ u16 unk_AA;
} EruptorBlastUpdateList;

typedef struct {
    /* 0x00 */ u8 unk_00[0xA];
    /* 0x0A */ u8 unk_0A;
} EruptorBlastUpdateUnk184;

typedef struct {
    /* 0x00 */ u8 unk_00[0xF8];
    /* 0xF8 */ f32 unk_F8;
} GunAimTargetHolostarData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} GunAimTargetHolostarPassedBlockersUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 *unk_10;
} GunAimTargetHolostarVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 oclass;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xC];
} HolostarShotDamage;

typedef struct {
    /* 0x000 */ u8 unk_00[0x6D0];
    /* 0x6D0 */ u8 *unk_6D0;
} HomingMissileUpdateVars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x138];
    /* 0x138 */ f32 unk_138;
} HomingMissileUpdateVarsUnk6D0;

typedef struct {
    /* 0x00 */ u8 unk_00[0xD4];
    /* 0xD4 */ u8 *unk_D4;
} HomingRocketBlastParticlesData;

typedef struct {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ u8 unk_20;
    /* 0x021 */ u8 unk_21[0x17];
    /* 0x038 */ u32 unk_38;
    /* 0x03C */ u8 unk_3C[0x24];
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 unk_61[0x7];
    /* 0x068 */ void *unk_68;
    /* 0x06C */ u8 unk_6C[0x4];
    /* 0x070 */ u8 unk_70[0x24];
    /* 0x094 */ u8 unk_94;
    /* 0x095 */ u8 unk_95[0x63];
    /* 0x0F8 */ f32 yaw;
    /* 0x0FC */ u8 unk_FC[0x34];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 unk_138[0x18];
    /* 0x150 */ u8 unk_150[0x80];
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ u8 unk_1D4[0x14C];
    /* 0x320 */ f32 unk_320;
    /* 0x324 */ u8 unk_324[0x7C];
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ u8 unk_3A4[0x9C];
    /* 0x440 */ vu0_v4 unk_440;
    /* 0x450 */ u8 unk_450[0x10];
    /* 0x460 */ s16 unk_460;
    /* 0x462 */ u8 unk_462[0xE];
    /* 0x470 */ u8 unk_470[0x18];
    /* 0x488 */ s32 unk_488;
    /* 0x48C */ u8 pad_48C[0x1C];
    /* 0x4A8 */ s32 unk_4A8;
    /* 0x4AC */ s32 unk_4AC;
    /* 0x4B0 */ s32 unk_4B0;
    /* 0x4B4 */ s32 unk_4B4;
    /* 0x4B8 */ s32 unk_4B8;
    /* 0x4BC */ f32 unk_4BC;
    /* 0x4C0 */ s32 unk_4C0;
    /* 0x4C4 */ s16 unk_4C4;
    /* 0x4C6 */ s16 unk_4C6;
    /* 0x4C8 */ f32 yaw2;
    /* 0x4CC */ f32 unk_4CC;
    /* 0x4D0 */ f32 unk_4D0;
    /* 0x4D4 */ u8 pad_4D4[0x9];
    /* 0x4DD */ u8 unk_4DD;
    /* 0x4DE */ u8 unk_4DE[0x22];
} LaserBotOverlayRec;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
} LaserEmitterModelUpdateVars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x13C];
    /* 0x13C */ s32 unk_13C;
} LaserL16BeamTraceLaserHitMobyUnk68;

typedef struct {
    /* 0x000 */ u8 unk_00[0x13C];
    /* 0x13C */ s32 unk_13C;
} LaserL22BeamTraceVars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x13C];
    /* 0x13C */ s32 cuboid;
} LaserRecordSettings;

typedef struct {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
} LavaL39GunUpdateData;

typedef struct {
    /* 0x000 */ u8 unk_00[0x514];
    /* 0x514 */ s32 unk_514;
    /* 0x518 */ u8 unk_518[0x18];
} LavaL39GunUpdateUnk60Entry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 *unk_40;
} MachineGunEnemyUpdateAreas;

typedef struct {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ s16 unk_32;
} MachineGunEnemyUpdateGroup;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MapPathTableData;

typedef struct {
    /* 0x00 */ vu0_v4 m[4];
    /* 0x40 */ u32 col[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} MegaturretFlashQuad;

typedef struct {
    /* 0x00 */ u8 unk_00[0x7E];
    /* 0x7E */ u16 unk_7E;
} MineLauncherUpdateMpData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x5C];
    /* 0x5C */ s32 unk_5C;
} MineSpawnHeldOtherUnk68;

typedef struct {
    /* 0x00 */ u8 unk_00[0x5C];
    /* 0x5C */ s32 unk_5C;
} MineSpawnHeldVictimUnk68;

typedef struct {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 unk_08;
} MineThrowPos;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
} MineThrownUpdateMpData;

typedef struct {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ u8 *unk_184;
} MpBlastEffectsData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 *owner;
} MpBlastEffectsVarsView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 *owner;
} MpDomeBlastEffectsVars;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2548];
    /* 0x2548 */ s32 unk_2548;
} MpHomingShotPlayerGlobalsUnk1C;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MpTrailProjectileVarsUnk1C;

typedef struct {
    /* 0x00 */ u8 unk_00[0xAA];
    /* 0xAA */ short unk_AA;
} ShootableBlastPropUpdateState;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2544];
    /* 0x2544 */ s32 unk_2544;
} ShotEventReplayData;

typedef struct {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ vu0_v4 target_velocity;
} ShotEventReplayDataView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x270];
    /* 0x270 */ vu0_v4 target_velocity;
} ShotEventReplayTarget;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ u8 unk_10[0x70];
} SoundSlotPositionEntry;

typedef struct {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ u8 *unk_184;
} SpawnFireBurstTextureTable;

typedef struct {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ f32 unk_38;
} TrailEmberProjectileVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} TrailedProjectileVarsMoby;

typedef struct {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ s32 unk_50;
} TurretDamageUpdateVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ u8 *ratchet;
} WeaponMuzzleBlastFxVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 frames_left;
} WeaponUpgradeFxDrawVars;

#endif
