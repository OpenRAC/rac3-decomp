#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00160220();
/* --- end of declarations from other files --- */

extern void *func_0011D380(void *, const void *, u32);
extern DmeStatistics D_001D39D8;
extern void func_00160E10(void);

/* localdecomp:start func_00160220 */
void func_00160220(void *dst) {
    func_00160E10();
    func_0011D380(dst, &D_001D39D8, sizeof(D_001D39D8));
}
/* localdecomp:end func_00160220 */
