#ifndef STRUCTS_MP_LEVEL_TYPES_H
#define STRUCTS_MP_LEVEL_TYPES_H

/* Types that several mp level files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s32 size;
} ArchivePart;

#endif
