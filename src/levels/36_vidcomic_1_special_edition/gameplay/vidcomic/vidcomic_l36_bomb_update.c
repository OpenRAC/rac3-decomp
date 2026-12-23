#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L36_0031D5F0 */
/* Ps2EeAs only uses $gp for this if it knows the size before the use. */
__asm__(".extern D_001DC7C4, 4");
extern f32 vidcomic_bomb_model_scale;
extern f32 angle_add(f32, f32);
extern void vidcomic_bomb_fly(u8 *);
extern void bouncing_bomb_tint(u8 *);

/* Update of a thrown bomb: sets its scale and, in state 0, moves it, spins it about two axes and
   runs `bouncing_bomb_tint` on it. */
void vidcomic_l36_bomb_update(u8 *moby) {
    u8 *moby_class = *(u8 **)(moby + 0x24);
    *(f32 *)(moby + 0x2C) = *(f32 *)(moby_class + 0x24) * vidcomic_bomb_model_scale;
    if (*(u8 *)(moby + 0x20) == 0) {
        vidcomic_bomb_fly(moby);
        *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), 0.0418879058f);
        *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 0.15707963f);
        bouncing_bomb_tint(moby);
    }
}
/* localdecomp:end func_L36_0031D5F0 */
