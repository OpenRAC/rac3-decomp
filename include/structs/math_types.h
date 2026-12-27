#ifndef STRUCTS_MATH_TYPES_H
#define STRUCTS_MATH_TYPES_H

/* Types that several math files use. */

#include "common.h"
#include "structs/vector.h"
#include "vu0.h"

struct InterpolatorKey;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} ArcPropClass;

typedef struct {
    /* 0x00 */ f32 pos[4][4];
    /* 0x40 */ u32 rgba[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ unsigned long count;
    /* 0x78 */ unsigned long tex;
    /* 0x80 */ unsigned long tex0;
    /* 0x88 */ unsigned long alpha;
} ArcPropQuad;

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
} ColourLerpFontGlyph;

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
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
    /* 0x90 */ vu0_v4 axis;
    /* 0xA0 */ vu0_v4 r[4];
} DustRingQuad;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46[2];
    /* 0x48 */ u8 *unk_48;
    /* 0x4C */ u8 unk_4C[8];
    /* 0x54 */ u8 *unk_54;
    /* 0x58 */ u8 *unk_58;
} Enemy1be3Class;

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
    /* 0x059 */ u8 unk_59[0x1];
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
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0xC8];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172[0xA];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[0x4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[0x5];
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ u8 unk_1AA[0xE];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0xC];
    /* 0x1CC */ u8 unk_1CC;
    /* 0x1CD */ u8 unk_1CD;
    /* 0x1CE */ u8 unk_1CE[0x9];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9[0x2];
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x44];
    /* 0x220 */ vu0_v4 target_eye;
    /* 0x230 */ s32 moby;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xA];
    /* 0x240 */ u8 layer[0x80];
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ s32 zone;
    /* 0x2D4 */ f32 scale;
    /* 0x2D8 */ s32 zone2;
    /* 0x2DC */ f32 scale2;
    /* 0x2E0 */ u8 unk_2E0[0x8];
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 unk_2EC[0x4];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ u8 unk_2F8[0x10];
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 cuboid_index;
    /* 0x310 */ u8 unk_310[0x10];
    /* 0x320 */ vu0_v4 pos;
    /* 0x330 */ vu0_v4 pos2;
} Enemy1be3VarsUs;

typedef struct {
    /* 0x00 */ s32 glyph_count;
    /* 0x04 */ ColourLerpFontGlyph e[1];
} FontGlyphTable;

typedef struct {
    /* 0x00 */ f32 *position;
    /* 0x04 */ f32 *size;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 *color;
    /* 0x10 */ f32 *visibility;
    /* 0x14 */ u8 unk_14[0x1C];
    /* 0x30 */ u32 full_width;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 back_color;
} GuiBarWidget;

typedef struct {
    /* 0x00 */ f32 *position;
    /* 0x04 */ f32 *size;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u32 *color;
    /* 0x10 */ f32 *visibility;
    /* 0x14 */ u8 unk_14[0x14];
    /* 0x28 */ f32 *sprite;
} GuiSpriteWidget;

typedef struct {
    /* 0x00 */ s32 *position;
    /* 0x04 */ s32 *size;
    /* 0x08 */ s32 *unk_08;
    /* 0x0C */ s32 *color;
    /* 0x10 */ s32 *visibility;
    /* 0x14 */ u8 position_borrowed;
    /* 0x15 */ u8 size_borrowed;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 color_borrowed;
    /* 0x18 */ u8 visibility_borrowed;
    /* 0x19 */ u8 pad[3];
    /* 0x1C */ s32 name;
    /* 0x20 */ s32 pool;
} GuiWidget;

typedef struct {
    /* 0x00 */ Vec2f *position;
    /* 0x04 */ Vec2f *size;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 *color;
    /* 0x10 */ f32 *visibility;
    /* 0x14 */ u8 unk_14[0x18];
    /* 0x2C */ f32 *anim_time;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 model;
} GuiWidget3d;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 visibility;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ u8 visibility_borrowed;
    /* 0x19 */ u8 pad3[7];
    /* 0x20 */ s32 pool;
} GuiWidgetVisibilitySlot;

typedef struct {
    /* 0x000 */ u8 pad0[0x78];
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ u8 unk_A0[4];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x64];
    /* 0x110 */ f32 unk_110[2];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x1E4];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ u8 unk_304[0xC];
    /* 0x310 */ s32 path_index;
    /* 0x314 */ u8 saved_node[0x10];
    /* 0x324 */ f32 vel_x;
    /* 0x328 */ f32 pos_x;
    /* 0x32C */ u8 unk_32C[0x8];
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ u8 unk_338[8];
    /* 0x340 */ s32 rate;
    /* 0x344 */ f32 goal;
    /* 0x348 */ u8 unk_348[8];
    /* 0x350 */ u8 saved_goal[0x28];
    /* 0x378 */ f32 unk_378;
    /* 0x37C */ u8 unk_37C[0x20];
    /* 0x39C */ f32 target;
} HolostarBossMoveVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 pad20[0x48];
    /* 0x68 */ HolostarBossMoveVars *vars;
    /* 0x6C */ u8 unk_6C[0x88];
    /* 0xF4 */ s32 angle;
} HolostarBossMoby;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ f32 *size;
    /* 0x08 */ u8 pad8[0x18];
    /* 0x20 */ s32 pool;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 *first;
    /* 0x2C */ s32 *anim_time;
    /* 0x30 */ u8 pad30[8];
    /* 0x38 */ u8 flag38;
    /* 0x39 */ u8 flag39;
    /* 0x3A */ u8 flag3A;
} InterpolateTrackVectorObject;

typedef struct InterpolatorKey {
    /* 0x00 */ struct InterpolatorKey *next;
    /* 0x04 */ int unknown;
    /* 0x08 */ float time;
    /* 0x0C */ float value[4];
} InterpolatorKey;

typedef struct {
    /* 0x00 */ char pad[12];
    /* 0x0C */ InterpolatorKey *first;
    /* 0x10 */ unsigned int count;
    /* 0x14 */ int mode;
} InterpolatorKeyTrack;

typedef struct {
    /* 0x00 */ char pad[8];
    /* 0x08 */ InterpolatorKeyTrack *track;
} InterpolatorKeyOwner;

typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 pending;
    /* 0x04 */ u8 r;
    /* 0x05 */ u8 g;
    /* 0x06 */ u8 b;
    /* 0x07 */ u8 pad[5];
    /* 0x0C */ s16 duration;
    /* 0x0E */ s16 previous;
} MatrixToAnglesMobyHitFlash;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ u8 *unk_20;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 hit_amount;
} NetUnitHit;

typedef struct {
    /* 0x00 */ s32 v[3];
} QuatFromEulerQuatNextAxisTable;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad10[6];
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[3];
    /* 0x1A */ u8 unk_1A;
} ShrubInstance;

typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
    /* 0x20 */ vu0_v4 c;
    /* 0x30 */ vu0_v4 pos;
} ShrubMatrix;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 (*fn1C)(void *, s32);
} UnitIfaceVtable;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ UnitIfaceVtable *unk_14;
} UnitIface;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ UnitIface *(*fn4)(void *);
} UnitIfaceSource;

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} ArcPropArcArcPropArcTargetsUnk24;

#endif
