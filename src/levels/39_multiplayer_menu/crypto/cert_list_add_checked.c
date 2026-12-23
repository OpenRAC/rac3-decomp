#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050CC00 */
extern s32 item_alloc_copy_register(s32, void *, s32, s32 *);
extern s32 typed_entry_list_append(void *, void *, void *, s32, void *);

/* cert_list_add_checked: Adds an entry to an entry list: when a4 is given it first converts a3 through `item_alloc_copy_register`, then calls `typed_entry_list_append`. A conversion failure returns 0x803.
 * Parameters: a0 the list owner, a1 type, a2 flag, a3 the value, a4 an optional converter argument. Returns 0 or an error. */
s32 cert_list_add_checked(void *owner, void *type, void *flag, s32 value, void *conv) {
    s32 out;
    if (conv == 0) {
        out = value;
    } else if (item_alloc_copy_register(*(s32 *)owner, conv, value, &out) != 0) {
        return 0x803;
    }
    return typed_entry_list_append(owner, type, flag, out, conv);
}
/* localdecomp:end func_L39_0050CC00 */
