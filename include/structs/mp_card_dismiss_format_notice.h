#ifndef STRUCTS_MP_CARD_DISMISS_FORMAT_NOTICE_H
#define STRUCTS_MP_CARD_DISMISS_FORMAT_NOTICE_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/card/dismiss_format_notice.c. */

typedef struct { u32 active:1, saveRequested:1, loadRequested:1, formatConfirmed:1, probeRequested:1, cancel:1, messageActive:1, showSaveError:1, showLoadError:1, transition:1, reserved10:1, rescan:1, restoreSlot:1, confirm:1, overwrite:1, rest:17; } DialogFlags;

#endif
