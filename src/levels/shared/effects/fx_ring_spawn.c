#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/effects/fx_ring_spawn.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"


/* declared by functions of L01_003002A8.c, which this file was cut from */
extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern void moby_update_bounds(struct Moby *);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void moby_remove(struct Moby *);

/* localdecomp:start func_L01_00301558 */

extern s32 level_custom_gravity_00301558;
extern void moby_lights_from_hero(struct Moby *);
extern void gravity_direction(u8 *, GatlingVec4 *, s32);
extern void matrix_align_to_down(u8 *, GatlingVec4 *, GatlingVec4 *);
extern void matrix_to_angles(u8 *, u8 *);

/* Spawns a ring effect (class 0x307) at pos, sized scale times its class scale, that grows by
   the factor grow and fades by fade each frame. It takes rotation if all three components are
   nonzero; otherwise, where the level has its own gravity, it lies flat to the local up. Returns
   the moby, or 0. */
struct Moby *fx_ring_spawn(GatlingVec4 *pos, GatlingVec4 *rotation, u8 fade, f32 scale, f32 grow) {
    GatlingVec4 up;
    GatlingVec4 basis[3];
    struct Moby *moby;
    struct FxRingVars *pvars;

    moby = moby_spawn(775, 128);
    if (moby != 0) {
        pvars = moby->pvar;
        moby_lights_from_hero(moby);
        moby_set_colour(moby, 40, 40, 70);
        moby->update_dist = 255;
        moby->draw_dist = 64;
        moby->scale *= scale;
        pvars->grow = grow;
        pvars->fade = fade;
        *(vu0_q *)&moby->position = pos->q;
        moby->rotation.z = rand_angle();
        if (rotation->f[0] != 0.0f && rotation->f[1] != 0.0f && rotation->f[2] != 0.0f) {
            *(vu0_q *)&moby->rotation = rotation->q;
        } else if (level_custom_gravity_00301558 != 0) {
            gravity_direction(&moby->position, &up, 0);
            matrix_align_to_down(moby->matrix, &up, basis);
            matrix_to_angles(moby->matrix, &moby->rotation);
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_00301558 */

/* localdecomp:start func_L01_003016B0 */
extern struct Moby *fx_ring_spawn(GatlingVec4 *pos, GatlingVec4 *dir, u8 type, f32 scale, f32 f13);
extern u8 zero_vector[];

/* Spawns a ring effect at position with the fixed rotation at `zero_vector` (zero, so it stands
   level) and the given fade. The scale and growth floats are passed through from the caller. */
void fx_ring_spawn_level(s32 position, u8 fade) {
    ((void (*)(s32 position, u8 *fade, u8 a2))fx_ring_spawn)(position, zero_vector, fade);
}
/* localdecomp:end func_L01_003016B0 */

/* localdecomp:start func_L01_003016D8 */
extern s32 level_custom_gravity[];

/* Update of the ring effect: multiplies its size by its growth, realigns it to the local up
   where the level has its own gravity, and lowers its opacity by the fade, removing it when it
   runs out. */
void fx_ring_update(struct Moby *moby) {
    s32 own_gravity;
    struct FxRingVars *pvars;
    u8 *matrix;
    GatlingVec4 up;
    GatlingVec4 basis[3];
    f32 scale;
    s32 opacity;

    own_gravity = level_custom_gravity[0];
    pvars = moby->pvar;
    scale = moby->scale * pvars->grow;
    moby->scale = scale;
    if (own_gravity != 0) {
        matrix = moby->matrix;
        gravity_direction(&moby->position, &up, 0);
        matrix_align_to_down(matrix, &up, &basis[0]);
        matrix_to_angles(matrix, &moby->rotation);
    }
    opacity = moby->opacity - pvars->fade;
    moby->opacity = opacity;
    if (!(pvars->fade < (u8)opacity)) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003016D8 */

/* localdecomp:start func_L01_00301788 */
/* Returns 1 while the moby is in state 1, which for a nanotech holder means it is still riding
   its crate. */
s32 nanotech_holder_is_riding(struct Moby *moby) {
    return moby->state == 1;
}
/* localdecomp:end func_L01_00301788 */
