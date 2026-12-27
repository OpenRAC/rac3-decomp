#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `homing_rocket_trail`: the last particle call's frame count is the random
 * 0x19..0x1E itself, without PAL's 50 Hz rescaling (n * 5 + 2) / 6.
 */
/* localdecomp:start func_L12_003D3578 */
#include "vu0.h"
__asm__(".extern D_L12_001DEFAC_003D3578, 4");
extern f32 D_L12_001DEFAC_003D3578;
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern u8 *particle_spawn_smoke_us(void *, s32, void *, u32, s32, f32, f32, f32, f32);
extern void particle_spawn_growing_puff_us(void *, void *, s32, s32, s32, f32);

/* Spawns the rocket's exhaust for one frame: a smoke puff behind it and a second, grey puff
   halfway along the distance it travels. */
void homing_rocket_trail_us(struct Moby *m, struct HomingRocketVars *dir, vu0_v4 *at) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 p;
    vu0_v4 d;
    s32 r;
    u32 color;
    f32 speed;
    f32 s;

    pos = *at;
    p = m->position;
    vec_scale_us(&p, &m->matrix[0], -1.2f);
    vec_add_ab(&p, &p, &m->position);
    speed = vec_length_us(dir) * D_L12_001DEFAC_003D3578;
    vec_scale_us(&vel, &m->matrix[0], speed);
    r = rand_int_us(0x20, 0x40);
    color = 0x7F000000 | ((r + 8) << 16) | (r << 8) | r;
    particle_spawn_smoke_us(&p, rand_int_us(0, 2) - 1, &vel, color, 0, 0.25f, 0.8f, 1.01f, rand_range_us(0.75f, 1.0f) * 210000.0f);
    vec_sub_ba(&d, &m->position, &pos);
    vec_scale_us(&d, &d, 0.5f);
    vec_add_ab(&p, &p, &d);
    r = rand_int_us(0x40, 0x80);
    color = 0x40000000 | (r << 16) | (r << 8) | r;
    s = rand_range_us(1.25f, 1.75f) * 210000.0f;
    particle_spawn_growing_puff_us(&p, &vel, color, 0x101010, rand_int_us(0x19, 0x1E), s);
}
/* localdecomp:end func_L12_003D3578 */
