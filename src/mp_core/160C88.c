#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern DmeItem *func_00160C88(void);
/* --- end of declarations from other files --- */

extern s32 func_00152150(void *, unsigned long);

/* localdecomp:start func_00160C88 */
DmeItem *func_00160C88(void) {
    DmeItem *entry = 0;

    func_00152150(&entry, 32);
    if (!entry) {
        return 0;
    }
    entry->field00 = 1;
    return entry;
}
/* localdecomp:end func_00160C88 */
