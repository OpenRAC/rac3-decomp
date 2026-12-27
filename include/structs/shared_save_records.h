#ifndef STRUCTS_SHARED_SAVE_RECORDS_H
#define STRUCTS_SHARED_SAVE_RECORDS_H

/* Records that the shared save code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by memcard_l39_update. */
struct MemcardRecord {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E[7];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[3];
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A[3];
    /* 0x2D */ u8 unk_2D;
};

/* Used by memcard_l39_update. */
struct MemcardRecord2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 size;
    /* 0x10 */ s32 unk_10;
};

/* Used by slot_machine_update. */
struct SlotMachineHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *hit;
    /* 0x24 */ u8 unk_24[0x86];
    /* 0xAA */ s16 hit_class_or_bolts;
};

#endif
