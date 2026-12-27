#ifndef STRUCTS_PARTICLES_TYPES_H
#define STRUCTS_PARTICLES_TYPES_H

/* Types that several particles files use. */

#include "common.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 *anchor;
    /* 0x14 */ u8 *next;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 collision;
    /* 0x1E */ s16 flags;
} ChainLinkVars;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 unk_0C;
} DestructiblePartVars;

typedef struct {
    /* 0x00 */ f32 f[4];
} DropGravityTable;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u8 unk_1A[2];
    /* 0x1C */ s32 unk_1C;
} Motion;

typedef struct {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 pad9;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 size;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ Motion e;
} FadingSmokeParticle;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u8 *unk_10;
} KorosVentJetEmitKorosParticleTextureLists;

typedef struct {
    /* 0x00 */ u8 b[8];
} PartDebrisRange;

typedef union {
    vu0_q q;
    f32 f[4];
} RisingSmokeVec;

typedef struct {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 skip_moby;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
} SmokeCollQuery;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ s32 color2;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_q unk_30;
} SpawnStreakParticleStreakParticle;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} StreakEmitShape;

typedef struct {
    /* 0x00 */ vu0_q v;
    /* 0x10 */ s32 skip_moby;
    /* 0x14 */ s32 w34;
    /* 0x18 */ s32 w38;
    /* 0x1C */ f32 f3C;
    /* 0x20 */ s32 w40;
} WispHitInfo;

typedef struct {
    /* 0x00 */ f32 unk_00;
} ParticleUpdateFireSmokeVelocityDataView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x120];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 unk_124[0x4];
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ u8 unk_12C[0x54];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[0x4];
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ u8 unk_18C[0x48];
    /* 0x1D4 */ f32 unk_1D4;
    /* 0x1D8 */ u8 unk_1D8[0x2C];
    /* 0x204 */ f32 unk_204;
} SpawnStreakParticleShape;

/* A row of the effect texture table. */
typedef struct StreakTexture {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 texture;
} StreakTexture;

#endif
