#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L36_0031D5F0 */
__asm__(".extern D_001DC7C4, 4");
extern f32 vidcomic_bomb_model_scale;
extern f32 angle_add(f32, f32);
extern void vidcomic_bomb_fly(struct Moby *);
extern void bouncing_bomb_tint(struct Moby *);

/*
 * Update of a thrown bomb: sets its scale and, in state 0, moves it, spins it about two axes and
 * runs `bouncing_bomb_tint` on it. Ps2EeAs only uses $gp for this if it knows the size before the
 * use.
 */
void vidcomic_l36_bomb_update(struct Moby *moby) {
    struct MobyClass *moby_class = moby->pclass;
    moby->scale = moby_class->scale * vidcomic_bomb_model_scale;
    if (moby->state == 0) {
        vidcomic_bomb_fly(moby);
        moby->rotation.x = angle_add(moby->rotation.x, 0.0418879058f);
        moby->rotation.y = angle_add(moby->rotation.y, 0.15707963f);
        bouncing_bomb_tint(moby);
    }
}
/* localdecomp:end func_L36_0031D5F0 */
