#ifndef STRUCTS_SSL2_TYPES_H
#define STRUCTS_SSL2_TYPES_H

/* Types that several ssl2 files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad[0x28];
} Ssl2CipherEntry;

#endif
