#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00160D28(void);
/* --- end of declarations from other files --- */

extern DmeStatistics D_001D39D8;
extern DmeTime D_001D3A10;
extern s32 func_001532B0(DmeTime *);

/* localdecomp:start func_00160D28 */
void func_00160D28(void)
{
    DmeStatistics *state = &D_001D39D8;

    state->counters[0].total = 0;
    state->counters[0].rate = 0.0f;
    state->counters[0].peakRate = 0.0f;
    state->counters[1].total = 0;
    state->counters[1].rate = 0.0f;
    state->counters[1].peakRate = 0.0f;
    state->counters[2].total = 0;
    state->counters[2].rate = 0.0f;
    state->counters[2].peakRate = 0.0f;
    state->counters[3].total = 0;
    state->counters[3].rate = 0.0f;
    state->counters[3].peakRate = 0.0f;
    func_001532B0(&state->timer);
    D_001D3A10 = state->timer;
}
/* localdecomp:end func_00160D28 */
