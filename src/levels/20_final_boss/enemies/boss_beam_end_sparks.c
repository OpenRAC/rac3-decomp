#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"


/* localdecomp:start func_L20_003E5058 */
#include "vu0.h"
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* Throws two sparkles from the far end of a boss beam (its start at pvars +0x10 plus its
   direction at length +0x30), each with a small random velocity and size. */
void boss_beam_end_sparks(struct Moby *moby) {
    struct BossBeamVars *pvars = moby->pvar;
    vu0_v4 velocity;
    vu0_v4 end_pos;
    f32 size;
    s32 i;

    for (i = 0; i < 2; i++) {
        vec_random_direction_length(&velocity, 0.120000005f, 0.20000002f);
        size = rand_range(1.0f, 2.0f);
        vec_set_length(&end_pos, pvars, pvars->length);
        vec_add_ba(&end_pos, &pvars->pos, &end_pos);
        particle_spawn_sparkle(&end_pos, 8, size, size, 0x7F070760, 0, rand_int(-3, 3), &velocity, 0.0f, 0);
    }
}
/* localdecomp:end func_L20_003E5058 */
