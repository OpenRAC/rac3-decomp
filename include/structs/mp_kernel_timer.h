#ifndef STRUCTS_MP_KERNEL_TIMER_H
#define STRUCTS_MP_KERNEL_TIMER_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/kernel/timer.c. */

typedef struct Alarm_125130 {
    struct Alarm_125130 *next;
    u8 pad4[0x40 - 4];
} Alarm_125130;

typedef struct {
    u64 overflows;
    int handlerId;
    int generation;
    int allocated;
    Alarm_125130 *freeList;
} Timer_125130;

#endif
