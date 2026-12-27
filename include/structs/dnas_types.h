#ifndef STRUCTS_DNAS_TYPES_H
#define STRUCTS_DNAS_TYPES_H

/* Types that several dnas files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x88];
    /* 0x88 */ long counter;
    /* 0x90 */ long counter2;
    /* 0x98 */ u8 unk_98[8];
    /* 0xA0 */ s32 unk_A0;
} LhashRetrieveView;

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 pad2;
    /* 0x04 */ u8 *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 *unk_0C;
    /* 0x10 */ s32 version;
} DnasInitWorkersView;

typedef struct {
    /* 0x0000 */ u8 pad0[0x10688];
    /* 0x10688 */ u64 unk_10688;
    /* 0x10690 */ u8 unk_10690[0xA8];
    /* 0x10738 */ s32 unk_10738;
} DnasSessionPathView;

#endif
