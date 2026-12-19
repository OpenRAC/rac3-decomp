#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00139A70 */
#include "cpu.h"
extern void *func_00139578(void);

s16 func_00139A70(s16 psm, s16 w, s16 h)
{
    u64 *gs;
    s32 bw;
    s32 bh;

    gs = func_00139578();
    bw = (w + 63) / 64;
    if (psm & 2) {
        bh = (h + 63) / 64;
    } else {
        bh = (h + 31) / 32;
    }
    if ((*gs & 0x0000FFFF0000FFFFULL) == 1) {
        return bw * bh;
    }
    return bw * bh * 2;
}
/* localdecomp:end func_00139A70 */
