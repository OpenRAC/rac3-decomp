#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166F30();
/* --- end of declarations from other files --- */

extern s32 func_001662A8(void *, s32, DmeRemote **);
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern s32 func_00167A40(u8 *, PacketAddress *);
extern s32 func_00167A98(u8 *, const PacketAddress *);

/* localdecomp:start func_00166F30 */
s32 func_00166F30(void *context, s32 index, DmeRemote **out) {
    DmeRemote *entry;
    DmeBlock *handle;
    PacketAddress settings;
    s32 result;

    *out = 0;
    if (!context) {
        return 2;
    }

    result = func_001662A8(context, index, out);
    if (result) {
        return result;
    }

    entry = *out;
    entry->value = 0;
    handle = func_00162300(&entry->first);
    if (!handle) {
        entry->state = 6;
        return 10;
    }

    if (func_00167A40((u8 *)handle, &settings)) {
        entry->state = 6;
        return 11;
    }

    settings.id = 0;
    if (func_00167A98((u8 *)handle, &settings)) {
        entry->state = 6;
        return 11;
    }

    return 0;
}
/* localdecomp:end func_00166F30 */
