#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00160E10(void);
/* --- end of declarations from other files --- */

extern DmeStatistics D_001D39D8;
extern s32 func_00153300(DmeTime *, u32 *);
extern void func_00160E88(DmeCounter *, u32);
extern s32 func_001532B0(DmeTime *);

/* localdecomp:start func_00160E10 */
void func_00160E10(void) {
    DmeStatistics *state = &D_001D39D8;
    u32 elapsed;

    func_00153300(&state->timer, &elapsed);
    if (elapsed <= 1000U) {
        return;
    }

    func_00160E88(&state->counters[0], elapsed);
    func_00160E88(&state->counters[1], elapsed);
    func_00160E88(&state->counters[2], elapsed);
    func_00160E88(&state->counters[3], elapsed);
    func_001532B0(&state->timer);
}
/* localdecomp:end func_00160E10 */
