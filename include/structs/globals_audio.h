#ifndef STRUCTS_GLOBALS_AUDIO_H
#define STRUCTS_GLOBALS_AUDIO_H

/*
 * Globals of audio. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"

/* `disc_read_mode`. */
struct DiscReadMode {
    /* 0x00 */ u8 unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0x2];
};

/* `mp_level_sound_defs`. */
struct MpLevelSoundDefs {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 flags;
    /* 0x19 */ u8 unk_19[0x1];
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s32 unk_1C;
};

#endif
