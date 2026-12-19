#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The host-change message 00165600 sends to every connected peer. */
typedef struct {
    u32 magic;
    u32 type;
    u32 host;
} DmeHostMessage;

extern s32 func_00165300(DmeService *owner, DmePeerRef *entry, u8 mode, s32 arg3, s32 arg4);

/* localdecomp:start func_00165600 */
s32 func_00165600(DmeService *svc, u32 start, u32 host)
{
    DmeHostMessage message;
    s32 found = 0;
    u32 index = 0;
    DmePeerRef *peer;

    message.magic = 0xEFF0CDAB;
    message.type = 3;
    message.host = host;
    if (start != 0) {
        if (host < start) {
            index = start - 1;
        }
    } else {
        index = svc->count - 1;
    }
    for (; host < index; index--) {
        if (svc->entries[index].type == 3) {
            found = 1;
        }
        if (svc->entries[index].type == 4) {
            found = 1;
        }
    }
    if (found == 0) {
        peer = svc->entries;
        for (index = 0; index < svc->count; index++, peer++) {
            if (peer->type == 3 || peer->type == 4) {
                func_00165300(svc, peer, 7, (s32)&message, sizeof(message));
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00165600 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00165730);
TEXT_FILL(1);
