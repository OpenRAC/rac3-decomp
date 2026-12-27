#ifndef STRUCTS_BIGINT_TYPES_H
#define STRUCTS_BIGINT_TYPES_H

/* Types that several bigint files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ s32 cap;
    /* 0x04 */ s32 timer;
    /* 0x08 */ long *d;
} BigNum;

typedef struct {
    /* 0x00 */ s32 cap;
    /* 0x04 */ s32 n;
    /* 0x08 */ unsigned long *d;
} BigintAddWordBigNum;

typedef struct {
    /* 0x00 */ s32 n;
    /* 0x04 */ s32 cap;
    /* 0x08 */ void *data;
} BigintExtGcdView;

typedef struct {
    /* 0x00 */ s32 cap;
    /* 0x04 */ s32 count;
    /* 0x08 */ unsigned long *words;
} BigintMulView;

#endif
