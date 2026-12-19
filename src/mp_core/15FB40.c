#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0015FB40();
/* --- end of declarations from other files --- */

extern DmeItem *func_00160C88(void);
extern void func_0015FB10(SocketOptions *);
extern s32 func_00161130(s32 *, u32, u32 *, SocketOptions *, s32 *);
extern void func_00160CC8(void *);

/* localdecomp:start func_0015FB40 */
s32 func_0015FB40(DmeItem **out, u32 address, s32 port, SocketOptions *options) {
    DmeItem *entry;
    SocketOptions *settings;
    s32 result;

    *out = 0;
    entry = func_00160C88();
    if (!entry) {
        return 10;
    }

    settings = &entry->options;
    if (options)
        *settings = *options;
    else
        func_0015FB10(settings);

    entry->flags = port;
    result = func_00161130(&entry->index, address, &entry->flags, settings, &entry->cached);
    if (result) {
        func_00160CC8(entry);
        return result;
    }

    *out = entry;
    entry->field04 = 1;
    return 0;
}
/* localdecomp:end func_0015FB40 */
