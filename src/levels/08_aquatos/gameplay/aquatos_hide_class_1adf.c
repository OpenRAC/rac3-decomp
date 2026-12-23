#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_00407680 */
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u32 D_L08_001E60B0[];
__asm__(".extern D_L08_001E60B0, 16");
void *moby_find_class(s32);

/* On level 8, while the scene mode is below 2, hides the first moby of class 0x1ADF. */
void aquatos_hide_class_1adf(void) {
    u8 *moby;

    if (level_current == 8) {
        if (D_L08_001E60B0[0] < 2) {
            moby = moby_find_class(0x1ADF);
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
void *moby_find_class(s32);

/* On level 8, while the scene mode is below 2, shows the first moby of class 0x1ADF again. */
void aquatos_show_class_1adf(void) {
    void *moby;

    if (level_current == 8) {
        if (D_L08_001E60B0[0] <= 1) {
            moby = moby_find_class(0x1ADF);
            if (moby != 0) {
                *(u8 *)((u8 *)moby + 0x31) = 1;
                *(u16 *)((u8 *)moby + 0x34) &= 0xFFFE;
            }
        }
    }
}
/* localdecomp:end func_L08_004076E0 */
