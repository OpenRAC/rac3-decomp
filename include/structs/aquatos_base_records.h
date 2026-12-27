#ifndef STRUCTS_AQUATOS_BASE_RECORDS_H
#define STRUCTS_AQUATOS_BASE_RECORDS_H

/* Records that the aquatos base code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by hero_change_state_aquatos_base. */
struct HeroChangeStateComboRow4d4 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by floor_button_is_pressed_aquatos_base. */
struct FloorButtonIsPressedAquatosBaseRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ s16 moby_class;
};

/* Used by hero_update_state_aquatos_base. */
struct HeroUpdateStateAquatosBaseRecord {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 unk_0A;
};

/* Used by hero_update_state_aquatos_base. */
struct HeroUpdateStateAquatosBaseSideVec {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 unk_0A;
};

#endif
