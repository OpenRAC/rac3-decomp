#include "common.h"

/* localdecomp:start func_L32_0034B5A8 */
extern s32 D_L32_001DF9C0 __attribute__((section(".data")));
extern s32 D_L32_001E1960[4];
extern s32 D_L32_001E1970[4];

/* Records id in the four-entry list of this frame's targets: first frees entries left from
   earlier frames, then takes the first empty one. */
void func_L32_0034B5A8(s32 target) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_L32_001E1970[i] < D_L32_001DF9C0) {
            D_L32_001E1960[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_L32_001E1960[i] == 0) {
            D_L32_001E1960[i] = target;
            D_L32_001E1970[i] = D_L32_001DF9C0;
            return;
        }
    }
}
/* localdecomp:end func_L32_0034B5A8 */
