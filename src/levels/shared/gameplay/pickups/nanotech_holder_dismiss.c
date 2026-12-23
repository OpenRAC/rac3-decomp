#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00303658 */
extern void *D_L01_001DFC34[];
extern void func_003CD250(void *);
extern void func_003C2880(u8 *);

/* Frees the holder's eight orb particles, then removes the holder, except the first holder,
   which goes to state 4 and stays. */
void func_L01_00303658(u8 *moby) {
    void **orb = (void **)(*(u8 **)(moby + 0x68) + 0x30);
    s32 i;

    for (i = 7; i >= 0; i--, orb++) {
        if (*orb != 0) {
            func_003CD250(*orb);
            *orb = 0;
        }
    }
    if (D_L01_001DFC34[0] == moby) {
        moby[0x20] = 4;
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L01_00303658 */
