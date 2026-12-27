#ifndef STRUCTS_EFFECTS_TYPES_H
#define STRUCTS_EFFECTS_TYPES_H

/* Types that several effects files use. */

#include "common.h"
#include "vu0.h"
#include "structs/vector.h"

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} BigBlastCameraShake;

typedef struct {
    /* 0x00 */ s32 v[2];
} CometSparkKinds;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 offset;
} Info;

typedef struct {
    /* 0x00 */ f32 v[4];
} __attribute__((aligned(16))) Vec4;

typedef struct {
    /* 0x00 */ Vec4 m[4];
} Mtx4;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 (*get)(void *);
} OrbTrailOwnerVTable;

typedef struct {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ OrbTrailOwnerVTable *vt;
    /* 0x018 */ u8 unk_18[0x238];
    /* 0x250 */ vu0_v4 dir;
} OrbTrailOwner;

struct Moby;

typedef struct {
    /* 0x00 */ u8 pad[0x4];
    /* 0x04 */ u8 *unk_04;
    /* 0x08 */ u8 unk_08[0x94];
    /* 0x9C */ s32 owner;
    /* 0xA0 */ u8 tail[0x10];
} AcidArcOwnerView;

typedef struct {
    /* 0x00 */ vu0_q axis[2];
    /* 0x20 */ u8 pad[0x78];
    /* 0x98 */ s32 release;
    /* 0x9C */ u8 *owner;
    /* 0xA0 */ s32 age;
    /* 0xA4 */ s32 life;
    /* 0xA8 */ s32 done;
    /* 0xAC */ s32 unused;
} AcidArcSlotView;

typedef struct {
    /* 0x00 */ u8 pad0[16];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[15];
    /* 0x30 */ u8 alpha;
    /* 0x31 */ u8 pad31;
    /* 0x32 */ s16 flags;
    /* 0x34 */ u8 unk_34[0x34];
    /* 0x68 */ u8 *vars;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ vu0_v4 c0;
    /* 0xD0 */ vu0_v4 d0;
    /* 0xE0 */ vu0_v4 e0;
} AcidCloud;

typedef struct {
    /* 0x00 */ vu0_q vec;
    /* 0x10 */ u8 rest[0x20];
} AcidDamageRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} ArenaTrailEnemyLookTarget;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 health_after;
    /* 0x034 */ s16 damage;
    /* 0x036 */ u8 unk_36[0x8];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 pad3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x1A];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 pad5F;
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 unk_61[0xF];
    /* 0x070 */ u8 unk_70[0xC0];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 unk_138[0x8];
    /* 0x140 */ ArenaTrailEnemyLookTarget *unk_140;
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ u8 unk_146[0x42];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x9C];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x14];
    /* 0x240 */ s32 controller;
    /* 0x244 */ u8 unk_244[0x1C];
    /* 0x260 */ u8 layer[0x48];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 unk_2AC[0x1C];
    /* 0x2C8 */ f32 angle;
    /* 0x2CC */ u8 unk_2CC[0x14];
    /* 0x2E0 */ u8 layer2[0x64];
    /* 0x344 */ f32 unk_344;
    /* 0x348 */ u8 unk_348[0x18];
    /* 0x360 */ u8 layer3[0x64];
    /* 0x3C4 */ f32 angle2;
    /* 0x3C8 */ f32 angle3;
    /* 0x3CC */ u8 unk_3CC[0x14];
    /* 0x3E0 */ u8 node[0x18C];
    /* 0x56C */ f32 unk_56C;
} ArenaTrailEnemyCommonArenaTrailEnemyVars;

typedef union {
    vu0_q q;
    f32 f[4];
} ArenaTrailEnemyPoint;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ ArenaTrailEnemyPoint radius;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x10];
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u8 unk_32[0x36];
    /* 0x68 */ ArenaTrailEnemyCommonArenaTrailEnemyVars *pvars;
    /* 0x6C */ u8 unk_6C[0x3];
    /* 0x6F */ u8 shadow_range;
    /* 0x70 */ u8 unk_70[0x88];
    /* 0xF8 */ f32 angle;
} ArenaTrailEnemyMoby;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_q position;
    /* 0x20 */ u8 pad20[0x12];
    /* 0x32 */ s16 draw_dist;
} GlowParticleMoby;

typedef struct {
    GlowParticleMoby *b;
    s32 joint;
    f32 unk_08;
    u8 unk_0C, spin_speed, unk_0E, unk_0F;
    union {
        vu0_q q;
        f32 f[4];
    } unk_10;
} SpawnAttachedGlowParticleView;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 lifetime;
    /* 0x0C */ f32 size;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ SpawnAttachedGlowParticleView attach;
} AttachedGlowParticle;

typedef struct {
    /* 0x00 */ vu0_v4 start;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ vu0_v4 vel;
    /* 0x30 */ u8 *obj;
    /* 0x34 */ s32 *local;
    /* 0x38 */ s32 mode;
    /* 0x3C */ f32 f3c;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 w4c;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ s32 unk_58;
} BlobSweep;

typedef struct {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ u8 *owner;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 active;
    /* 0x19 */ u8 kind;
    /* 0x1A */ u16 class_id;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 enabled;
} BoltDamage;

typedef struct {
    /* 0x000 */ u8 pad[0x184];
    /* 0x184 */ u8 *unk_184;
} BoltHitTextureView;

typedef struct {
    /* 0x00 */ vu0_v4 initial;
    /* 0x10 */ vu0_v4 starting;
    /* 0x20 */ vu0_v4 direction;
    /* 0x30 */ vu0_v4 previous;
    /* 0x40 */ vu0_v4 axis;
    /* 0x50 */ BoltDamage query;
    /* 0x80 */ vu0_v4 temporary;
} BoltScratch;

typedef struct {
    /* 0x000 */ u8 pad0[0x64];
    /* 0x064 */ u8 *first;
    /* 0x068 */ u8 unk_68[0x138];
    /* 0x1A0 */ u8 *second;
} BoltTextureView;

typedef struct {
    /* 0x00 */ u8 pad[0x6c];
    /* 0x6C */ f32 damage;
} BoltWeaponStats;

typedef struct {
    /* 0x00 */ int values[6];
} BurstPalette;

typedef struct {
    /* 0x00 */ float f[4];
} __attribute__((aligned(16))) BurstVector;

typedef struct {
    /* 0x00 */ vu0_q start;
    /* 0x10 */ vu0_q end;
    /* 0x20 */ vu0_q velocity;
    /* 0x30 */ u8 *hit;
    /* 0x34 */ s32 *options;
    /* 0x38 */ s32 mode;
    /* 0x3C */ f32 radius;
    /* 0x40 */ f32 factor0;
    /* 0x44 */ f32 factor1;
    /* 0x48 */ s32 flags;
    /* 0x4C */ s32 unknown;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad5C[4];
} CollSweepMove;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void (*unk_24)(s32, s32);
    /* 0x28 */ u8 unk_28[0x1C];
    /* 0x44 */ void (*unk_44)(s32);
} CutsceneTriggerClassCallbacks;

typedef struct {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 cuboid_index2;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ s8 unk_09;
    /* 0x0A */ u8 ba;
    /* 0x0B */ s8 cb;
    /* 0x0C */ s8 cc;
    /* 0x0D */ u8 bd;
    /* 0x0E */ u8 pe;
    /* 0x0F */ u8 bf;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ s32 unk_20[4];
    /* 0x30 */ s32 moby_index;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s8 message_index;
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 b3a;
    /* 0x3B */ u8 b3b;
} CutsceneTriggerVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[3];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x2E];
    /* 0x64 */ void (*unk_64)(u8 *);
} CutsceneTriggerWokenMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} DebrisClassView;

typedef struct {
    /* 0x00 */ f32 v[4];
} DebrisInitView;

typedef struct {
    /* 0x00 */ u32 c[4];
} DebrisSmokeShades;

typedef struct {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} DebrisSourceColor;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
} DebrisSpawnParams;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
} DebrisThrowTowardsCameraView;

typedef struct {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 pitch;
    /* 0x14 */ f32 yaw;
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 duration;
    /* 0x1C */ s16 scale;
    /* 0x1E */ s16 alpha;
    /* 0x20 */ s32 colors[4];
    /* 0x30 */ s32 kind;
    /* 0x34 */ s32 collide;
    /* 0x38 */ s32 texture;
    /* 0x3C */ s16 a;
    /* 0x3E */ s16 b;
} DebrisUpdateDebrisPieceVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x26];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 unk_28[0x48];
    /* 0x70 */ vu0_q unk_70;
} DebrisUpdateView;

typedef struct {
    /* 0x00 */ u8 p[0x10];
    /* 0x10 */ void *collision;
} DestructibleClass;

typedef struct {
    /* 0x00 */ u8 p[0x2C];
    /* 0x2C */ f32 damage;
} DestructibleHit;

typedef struct {
    /* 0x00 */ s32 index;
    /* 0x04 */ s32 other;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 health;
    /* 0x14 */ f32 max;
    /* 0x18 */ s32 delay;
    /* 0x1C */ s32 ownArg;
    /* 0x20 */ s32 otherArg;
} DestructibleUpdateDestructibleVars;

typedef struct {
    /* 0x00 */ f32 v[8];
} __attribute__((aligned(16))) DestructibleUpdateView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ f32 unk_24;
    /* 0x028 */ u8 unk_28[0x24];
    /* 0x04C */ f32 unk_4C;
    /* 0x050 */ u8 unk_50[0xC20];
    /* 0xC70 */ f32 unk_C70[12][4];
    /* 0xD30 */ f32 unk_D30[12];
    /* 0xD60 */ f32 unk_D60;
} EnergyOrbGlowDrawEnergyOrbGlowVars;

typedef struct {
    /* 0x00 */ s32 v[6];
} ExplosionColourTable;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[0x14];
} ExplosionDamageEvent;

typedef struct {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
} ExplosionDamageRecord;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
} ExplosionEmitterStatus;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 pad6;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 scale;
    /* 0x18 */ s32 distort;
    /* 0x1C */ s32 screen_flash;
    /* 0x20 */ s32 flame_count;
    /* 0x24 */ s32 orange_count;
    /* 0x28 */ s32 red_count;
    /* 0x2C */ s32 smoke_count;
    /* 0x30 */ s32 spark_count;
    /* 0x34 */ s32 dome;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ void *parent;
} ExplosionL04SpawnExplosionVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ vu0_v4 unk_20;
} ExplosionLightTemplate;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
} ExplosionMpSmokeState;

typedef struct {
    /* 0x00 */ u8 pad0[9];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ ExplosionMpSmokeState sub;
} ExplosionMpSmokeParticle;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 timer;
} ExplosionOwnerVars;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 ground_burst;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 dome;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 smoke_count;
    /* 0x30 */ s16 debris_count;
    /* 0x32 */ s16 glare_count;
    /* 0x34 */ u8 unk_34[2];
    /* 0x36 */ s16 burst_variant;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s16 spark_ring;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ s32 flame_color;
    /* 0x44 */ s32 flame_color2;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 smoke_color;
    /* 0x5C */ s32 dome_color;
    /* 0x60 */ s32 burst_color;
    /* 0x64 */ s32 damage_flags;
    /* 0x68 */ f32 damage_radius;
    /* 0x6C */ f32 damage;
} ExplosionPvars;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ vu0_v4 pos;
    /* 0x30 */ u8 pad30[0x28];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad5C[0x24];
} ExplosionSoundSlot;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} ExplosionSpawnMpCamera;

typedef struct {
    /* 0x00 */ f32 m[16];
    /* 0x40 */ u32 unk_40[4];
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ unsigned long unk_70;
    /* 0x78 */ unsigned long tex0;
    /* 0x80 */ unsigned long unk_80;
    /* 0x88 */ unsigned long unk_88;
} ExplosionSpriteQuad;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ s32 c[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long unk_78;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} FxBillboardQuad;

typedef struct {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ u8 *moby;
} FxJaggedBeamView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x33];
    /* 0x33 */ u8 unk_33;
} FxQuadSetupTieTextureEntry;

typedef struct {
    /* 0x000 */ u8 pad[0x80];
    /* 0x080 */ f32 unk_80[4];
    /* 0x090 */ u8 unk_90[0x3D0];
} FxViewBasis;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad14[0xC];
} GlowEmitterSettings;

typedef struct {
    /* 0x00 */ f32 verts[4][4];
    /* 0x40 */ u32 color[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ unsigned long unk_70;
    /* 0x78 */ unsigned long tex;
    /* 0x80 */ unsigned long reg80;
    /* 0x88 */ unsigned long prim;
} GlowQuad;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ u8 pad20[16];
} __attribute__((aligned(16))) GlowShotUpdateView;

typedef struct {
    /* 0x00 */ vu0_q velocity;
    /* 0x10 */ f32 spin_x;
    /* 0x14 */ f32 spin_y;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ void *owner;
    /* 0x34 */ s32 curve;
} WeaponStatsRow;

typedef struct {
    /* 0x00 */ f32 f[4];
} __attribute__((aligned(16))) InfectoBurstStartFxView;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
} __attribute__((aligned(16))) Inner;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 pos[0x28];
    /* 0x38 */ s32 count;
    /* 0x3C */ DebrisSourceColor *cols;
} LaserBoltImpactVars;

typedef struct {
    /* 0x00 */ f32 world_size;
    /* 0x04 */ f32 world_size2;
} MaterializeFloatRange;

typedef struct {
    /* 0x00 */ s32 lo;
    /* 0x04 */ s32 hi;
} MaterializeIntRange;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 radius;
    /* 0x10 */ f32 x2;
    /* 0x14 */ f32 y2;
    /* 0x18 */ f32 z2;
    /* 0x1C */ f32 kind;
} MaterializeShapeBound;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 size;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 burst_count_a;
    /* 0x24 */ s32 burst_count_b;
    /* 0x28 */ s32 burst_count_c;
    /* 0x2C */ s32 smoke_count;
    /* 0x30 */ s32 glare_count;
    /* 0x34 */ s32 with_dome;
} MiniExplosionSpawnVars;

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
    /* 0x38 */ s32 unk_38;
} MiniExplosionVars;

typedef struct {
    /* 0x000 */ f32 x;
    /* 0x004 */ f32 y;
    /* 0x008 */ f32 z;
    /* 0x00C */ f32 w;
    /* 0x010 */ u8 pad[0x450];
} MissileCameraView;

typedef struct {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ struct Moby *moby;
    /* 0x14 */ u32 flags;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 unk_20;
} MissileDamage;

typedef struct {
    /* 0x00 */ f32 aim[3];
    /* 0x0C */ void *owner;
    /* 0x10 */ void *target;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ f32 speed;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 timer;
    /* 0x26 */ u8 armed;
    /* 0x27 */ u8 frames;
    /* 0x28 */ f32 angle;
    /* 0x2C */ s32 trail;
    /* 0x30 */ vu0_v4 dir;
    /* 0x40 */ u8 pad40[0x10];
    /* 0x50 */ s32 sound;
} MissileSpawnVars;

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ s32 owner;
    /* 0x10 */ u8 *moby;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ f32 speed;
    /* 0x1C */ u8 unk_1C[8];
    /* 0x24 */ s16 timer;
    /* 0x26 */ u8 armed;
    /* 0x27 */ u8 frames;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 trail;
    /* 0x30 */ vu0_v4 dir;
    /* 0x40 */ u8 pad40[0x10];
    /* 0x50 */ s32 sound;
} MissileVars;

typedef union {
    vu0_q q;
    f32 f[4];
} N90MuzzleFlamesSpawnView;

typedef struct {
    /* 0x00 */ u8 pad[0x47];
    /* 0x47 */ u8 flag;
    /* 0x48 */ s16 time[4];
    /* 0x50 */ f32 angle[4];
} NanotechGlowVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ s16 timer[4];
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ f32 angle[4];
} OrbTrailFlares;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s16 ticks;
    /* 0x1E */ s16 ticks2;
} OrbTrailParticleLife;

typedef struct {
    /* 0x00 */ u8 pad0[0xA];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ Inner particle_vars;
} __attribute__((aligned(16))) Part;

typedef struct {
    /* 0x000 */ vu0_q dir;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ s32 curve;
    /* 0x020 */ u8 unk_20[4];
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ u8 unk_28[4];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x110];
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
} QuantumWaveVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[2];
    /* 0x23 */ u8 opacity;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ QuantumWaveVars *pvar;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ u8 unk_C0[0x10];
    /* 0xD0 */ u8 unk_D0[0x20];
    /* 0xF0 */ f32 unk_F0;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 angle;
} QuantumWaveMoby;

typedef union {
    vu0_q q;
    f32 f[4];
} RailOffset;

typedef struct {
    /* 0x00 */ char pad0[0x20];
    /* 0x20 */ unsigned char b32;
} RibbonGlowDrawView;

typedef union {
    vu0_q q;
    f32 f[4];
} RibbonVector;

typedef struct {
    /* 0x00 */ RibbonVector pos[4];
    /* 0x40 */ u32 color[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ u8 tail[0x20];
} RibbonPoly;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ u32 c[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long unk_78;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
} RibbonTrailQuadMp;

typedef struct {
    /* 0x00 */ f32 a;
    /* 0x04 */ f32 b;
} RingStripUv;

typedef struct {
    /* 0x00 */ u8 pad[0xB0];
} SceneSparkTimelineView;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 *owner;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ f32 off[3];
} ShieldSparkleFollow;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u32 color;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 size;
    /* 0x10 */ f32 pos[4];
    /* 0x20 */ ShieldSparkleFollow hit_pos;
} ShieldSparkle;

typedef struct {
    /* 0x00 */ u8 a;
    /* 0x01 */ u8 b;
    /* 0x02 */ u8 unk_02[0x6A];
    /* 0x6C */ f32 damage;
} ShieldWeaponDamageRow;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ u8 *source;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 sub;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 one;
} ShieldZapHit;

typedef struct {
    /* 0x00 */ vu0_q position;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 active;
    /* 0x1A */ u16 class_id;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 enabled;
    /* 0x24 */ u8 unk_24[12];
} ShockHit;

typedef struct {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ u8 *unk_10;
    /* 0x014 */ u8 pad14[0x15C];
    /* 0x170 */ u8 *unk_170;
} SmokeBurstTextureLists;

typedef struct {
    /* 0x00 */ s16 life;
    /* 0x02 */ s16 pad;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 rgba;
    /* 0x18 */ u32 end_rgba;
    /* 0x1C */ u32 unk_1C;
} SmokePuffParams;

typedef struct {
    /* 0x00 */ f32 v[4];
} __attribute__((aligned(16))) SpawnExplosionEffectsView;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 hero_glow;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 angle;
    /* 0x18 */ f32 angle2;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
} TeleportRingVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ TeleportRingVars *s;
    /* 0x6C */ u8 unk_6C[0x74];
    /* 0xE0 */ vu0_q unk_E0;
} TeleportPadMoby;

typedef struct {
    /* 0x00 */ u8 unk_00[0xF];
    /* 0x0F */ u8 cnt;
    /* 0x10 */ u8 q[0xC];
    /* 0x1C */ FxQuadSetupTieTextureEntry *ent;
} TieClassTextures;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u16 empty;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[7];
    /* 0x1F */ u8 unk_1F;
} TieDrawRecord;

typedef struct {
    /* 0x00 */ s16 a;
    /* 0x02 */ s16 b;
} TieTextureVram;

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ f32 unk_24;
} TracerDebrisClass;

typedef struct {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 z;
    /* 0x0C */ s32 w;
} TracerDebrisTints;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ s32 col[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ u8 unk_70[0x20];
} TrailQuad;

typedef struct {
    /* 0x00 */ f32 dir[4];
    /* 0x10 */ f32 rnd[4];
} __attribute__((aligned(16))) Vecs;

typedef union {
    vu0_q q;
    f32 f[4];
} ViewTestPoint;

typedef struct {
    /* 0x00 */ u8 pad[0x6C];
    /* 0x6C */ f32 gun;
    /* 0x70 */ u8 rest[0x80];
} WeaponTableRow;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ u8 *table;
} WeaponUpgradeFxUpdateParticleTypeTextures;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_q unk_20;
} CollHitPointL01Data;

typedef struct {
    /* 0x00 */ u8 unk_00[0x5C];
    /* 0x5C */ u8 *unk_5C;
} Deployable10a9TrailMpData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 radius;
    /* 0x14 */ s32 timer;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 flash_alpha;
    /* 0x28 */ s32 slot;
} ExplosionEffectUpdateExplosionVars;

typedef struct {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ u8 *unk_170;
} ExplosionEffectUpdateMpData;

typedef struct {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ u8 *unk_184;
} ExplosionL01BurstSpawnTextures;

typedef struct {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ u8 *unk_184;
} ExplosionL05BurstSpawnTextureTable;

typedef struct {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ u8 *unk_184;
} ExplosionL07BurstSpawnTextures;

typedef struct {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ u8 *unk_184;
} ExplosionL09BurstSpawnTable;

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ s32 c[4];
    /* 0x50 */ Vec2f uv[4];
    /* 0x70 */ long g0;
    /* 0x78 */ long texture;
    /* 0x80 */ long g2;
    /* 0x88 */ long alpha_reg;
} GreenOrbBoltQuad;

typedef struct {
    /* 0x00 */ u8 unk_00[0xD4];
    /* 0xD4 */ u8 *unk_D4;
} MaterializeFxSparkleMobyParticleTextures;

typedef struct {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ u8 *unk_170;
} ParticleTypeTexturesData;

typedef struct {
    /* 0x00 */ u8 unk_00[0xA];
    /* 0x0A */ s16 unk_0A;
} SmokeRingSpawnParticle;

#endif
