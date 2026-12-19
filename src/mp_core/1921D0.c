#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001921D0 */
typedef struct {
    s8 d[12];
} Days_13AB10;

extern Days_13AB10 D_001C28D0;

void func_001921D0(u8 *t)
{
    Days_13AB10 days;
    s32 y;

    y = t[7];
    days = D_001C28D0;
    t[5]++;
    if ((y & 3) == 0) {
        days.d[1] = 29;
    }
    if (days.d[t[6] - 1] < t[5]) {
        t[5] = 1;
        t[6]++;
        if (t[6] == 13) {
            if (t[7] == 99) {
                t[7] = 0;
            } else {
                t[7]++;
            }
            t[6] = 1;
        }
    }
}
/* localdecomp:end func_001921D0 */
