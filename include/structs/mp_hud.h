#ifndef STRUCTS_MP_HUD_H
#define STRUCTS_MP_HUD_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/hud/hud.c. */

typedef struct {
    /* 0x00 */ s16 palette;
    /* 0x02 */ s16 image;
} HudFrame;

#endif
