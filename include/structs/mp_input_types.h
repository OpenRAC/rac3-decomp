#ifndef STRUCTS_MP_INPUT_TYPES_H
#define STRUCTS_MP_INPUT_TYPES_H

/* Types that several mp input files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 max_count;
    /* 0x08 */ s32 init_count;
    /* 0x0C */ s32 wait_threads;
    /* 0x10 */ u32 attr;
    /* 0x14 */ void *option;
} RingLockConfig;

#endif
