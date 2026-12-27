#ifndef PVARS_SHARED_SYSTEM_H
#define PVARS_SHARED_SYSTEM_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared system code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by pad_linked_light_enabled. */
struct PadLinkedLightEnabledVars {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ s32 light_index;
};

/* Used by unit_send_timer_message. */
struct UnitSendTimerMessageVars {
    /* 0x00 */ s32 unk_00;
};

#endif
