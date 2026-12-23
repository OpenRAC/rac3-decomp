#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00662B68 (src/levels/shared/L39_00662678.c) */
/* localdecomp:start func_L39_00660290 */
typedef struct {
    u32 f0;
    u32 f4;
    char p8[0x44];
    u32 f4C;
} S_662B68_A;
typedef struct {
    u8 pad[0x128];
    u32 tick;
} S_662B68_P;
extern S_662B68_P mp_network_state_us;

/* from rac4-decomp's func_0053CB70 */
/* Stores the global tick in field 4 of the record, sets field 0 high bits to the tick span of b + c
 * when c is positive, else clears them, and sets field 0x4C to tick + b. */
void guber_event_set_times_us(S_662B68_A *a, s32 b, s32 c)
{
    u32 p = mp_network_state_us.tick;
    a->f4 = p;
    if (c > 0)
        a->f0 = (a->f0 & 0x1fff) |
                ((mp_network_state_us.tick + b + c - p) << 13);
    else
        a->f0 &= 0x1fff;
    a->f4C = mp_network_state_us.tick + b;
}
/* localdecomp:end func_L39_00660290 */
