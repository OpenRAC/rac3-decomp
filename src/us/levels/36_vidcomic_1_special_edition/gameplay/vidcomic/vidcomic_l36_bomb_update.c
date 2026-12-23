#include "common.h"
#include "names/us/levels/level_36.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L36_0031D5F0 (src/levels/36_vidcomic_1_special_edition/L36_0031D5F0.c): 0.0418879 -> 0.0349066; 0.15708 -> 0.1309 */
/* localdecomp:start func_L36_0031D0A0 */
/* Ps2EeAs only uses $gp for this if it knows the size before the use. */
__asm__(".extern D_L36_001DC804, 4");
extern f32 vidcomic_bomb_model_scale_us;
extern f32 func_0038DAB8(f32, f32);
extern void vidcomic_bomb_fly(u8 *);
extern void bouncing_bomb_tint(u8 *);

/* Per-frame update: sets the moby's scale from its class scale, and in state 0 runs
 * `vidcomic_bomb_fly`, nudges its two rotation angles toward fixed values and runs `bouncing_bomb_tint`. */
void vidcomic_l36_bomb_update(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x24);
    *(f32 *)(a0 + 0x2C) = *(f32 *)(p + 0x24) * vidcomic_bomb_model_scale_us;
    if (*(u8 *)(a0 + 0x20) == 0) {
        vidcomic_bomb_fly(a0);
        *(f32 *)(a0 + 0xF0) = func_0038DAB8(*(f32 *)(a0 + 0xF0), 0.0349065885f);
        *(f32 *)(a0 + 0xF4) = func_0038DAB8(*(f32 *)(a0 + 0xF4), 0.130899698f);
        bouncing_bomb_tint(a0);
    }
}
/* localdecomp:end func_L36_0031D0A0 */
