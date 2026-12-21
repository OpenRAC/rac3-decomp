#ifndef STRUCTS_MP_CARD_DIALOG_H
#define STRUCTS_MP_CARD_DIALOG_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/card/dialog.c. */

typedef struct {
    u8 pad[0x10];
    s32 result;
    u8 pad2[0x150];
    s32 request;
    s32 requestCard;
    u8 pad3[0x10];
    s32 pending;
} CardRequest;

#endif
