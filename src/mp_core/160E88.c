#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00160E88(DmeCounter *, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00160E88 */
void func_00160E88(DmeCounter *stats, u32 elapsed) {
    if (elapsed != 0) {
        stats->rate = (f32)stats->total / ((f32)elapsed / 1000.0f);
    } else {
        stats->rate = 0.0f;
    }
    if (stats->rate > stats->peakRate) {
        stats->peakRate = stats->rate;
    }
    stats->total = 0;
}
/* localdecomp:end func_00160E88 */
TEXT_FILL(1);
