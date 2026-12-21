#ifndef STRUCTS_MP_LIBC_DTOA_H
#define STRUCTS_MP_LIBC_DTOA_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/libc/dtoa.c. */

typedef struct Bigint_1171C8 {
    struct Bigint_1171C8 *next;
    s32 sizeClass;
    s32 capacity;
    s32 sign;
    s32 used;
    u32 words[1];
} Bigint_1171C8;

#endif
