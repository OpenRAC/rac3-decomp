#include "common.h"

/* localdecomp:start func_L39_0051F6B8 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

extern s32 func_L01_00457458(s32, s32);
extern void func_003C2880(u8 *);

/* Draw callback of the explosion moby: removes it if its entity slot is no longer held. It draws
   nothing. */
void func_L39_0051F6B8(u8 *moby) {
    Vec4 v;
    u8 *pvars;

    if (moby == 0) {
        return;
    }
    if (moby[32] == 254) {
        return;
    }
    if (moby[32] == 253) {
        return;
    }
    pvars = *(u8 **)(moby + 104);
    if (pvars == 0) {
        return;
    }
    if (!func_L01_00457458(*(s16 *)(moby + 170), *(s32 *)(pvars + 40))) {
        func_003C2880(moby);
    } else {
        v.q = *(u128_t *)(moby + 16);
        v.f[3] = 2.0f;
    }
}
/* localdecomp:end func_L39_0051F6B8 */
