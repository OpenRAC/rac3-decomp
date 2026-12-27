#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_get_world_status(void);
/* --- end of declarations from other files --- */

extern s32 net_world_status;

LINKER_REMNANT("asm/mp_core/remnants", func_0019B5D8);

/* localdecomp:start net_set_world_status */
/* Save status for the next game report. The lobby uses 1 on creation and 2 when starting. */
void net_set_world_status(s32 status) {
    net_world_status = status;
}
/* localdecomp:end net_set_world_status */

/* localdecomp:start net_get_world_status */
/* Return the status used to refresh the current world report. */
s32 net_get_world_status(void) {
    return net_world_status;
}
/* localdecomp:end net_get_world_status */
