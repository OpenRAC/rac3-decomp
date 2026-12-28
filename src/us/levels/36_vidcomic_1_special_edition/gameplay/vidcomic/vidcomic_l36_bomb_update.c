#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_36.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vidcomic_l36_bomb_update`. Constants changed from PAL to NTSC-U: 0.0418879 ->
 * 0.0349066; 0.15708 -> 0.1309.
 */
/* localdecomp:start func_L36_0031D0A0 */
__asm__(".extern D_L36_001DC804, 4");
extern f32 vidcomic_bomb_model_scale_us;
extern f32 angle_add_us(f32, f32);
extern void vidcomic_bomb_fly(struct Moby *);
extern void bouncing_bomb_tint_us(struct Moby *);

/*
 * Per-frame update: sets the moby's scale from its class scale, and in state 0 runs
 * `vidcomic_bomb_fly`, nudges its two rotation angles toward fixed values and runs
 * `bouncing_bomb_tint_us`. Ps2EeAs only uses $gp for this if it knows the size before the use.
 */
void vidcomic_l36_bomb_update_us(struct Moby *a0) {
    struct MobyClass *p = a0->pclass;
    a0->scale = p->scale * vidcomic_bomb_model_scale_us;
    if (a0->state == 0) {
        vidcomic_bomb_fly(a0);
        a0->rotation.x = angle_add_us(a0->rotation.x, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        a0->rotation.y = angle_add_us(a0->rotation.y, DEG_TO_RAD(7.5f));
        bouncing_bomb_tint_us(a0);
    }
}
/* localdecomp:end func_L36_0031D0A0 */
