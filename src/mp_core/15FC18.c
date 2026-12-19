#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0015FC18();
/* --- end of declarations from other files --- */

extern s32 func_00160CE8(DmeItem *);
extern void func_001614A0(s32);
extern void func_00160CC8(void *);

/* localdecomp:start func_0015FC18 */
void func_0015FC18(DmeItem *item) {
    if (func_00160CE8(item)) {
        func_001614A0(item->index);
        item->field04 = 0;
        item->field00 = 0;
        func_00160CC8(item);
    }
}
/* localdecomp:end func_0015FC18 */
