#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* localdecomp:start func_L09_003EF9B8 */
#include "vu0.h"
/*
 * Log - first wording after `debris_throw_towards_camera`'s call of `debris_spawn_us`: 124 (with --as ps2as) -
 * v.z = 345, b.z = random, qzero for the bare sq $0: 123; &b in a temporary (retail keeps it in
 * $s4): 21 - s *= random; v.x += s: 13; separate sin and cos variables: MATCH (with --as ps2as)
 */

extern Vec4f D_L09_001DF5B0;
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern u8 *debris_spawn_us(vu0_v4 *a, vu0_v4 *b, s32 c, s32 d, s32 e, s32 f, Vec4f *g, s32 h, s32 i, s32 j, f32 k, f32 l);

/* Spawns one falling piece of debris at a random point around the moby, always from height 345,
   with a random downward speed, color, life and scale. */
void spawn_falling_debris_us(struct Moby *a0) {
    vu0_v4 b;
    vu0_v4 v;
    Vec4f w;
    f32 scale;
    f32 ang;
    f32 lo;
    f32 s;
    f32 c;
    s32 col;
    s32 flag;
    s32 n;
    struct Moby *o;
    vu0_v4 *pb;

    scale = a0->scale / a0->pclass->scale;
    col = 0x44925;
    ang = rand_angle_us();
    v = *(vu0_v4 *)&a0->position;
    s = fast_cos_us(ang);
#ifdef VERSION_KR
    lo = scale * 4.0f;
    scale = scale * 8.0f;
#else
    scale = scale * 8.0f;
    lo = scale * 0.5f;
#endif
    s *= rand_range_us(lo, scale);
    v.x += s;
    c = fast_sin_us(ang);
    c *= rand_range_us(lo, scale);
    v.y += c;
    pb = &b;
    qzero(pb);
    v.z = 345.0f;
    b.z = rand_range_us(-3.0f, -0.5f) * NTSC_FRAME_TIME;
    if (rand_below_us(3) != 0) {
        col = 0xC3F24;
    }
    w = D_L09_001DF5B0;
    flag = rand_below_us(5) == 0;
    n = rand_int_us(90, 150);
    o = debris_spawn_us(&v, pb, n, flag, 0, col, &w, 0, 0x96, 0x96, 1.0f, rand_range_us(3.0f, 18.0f));
    if (o != 0) {
        o->scale = o->pclass->scale * rand_range_us(2.0f, 4.0f);
    }
}
/* localdecomp:end func_L09_003EF9B8 */
