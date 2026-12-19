#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00160258();
extern s32 func_001602A8();
/* --- end of declarations from other files --- */

extern s32 func_00160CE8(DmeItem *);

/* localdecomp:start func_00160258 */
s32 func_00160258(DmeItem *item, s32 **out) {
    *out = 0;
    if (!func_00160CE8(item)) {
        return 2;
    }
    *out = &item->index;
    return 0;
}
/* localdecomp:end func_00160258 */

/* localdecomp:start func_001602A8 */
s32 func_001602A8(DmeItem *item, u32 *out) {
    *out = 0;
    if (!func_00160CE8(item)) {
        return 2;
    }
    *out = item->flags;
    return 0;
}
/* localdecomp:end func_001602A8 */
