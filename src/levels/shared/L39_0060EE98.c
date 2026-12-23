#include "common.h"

/* localdecomp:start func_L39_0060EE98 */
/* from the frontbin copy func_003E59C8 */
extern u8 D_L39_002E54E0_0060EE98[];
extern s32 D_L39_0024CC90;
extern void func_003E6670(void *);
extern void func_003E5928(void);
extern void func_00118ED0(void (*)(void));

/* Returns GUI page idx, constructing all five pages (empty root slots and element tables) and
   registering their exit handler on first use. */
void *func_L39_0060EE98(s32 index) {
    u8 *page;
    s32 *slot;
    s32 n, j;
    if (D_L39_0024CC90 == 0) {
        page = D_L39_002E54E0_0060EE98;
        n = 4;
        do {
            slot = (s32 *)(page + 0x50);
            for (j = 0x22; j != -1; j--) *slot++ = 0;
            func_003E6670(page + 0x1C4);
            func_003E6670(page + 0x21CC);
            page += 0x41DC;
            n--;
        } while (n != -1);
        D_L39_0024CC90 = 1;
        func_00118ED0(func_003E5928);
    }
    return D_L39_002E54E0_0060EE98 + index * 0x41DC;
}
/* localdecomp:end func_L39_0060EE98 */
