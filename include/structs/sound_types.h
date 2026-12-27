#ifndef STRUCTS_SOUND_TYPES_H
#define STRUCTS_SOUND_TYPES_H

/* Types that several sound files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
} ScfBcdClock;

typedef struct {
    /* 0x00 */ u8 b[0x18];
} SndCommand60Block;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ SndCommand60Block v;
} SndCommand60Data;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} SndRpcClientView;

#endif
