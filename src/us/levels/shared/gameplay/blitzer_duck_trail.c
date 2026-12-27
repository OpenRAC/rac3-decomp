#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `blitzer_duck_trail` in src/levels/shared/gameplay/gravity_turns_check.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667, frame count not scaled by 5/6.
 */
#include "vu0.h"


extern void fe_func_0038CE20(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
typedef vu0_v4 V_003DA3F0;
extern u8 *particle_type_textures_us[];

/* localdecomp:start func_L01_003D9640 */
#include "vu0.h"
extern vu0_v4 hero_gravity_down_us;
/* Scatters ten sparks along the line from position to the duck, drifting down against the world
   up. */
void blitzer_duck_trail_us(u8 *obj, vu0_q *position) {
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern s32 fe_func_00382498(s32, s32);
    extern s32 random_next_us(void);
    extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    vu0_v4 input;
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 delta;
    s32 count, frames, mode, intensity;
    s32 i;
    u32 color;
    f32 speed;
    *(vu0_q *)&input = *position;
    pos = input;
    vec_sub_ab(&delta, obj + 0x10, &input);
    vec_set_length_us(&delta, &delta, 0.1f);
    i = 9;
    while (i >= 0) {
        struct Particle *particle;
        {
            f32 n = rand_range_signed_us(1.0f, 3.0f);
            count = n;
        }
        {
            f32 scale = rand_range_us(0.2f, 1.0f);
            fe_func_0038CE20(&velocity, &hero_gravity_down_us, -(scale * 0.016666668f));
        }
        frames = fe_func_00382498(30, 55);
        {
            f32 s = rand_range_us(200.0f, 1000.0f);
            speed = s;
        }
        {
            s32 r = random_next_us();
            if (r & 2) { color = 0x104080; intensity = 64; speed += speed; }
            else { color = 0x4080FF; intensity = 80; }
        }
        particle = particle_spawn_ember_us(&pos, &velocity, frames, intensity, color, count, 31500.001953125f, speed, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &delta);
        if (particle) {
            u8 *tex = particle_type_textures_us[0x17];
            particle->texture = tex[0];
            particle->blend = intensity == 80 ? 0x48 : 0x44;
        }
        i--;
    }
}
/* localdecomp:end func_L01_003D9640 */
