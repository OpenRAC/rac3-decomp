#ifndef STRUCTS_MP_LEVEL_RELOCATE_H
#define STRUCTS_MP_LEVEL_RELOCATE_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/level/relocate.c. */

typedef struct { u8 p0[0x20]; s32 paletteBase; u8 p24[0x10]; s32 pixelBase; } TextureBases;

#endif
