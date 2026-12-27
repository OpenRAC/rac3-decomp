#ifndef STRUCTS_CORE_TYPES_H
#define STRUCTS_CORE_TYPES_H

/* Types that several core files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ u8 act[8][4];
    /* 0x50 */ u8 unk_50[0x14];
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 unk_65[5];
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 unk_6B[7];
    /* 0x72 */ u8 unk_72;
    /* 0x73 */ u8 unk_73[0xD];
} PadActuatorData;

#endif
