#ifndef STRUCTS_MP_RT_DNS_H
#define STRUCTS_MP_RT_DNS_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/rt/dns.c. */

typedef struct {
    /* 0x00 */ u8 addressData[0x44];
    /* 0x44 */ s32 status;
} QueryResponse;

#endif
