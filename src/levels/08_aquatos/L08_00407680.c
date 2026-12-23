#include "common.h"

/* localdecomp:start func_L08_00407680 */
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern u32 D_L08_001E60B0[];
__asm__(".extern D_L08_001E60B0, 16");
void *func_L08_00406A30(s32);

/* On level 8, while the scene mode is below 2, hides the first moby of class 0x1ADF. */
void func_L08_00407680(void) {
    u8 *moby;

    if (D_001D545C == 8) {
        if (D_L08_001E60B0[0] < 2) {
            moby = func_L08_00406A30(0x1ADF);
            if (moby != 0) {
                moby[0x31] = 0;
                *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 1;
            }
        }
    }
}
/* localdecomp:end func_L08_00407680 */

/* localdecomp:start func_L08_004076E0 */
__asm__(".extern D_001D545C, 16");
extern u32 D_L08_001E60B0[];
__asm__(".extern D_L08_001E60B0, 16");
void *func_L08_00406A30(s32);

/* On level 8, while the scene mode is below 2, shows the first moby of class 0x1ADF again. */
void func_L08_004076E0(void) {
    void *moby;

    if (D_001D545C == 8) {
        if (D_L08_001E60B0[0] <= 1) {
            moby = func_L08_00406A30(0x1ADF);
            if (moby != 0) {
                *(u8 *)((u8 *)moby + 0x31) = 1;
                *(u16 *)((u8 *)moby + 0x34) &= 0xFFFE;
            }
        }
    }
}
/* localdecomp:end func_L08_004076E0 */
