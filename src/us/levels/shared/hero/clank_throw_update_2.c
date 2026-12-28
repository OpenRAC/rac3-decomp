#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

extern ClankThrowShot *clank_throw_spawn_us(void *, void *, void *);

/* localdecomp:start func_L19_003AD7D8 */
#include "vu0.h"

extern vu0_v4 D_L19_001E8E60_003AD7D8;
extern u8 *moby_spawn_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void moby_follow_parent(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
ClankThrowShot; /* func_L19_003AF1D0 declares this function as Eff_003AF1D0 *(void *, void *, void *) */

/* Spawns the thrown projectile (class 0x1AB7) at origin with the given velocity and a random
   spin, and returns it, or 0 if no moby is free. If something is just behind the start point, it
   starts from a fixed hit point with the velocity reversed. */
ClankThrowShot *clank_throw_spawn_us(void *a0, void *a1, void *a2) {
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    struct Moby *m;
    struct ClankThrowRecord *d;
    vu0_q q;

    m = moby_spawn_us(0x1AB7, 0x80);
    if (m != 0) {
        d = m->pvar;
        d->unk_00 = 0xC8;
        d->unk_08 = rand_range_us(-(DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME), DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        *(vu0_q *)&d->unk_20 = *(vu0_q *)a2;
        moby_follow_parent(m, a0);
        q = *(vu0_q *)a1;
        *(vu0_q *)&m->position = q;
        *(vu0_q *)v10 = q;
        vec_set_length_us(v0, &d->unk_20, -0.5f);
        vec_add_ab(v0, v0, v10);
        if (coll_line_us(v0, v10, 2, 0, 0) != 0) {
            m->position = D_L19_001E8E60_003AD7D8;
            vec_scale_us(&d->unk_20, &d->unk_20, -1.0f);
        }
        moby_set_state(m, 0, 0);
    }
    return (ClankThrowShot *)m;
}
/* localdecomp:end func_L19_003AD7D8 */
