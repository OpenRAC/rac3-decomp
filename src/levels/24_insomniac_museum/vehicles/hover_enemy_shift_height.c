#include "common.h"
#include "names/levels/level_24.h"

/* localdecomp:start func_L24_0035A550 */
/* Raises the hover height value at pvars +0x1BC by the given amount and lowers the two offsets
   at +0x1F4 and +0x1FC by the same, so a jump of the moby's position does not disturb its
   hovering. */
void hover_enemy_shift_height(void *moby, f32 dz) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    *(f32 *)((u8 *)pvars + 0x1BC) = (f32) ((*(f32 *)((u8 *)pvars + 0x1BC)) + dz);
    *(f32 *)((u8 *)pvars + 0x1F4) = (f32) ((*(f32 *)((u8 *)pvars + 0x1F4)) - dz);
    *(f32 *)((u8 *)pvars + 0x1FC) = (f32) ((*(f32 *)((u8 *)pvars + 0x1FC)) - dz);
}
/* localdecomp:end func_L24_0035A550 */
