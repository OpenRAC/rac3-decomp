#ifndef STRUCTS_VEHICLES_TYPES_H
#define STRUCTS_VEHICLES_TYPES_H

/* Types that several vehicles files use. */

#include "common.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad[0xDC];
    /* 0xDC */ f32 unk_DC;
    /* 0xE0 */ s16 unk_E0;
    /* 0xE2 */ s16 unk_E2;
    /* 0xE4 */ s16 unk_E4;
} MobyWalker;

typedef struct {
    /* 0x000 */ char unk_00[0xC8];
    /* 0x0C8 */ f32 timer;
    /* 0x0CC */ char p1[0x5F0];
    /* 0x6BC */ s32 index;
    /* 0x6C0 */ char p2[0x10];
    /* 0x6D0 */ s32 a[8];
    /* 0x6F0 */ s32 b[8];
    /* 0x710 */ s32 c[4];
    /* 0x720 */ s32 d[8];
} ShipDestinationVars;

typedef struct {
    /* 0x00 */ vu0_v4 r[4];
} ShipMatrix;

struct GuberMessage;
struct HoverDriftVehicle;
struct Moby;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void (*unk_04)(void);
    /* 0x08 */ void (*unk_08)(void);
} DismountClassHooks;

typedef union {
    vu0_q q;
    f32 f[4];
} DismountQuadFloat;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ DismountQuadFloat pos;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ u8 *def;
    /* 0x28 */ u8 unk_28[0x40];
    /* 0x68 */ u8 *vars;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 collision;
    /* 0x9C */ s32 ray_coll;
} DismountVehicleMoby;

typedef struct GuberMessage {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 time;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 data[4];
    /* 0x28 */ u8 unk_28[0x5C];
    /* 0x84 */ struct GuberMessage *next;
} GuberMessage;

typedef struct {
    /* 0x00 */ u8 pad0[0x98];
    /* 0x98 */ s32 unk_98;
} HeroBodyMoby;

typedef struct {
    /* 0x000 */ u8 pad0[0x27B];
    /* 0x27B */ u8 unk_27B;
} HeroCamera;

typedef struct {
    /* 0x00 */ s32 target;
} HeroNetRecord;

typedef union {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} HeroValueBuf;

struct HoverDriftVehicle {
    /* 0x000 */ u8 pad0[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x20];
    /* 0x300 */ u8 unk_300;
};

struct HoverDriftVars {
    /* 0x000 */ u8 pad0[0x290];
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ f32 unk_294;
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 unk_29C[0xE8];
    /* 0x384 */ struct HoverDriftVehicle *unk_384;
};

typedef struct {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ u8 push_strength;
    /* 0x045 */ u8 unk_45[0x11B];
    /* 0x160 */ vu0_v4 target;
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ u8 unk_180[0x16];
    /* 0x196 */ s16 unk_196;
    /* 0x198 */ u8 unk_198[0x14];
    /* 0x1AC */ f32 turn_angle;
    /* 0x1B0 */ u8 unk_1B0[0x10];
    /* 0x1C0 */ u8 mover[0x10];
} HoverEnemyChargePvars;

typedef struct {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ f32 angle;
    /* 0x01C */ u8 unk_1C[0x364];
    /* 0x380 */ u8 unk_380[0x40];
    /* 0x3C0 */ u8 unk_3C0[0x68];
    /* 0x428 */ f32 unk_428;
} HoverGunnerCamera;

typedef struct {
    /* 0x000 */ u8 pad0[0x100];
    /* 0x100 */ f32 rx;
    /* 0x104 */ f32 ry;
    /* 0x108 */ u8 unk_108[0x9C];
    /* 0x1A4 */ s32 pressed;
} HoverGunnerPad;

typedef struct {
    /* 0x0000 */ u8 pad0[0x110];
    /* 0x0110 */ f32 unk_110;
    /* 0x0114 */ f32 unk_114;
    /* 0x0118 */ u8 unk_118[0x208];
    /* 0x0320 */ s16 unk_320;
    /* 0x0322 */ u8 unk_322[0x16F2];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xAB4];
    /* 0x24C9 */ u8 player;
    /* 0x24CA */ u8 unk_24CA[0x66];
    /* 0x2530 */ HoverGunnerCamera *unk_2530;
    /* 0x2534 */ HoverGunnerPad *unk_2534;
    /* 0x2538 */ u8 unk_2538[0xC];
    /* 0x2544 */ s32 unk_2544;
} HoverGunnerPlayer;

typedef struct {
    /* 0x000 */ u8 pad0[0x2DC];
    /* 0x2DC */ HoverGunnerPlayer *gunner;
    /* 0x2E0 */ u8 unk_2E0[0x28];
    /* 0x308 */ f32 unk_308;
} HoverGunnerVehicle;

typedef struct {
    /* 0x000 */ u8 pad[0x100];
    /* 0x100 */ f32 unk_100;
} HoverJointPad;

typedef struct {
    /* 0x0000 */ u8 pad0[0x110];
    /* 0x0110 */ f32 unk_110;
    /* 0x0114 */ f32 unk_114;
    /* 0x0118 */ u8 unk_118[0x208];
    /* 0x0320 */ s16 unk_320;
    /* 0x0322 */ u8 unk_322[0x2212];
    /* 0x2534 */ HoverJointPad *unk_2534;
    /* 0x2538 */ u8 unk_2538[0xC];
    /* 0x2544 */ s32 unk_2544;
} HoverJointDriver;

typedef struct {
    /* 0x000 */ u8 pad0[0x2D8];
    /* 0x2D8 */ HoverJointDriver *unk_2D8;
} HoverJointVehicle;

typedef struct {
    /* 0x0000 */ u8 pad0[0x2D0];
    /* 0x02D0 */ s32 unk_2D0;
    /* 0x02D4 */ u8 unk_2D4[0x1712];
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x2D];
    /* 0x1A14 */ u8 unk_1A14;
} HoverPlayer;

typedef struct {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[4];
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[4];
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ u8 unk_3C[4];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[4];
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ u8 unk_4C[0x414];
} HoverShakeCamera;

typedef struct {
    /* 0x0000 */ u8 pad0[0x1A14];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xAB4];
    /* 0x24C9 */ u8 unk_24C9;
    /* 0x24CA */ u8 unk_24CA[0x6A];
    /* 0x2534 */ void *unk_2534;
} HoverShakePlayer;

typedef struct {
    /* 0x000 */ u8 pad0[0x2D8];
    /* 0x2D8 */ HoverShakePlayer *player;
    /* 0x2DC */ HoverShakePlayer *player2;
} HoverShakeSeats;

typedef struct {
    /* 0x000 */ u8 pad0[0x384];
    /* 0x384 */ HoverShakeSeats *unk_384;
} HoverShakePvars;

typedef struct {
    /* 0x00 */ f32 v[4];
} __attribute__((aligned(16))) HoverVehicleExhaustSpawnView;

typedef struct {
    /* 0x00 */ vu0_v4 point;
    /* 0x10 */ vu0_v4 q;
    /* 0x20 */ vu0_v4 n;
} HoverVehicleGunnerUpdateView;

typedef struct {
    /* 0x000 */ u8 pad0[0xC0];
    /* 0x0C0 */ vu0_v4 vel;
    /* 0x0D0 */ u8 unk_D0[0x8];
    /* 0x0D8 */ f32 angle;
    /* 0x0DC */ u8 unk_DC[0x4C];
    /* 0x128 */ s16 unk_128;
    /* 0x12A */ s16 counter;
    /* 0x12C */ u8 unk_12C[0xC];
    /* 0x138 */ f32 speed;
} HoverVehiclePhysicsUpdateHoverVehicleMotion;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 target;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
} VehicleType0Handling;

typedef struct {
    /* 0x000 */ u8 pad0[0x620];
    /* 0x620 */ vu0_v4 unk_620;
    /* 0x630 */ u8 unk_630[0x20];
    /* 0x650 */ f32 unk_650;
    /* 0x654 */ f32 unk_654;
    /* 0x658 */ f32 unk_658;
    /* 0x65C */ u8 unk_65C[0x4];
    /* 0x660 */ vu0_v4 unk_660[4];
    /* 0x6A0 */ f32 unk_6A0;
    /* 0x6A4 */ f32 unk_6A4;
    /* 0x6A8 */ f32 unk_6A8;
    /* 0x6AC */ u8 unk_6AC[0x24];
    /* 0x6D0 */ HoverVehiclePhysicsUpdateHoverVehicleMotion *c;
    /* 0x6D4 */ f32 unk_6D4;
    /* 0x6D8 */ f32 unk_6D8;
    /* 0x6DC */ f32 pos_z;
    /* 0x6E0 */ u8 unk_6E0[0x18];
    /* 0x6F8 */ f32 damping;
    /* 0x6FC */ u8 unk_6FC[0x4];
    /* 0x700 */ f32 unk_700;
    /* 0x704 */ u8 unk_704[0x8];
    /* 0x70C */ f32 unk_70C;
    /* 0x710 */ u16 unk_710;
    /* 0x712 */ u8 unk_712[0x1];
    /* 0x713 */ u8 unk_713;
    /* 0x714 */ u8 unk_714;
    /* 0x715 */ u8 unk_715[0x5];
    /* 0x71A */ s16 unk_71A;
    /* 0x71C */ s16 unk_71C;
    /* 0x71E */ s16 unk_71E;
    /* 0x720 */ VehicleType0Handling *s;
    /* 0x724 */ u8 unk_724[0x68];
    /* 0x78C */ u16 unk_78C;
    /* 0x78E */ u8 unk_78E[0x21];
    /* 0x7AF */ u8 unk_7AF;
    /* 0x7B0 */ s32 unk_7B0;
    /* 0x7B4 */ s32 unk_7B4[7];
} HoverVehiclePhysicsVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ HoverVehiclePhysicsVars *g;
    /* 0x6C */ u8 unk_6C[0x50];
    /* 0xBC */ u8 unk_BC;
    /* 0xBD */ u8 unk_BD[0x3];
    /* 0xC0 */ vu0_v4 mtx[3];
    /* 0xF0 */ f32 angle;
    /* 0xF4 */ f32 angle2;
    /* 0xF8 */ f32 angle3;
} HoverVehicleMoby09;

typedef struct {
    /* 0x000 */ u8 pad0[0xC0];
    /* 0x0C0 */ vu0_v4 f270;
    /* 0x0D0 */ u8 unk_D0[0x40];
    /* 0x110 */ s32 f2E8;
    /* 0x114 */ u8 unk_114[0x24];
    /* 0x138 */ f32 f310;
} HoverVehiclePartMotion;

typedef struct {
    /* 0x000 */ u8 pad0[0x2B0];
    /* 0x2B0 */ u8 unk_2B0[0x100];
    /* 0x3B0 */ u8 unk_3B0[0x320];
    /* 0x6D0 */ HoverVehiclePartMotion *unk_6D0;
    /* 0x6D4 */ u8 unk_6D4[0x1C];
    /* 0x6F0 */ f32 unk_6F0;
    /* 0x6F4 */ f32 unk_6F4;
    /* 0x6F8 */ u8 unk_6F8[0x54];
    /* 0x74C */ f32 unk_74C;
    /* 0x750 */ f32 unk_750;
} HoverVehiclePartVars;

typedef struct {
    /* 0x000 */ u8 pad0[0x2D8];
    /* 0x2D8 */ HoverPlayer *unk_2D8;
    /* 0x2DC */ HoverPlayer *unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x48];
    /* 0x328 */ s32 unk_328;
} HoverVehicleRecord;

typedef struct {
    /* 0x0000 */ u8 a[0x19E0];
    /* 0x19E0 */ int unk_19E0;
    /* 0x19E4 */ short unk_19E4;
    /* 0x19E6 */ u8 b[0xBDA];
    /* 0x25C0 */ u8 *unk_25C0;
    /* 0x25C4 */ int unk_25C4;
    /* 0x25C8 */ u8 c[0x244];
    /* 0x280C */ int unk_280C;
} HoverVehicleSuspensionUpdateHero;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ s32 held;
    /* 0x1A4 */ u8 unk_1A4[0x8];
    /* 0x1AC */ s32 unk_1AC;
} VehicleType0Pad;

typedef struct {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ u8 * vt;
    /* 0x0018 */ u8 unk_18[0xF8];
    /* 0x0110 */ vu0_v4 vel;
    /* 0x0120 */ u8 unk_120[0x200];
    /* 0x0320 */ s16 unk_320;
    /* 0x0322 */ u8 unk_322[0xCAE];
    /* 0x0FD0 */ f32 yaw;
    /* 0x0FD4 */ u8 unk_FD4[0xA36];
    /* 0x1A0A */ u8 unk_1A0A;
    /* 0x1A0B */ u8 unk_1A0B[0x9];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xA53];
    /* 0x2468 */ f32 unk_2468;
    /* 0x246C */ u8 unk_246C[0xB8];
    /* 0x2524 */ u8 * unk_2524;
    /* 0x2528 */ u8 unk_2528[0xC];
    /* 0x2534 */ VehicleType0Pad * m;
    /* 0x2538 */ f32 position_x;
    /* 0x253C */ f32 position_y;
    /* 0x2540 */ f32 position_z;
    /* 0x2544 */ u8 unk_2544[0x14];
    /* 0x2558 */ VehicleType0Pad * unk_2558;
} VehicleType0Rider;

typedef struct {
    /* 0x000 */ u8 pad0[0x1B0];
    /* 0x1B0 */ vu0_v4 unk_1B0;
    /* 0x1C0 */ u8 unk_1C0[0x70];
    /* 0x230 */ vu0_v4 position;
    /* 0x240 */ vu0_v4 unk_240;
    /* 0x250 */ vu0_v4 position2;
    /* 0x260 */ vu0_v4 unk_260;
    /* 0x270 */ vu0_v4 vel;
    /* 0x280 */ u8 unk_280[0x8];
    /* 0x288 */ f32 angle;
    /* 0x28C */ u8 unk_28C[0x4C];
    /* 0x2D8 */ VehicleType0Rider * driver;
    /* 0x2DC */ VehicleType0Rider * u;
    /* 0x2E0 */ u8 unk_2E0[0x18];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x4];
    /* 0x300 */ u8 unk_300;
    /* 0x301 */ u8 unk_301[0x1];
    /* 0x302 */ s16 counter;
    /* 0x304 */ u8 unk_304[0x4];
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ u8 unk_30C[0x4];
    /* 0x310 */ f32 speed;
} VehicleType0Record;

typedef struct {
    /* 0x000 */ u8 pad0[0x620];
    /* 0x620 */ vu0_v4 vel;
    /* 0x630 */ u8 unk_630[0x20];
    /* 0x650 */ f32 unk_650;
    /* 0x654 */ f32 unk_654;
    /* 0x658 */ f32 unk_658;
    /* 0x65C */ u8 unk_65C[0x4];
    /* 0x660 */ vu0_v4 unk_660[4];
    /* 0x6A0 */ f32 unk_6A0;
    /* 0x6A4 */ f32 unk_6A4;
    /* 0x6A8 */ f32 unk_6A8;
    /* 0x6AC */ u8 unk_6AC[0x24];
    /* 0x6D0 */ VehicleType0Record * c;
    /* 0x6D4 */ f32 unk_6D4;
    /* 0x6D8 */ f32 unk_6D8;
    /* 0x6DC */ f32 position_z;
    /* 0x6E0 */ u8 unk_6E0[0x18];
    /* 0x6F8 */ f32 damping;
    /* 0x6FC */ u8 unk_6FC[0x4];
    /* 0x700 */ f32 unk_700;
    /* 0x704 */ u8 unk_704[0x8];
    /* 0x70C */ f32 rotation_z;
    /* 0x710 */ u16 unk_710;
    /* 0x712 */ u8 unk_712[0x1];
    /* 0x713 */ u8 unk_713;
    /* 0x714 */ u8 unk_714;
    /* 0x715 */ u8 unk_715[0x5];
    /* 0x71A */ s16 unk_71A;
    /* 0x71C */ s16 unk_71C;
    /* 0x71E */ s16 unk_71E;
    /* 0x720 */ VehicleType0Handling * s;
    /* 0x724 */ u8 unk_724[0x68];
    /* 0x78C */ u16 unk_78C;
    /* 0x78E */ u8 unk_78E[0x21];
    /* 0x7AF */ u8 unk_7AF;
    /* 0x7B0 */ u8 unk_7B0[0x4];
    /* 0x7B4 */ s32 unk_7B4[7];
} MpHoverVehiclePhysicsUpdateVehicleType0Vars;

typedef struct {
    /* 0x000 */ u8 pad0[0x660];
    /* 0x660 */ vu0_v4 unk_660[4];
    /* 0x6A0 */ vu0_v4 unk_6A0;
    /* 0x6B0 */ f32 unk_6B0[4];
    /* 0x6C0 */ u8 unk_6C0[0x10];
    /* 0x6D0 */ u8 *unk_6D0;
    /* 0x6D4 */ u8 unk_6D4[0x3C];
    /* 0x710 */ u16 unk_710;
    /* 0x712 */ u8 pad712;
    /* 0x713 */ u8 unk_713;
    /* 0x714 */ u8 pad714;
    /* 0x715 */ u8 unk_715;
    /* 0x716 */ u8 unk_716[4];
    /* 0x71A */ s16 unk_71A;
    /* 0x71C */ u8 unk_71C[0x38];
    /* 0x754 */ s16 unk_754;
    /* 0x756 */ u8 unk_756[0x4E];
    /* 0x7A4 */ f32 unk_7A4;
    /* 0x7A8 */ s32 unk_7A8;
} MpHoverVehicleSuspensionUpdateView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[2];
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 pad14[8];
    /* 0x1C */ s32 unk_1C[1];
} PlaybackBones;

typedef struct {
    /* 0x00 */ u8 pad[0x70];
    /* 0x70 */ f32 angles[4];
} PlaybackCamRecord;

typedef struct {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ vu0_v4 position;
    /* 0x150 */ vu0_v4 rotation;
    /* 0x160 */ f32 forward[4];
    /* 0x170 */ f32 right[4];
    /* 0x180 */ f32 up[4];
} PlaybackCamera;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u8 count;
    /* 0x0D */ u8 unk_0D[0x3B];
    /* 0x48 */ s32 slots[1];
} PlaybackClass;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 status;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ PlaybackClass *classData;
    /* 0x28 */ u8 unk_28[0xA];
    /* 0x32 */ s16 drawDistance;
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ unsigned long colorData;
    /* 0x40 */ u8 frame;
    /* 0x41 */ u8 nextFrame;
    /* 0x42 */ u8 unk_42[2];
    /* 0x44 */ f32 animTime;
    /* 0x48 */ u8 unk_48[0x10];
    /* 0x58 */ u8 *joints;
    /* 0x5C */ u8 *previousJoints;
    /* 0x60 */ u8 pad60;
    /* 0x61 */ u8 animId;
    /* 0x62 */ u8 opacity;
    /* 0x63 */ u8 mobyState;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ u8 *keys;
    /* 0x6C */ u8 unk_6C[3];
    /* 0x6F */ u8 shadowRange;
    /* 0x70 */ u8 unk_70[8];
    /* 0x78 */ u32 color;
    /* 0x7C */ u8 unk_7C[0x19];
    /* 0x95 */ u8 effectOpacity;
    /* 0x96 */ u8 unk_96[2];
    /* 0x98 */ s32 updateState;
    /* 0x9C */ u8 unk_9C[0xE];
    /* 0xAA */ s16 classId;
    /* 0xAC */ u8 unk_AC[6];
    /* 0xB2 */ s16 partFlags;
    /* 0xB4 */ u8 unk_B4[8];
    /* 0xBC */ u8 effectScale;
    /* 0xBD */ u8 unk_BD[3];
    /* 0xC0 */ f32 matrix[12];
    /* 0xF0 */ vu0_v4 rotation;
} PlaybackMoby;

typedef struct {
    /* 0x00 */ f32 v[3];
} ShipExhaustVertex;

typedef struct {
    /* 0x00 */ u8 pad[0x70];
    /* 0x70 */ u8 *a[4];
    /* 0x80 */ u8 *b[4];
} ShipFlameVars;

typedef struct {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ s32 map_path_index;
    /* 0x08 */ struct Moby *child;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 counter;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} ShipFlightVars;

typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ s32 timer;
    /* 0x44 */ s32 state;
} ShipMobyDrawTimedMessageScreen;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 collision;
} ShipPartMobyClass;

typedef struct {
    /* 0x00 */ u8 pad0[0x2A];
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ u8 unk_2C[0x44];
    /* 0x70 */ u8 position[0x10];
    /* 0x80 */ vu0_v4 angles;
} ShipSequenceState;

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
} ShipShadowDrawView;

typedef struct {
    /* 0x00 */ vu0_v4 verts[4];
    /* 0x40 */ u32 colors[4];
    /* 0x50 */ u8 tag[0x20];
    /* 0x70 */ long q0;
    /* 0x78 */ long tex0;
    /* 0x80 */ long q2;
    /* 0x88 */ long q3;
} ShipShadowQuad;

typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ f32 pos_x;
} ShipSwayHeight;

typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ f32 pos_x;
} ShipWobbleHeightView;

typedef struct {
    /* 0x00 */ u8 b[0x80];
} ShockDroidNetMessagesView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
} ShotImpactMobyClass;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2548];
    /* 0x2548 */ s32 team;
} ShotImpactOwner;

typedef struct {
    /* 0x000 */ u8 pad0[0x2E8];
    /* 0x2E8 */ s32 unk_2E8;
} VehicleBurnRecord;

typedef struct {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ u8 *target[4];
    /* 0x030 */ u8 pad30[0x30];
    /* 0x060 */ f32 unk_60[4];
    /* 0x070 */ f32 unk_70[4];
    /* 0x080 */ f32 unk_80[4];
    /* 0x090 */ f32 unk_90[4];
    /* 0x0A0 */ f32 unk_A0[4];
    /* 0x0B0 */ f32 unk_B0[4];
    /* 0x0C0 */ f32 unk_C0[4];
    /* 0x0D0 */ f32 unk_D0[4];
    /* 0x0E0 */ f32 unk_E0[4];
    /* 0x0F0 */ f32 unk_F0[4];
    /* 0x100 */ s32 unk_100[4];
} VehicleCameraData;

typedef struct {
    /* 0x00 */ s32 v;
    /* 0x04 */ u8 pad[0x1C];
} VehicleCameraMoveView;

typedef union {
    vu0_q q;
    vu0_v4 v;
} VehicleCameraVector;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8 unk_1C[2];
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ vu0_q unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 unk_34;
} VehicleCameraVolume;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x1A0A];
    /* 0x1A0A */ u8 unk_1A0A;
} VehicleCheckFallenView;

typedef struct {
    /* 0x00 */ vu0_v4 r[3];
} VehicleCollideBasis;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ void (*begin)(void);
    /* 0x08 */ void (*end)(void);
} VehicleCollideHooks;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void (*unk_34)(void *, s32, s32, s32, s32);
} VehicleUpdateDamageHeroVtable;

typedef struct {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ VehicleUpdateDamageHeroVtable *vt;
    /* 0x0018 */ u8 unk_18[0x19F2];
    /* 0x1A0A */ u8 unk_1A0A;
    /* 0x1A0B */ u8 unk_1A0B[0x9];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xB0F];
    /* 0x2524 */ HeroBodyMoby *unk_2524;
    /* 0x2528 */ u8 unk_2528[0xC];
    /* 0x2534 */ s32 unk_2534;
} VehicleDamageHero;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u8 pos10[0x24];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x60];
    /* 0x96 */ s16 unk_96;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xC];
    /* 0xA8 */ u8 unk_A8;
    /* 0xA9 */ u8 padA9;
    /* 0xAA */ s16 unk_AA;
    /* 0xAC */ u8 unk_AC[0x10];
    /* 0xBC */ u8 unk_BC;
} VehicleDamageMoby;

typedef struct {
    /* 0x00 */ f32 v[4];
} __attribute__((aligned(16))) VehicleExhaustUpdateView;

typedef union {
    u8 b[8];
    u32 w[2];
} VehicleExitDecodeBuf;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ s32 parent;
} VehicleExitGunnerView;

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 uid;
} VehicleGuberEvent;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void (*fn34)(void *, s32, s32, s32, s32);
} VehicleGunnerExitMethods;

typedef struct {
    /* 0x000 */ u8 pad[0x27B];
    /* 0x27B */ u8 unk_27B;
} VehicleHandleEventHeroCamera;

typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ void (*fn18)(void *);
} VehicleHandleEventVehicleTypeCallbacks;

typedef struct {
    /* 0x00 */ u8 pad[0xBC];
    /* 0xBC */ u8 unk_BC;
} VehicleHandleEventView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 height;
} VehicleMissileAimInfo;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ f32 pitch_rate;
    /* 0x08 */ f32 yaw_rate;
    /* 0x0C */ u8 unk_0C[0x18];
    /* 0x24 */ s32 timer;
    /* 0x28 */ struct Moby *target;
    /* 0x2C */ f32 speed;
} VehicleMissileVars;

typedef struct {
    /* 0x00 */ f32 v[4];
} __attribute__((aligned(16))) VehicleMoveAndCollideView;

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
    vu0_q q;
} VehiclePadDecodeBuffer;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x10];
} VehiclePadNetEventView;

typedef union {
    vu0_q q;
    f32 f[4];
} VehicleUpdateSeatsView;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ VehicleUpdateSeatsView unk_10;
    /* 0x20 */ u8 pad20[0x8A];
    /* 0xAA */ s16 unk_AA;
    /* 0xAC */ u8 unk_AC[0x10];
    /* 0xBC */ u8 unk_BC;
    /* 0xBD */ u8 unk_BD[3];
    /* 0xC0 */ VehicleUpdateSeatsView unk_C0;
    /* 0xD0 */ VehicleUpdateSeatsView unk_D0;
    /* 0xE0 */ VehicleUpdateSeatsView unk_E0;
    /* 0xF0 */ VehicleUpdateSeatsView unk_F0;
} VehicleSeatMoby;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} VehicleShotClass;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x14];
} VehicleShotDamageInfo;

typedef struct {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ f32 unk_38;
} VehicleShotL18UpdateView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 *owner;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 length;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 extra_word;
    /* 0x64 */ s32 extra_word2;
} VehicleShotVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ VehicleShotClass *cls;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[0x34];
    /* 0x68 */ VehicleShotVars *vars;
    /* 0x6C */ u8 unk_6C[0x88];
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 yaw;
} VehicleShotMoby;

typedef struct {
    /* 0x00 */ vu0_q vel;
    /* 0x10 */ f32 angle;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 damage;
    /* 0x1C */ s32 damage_flags;
    /* 0x20 */ s32 variant;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 *owner_id;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E[0x12];
    /* 0x40 */ vu0_q unk_40;
} VehicleShotSpawnVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
} VehicleStateMoby;

typedef struct {
    /* 0x000 */ u8 pad0[0x270];
    /* 0x270 */ vu0_v4 unk_270;
    /* 0x280 */ u8 unk_280[0x58];
    /* 0x2D8 */ u8 *unk_2D8;
    /* 0x2DC */ u8 unk_2DC[0xC];
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 unk_2EC[0x24];
    /* 0x310 */ f32 unk_310;
} VehicleType0AnimRecord;

typedef struct {
    /* 0x000 */ u8 pad0[0x2B0];
    /* 0x2B0 */ u8 unk_2B0[0x100];
    /* 0x3B0 */ u8 unk_3B0[0x320];
    /* 0x6D0 */ VehicleType0AnimRecord *unk_6D0;
    /* 0x6D4 */ u8 unk_6D4[0x1C];
    /* 0x6F0 */ f32 unk_6F0;
    /* 0x6F4 */ f32 unk_6F4;
    /* 0x6F8 */ u8 unk_6F8[0x54];
    /* 0x74C */ f32 unk_74C;
    /* 0x750 */ f32 unk_750;
} VehicleType0AnimVars;

typedef struct {
    /* 0x000 */ u8 *unk_00;
    /* 0x004 */ u8 unk_04[0x2C];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x8];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 pad3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x1E];
    /* 0x062 */ u8 unk_62;
    /* 0x063 */ u8 unk_63[0x17D];
    /* 0x1E0 */ u8 unk_1E0[0x390];
    /* 0x570 */ u8 unk_570[0x40];
    /* 0x5B0 */ vu0_q unk_5B0;
    /* 0x5C0 */ u8 unk_5C0[0x30];
    /* 0x5F0 */ vu0_q unk_5F0;
    /* 0x600 */ u8 unk_600[0xD0];
    /* 0x6D0 */ u8 *unk_6D0;
    /* 0x6D4 */ u8 unk_6D4[0x8];
    /* 0x6DC */ f32 position_z;
    /* 0x6E0 */ u8 unk_6E0[0x35];
    /* 0x715 */ u8 unk_715;
    /* 0x716 */ u8 unk_716[0xA];
    /* 0x720 */ u8 *unk_720;
    /* 0x724 */ f32 unk_724;
    /* 0x728 */ f32 unk_728;
    /* 0x72C */ s32 unk_72C;
    /* 0x730 */ s32 unk_730;
    /* 0x734 */ f32 unk_734;
    /* 0x738 */ f32 unk_738;
    /* 0x73C */ f32 unk_73C;
    /* 0x740 */ u8 unk_740[0x8];
    /* 0x748 */ s32 unk_748;
    /* 0x74C */ u8 unk_74C[0x10];
    /* 0x75C */ s32 unk_75C;
    /* 0x760 */ u8 unk_760[0x18];
    /* 0x778 */ s32 unk_778[4];
    /* 0x788 */ s32 unk_788;
    /* 0x78C */ s32 unk_78C;
    /* 0x790 */ s32 unk_790[4];
    /* 0x7A0 */ u8 unk_7A0[0x14];
    /* 0x7B4 */ s32 unk_7B4[7];
} VehicleType0UpdateVehicleType0Vars;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ s32 unk_30;
} VehicleType2BoltPvars;

typedef struct {
    /* 0x00 */ u8 pad[0x90];
    /* 0x90 */ s32 unk_90;
} VehicleType2BoltSpawnResult;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ u32 unk_1A0;
} VehicleType2FirePad;

typedef struct {
    /* 0x0000 */ s32 guber;
    /* 0x0004 */ u8 unk_04[0x31C];
    /* 0x0320 */ s16 unk_320;
    /* 0x0322 */ u8 unk_322[0x2212];
    /* 0x2534 */ VehicleType2FirePad *unk_2534;
    /* 0x2538 */ u8 unk_2538[0x10];
    /* 0x2548 */ s32 team;
} VehicleType2FireDriver;

typedef struct {
    /* 0x000 */ u8 pad0[0x2D8];
    /* 0x2D8 */ VehicleType2FireDriver *driver;
} VehicleType2FireSeat;

typedef union {
    u8 b[8];
    u32 w[2];
} VehicleType2ReleaseDriverScrambledValueBuffer;

typedef struct {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ vu0_v4 facing;
    /* 0x020 */ u8 unk_20[0x25B];
    /* 0x27B */ u8 unk_27B;
} VehicleType2UpdateHeroCamera;

typedef union {
    u8 b[8];
    u32 w[2];
    vu0_v4 v;
} VehicleType2UpdateHeroValueBuf;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 (*unk_34)(void *, s32, s32, s32, s32);
} VehicleType2UpdateHeroVtable;

typedef struct {
    /* 0x00 */ u8 unk_00[0xBC];
    /* 0xBC */ u8 unk_BC;
} VehicleType2UpdateView;

typedef struct {
    /* 0x000 */ u8 pad0[0x300];
    /* 0x300 */ u8 unk_300;
    /* 0x301 */ u8 unk_301[7];
    /* 0x308 */ f32 unk_308;
} VehicleType3MoveAndCollideVehicleType3Record;

typedef struct {
    /* 0x00 */ u8 pad[0x28];
} VehicleTypeRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ VehicleDamageMoby *o20;
    /* 0x24 */ u8 unk_24[5];
    /* 0x29 */ u8 unk_29;
} VehicleUpdateDamageMobyHit;

typedef union {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} VehicleUpdateDamageView;

typedef union {
    u8 b[8];
    u32 w[2];
} VehicleUpdateDecodeBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
} VehicleUpdateMobyClass;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q position;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ VehicleUpdateMobyClass *pclass;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x42];
    /* 0x78 */ s32 glow_color;
    /* 0x7C */ u8 unk_7C[0x1A];
    /* 0x96 */ u16 counter;
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0xC];
    /* 0xA8 */ u8 hit;
    /* 0xA9 */ u8 padA9;
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 unk_AC[0x10];
    /* 0xBC */ u8 unk_BC;
    /* 0xBD */ u8 unk_BD[0x33];
    /* 0xF0 */ vu0_q rotation;
} VehicleUpdateMoby;

typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x2E];
    /* 0x062 */ u8 unk_62;
    /* 0x063 */ u8 unk_63[0x1D];
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ u8 unk_84[0x284];
    /* 0x308 */ s32 list[18];
    /* 0x350 */ u8 unk_350[0x20];
    /* 0x370 */ s32 group;
    /* 0x374 */ u8 unk_374[0xE];
    /* 0x382 */ u8 unk_382;
    /* 0x383 */ u8 pad383;
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 unk_388[0x78];
    /* 0x400 */ vu0_q unk_400;
    /* 0x410 */ vu0_q unk_410;
    /* 0x420 */ u8 unk_420[0x10];
    /* 0x430 */ s8 unk_430;
    /* 0x431 */ s8 unk_431;
    /* 0x432 */ s8 unk_432;
    /* 0x433 */ s8 unk_433;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ s32 unk_438;
    /* 0x43C */ u8 unk_43C[4];
    /* 0x440 */ u8 unk_440;
    /* 0x441 */ u8 unk_441[3];
    /* 0x444 */ f32 unk_444;
    /* 0x448 */ s32 unk_448;
} VehicleUpdatePvars;

typedef struct {
    /* 0x00 */ void (*unk_00)(void *);
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void (*unk_08)(void *);
    /* 0x0C */ u8 unk_0C[0x10];
} VehicleUpdateRemoteVehicleTypeCallbacks;

typedef struct {
    /* 0x00 */ u8 pad[0xBC];
    /* 0xBC */ u8 moby_state;
} VehicleUpdateRequestsView;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void (*unk_34)(void *, s32, s32, s32, s32);
} VehicleUpdateRiderMethods;

typedef struct {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ VehicleUpdateRiderMethods *vt;
    /* 0x0018 */ u8 unk_18[0x308];
    /* 0x0320 */ s16 unk_320;
    /* 0x0322 */ u8 unk_322[0x16C2];
    /* 0x19E4 */ u8 unk_19E4;
    /* 0x19E5 */ u8 unk_19E5[0x25];
    /* 0x1A0A */ u8 unk_1A0A;
    /* 0x1A0B */ u8 unk_1A0B[0xB3D];
    /* 0x2548 */ s32 team;
} VehicleUpdateRider;

typedef struct {
    /* 0x000 */ u8 pad0[0x1A4];
    /* 0x1A4 */ s32 unk_1A4;
} VehicleUpdateSeatsHeroPad;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ void (*unk_0C)(void *);
    /* 0x10 */ u8 pad10[0xC];
} VehicleUpdateSeatsVehicleTypeCallbacks;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
} VeldinShipFlightUpdateView;

typedef struct {
    /* 0x00 */ u8 pad[0x88];
    /* 0x88 */ s32 tbl[1];
} WaterPlaneDrawTeamCodeTable;

typedef struct {
    /* 0x00 */ u8 b[16];
} WaterPlaneDrawView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ArenaHoverEnemy2VarsUnk240;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
} ArenaHoverEnemyL07VarsController;

typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ void *cam_table;
} CameraClassesTyhrranosiEntry;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
} DismountSecondVehicleMobyDef;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
} DismountVehicleMobyDef;

typedef struct {
    /* 0x00 */ s16 h30;
    /* 0x02 */ s16 h32;
    /* 0x04 */ f32 f34;
    /* 0x08 */ f32 f38;
    /* 0x0C */ f32 f3C;
    /* 0x10 */ f32 f40;
    /* 0x14 */ s32 start_color;
    /* 0x18 */ s32 end_color;
    /* 0x1C */ s32 n4C;
} ExhaustPuffParams;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 target;
} HoverVehicleAutoTurretVarsUnk75C;

typedef struct {
    /* 0x000 */ u8 unk_00[0x320];
    /* 0x320 */ s16 unk_320;
} HoverVehicleDropBombRecord2Unk2D8;

typedef struct {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ s32 unk_60;
} HoverVehicleFireMissileVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
} HoverVehicleLinkedMobyUnk24;

typedef struct {
    /* 0x000 */ u8 unk_00[0x1AC];
    /* 0x1AC */ s32 unk_1AC;
} HoverVehicleSyncDriverUnk2558;

typedef struct {
    /* 0x000 */ u8 unk_00[0xE0];
    /* 0x0E0 */ vu0_q unk_E0;
    /* 0x0F0 */ vu0_q unk_F0;
    /* 0x100 */ u8 unk_100[0x38];
    /* 0x138 */ int unk_138;
} HoverVehicleVarsMotion;

typedef struct {
    /* 0x000 */ u8 unk_00[0x2D8];
    /* 0x2D8 */ s32 *unk_2D8;
} HoverVehicleVarsUnk384;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} ShipRampOpenBarrierUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ s32 unk_98;
} ShipRampOpenP54;

typedef struct {
    /* 0x000 */ vu0_q unk_00;
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ vu0_q unk_20;
    /* 0x030 */ u8 unk_30[0x56];
    /* 0x086 */ s16 unk_86;
    /* 0x088 */ u8 unk_88[0x10];
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ u8 unk_9C[0x54];
    /* 0x0F0 */ vu0_q unk_F0;
    /* 0x100 */ vu0_q unk_100;
    /* 0x110 */ u8 unk_110[0x90];
    /* 0x1A0 */ s32 unk_1A0;
} ShipSetPoseTyhrranosisData;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 unk_0C;
} VehicleCameraAimVarsUnk720;

typedef struct {
    /* 0x000 */ u8 unk_00[0x240];
    /* 0x240 */ u8 *target;
} VehicleCameraMoveDataView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_v4 dir;
} VehicleCameraMoveDataView2;

typedef struct {
    /* 0x000 */ u8 unk_00[0x720];
    /* 0x720 */ u8 *unk_720;
} VehicleCameraMoveVars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_q unk_20;
} VehicleCameraUpdateVolume;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} VehicleCameraVarsWatched;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
} VehicleMobyDef;

typedef struct {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ f32 stick;
    /* 0x104 */ f32 stick2;
} VehicleRecordUnk2534;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ s32 unk_2524;
} VehicleRemoveGunnerDriver;

typedef struct {
    /* 0x00 */ u8 unk_00[0xB8];
    /* 0xB8 */ s32 unk_B8;
} VehicleRemoveGunnerVehUnk2D0;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2548];
    /* 0x2548 */ s32 unk_2548;
} VehicleShotPvarsUnk28;

typedef struct {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ f32 unk_110;
} VehicleType0AnimRecordUnk2D8;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 unk_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} VehicleType0RiderUnk2524;

typedef struct {
    /* 0x000 */ u8 unk_00[0x2DC];
    /* 0x2DC */ s32 unk_2DC;
} VehicleType0UpdateVehicle;

typedef struct {
    /* 0x000 */ u8 unk_00[0x290];
    /* 0x290 */ vu0_q unk_290;
    /* 0x2A0 */ vu0_q unk_2A0;
} VehicleType0UpdateVehicleType0VarsUnk6D0;

typedef struct {
    /* 0x000 */ u8 unk_00[0x10C];
    /* 0x10C */ f32 unk_10C;
} VehicleType3DriveDriverUnk2534;

typedef struct {
    /* 0x000 */ u8 unk_00[0x2D8];
    /* 0x2D8 */ u8 *driver;
} VehicleType3VarsVehicle;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x4D84];
    /* 0x4D84 */ s32 unk_4D84;
} VehicleUpdateRemoteRider;

#endif
