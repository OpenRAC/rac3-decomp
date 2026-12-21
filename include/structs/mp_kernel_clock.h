#ifndef STRUCTS_MP_KERNEL_CLOCK_H
#define STRUCTS_MP_KERNEL_CLOCK_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/kernel/clock.c. */

typedef struct {
    s8 days[12];
} MonthLengths;

#endif
