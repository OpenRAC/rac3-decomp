#include "common.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L01_004CF388);

/* localdecomp:start func_L01_004CF390 */
/* Stores a value at +0x2C of a HUD animation: what the animation drives (0 for nothing). */
void hud_anim_set_property(void *anim, s32 value) {
    *(s32 *)((u8 *)anim + 0x2C) = value;
}
/* localdecomp:end func_L01_004CF390 */

LINKER_REMNANT("asm/levels", func_L01_004CF398);

/* localdecomp:start func_L01_004CF3A0 */
/* Returns a HUD animation's time, then rewinds it to 0 and marks it as playing. */
f32 hud_anim_rewind(u8 *anim) {
    f32 old_time = *(f32 *)(anim + 24);
    *(s32 *)(anim + 24) = 0;
    anim[40] = 1;
    return old_time;
}
/* localdecomp:end func_L01_004CF3A0 */
