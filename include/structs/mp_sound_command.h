#ifndef STRUCTS_MP_SOUND_COMMAND_H
#define STRUCTS_MP_SOUND_COMMAND_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/sound/command.c. */

typedef struct {
    /* 0x00 */ s32 firstWord;
    /* 0x04 */ s32 secondWord;
} SoundRpcClient;

#endif
