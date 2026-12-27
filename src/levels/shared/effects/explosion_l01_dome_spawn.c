#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L01_00304018 */
extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void moby_update_bounds(struct Moby *);
/* Spawns a tinted effect moby of class 0x4A8 at p with a random rotation, starting at size 0,
   carrying the vector q, a lifetime in frames, a target size and the owner in its pvars. Returns
   it, or 0. */
struct Moby *explosion_l01_dome_spawn(s32 owner, vu0_q *position, vu0_q *direction, s32 frames, u8 red, u8 green, u8 blue, u8 alpha, f32 scale) {
    struct Moby *moby;
    struct ExplosionDomeVars *pvars;
    GatlingVec4 rotation;
    GatlingVec4 angles;
    moby = moby_spawn(1192, 128);
    if (moby != 0) {
        pvars = moby->pvar;
        angles.q = 0;
        angles.f[0] = rand_range(-3.1415927f, 3.1415927f);
        angles.f[1] = rand_range(-3.1415927f, 3.1415927f);
        angles.f[2] = rand_range(-3.1415927f, 3.1415927f);
        rotation = angles;
        moby->state = 0;
        moby->opacity = alpha;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->in_view = 1;
        moby_set_colour(moby, red, green, blue);
        pvars->unk_18 = moby->scale * scale;
        *(s32 *)&moby->scale = 0;
        pvars->owner = owner;
        *(vu0_q *)&moby->position = *position;
        *(vu0_q *)&pvars->unk_00 = *direction;
        *(GatlingVec4 *)&moby->rotation = rotation;
        pvars->alpha = alpha;
        pvars->frames = frames;
        pvars->frames2 = pvars->frames;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_00304018 */

