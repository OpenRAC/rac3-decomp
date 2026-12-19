#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017ADA0(PeerRoom *);
/* --- end of declarations from other files --- */

extern void func_00178E10(u32 *);

/* localdecomp:start func_0017ADA0 */
void func_0017ADA0(PeerRoom *list) {
    s32 i;

    for (i = 0; i < list->count; i++) {
        func_00178E10((u32 *)&list->entries[i]);
    }
}
/* localdecomp:end func_0017ADA0 */
