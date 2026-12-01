#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

INCLUDE_ASM("asm/levels", func_L01_00303228);

/* localdecomp:start func_L01_00303658 */
extern void *D_L01_001DFC34[];
extern void func_003CD250(void *);
extern void func_003C2880(u8 *);

void func_L01_00303658(u8 *m) {
    void **p = (void **)(*(u8 **)(m + 0x68) + 0x30);
    s32 i;

    for (i = 7; i >= 0; i--, p++) {
        if (*p != 0) {
            func_003CD250(*p);
            *p = 0;
        }
    }
    if (D_L01_001DFC34[0] == m) {
        m[0x20] = 4;
    } else {
        func_003C2880(m);
    }
}
/* localdecomp:end func_L01_00303658 */
