#ifndef STRUCTS_MP_CDVD_TYPES_H
#define STRUCTS_MP_CDVD_TYPES_H

/* Types that several mp cdvd files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ int count;
    /* 0x04 */ int maximum;
    /* 0x08 */ int initial;
    /* 0x0C */ int waitingThreads;
    /* 0x10 */ u32 attributes;
    /* 0x14 */ u32 option;
} CdSemaphoreParams;

#endif
