#include "common.h"

/* localdecomp:start func_L19_00345E20 */
#include "vu0.h"
extern f32 D_L19_001DD2A8;
__asm__(".extern D_L19_001DD2A8, 4");
extern f32 func_0038DAB8(f32, f32);
extern void func_003C2880(void *);

/* Update of a flying piece: moves it by its velocity under gravity, spins it, and removes it
   when the counter at +0xBC runs out. */
void func_L19_00345E20(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * D_L19_001DD2A8;
    *(f32 *)(pvars + 8) = *(f32 *)(pvars + 8) - 0.006f;
    vec_add_ba(moby + 0x10, moby + 0x10, pvars);
    vec_add_ab(moby + 0xF0, moby + 0xF0, pvars + 0x10);
    *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), *(f32 *)(pvars + 0x10));
    *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x14));
    *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x18));
    moby[0xBC]--;
    if (moby[0xBC] == 0) {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L19_00345E20 */
