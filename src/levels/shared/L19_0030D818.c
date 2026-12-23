#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L19_0030D818 */
void func_L01_004450F0(void *, s32, s32);
s32 func_L01_00456250(void *);
void func_L01_004AA7E8(void *, s32);

/* An invisible blocker that follows the moby's triggered flag: hidden with no collision at
   first, solid while triggered, and passable again once the flag clears. */
void func_L19_0030D818(void *moby) {
    u8 state;

    state = *(u8 *)((u8 *)moby + 0x20);
    switch (state) {                              /* irregular */
    case 0:
        func_L01_004450F0(moby, 1, -1);
        *(s32 *)((u8 *)moby + 0x98) = 0;
        *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
        func_L01_004AA7E8(moby, 1);
        return;
    case 1:
        if (func_L01_00456250(moby) != 0) {
            func_L01_004450F0(moby, 2, -1);
            *(s32 *)((u8 *)moby + 0x98) = (s32) (*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x24))) + 0x10));
            return;
        }
        return;
    case 2:
        if (func_L01_00456250(moby) == 0) {
            func_L01_004450F0(moby, 1, -1);
            *(s32 *)((u8 *)moby + 0x98) = 0;
        }
        break;
    }
}
/* localdecomp:end func_L19_0030D818 */

/* localdecomp:start func_L19_0030D8F8 */
extern s32 func_00382380(s32, s32, s32);

/* Returns whether a point lies inside the cuboid whose index is at pvar +0x70 of the moby. */
s32 func_L19_0030D8F8(u8 *moby, s32 point) {
    return func_00382380(point, *(s32 *)(*(u8 **)(moby + 104) + 112), 0) != 0;
}
/* localdecomp:end func_L19_0030D8F8 */
