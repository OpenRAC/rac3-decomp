#ifndef STRUCTS_MP_PEER_TYPES_H
#define STRUCTS_MP_PEER_TYPES_H

/* Types that several mp peer files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u32 sequence;
    /* 0x04 */ u32 size;
    /* 0x08 */ u8 data[0xF8];
} PeerAudioSlot;

#endif
