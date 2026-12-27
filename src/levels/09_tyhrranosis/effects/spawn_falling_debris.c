#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* localdecomp:start func_L09_003F1840 */
#include "vu0.h"
/*
 * Log - first wording after `debris_throw_towards_camera`'s call of `debris_spawn`: 124 (with --as
 * ps2as) - v.z = 345, b.z = random, qzero for the bare sq $0: 123; &b in a temporary (retail keeps
 * it in $s4): 21 - s *= random; v.x += s: 13; separate sin and cos variables: MATCH (with --as
 * ps2as)
 */

extern Vec4f D_L09_001DF570;
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *debris_spawn(vu0_v4 *a, vu0_v4 *b, s32 c, s32 d, s32 e, s32 f, Vec4f *g, s32 h, s32 i, s32 j, f32 k, f32 l);

/* Spawns one falling piece of debris at a random point around the moby, always from height 345,
   with a random downward speed, color, life and scale. */
void spawn_falling_debris(struct Moby *moby) {
    vu0_v4 velocity;
    vu0_v4 position;
    Vec4f w;
    f32 scale;
    f32 angle;
    f32 min_radius;
    f32 x_offset;
    f32 y_offset;
    s32 colour;
    s32 flag;
    s32 n;
    struct Moby *debris;
    vu0_v4 *velocity_ptr;

    scale = moby->scale / moby->pclass->scale;
    colour = 0x44925;
    angle = rand_angle();
    position = *(vu0_v4 *)&moby->position;
    x_offset = fast_cos(angle);
    scale = scale * 8.0f;
    min_radius = scale * 0.5f;
    x_offset *= rand_range(min_radius, scale);
    position.x += x_offset;
    y_offset = fast_sin(angle);
    y_offset *= rand_range(min_radius, scale);
    position.y += y_offset;
    velocity_ptr = &velocity;
    qzero(velocity_ptr);
    position.z = 345.0f;
    velocity.z = rand_range(-3.0f, -0.5f) * 0.020000001f;
    if (rand_below(3) != 0) {
        colour = 0xC3F24;
    }
    w = D_L09_001DF570;
    flag = rand_below(5) == 0;
    n = rand_int(0x4B, 0x7D);
    debris = debris_spawn(&position, velocity_ptr, n, flag, 0, colour, &w, 0, 0x96, 0x96, 1.0f, rand_range(3.0f, 18.0f));
    if (debris != 0) {
        debris->scale = debris->pclass->scale * rand_range(2.0f, 4.0f);
    }
}
/* localdecomp:end func_L09_003F1840 */
