#include "common.h"

/* localdecomp:start func_L03_00411778 */
extern s16 D_001A4DEE[];
extern s32 D_L03_001E6834[];

/* On the sequence frame matching arg0, stores the length of the span to arg1 in D_001A4DEE. Both
   times are 60 Hz frames converted to 50 Hz. */
void func_L03_00411778(s32 start, s32 end) {
    if (D_L03_001E6834[0] == ((s32) ((start * 5) + 2) / 6)) {
        D_001A4DEE[0] = (s16) ((s32) (((end - start) * 5) + 2) / 6);
    }
}
/* localdecomp:end func_L03_00411778 */
