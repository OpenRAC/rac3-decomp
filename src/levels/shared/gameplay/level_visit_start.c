#include "common.h"

LINKER_REMNANT("asm/levels", func_L03_0034B2F0);

/* localdecomp:start func_L03_0034B348 */
extern u8 D_001D545C;
extern u8 D_001426E0[];
extern u8 D_00142660[];
extern u8 D_001A4BE0[];
extern void func_00392DF0(s32 a0, s32 a1);
/* Records the current level number, clears a set of per-visit counters and flags, and requests a
   change to the given level. */
void func_L03_0034B348(s32 level) {
    u8 current_level = D_001D545C;
    u8 *p = D_001426E0;
    u8 *g = D_001A4BE0;
    u8 *q;
    s32 *slot;
    s32 i;
    p[80] = current_level;
    p[82] = 0;
    p[85] = 0;
    p[86] = 0;
    *(s32 *)(g + 6904) = 0;
    p[87] = 0;
    *(s32 *)(g + 6968) = 0;
    q = D_00142660;
    *(s16 *)(q + 114) = 0;
    *(s16 *)(q + 112) = 0;
    q[116] = 0;
    q[118] = 0;
    q[117] = 0;
    q[119] = 0;
    slot = (s32 *)(q + 108);
    for (i = 3; i >= 0; i--) {
        *slot-- = 0;
    }
    func_00392DF0(level, 1);
}
/* localdecomp:end func_L03_0034B348 */
