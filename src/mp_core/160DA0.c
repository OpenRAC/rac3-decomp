#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00160DA0(u32, u32, u32);
/* --- end of declarations from other files --- */

extern DmeStatistics D_001D39D8;
extern void func_00160E10(void);

/* localdecomp:start func_00160DA0 */
void func_00160DA0(u32 first, u32 second, u32 extra) {
    if (first != 0) {
        D_001D39D8.counters[0].total++;
        D_001D39D8.counters[1].total += first + extra;
    }
    if (second != 0) {
        D_001D39D8.counters[2].total++;
        D_001D39D8.counters[3].total += second + extra;
    }
    func_00160E10();
}
/* localdecomp:end func_00160DA0 */
