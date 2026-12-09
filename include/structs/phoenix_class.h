#ifndef STRUCTS_PHOENIX_CLASS_H
#define STRUCTS_PHOENIX_CLASS_H

/*
 * What the Phoenix class functions (shared/L02_003B4A98.c, and level 03's copies in
 * 03_starship_phoenix/L03_003C0608.c and the six files after it) and the state handlers compiled
 * after them (config/levels/joins.txt) read of D_001CCFD0: the fields their loads name, at the
 * offsets retail reads. A handler shares its unit with the class functions, so all of them
 * declare it here.
 */

#include "common.h"

typedef struct {
    u8 pad[0x24];
    s32 i24;
    u8 pad28[0x6C - 0x28];
    s32 i6C;
    u8 pad70[6];
    s16 h76;
    u8 pad78[0x94 - 0x78];
    s32 i94;
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} G_001CCFD0;

extern G_001CCFD0 D_001CCFD0;

#endif
