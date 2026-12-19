#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00179498(ChannelOwner *, ChannelSummary *);
/* --- end of declarations from other files --- */

extern s32 func_0017B778(void *);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start func_00179498 */
void func_00179498(ChannelOwner *owner, ChannelSummary *out) {
    out->type = owner->type;
    func_00120D28(out->name, owner->name, sizeof(out->name));
    out->name[59] = 0;
    out->count = func_0017B778(&owner->chain);
}
/* localdecomp:end func_00179498 */
