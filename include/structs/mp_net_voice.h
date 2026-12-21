#ifndef STRUCTS_MP_NET_VOICE_H
#define STRUCTS_MP_NET_VOICE_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/net/voice.c, src/mp_core/voice/network.c. */

typedef struct {
    u8 frame[6][320];
} VoiceBlock;

typedef struct {
    u8 data[320];
} VoiceFrame;

#endif
