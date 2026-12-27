#ifndef STRUCTS_SHARED_TEXT_RECORDS_H
#define STRUCTS_SHARED_TEXT_RECORDS_H

/* Records that the shared text code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* In text_screen_state. Used by text_screen_enter, text_screen_leave and text_screen_row_line. */
struct TextScreenState {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[6];
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 unk_26[2];
    /* 0x28 */ s16 unk_28;
};

#endif
