#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00177080(PeerState *, const void *, s32, u32, u32);

/* localdecomp:start func_00177100 */
s32 func_00177100(void *arg0, void *arg1, s32 initial, LobbyNode *entry) {
    s32 result = initial;
    u32 mode = entry->mode;
    s32 value;

    if (entry->payload.params.field00 && (mode == 2 || mode == 0)) {
        if (!entry->payload.params.field08) {
            return -1;
        }
        result = func_00177080(arg0, arg1, initial, entry->payload.params.field00, entry->payload.params.field08);
    }
    if (entry->payload.params.field04 && mode < 2) {
        if (!entry->payload.params.field0C) {
            return -1;
        }
        value = func_00177080(arg0, arg1, initial, entry->payload.params.field04, entry->payload.params.field0C);
        if (value != initial)
            result = value;
    }
    return result;
}
/* localdecomp:end func_00177100 */
