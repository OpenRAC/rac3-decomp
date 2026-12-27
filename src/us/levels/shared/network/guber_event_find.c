#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00660290 */
typedef struct {
    u32 unk_00;
    u32 unk_04;
    char unk_08[0x44];
    u32 unk_4C;
} S_662B68_A;
extern struct MpNetworkState mp_network_state_us;

/* from rac4-decomp's func_0053CB70 */
/* Stores the global tick in field 4 of the record, sets field 0 high bits to the tick span of b + c
 * when c is positive, else clears them, and sets field 0x4C to tick + b. */
void guber_event_set_times_us(S_662B68_A *a, s32 b, s32 c)
{
    u32 p = mp_network_state_us.time;
    a->unk_04 = p;
    if (c > 0)
        a->unk_00 = (a->unk_00 & 0x1fff) |
                ((mp_network_state_us.time + b + c - p) << 13);
    else
        a->unk_00 &= 0x1fff;
    a->unk_4C = mp_network_state_us.time + b;
}
/* localdecomp:end func_L39_00660290 */
