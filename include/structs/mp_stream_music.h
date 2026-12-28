#ifndef STRUCTS_MP_STREAM_MUSIC_H
#define STRUCTS_MP_STREAM_MUSIC_H

#include "version.h"
#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/stream/music.c. */

typedef struct {
    s32 offset;
    s32 size;
} SoundEntry;

typedef struct {
    u8 pad0[0x7A04 + DISC_TOC_SHIFT];
    s32 base;
    SoundEntry entries[1];
} SoundTable;

#endif
