#ifndef STRUCTS_MP_LOADING_TYPES_H
#define STRUCTS_MP_LOADING_TYPES_H

/* Types that several mp loading files use. */

#include "version.h"
#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 state;
} MpLoadingFade;

typedef struct {
    /* 0x000 */ u8 pad0[0x17C];
    /* 0x17C */ s16 unk_17C;
    /* 0x17E */ u8 pad17E[2];
    /* 0x180 */ s32 state;
    /* 0x184 */ u8 pad184[4];
    /* 0x188 */ s8 unk_188;
    /* 0x189 */ u8 pad189[6];
    /* 0x18F */ s8 unk_18F;
    /* 0x190 */ u8 pad190[4];
    /* 0x194 */ s8 unk_194;
    /* 0x195 */ u8 pad195[1];
    /* 0x196 */ s8 unk_196;
    /* 0x197 */ s8 unk_197;
    /* 0x198 */ s8 unk_198;
    /* 0x199 */ u8 pad199[1];
    /* 0x19A */ s8 unk_19A;
    /* 0x19B */ s8 unk_19B;
    /* 0x19C */ s8 unk_19C;
    /* 0x19D */ u8 pad19D[2];
    /* 0x19F */ u8 unk_19F;
} MpLoadingMatchSettings;

typedef struct {
    /* 0x000 */ u8 pad0[0x170];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 pad174[0x604 - 0x174];
    /* 0x604 */ s32 unk_604;
} MpLoadingNetworkState;

typedef struct {
    /* 0x000 */ u8 pad0[0x180];
    /* 0x180 */ s32 state;
    /* 0x184 */ s8 unk_184[4];
    /* 0x188 */ s8 unk_188;
    /* 0x189 */ u8 pad189[6];
    /* 0x18F */ s8 nodes;
    /* 0x190 */ u8 pad190[4];
    /* 0x194 */ s8 unk_194;
    /* 0x195 */ u8 pad195[5];
    /* 0x19A */ s8 unk_19A;
    /* 0x19B */ s8 unk_19B;
    /* 0x19C */ s8 spawn_with_weapons;
    /* 0x19D */ u8 pad19D[2];
    /* 0x19F */ u8 player_names;
} MpTipGameSettings;

typedef struct {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ s32 map_index;
    /* 0x010 */ s32 timer;
    /* 0x014 */ s32 phase;
    /* 0x018 */ u8 pad18[8];
    /* 0x020 */ f32 camera_x;
    /* 0x024 */ f32 camera_y;
    /* 0x028 */ s32 camera_z;
    /* 0x02C */ u8 pad2C[4];
    /* 0x030 */ f32 rotation_x;
    /* 0x034 */ f32 rotation_y;
    /* 0x038 */ f32 rotation_z;
    /* 0x03C */ u8 pad3C[4];
    /* 0x040 */ char unk_40[MP_LOADING_LABEL_SIZE];
    /* 0x060 */ char unk_60[MP_LOADING_LABEL_SIZE];
    /* 0x080 */ char unk_80[MP_LOADING_LABEL_SIZE];
    /* 0x0A0 */ char unk_A0[MP_LOADING_LABEL_SIZE];
    /* 0x0C0 */ char unk_C0[MP_LOADING_LABEL_SIZE];
    /* 0x0E0 */ char unk_E0[MP_LOADING_LABEL_SIZE];
    /* 0x100 */ char unk_100[MP_LOADING_LABEL_SIZE];
    /* 0x120 */ char unk_120[MP_LOADING_LABEL_SIZE];
    /* 0x140 */ char unk_140[MP_LOADING_LABEL_SIZE];
    /* 0x160 */ char unk_160[MP_LOADING_LABEL_SIZE];
    /* 0x180 */ char unk_180[MP_LOADING_LABEL_SIZE];
    /* 0x1A0 */ char unk_1A0[MP_LOADING_LABEL_SIZE];
    /* 0x1C0 */ char unk_1C0[MP_LOADING_LABEL_SIZE];
    /* 0x1E0 */ char unk_1E0[MP_LOADING_LABEL_SIZE];
    /* 0x200 */ char unk_200[MP_LOADING_LABEL_SIZE];
    /* 0x220 */ char unk_220[MP_LOADING_LABEL_SIZE];
    /* 0x240 */ char unk_240[MP_LOADING_LABEL_SIZE];
#ifdef VERSION_ASIA
    /* 0x480 */ u8 unk_480;
#endif
    /* 0x260 */ char unk_260[MP_LOADING_LABEL_SIZE];
    /* 0x280 */ char unk_280[MP_LOADING_LABEL_SIZE];
    /* 0x2A0 */ char unk_2A0[MP_LOADING_LABEL_SIZE];
    /* 0x2C0 */ char unk_2C0[MP_LOADING_LABEL_SIZE];
    /* 0x2E0 */ char unk_2E0[MP_LOADING_LABEL_SIZE];
    /* 0x300 */ char unk_300[MP_LOADING_LABEL_SIZE];
    /* 0x320 */ char unk_320[MP_LOADING_LABEL_SIZE];
    /* 0x340 */ char unk_340[MP_LOADING_LABEL_SIZE];
    /* 0x360 */ char unk_360[MP_LOADING_LABEL_SIZE];
    /* 0x380 */ char unk_380[MP_LOADING_LABEL_SIZE];
    /* 0x3A0 */ char unk_3A0[MP_LOADING_LABEL_SIZE];
    /* 0x3C0 */ char unk_3C0[MP_LOADING_LABEL_SIZE];
    /* 0x3E0 */ char unk_3E0[MP_LOADING_LABEL_SIZE];
    /* 0x400 */ char unk_400[MP_LOADING_LABEL_SIZE];
    /* 0x420 */ char unk_420[MP_LOADING_LABEL_SIZE];
    /* 0x440 */ u8 pad440[11 * MP_LOADING_LABEL_SIZE];
    /* 0x5A0 */ char unk_5A0[MP_LOADING_LABEL_SIZE];
    /* 0x5C0 */ u8 pad5C0[ASIA_OR(0xC3, 0xE0)];
    /* 0x6A0 */ s32 unk_6A0;
    /* 0x6A4 */ s32 time_limit;
    /* 0x6A8 */ u8 unk_6A8;
    /* 0x6A9 */ u8 unk_6A9;
    /* 0x6AA */ u8 unk_6AA;
    /* 0x6AB */ u8 unk_6AB;
    /* 0x6AC */ u8 unk_6AC;
    /* 0x6AD */ u8 unk_6AD;
    /* 0x6AE */ u8 unk_6AE;
    /* 0x6AF */ u8 unk_6AF;
} InitMatchLoadingScreenMpMatchLoadingScreen;

typedef struct {
    /* 0x000 */ u8 unk_00;
    /* 0x001 */ u8 mode;
    /* 0x002 */ u8 score;
    /* 0x003 */ u8 time;
    /* 0x004 */ u8 unk_04;
    /* 0x005 */ u8 unk_05;
    /* 0x006 */ u8 unk_06;
    /* 0x007 */ u8 unk_07;
    /* 0x008 */ u8 unk_08;
    /* 0x009 */ u8 unk_09;
    /* 0x00A */ u8 unk_0A;
    /* 0x00B */ u8 pad[0x6A4 - 0xB + MP_LOADING_SHIFT];
    /* 0x6A4 */ s32 time_limit;
} MpPreviewHiddenRows;

typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 fade;
} MpUpdateLoadingSplashMpSplashState;

#endif
