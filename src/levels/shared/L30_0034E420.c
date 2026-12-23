#include "common.h"

/* localdecomp:start func_L30_0034E420 */
extern void func_003C2F58(void *, s32, void *);
/* Writes the world position of a pickup's glow point, which model point being chosen by its type
   (pvars+0x14). */
void func_L30_0034E420(void *moby, void *out) {
    u8 *pvars = *(u8 **)((u8 *)moby + 104);
    if (*(s32 *)(pvars + 20) == 1) {
        func_003C2F58(moby, 0, out);
    }
    if (*(s32 *)(pvars + 20) == 4) {
        func_003C2F58(moby, 0, out);
    }
    if (*(s32 *)(pvars + 20) == 3) {
        func_003C2F58(moby, 1, out);
    }
    if (*(s32 *)(pvars + 20) == 2) {
        func_003C2F58(moby, 1, out);
    }
}
/* localdecomp:end func_L30_0034E420 */

/* localdecomp:start func_L30_0034E4D0 */
extern s32 D_L30_001DD4F0[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD4F0, 4");
extern s32 D_L30_001DD500[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD500, 4");
extern s32 D_L30_001DD510[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD510, 4");
extern s32 D_L30_001DD520[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD520, 4");
/* Returns color number index (0-2) for a pickup's type, or 0 for an unknown type or index. */
s32 func_L30_0034E4D0(void *moby, u32 index) {
    u8 *pvars = *(u8 **)((u8 *)moby + 104);
    if (index >= 3) {
        return 0;
    }
    if (*(s32 *)(pvars + 20) == 1) {
        return D_L30_001DD4F0[index];
    }
    if (*(s32 *)(pvars + 20) == 4) {
        return D_L30_001DD500[index];
    }
    if (*(s32 *)(pvars + 20) == 3) {
        return D_L30_001DD510[index];
    }
    if (*(s32 *)(pvars + 20) == 2) {
        return D_L30_001DD520[index];
    }
    return 0;
}
/* localdecomp:end func_L30_0034E4D0 */
