#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } V_3C8138 __attribute__((aligned(16)));

/* localdecomp:start func_L19_003C8138 */
extern u8 *damage_queue_get(u8 *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_play_sound(s32, s32, u8 *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_remove(void *);

/* When the moby takes a hit it throws debris along two of its matrix axes, plays its sound and
   is removed. */
void breakable_hit_burst_update_thran(u8 *moby) {
    V_3C8138 axes[3];
    V_3C8138 axis_sum;

    if (damage_queue_get(moby, -1, 0) != 0) {
        vec_scale(&axes[0], moby + 0xC0, 0.02f);
        vec_scale(&axes[1], moby + 0xE0, 0.02f);
        vec_add_ab(&axis_sum, &axes[0], &axes[1]);
        axes[2] = axis_sum;
        axes[0] = axis_sum;
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0xFF, axes, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L19_003C8138 */
