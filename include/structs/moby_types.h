#ifndef STRUCTS_MOBY_TYPES_H
#define STRUCTS_MOBY_TYPES_H

/* Types that several moby files use. */

#include "common.h"
#include "vu0.h"
#include "structs/vector.h"

struct Moby;

typedef struct {
    /* 0x00 */ u8 p[0x24];
} ClassUpdateDataRecord;

typedef struct {
    /* 0x00 */ u8 pad[6];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[5];
    /* 0x0C */ u8 sequence_slot;
    /* 0x0D */ u8 unk_0D[0x3B];
    /* 0x48 */ void *unk_48[1];
} CutsceneActorClass;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ f32 unk_10;
} FlameDamageRecord;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} FlameVolume;

typedef struct {
    /* 0x00 */ f32 m[12];
    /* 0x30 */ Vec4f v;
} JointMatrix;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ f32 *unk_1C;
} KnockbackMobyData;

typedef struct {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08[9];
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 speed;
    /* 0x20 */ f32 up_speed;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 unk_3A[0x12];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 unk_58[8];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 angle;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s8 unk_6C;
    /* 0x6D */ s8 unk_6D;
    /* 0x6E */ s8 unk_6E;
    /* 0x6F */ s8 unk_6F;
    /* 0x70 */ u8 unk_70[2];
    /* 0x72 */ s8 unk_72;
    /* 0x73 */ s8 unk_73;
    /* 0x74 */ u8 unk_74[2];
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 start_key;
    /* 0x79 */ u8 start_key2;
    /* 0x7A */ u8 start_key3;
    /* 0x7B */ u8 unk_7B[5];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
} KnockbackState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 n;
    /* 0x11 */ u8 unk_11;
} MobyAnimSeq;

typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ MobyAnimSeq *e[1];
} MobyAnimClass;

typedef struct {
    /* 0x00 */ u8 c[0xC];
    /* 0x0C */ s32 unk_0C;
} MobyMeshEntry;

typedef struct {
    /* 0x00 */ u8 pad[0x40];
} MobySpaceMatrix;

typedef struct {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ f32 unk_30[3];
    /* 0x3C */ f32 unk_3C[3];
    /* 0x48 */ f32 unk_48[3];
    /* 0x54 */ f32 unk_54[3];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78[3];
    /* 0x84 */ f32 unk_84[3];
    /* 0x90 */ f32 unk_90[3];
    /* 0x9C */ f32 unk_9C[3];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
} MobySway;

typedef struct {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 rotation;
    /* 0x30 */ u8 unk_30[0x18];
    /* 0x48 */ f32 unk_48[3];
    /* 0x54 */ f32 unk_54[3];
    /* 0x60 */ f32 unk_60[3];
    /* 0x6C */ f32 unk_6C[3];
    /* 0x78 */ f32 unk_78[3];
    /* 0x84 */ f32 unk_84[3];
    /* 0x90 */ f32 unk_90[3];
    /* 0x9C */ f32 unk_9C[3];
} MobyWobbleInitState;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A4];
    /* 0x1A4 */ s32 pressed;
    /* 0x1A8 */ u8 unk_1A8[0x2C];
    /* 0x1D4 */ s32 hands_off_stick;
} MorphedPlayerPad;

typedef struct {
    /* 0x000 */ s32 flags;
    /* 0x004 */ u8 unk_04[0x2D4];
    /* 0x2D8 */ u32 *unk_2D8;
    /* 0x2DC */ u8 unk_2DC[0x34];
    /* 0x310 */ f32 unk_310;
} MoveCollideGuber;

typedef struct {
    /* 0x00 */ vu0_q r[4];
} MovingCollisionMatrix;

typedef struct {
    /* 0x00 */ u8 pad[0x48];
    /* 0x48 */ void *a[1];
} ReactionModelUs;

typedef struct {
    /* 0x000 */ u8 pad0[0x240];
    /* 0x240 */ struct Moby *moby;
    /* 0x244 */ u8 unk_244[0x10];
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 unk_258[0x23];
    /* 0x27B */ u8 unk_27B;
} S2530;

typedef struct {
    /* 0x00 */ f32 v[3];
} WobbleAxisValues;

struct MobyJointLayer;
struct MorphedPlayerAttackerGuber;
struct WreckSourceClass;

typedef struct {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 t;
} AnimSoundTrigger;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 k;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 n;
    /* 0x13 */ u8 unk_13[9];
    /* 0x1C */ AnimSoundTrigger e[1];
} AnimSoundSequence;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u8 cnt;
    /* 0x0D */ u8 unk_0D[0x3B];
    /* 0x48 */ AnimSoundSequence *y[1];
} AnimSoundClass;

typedef struct {
    /* 0x00 */ u8 pad[0x64];
    /* 0x64 */ s32 unk_64;
} BurstDrop;

typedef struct {
    /* 0x000 */ u8 pad[0x158];
    /* 0x158 */ f32 yaw;
} CameraYawView;

typedef struct {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ s32 a;
    /* 0x3C */ s32 b;
} CheckpointHeroRecord;

typedef struct {
    /* 0x00 */ void (*unk_00)(u8 *);
    /* 0x04 */ void (*unk_04)(u8 *);
} Class19E1Interface;

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ CutsceneActorClass *pclass;
    /* 0x28 */ u8 unk_28[0xA];
    /* 0x32 */ s16 draw_dist;
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ long light;
    /* 0x40 */ u8 pad40[2];
    /* 0x42 */ u8 sequence_slot;
    /* 0x43 */ u8 sequence_slot2;
    /* 0x44 */ u8 unk_44[0x1E];
    /* 0x62 */ u8 lod_dist;
    /* 0x63 */ u8 metal_dist;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ u8 *key_positions;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ s16 oclass;
} CutsceneSpawnMoby;

typedef struct {
    /* 0x000 */ u8 unk_00[0x47C];
    /* 0x47C */ void *unk_47C;
    /* 0x480 */ u8 unk_480[0x14];
    /* 0x494 */ s32 unk_494;
    /* 0x498 */ s32 unk_498;
    /* 0x49C */ s32 unk_49C;
    /* 0x4A0 */ u8 unk_4A0[0x88];
    /* 0x528 */ f32 unk_528;
} StartBumpReactionView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ StartBumpReactionView *pvars;
    /* 0x6C */ u8 unk_6C[0x29];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u16 unk_96;
} EnterStateIfFlaggedView;

typedef struct {
    /* 0x00 */ vu0_q v[2];
} ExhaustNozzleOffsets;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16[6];
    /* 0x1C */ void *unk_1C;
} ExhaustParticleMotion;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} ExplodingBreakableClass;

typedef struct {
    /* 0x00 */ s32 id0;
    /* 0x04 */ s32 id1;
    /* 0x08 */ s32 flags;
    /* 0x0C */ s16 level;
    /* 0x0E */ s16 active;
    /* 0x10 */ f32 angles[3];
    /* 0x1C */ s32 mode;
    /* 0x20 */ f32 firstAngle;
    /* 0x24 */ f32 firstVelocity;
    /* 0x28 */ f32 secondAngle;
    /* 0x2C */ f32 secondVelocity;
    /* 0x30 */ f32 firstSpeed;
    /* 0x34 */ f32 firstStep;
    /* 0x38 */ f32 secondSpeed;
    /* 0x3C */ f32 secondStep;
    /* 0x40 */ u8 entries[0x4A];
    /* 0x8A */ u8 present;
    /* 0x8B */ u8 unk_8B[2];
    /* 0x8D */ u8 update;
} FloatingAttachmentVars;

typedef struct {
    /* 0x00 */ vu0_q v;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angle2;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
} FlutterSpawnVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 z;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x0B];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ FlutterSpawnVars *unk_68;
    /* 0x6C */ u8 unk_6C[0x50];
    /* 0xBC */ u8 unk_BC;
    /* 0xBD */ u8 unk_BD[0x13];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 unk_E0[0x10];
    /* 0xF0 */ f32 unk_F0;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 angle;
} FlutterSpawnMoby;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ unsigned int vector[4];
    /* 0x20 */ struct Moby *owner;
    /* 0x24 */ char unk_24[4];
    /* 0x28 */ unsigned char kind;
    /* 0x29 */ char unk_29[3];
    /* 0x2C */ float damage;
    /* 0x30 */ int flags;
} HitDamageRecord;

typedef struct {
    /* 0x00 */ float health;
    /* 0x04 */ short threshold;
    /* 0x06 */ char unk_06[0x11];
    /* 0x17 */ unsigned char kind;
} HitHealthRecord;

typedef struct {
    /* 0x00 */ HitHealthRecord *health;
    /* 0x04 */ char unk_04[0x1c];
    /* 0x20 */ void *extra;
} HitMobyState;

typedef struct {
    /* 0x00 */ char unk_00[7];
    /* 0x07 */ unsigned char unk_07;
    /* 0x08 */ char unk_08[8];
    /* 0x10 */ unsigned char state;
    /* 0x11 */ char unk_11[9];
    /* 0x1A */ unsigned char unk_1A;
    /* 0x1B */ char p1b[0x1d];
    /* 0x38 */ unsigned short unk_38;
    /* 0x3A */ char p3a[6];
    /* 0x40 */ float unk_40;
    /* 0x44 */ int tick;
    /* 0x48 */ unsigned char substate;
    /* 0x49 */ char unk_49[15];
    /* 0x58 */ float unk_58;
    /* 0x5C */ float f5c;
    /* 0x60 */ char unk_60[0x10];
    /* 0x70 */ short owner;
    /* 0x72 */ char unk_72[3];
    /* 0x75 */ unsigned char unk_75;
    /* 0x76 */ char unk_76;
    /* 0x77 */ unsigned char unk_77;
    /* 0x78 */ char unk_78[0x30];
    /* 0xA8 */ float unk_A8;
    /* 0xAC */ float unk_AC;
    /* 0xB0 */ int padB0;
    /* 0xB4 */ int flagsB4;
    /* 0xB8 */ int unk_B8;
    /* 0xBC */ int unk_BC;
} HitReactionRecord;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0x3E];
} HoverVehicleJointLayer;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad14[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0x1C];
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46;
} HoverVehicleMobyClass;

typedef struct {
    /* 0x000 */ u8 pad0[0xC0];
    /* 0x0C0 */ vu0_q unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x10];
    /* 0x0E0 */ vu0_q unk_E0;
    /* 0x0F0 */ vu0_q rotation;
    /* 0x100 */ void *vehicle;
    /* 0x104 */ u8 unk_104[0x20];
    /* 0x124 */ s16 unk_124;
    /* 0x126 */ u8 unk_126[4];
    /* 0x12A */ s16 unk_12A;
    /* 0x12C */ u8 unk_12C[2];
    /* 0x12E */ s16 unk_12E;
    /* 0x130 */ u8 unk_130[8];
    /* 0x138 */ f32 unk_138;
} HoverVehicleMotion;

typedef struct {
    /* 0x000 */ f32 *unk_00;
    /* 0x004 */ u8 unk_04[0x2C];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[8];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 pad3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x1E];
    /* 0x062 */ u8 unk_62;
    /* 0x063 */ u8 unk_63[0x16D];
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ u8 unk_1D4[0xA];
    /* 0x1DE */ u8 unk_1DE;
    /* 0x1DF */ u8 unk_1DF;
    /* 0x1E0 */ HoverVehicleJointLayer slots[17];
    /* 0x620 */ u8 unk_620[0x30];
    /* 0x650 */ f32 unk_650;
    /* 0x654 */ f32 unk_654;
    /* 0x658 */ f32 unk_658;
    /* 0x65C */ u8 unk_65C[0x74];
    /* 0x6D0 */ HoverVehicleMotion *unk_6D0;
    /* 0x6D4 */ u8 unk_6D4[8];
    /* 0x6DC */ f32 unk_6DC;
    /* 0x6E0 */ u8 unk_6E0[0x30];
    /* 0x710 */ u16 unk_710;
    /* 0x712 */ u8 unk_712[3];
    /* 0x715 */ u8 unk_715;
    /* 0x716 */ u8 unk_716[0xA];
    /* 0x720 */ void *unk_720;
    /* 0x724 */ u8 unk_724[0x34];
    /* 0x758 */ s32 unk_758;
    /* 0x75C */ s32 unk_75C;
    /* 0x760 */ s16 unk_760;
    /* 0x762 */ s16 unk_762;
    /* 0x764 */ s32 unk_764[5];
    /* 0x778 */ s32 unk_778;
    /* 0x77C */ s32 unk_77C;
    /* 0x780 */ s32 unk_780;
    /* 0x784 */ s32 unk_784;
    /* 0x788 */ s32 unk_788;
    /* 0x78C */ u8 unk_78C[4];
    /* 0x790 */ s32 unk_790[4];
    /* 0x7A0 */ u8 unk_7A0[0x14];
    /* 0x7B4 */ s32 unk_7B4[7];
    /* 0x7D0 */ s32 unk_7D0;
} HoverVehiclePvars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 pos[4] __attribute__((aligned(16)));
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ HoverVehicleMobyClass *pclass;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ s16 draw_dist;
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ HoverVehiclePvars *sub;
    /* 0x6C */ u8 unk_6C[3];
    /* 0x6F */ u8 shadow_range;
    /* 0x70 */ u8 unk_70[0x26];
    /* 0x96 */ s16 counter;
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0x20];
    /* 0xBC */ u8 unk_BC;
    /* 0xBD */ u8 unk_BD[0x33];
    /* 0xF0 */ vu0_q rotation;
} HoverVehicleMoby;

typedef struct {
    /* 0x00 */ s32 sequence;
    /* 0x04 */ f32 a;
    /* 0x08 */ f32 b;
    /* 0x0C */ f32 c;
    /* 0x10 */ f32 d;
    /* 0x14 */ f32 minus_one;
    /* 0x18 */ f32 minus_one2;
    /* 0x1C */ f32 g;
} KnockbackMotion;

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 *unk_20;
    /* 0x24 */ void (*unk_24)(void);
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
} LibStateRecord;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 pad19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 unk_24[0xC];
} MegabotDamage;

typedef struct {
    /* 0x00 */ u8 p[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ s8 unk_11;
} MobyAnimSeqHead;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ MobyAnimClass *unk_24;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 clamped_key;
    /* 0x41 */ u8 last_key;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ f32 *unk_58;
    /* 0x5C */ u8 p5c[4];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0xB];
    /* 0x6C */ u8 unk_6C;
} MobyAnimState;

typedef struct {
    /* 0x00 */ u8 thresholds[16];
    /* 0x10 */ f32 previous;
} MobyBangleBreakState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ MobyAnimClass *unk_24;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 pose_slot;
    /* 0x41 */ u8 keyframe;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 sequence;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ void *unk_50;
    /* 0x54 */ void *unk_54;
    /* 0x58 */ u8 unk_58[8];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0xB];
    /* 0x6C */ u8 unk_6C;
    /* 0x6D */ u8 unk_6D[0x13];
    /* 0x80 */ vu0_q unk_80;
    /* 0x90 */ u8 unk_90[0x19];
    /* 0xA9 */ u8 unk_A9;
} MobyBlendState;

typedef union {
    u8 b[0x1B0];
    u8 *ptr[0x6C];
} MobyBreakApartParticleTypeTextures;

typedef struct {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ s32 unk_64;
} MobyBurstDebrisThranView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ u8 *tbl[1];
} MobyClassSeqTable;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 unk_10;
} MobyFadeEffectUpdateView;

typedef struct {
    /* 0x00 */ f32 value;
    /* 0x04 */ s16 maximum;
} MobyHealth;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ s8 unk_11;
} MobyInitMobyAnimSeqHead;

typedef struct {
    /* 0x00 */ u8 unk_00[0x13];
    /* 0x13 */ u8 unk_13;
} MobyInitView;

typedef struct MobyJointLayer {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ struct MobyJointLayer *next;
} MobyJointLayer;

typedef struct {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ MobyJointLayer *head;
} MobyJointLayerList;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ MobyClassSeqTable *unk_24;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x14];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[0xC];
    /* 0x6C */ u8 unk_6C;
    /* 0x6D */ u8 unk_6D;
    /* 0x6E */ u8 unk_6E;
} MobyKeyframeState;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
} MobyKnockbackStartView;

typedef struct {
    /* 0x00 */ u8 pad0[0x11];
    /* 0x11 */ u8 startAnimation;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ u8 idleTicks;
    /* 0x15 */ u8 endAnimation;
    /* 0x16 */ u8 unk_16[4];
    /* 0x1A */ u8 mode;
    /* 0x1B */ u8 contactAge;
    /* 0x1C */ u8 unk_1C[0x10];
    /* 0x2C */ f32 damping;
    /* 0x30 */ f32 probeRange;
    /* 0x34 */ f32 probeOffset;
    /* 0x38 */ u16 flags;
    /* 0x3A */ u8 unk_3A[2];
    /* 0x3C */ f32 repel;
    /* 0x40 */ f32 minimumHeight;
    /* 0x44 */ u8 unk_44[8];
    /* 0x4C */ f32 acceleration;
    /* 0x50 */ f32 fallAcceleration;
    /* 0x54 */ f32 stopFrame;
    /* 0x58 */ u8 unk_58[8];
    /* 0x60 */ f32 endFrame;
    /* 0x64 */ f32 turnTarget;
    /* 0x68 */ f32 turnRate;
    /* 0x6C */ u8 unk_6C[0xF];
    /* 0x7B */ u8 finishFrame;
    /* 0x7C */ s32 collisionId;
    /* 0x80 */ vu0_v4 velocity;
    /* 0x90 */ vu0_v4 rotation;
    /* 0xA0 */ u8 unk_A0[0x10];
    /* 0xB0 */ f32 groundSnap;
} MobyKnockbackStepKnockbackMotion;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x36];
    /* 0x6C */ u8 unk_6C;
    /* 0x6D */ u8 unk_6D;
    /* 0x6E */ u8 unk_6E[0xE];
    /* 0x7C */ u16 unk_7C;
} MobyLoopSound;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} MobyShapePoint;

typedef struct MorphedPlayerAttackerGuber {
    u32 unk_00;
    u8 pad4[0x10];
    struct {
        u8 pad[0x1C];
        s32 (*f1C)(struct MorphedPlayerAttackerGuber *, s32);
    } *vt14;
} MorphedPlayerAttackerGuber;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ struct Moby *moby;
} MorphedPlayerHit;

typedef struct {
    /* 0x00 */ u8 pad0[0x7C];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 unk_88[8];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 unk_94[8];
    /* 0x9C */ s32 mp_player_object_index;
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
} MorphedPlayerUpdateMorphedPlayerVars;

typedef struct {
    /* 0x000 */ u8 pad0[0x2D8];
    /* 0x2D8 */ s32 *unk_2D8;
    /* 0x2DC */ u8 unk_2DC[0x34];
    /* 0x310 */ f32 unk_310;
} MorphedPlayerUpdateView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
} MoveCollideMobyClass;

typedef struct {
    /* 0x00 */ u8 pad0[0x1A];
    /* 0x1A */ u8 mode;
    /* 0x1B */ u8 unk_1B[0x11];
    /* 0x2C */ f32 boundarySpeed;
    /* 0x30 */ f32 probeRange;
    /* 0x34 */ f32 probeOffset;
    /* 0x38 */ u16 flags;
    /* 0x3A */ u8 unk_3A[2];
    /* 0x3C */ f32 slideSpeed;
    /* 0x40 */ f32 minimumHeight;
    /* 0x44 */ u8 unk_44[8];
    /* 0x4C */ f32 speed;
    /* 0x50 */ f32 slopeSpeed;
    /* 0x54 */ f32 maxAnimation;
    /* 0x58 */ u8 unk_58[8];
    /* 0x60 */ f32 animationThreshold;
    /* 0x64 */ f32 turnTarget;
    /* 0x68 */ f32 turnRate;
    /* 0x6C */ u8 unk_6C[0x14];
    /* 0x80 */ vu0_v4 velocity;
} MoveState;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 *child;
} OrderStartChaseMobyVendorVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 rotation_z;
    /* 0x14 */ s16 unk_14;
} PickupL10Vars;

typedef struct {
    /* 0x00 */ u8 pad[0x48];
    /* 0x48 */ void *a[1];
} ReactionAnimClass;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 gravity;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 spin;
    /* 0x16 */ u8 unk_16[6];
    /* 0x1C */ void *unk_1C;
} SceneMobySetupView;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ SceneMobySetupView unk_10;
    /* 0x30 */ ExhaustParticleMotion s20;
} SceneMobySetupModeBitsView;

typedef struct {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 pad3[0xD];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ vu0_v4 org;
} SparkRayParticle;

typedef struct {
    /* 0x00 */ s16 lifeMax;
    /* 0x02 */ s16 lifeMin;
    /* 0x04 */ f32 size;
    /* 0x08 */ f32 alpha;
    /* 0x0C */ f32 speedMax;
    /* 0x10 */ f32 speedMin;
    /* 0x14 */ s32 color0;
    /* 0x18 */ s32 color1;
} SparkSpraySettings;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ u8 *tex;
} SprayTextureTable;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} SprayVolume;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} TexturedSprayVolume;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 w;
} __attribute__((aligned(16))) ThrownExplosiveMoveView;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 pad[0x8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[0x14];
} ThrownObjectDamage;

typedef struct {
    /* 0x00 */ s32 f[3];
    /* 0x0C */ u8 b[4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 packet;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xC];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[6];
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ u8 pad40[6];
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ f32 unk_48;
} TieClassData;

typedef union {
    struct {
        unsigned long d0;
        unsigned long r8;
        unsigned long d10;
        unsigned long r18;
        unsigned long d20;
        unsigned long r28;
        unsigned long d30;
        unsigned long r38;
    } q;
    struct {
        s32 f0;
        s32 f4;
        s32 f8;
        s32 fC;
        s32 f10;
        s32 f14;
        s32 f18;
        s32 f1C;
        s32 f20;
        s32 f24;
        s32 f28;
        s32 f2C;
        s32 f30;
        s32 f34;
        s32 f38;
        s32 f3C;
    } w;
} TieClassPrepareView;

typedef union {
    struct {
        unsigned long d0;
        unsigned long r8;
        unsigned long d10;
        unsigned long r18;
        unsigned long d20;
        unsigned long r28;
        unsigned long d30;
        unsigned long r38;
        unsigned long d40;
        unsigned long r48;
    } q;
    struct {
        s32 f0;
        s32 f4;
        s32 f8;
        s32 fC;
        s32 f10;
        s32 f14;
        s32 f18;
        s32 f1C;
        s32 f20;
        s32 f24;
        s32 f28;
        s32 f2C;
        s32 f30;
        s32 f34;
    } w;
} TieClassRegisterView;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ u16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ s16 nmip;
    /* 0x0A */ s16 cbp;
    /* 0x0C */ s16 tbp2;
    /* 0x0E */ s16 tbp3;
} TieTextureEntry;

typedef union {
    u8 b[0x600];
    s8 c[0x600];
    s16 h[0x300];
    u16 uh[0x300];
    s32 i[0x180];
    u32 u[0x180];
    f32 f[0x180];
    u8 *ptr[0x180];
    vu0_q q[0x60];
} TwoEyedMobyView;

typedef struct {
    /* 0x000 */ u8 pad0[0x17C];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ u8 unk_190[0x10];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[5];
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ s16 unk_1AA;
    /* 0x1AC */ u8 unk_1AC[0x2C];
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
} TyhrranoidMoveSettings;

struct WreckSourceClass {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ f32 unk_24;
};

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q position;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ struct WreckSourceClass *pclass;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 f2c;
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u16 f32h;
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 pad3[2];
    /* 0x38 */ unsigned long light;
    /* 0x40 */ u8 unk_40[0xB0];
    /* 0xF0 */ vu0_q angles;
} WreckCopyMoby;

typedef struct {
    /* 0x00 */ s16 selectors[4];
    /* 0x08 */ u32 colors[4][4];
    /* 0x48 */ f32 rate;
    /* 0x4C */ vu0_q *vertices;
    s16 (*indices)[8];
    f32 (*uv)[2];
    /* 0x58 */ s16 count;
    /* 0x5A */ u8 unk_5A[2];
    /* 0x5C */ f32 uv_rate;
} WrenchTrailStyle;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 unk_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} DaxxRopeLinkVarsLinked8;

typedef struct {
    /* 0x00 */ u8 unk_00[0x4A];
    /* 0x4A */ unsigned char unk_4A;
    /* 0x4B */ u8 unk_4B[0x5];
} FloatingAttachmentMobyUpdateEntryEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
} MobyKnockbackStepData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} MobyKnockbackStepVarsView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} OrderActorDataTarget;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} PickupL10MobyUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
} ReactionAnimClassA;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
} ReactionModelUsA;

#endif
