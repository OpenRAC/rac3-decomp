#ifndef STRUCTS_MP_DME_OBJECT_TYPE_H
#define STRUCTS_MP_DME_OBJECT_TYPE_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/dme/object_type.c. */

typedef struct {
    u8 pad00[0x54];
    s32 (*addField)(s32, s32, s32, s32, s32, s32);
    u8 pad58[12];
    s32 (*createObject)(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
} ObjectRegistrationApi;

#endif
