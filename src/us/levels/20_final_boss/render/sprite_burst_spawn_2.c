#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_U_L20_003F27E0 */
extern u8 *final_boss_particle_texture_lists_us[];
extern u32 eruption_rock_unused_color_a_us, eruption_rock_unused_color_b_us;
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void vec_random_direction_length(f32 *, f32, f32);

/*
 * Throws one rock of the eruption up in a random direction, with a random size, life and texture.
 */
void eruption_rock_spawn_us(void *a0) {
    vu0_v4 v;
    f32 size;
    u32 col;
    struct Particle *e;
    vec_random_direction_length(&v.x, 0.016666668f, 0.041666668f);
    v.z = fabs_asm(v.z) + rand_range_us(7.0f, 10.5f) * 0.016666668f;
    size = rand_range_us(0.06f, 0.22f);
    /* The default colour is overwritten, but its random draw is retained. */
    col = rand_below_us(3) ? eruption_rock_unused_color_a_us : eruption_rock_unused_color_b_us;
    col = rand_below_us(3) ? 0x263438 : 0x273538;
    e = particle_spawn_sprite_us(
        a0, &v, rand_int_us(90, 150), col, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.0043333336f, 0);
    if (e != 0) {
        e->texture = final_boss_particle_texture_lists_us[0x184 / 4][rand_below_us(3) + 10];
        e->blend = 0x44;
    }
}
/* localdecomp:end func_U_L20_003F27E0 */
