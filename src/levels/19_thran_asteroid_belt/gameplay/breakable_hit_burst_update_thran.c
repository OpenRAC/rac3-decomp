#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L19_003C8138 */
extern u8 *damage_queue_get(struct Moby *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_play_sound(s32, s32, struct Moby *);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_remove(void *);

/* When the moby takes a hit it throws debris along two of its matrix axes, plays its sound and
   is removed. */
void breakable_hit_burst_update_thran(struct Moby *moby) {
    vu0_v4 axes[3];
    vu0_v4 axis_sum;

    if (damage_queue_get(moby, -1, 0) != 0) {
        vec_scale(&axes[0], moby->matrix, 0.02f);
        vec_scale(&axes[1], &moby->matrix[2], 0.02f);
        vec_add_ab(&axis_sum, &axes[0], &axes[1]);
        axes[2] = axis_sum;
        axes[0] = axis_sum;
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0xFF, axes, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L19_003C8138 */
