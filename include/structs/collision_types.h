#ifndef STRUCTS_COLLISION_TYPES_H
#define STRUCTS_COLLISION_TYPES_H

/* Types that several collision files use. */

#include "common.h"
#include "structs/hero_types.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ int unk_00;
    /* 0x04 */ int unk_04;
} LevelPathHeader;

struct Moby;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
} AgentClassCollision;

typedef union {
    vu0_q q;
    f32 f[4];
} AgentProbeVector;

typedef union {
    vu0_q q;
    f32 f[4];
} AgentQuad;

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 unk_20;
} AgentSpawnView;

typedef struct {
    /* 0x00 */ short unk_00;
    /* 0x02 */ char unk_02[0x7E];
} Bank;

typedef struct {
    /* 0x00 */ s32 w[5];
} Blob20;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x40];
} CameraBlendLerpStateUs;

typedef struct {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x1B0];
    /* 0x1C0 */ vu0_v4 unk_1C0;
    /* 0x1D0 */ u8 unk_1D0[0x1B0];
    /* 0x380 */ u8 unk_380[0x40];
    /* 0x3C0 */ u8 unk_3C0[0xA0];
} CameraBlendViewUs;

typedef struct {
    /* 0x00 */ float unk_00;
    /* 0x04 */ float unk_04;
    /* 0x08 */ float unk_08;
    /* 0x0C */ int unk_0C;
    /* 0x10 */ float unk_10;
    /* 0x14 */ float unk_14;
    /* 0x18 */ float unk_18;
    /* 0x1C */ int heap;
} CameraInstance;

typedef struct {
    /* 0x00 */ f32 strength;
    /* 0x04 */ f32 value;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 duration;
} CameraShake;

typedef struct {
    /* 0x00 */ short unk_00;
    /* 0x02 */ short unk_02;
    /* 0x04 */ short unk_04;
    /* 0x06 */ short unk_06;
    /* 0x08 */ short unk_08;
    /* 0x0A */ char unk_0A[2];
    /* 0x0C */ int unk_0C;
    /* 0x10 */ int unk_10;
    /* 0x14 */ int unk_14;
    /* 0x18 */ int unk_18;
    /* 0x1C */ int unk_1C;
    /* 0x20 */ char pad20[0x10];
} ShapeGroupEntry;

typedef union {
    vu0_q q;
    float f[4];
    int i[4];
} CollisionLoadView;

typedef struct {
    /* 0x00 */ u8 b[0x80];
} CuboidMoverSoundSlot;

typedef struct {
    /* 0x00 */ int offset;
    /* 0x04 */ int size;
} DataBlockEntry;

typedef struct {
    /* 0x00 */ CollisionLoadView row[4];
} InstanceMatrix;

typedef struct {
    /* 0x00 */ char unk_00[8];
    /* 0x08 */ int heap;
    /* 0x0C */ char unk_0C[0x84];
} LevelSoundRecord;

typedef struct {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ char *data;
    /* 0x10 */ int unk_10;
    /* 0x14 */ int unk_14;
    /* 0x18 */ int unk_18;
    /* 0x1C */ char unk_1C[0x2C];
    /* 0x48 */ char *heap;
    /* 0x4C */ char *mark4C;
    /* 0x50 */ char *mark50;
    /* 0x54 */ char *mark54;
    /* 0x58 */ char *mark58;
    /* 0x5C */ char *mark5C;
    /* 0x60 */ char *mark60;
    /* 0x64 */ char *mark64;
} LoadCtx;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ CollisionLoadView pos;
    /* 0x20 */ unsigned char state;
    /* 0x21 */ unsigned char unk_21;
    /* 0x22 */ char unk_22[2];
    /* 0x24 */ char *pClass;
    /* 0x28 */ char unk_28[4];
    /* 0x2C */ float scale;
    /* 0x30 */ unsigned char unk_30;
    /* 0x31 */ char pad31;
    /* 0x32 */ unsigned short unk_32;
    /* 0x34 */ unsigned short unk_34;
    /* 0x36 */ unsigned short unk_36;
    /* 0x38 */ int unk_38;
    /* 0x3C */ char colour[0x27];
    /* 0x63 */ unsigned char unk_63;
    /* 0x64 */ int update;
    /* 0x68 */ int heap;
    /* 0x6C */ char unk_6C[0x12];
    /* 0x7E */ unsigned char unk_7E;
    /* 0x7F */ char unk_7F[0x2B];
    /* 0xAA */ short oClass;
    /* 0xAC */ char unk_AC[4];
    /* 0xB0 */ unsigned char unk_B0;
    /* 0xB1 */ unsigned char unk_B1;
    /* 0xB2 */ short uid;
    /* 0xB4 */ short bolts;
    /* 0xB6 */ short xp;
    /* 0xB8 */ char unk_B8[0x38];
    /* 0xF0 */ float rot[4];
} LoadedMoby;

typedef struct {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ unsigned char unk_0C;
    /* 0x0D */ char unk_0D[0x17];
    /* 0x24 */ float unk_24;
    /* 0x28 */ char unk_28[0x1C];
    /* 0x44 */ unsigned short unk_44;
} MobyClassHeader;

typedef struct {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ s32 half_width;
    /* 0x0C */ s32 half_height;
    /* 0x10 */ s32 left;
    /* 0x14 */ s32 top;
    /* 0x18 */ s32 right;
    /* 0x1C */ s32 bottom;
} PointInCuboidScreenExtent;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0xC];
} PointInCuboidView;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 x1;
    /* 0x08 */ s32 y0;
    /* 0x0C */ s32 y1;
} ScissorRect;

typedef struct {
    /* 0x000 */ u8 pad0[88];
    /* 0x058 */ s32 a[6];
    /* 0x070 */ s32 b[4];
    /* 0x080 */ s32 c[4];
    /* 0x090 */ u8 unk_90[224];
    /* 0x170 */ u8 links[16];
} TransportParticleVars;

typedef struct {
    /* 0x000 */ u8 pad0[258];
    /* 0x102 */ u8 active;
    /* 0x103 */ u8 unk_103[0x5];
    /* 0x108 */ s32 group;
} TransportSquadOwnerVars;

typedef struct {
    /* 0x000 */ u8 pad[0x54];
    /* 0x054 */ struct Moby *unk_54;
    /* 0x058 */ u8 unk_58[0xA8];
    /* 0x100 */ u8 unk_100;
} TransportWalkVars;

typedef struct {
    /* 0x000 */ u8 unk_00[0xA0];
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[8];
    /* 0x0B0 */ f32 unk_B0;
    /* 0x0B4 */ u8 unk_B4[0xEC];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ u8 unk_1A8[0x68];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ f32 unk_214;
    /* 0x218 */ f32 unk_218;
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ u8 unk_220[8];
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ u8 unk_230[8];
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 unk_250[0x18];
    /* 0x268 */ s32 unk_268;
} ViewConstantsBlock;

typedef struct {
    /* 0x00 */ GatlingVec4 v;
    /* 0x10 */ u8 *moby;
    /* 0x14 */ s32 pad14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[20];
} WhipDamageRecord;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} BodyRecordUnk24;

typedef struct {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ f32 alpha;
    /* 0x08 */ s32 charge_frames;
    /* 0x0C */ s32 triggered;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 sound_slot;
    /* 0x18 */ s32 charge_time;
} CuboidFieldInitVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x86];
    /* 0x86 */ s16 unk_86;
} GalacticRangerShotVarsRgb;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0x2];
} HudPalettePageEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ f32 scale;
    /* 0x20 */ u8 unk_20[0x20];
} ShrubInstanceEntry;

/* What the last line or sphere test hit. The symbol starts at 0x18 of the collision result. */
typedef struct LineHit {
    /* 0x00 */ struct Moby *moby; /* 0 when it hit the level itself */
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 point[4];
} LineHit;

#endif
