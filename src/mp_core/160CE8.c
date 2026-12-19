#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00160CE8(DmeItem *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00160CE8 */
s32 func_00160CE8(DmeItem *item) {
    if (item && item->field00 && item->field04 && item->options.flags < 4) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_00160CE8 */
