#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003E3308 */
#include "vu0.h"
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* Throws two sparkles from the far end of a boss beam (its start at pvars +0x10 plus its
   direction at length +0x30), each with a small random velocity and size. */
void boss_beam_end_sparks_us(struct Moby *a0) {
    struct BossBeamVars *p = a0->pvar;
    vu0_v4 col;
    vu0_v4 pos;
    f32 s;
    s32 i;

    for (i = 0; i < 2; i++) {
        vec_random_direction_length(&col, 0.10000001f, 0.1666666716f);
        s = rand_range_us(1.0f, 2.0f);
        vec_set_length_us(&pos, p, p->length);
        vec_add_ba(&pos, &p->pos, &pos);
        particle_spawn_sparkle(&pos, 10, s, s, 0x7F070760, 0, rand_int_us(-3, 3), &col, 0.0f, 0);
    }
}
/* localdecomp:end func_L20_003E3308 */
