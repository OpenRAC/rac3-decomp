#ifndef STRUCTS_MP_TRANSITION_TYPES_H
#define STRUCTS_MP_TRANSITION_TYPES_H

/* Types that several mp transition files use. */

#include "version.h"
#include "common.h"

typedef struct {
    u8 unk_00[0x1284 + DISC_TOC_SHIFT];
    s32 unk_1284;
    u8 unk_1288[0x30];
    struct {
        s32 a;
        s32 b;
    } unk_12B8[1];
} MpLoadTransitionSceneView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x10];
    /* 0x34 */ s32 unk_34;
} VramLayoutSceneMp;

#endif
