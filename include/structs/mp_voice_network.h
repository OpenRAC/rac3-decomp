#ifndef STRUCTS_MP_VOICE_NETWORK_H
#define STRUCTS_MP_VOICE_NETWORK_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/voice/network.c. */

typedef struct VoiceCodec {
    VoiceHandle *encoder;
    DecoderHandle *decoder[3];
    VoiceBuffer input;
    VoiceBuffer output[3];
} VoiceCodec;

typedef struct {
    u8 data[8];
} VoicePacket;

#endif
