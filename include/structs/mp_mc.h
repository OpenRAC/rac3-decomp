#ifndef STRUCTS_MP_MC_H
#define STRUCTS_MP_MC_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/mc/mc.c. */

typedef struct {
    s32 descriptor;
    s32 port;
    s32 slot;
    s32 size;
    u8 pad10[8];
    void *buffer;
    void *replyBuffer;
    u8 pad20[0x10];
} CardRequest;

#endif
