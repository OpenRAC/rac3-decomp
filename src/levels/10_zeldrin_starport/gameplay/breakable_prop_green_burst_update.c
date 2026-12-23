#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C7378 */
typedef int u128_t_3C7378 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C7378;
__asm__(".extern D_L10_001DE8F8, 4");
__asm__(".extern D_L10_001DE8FC, 4");
extern f32 breakable_1ebe_debris_height;
extern f32 breakable_1ebe_explosion_size;
extern u8 zero_vector_zeldrin[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32, s32, f32, f32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, leaves a class 0x1EBE moby in its
   place, sprays particles, sets off a small explosion, drops bolts and removes itself. */
void breakable_prop_remains_1ebe_update(u8 *moby) {
    V4_3C7378 offset;
    V4_3C7378 temp;
    u128_t_3C7378 zero;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0x7F, zero_vector_zeldrin, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, 0xFF, -1.0f, 0xB4, 0, 0, 0x23, 0, 3,
                          1.0f, 1.0f);
        moby_spawn_at_moby(moby, 0x1EBE, 0);
        zero = 0;
        *(u128_t_3C7378 *)&temp = zero;
        temp.z = breakable_1ebe_debris_height;
        offset = temp;
        vec_scale(&offset, &offset, 5.05025f);
        *(u128_t_3C7378 *)&temp = zero;
        temp.z = -0.14000002f;
        moby_particle_spray(moby, &offset, 0.1f, &temp, 0x14, 0, 0.18000001f, 2.525125f, 20.0f, 1.0f, 0);
        vec_scale(&offset, &offset, *(f32 *)(moby + 0x2C));
        vec_rotate_by_matrix(&offset, &offset, moby + 0xC0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        explosion_spawn(&offset, 0, 0, 0, 0, 2, 5, 0, breakable_1ebe_explosion_size * 5.05025f * 0.19801f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C7378 */

/* localdecomp:start func_L10_003C75E8 */
#include "vu0.h"
typedef int u128_t_3C75E8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C75E8;
typedef struct { u8 pad0[0x10]; u8 *f10; u8 pad14[0xD4 - 0x14]; u8 *fD4; } ParticleTextureListsView;
__asm__(".extern D_L10_001DE900, 4");
__asm__(".extern D_L10_001DE904, 4");
__asm__(".extern D_L10_001DE908, 4");
__asm__(".extern D_L10_001DE90C, 4");
__asm__(".extern D_L10_001DE910, 4");
__asm__(".extern D_L10_001DE914, 4");
extern f32 green_burst_spawn_radius;
extern f32 green_burst_rise_speed;
extern f32 green_burst_sprite_size;
extern f32 green_burst_second_sprite_size;
extern f32 D_L10_001DE910;
extern f32 D_L10_001DE914;
extern ParticleTextureListsView particle_texture_lists_zeldrin;
extern u8 zero_vector_zeldrin[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Update for a breakable prop: on damage it throws debris, bursts into green rising sprites
   around itself, drops bolts and removes itself. */
void breakable_prop_green_burst_update(u8 *moby) {
    V4_3C75E8 point;
    V4_3C75E8 velocity;
    V4_3C75E8 up;
    s32 i;
    s32 color;
    u8 *particle;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0xF, zero_vector_zeldrin, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, 0xFF, -1.0f, 0xB4, 0, 0, 0x23, 0, 3, 1.0f, 1.0f);
        *(u128_t_3C75E8 *)&up = 0;
        up.z = 1.0f;
        for (i = 0; i < 10; i++) {
            color = 0x7F00CF88;
            rand_direction(&point, green_burst_spawn_radius * 0.2f, green_burst_spawn_radius);
            vec_add_ab(&point, &point, moby + 0x10);
            vec_scale(&velocity, &up, rand_range(green_burst_rise_speed * 0.5f, green_burst_rise_speed) * 0.020000001f);
            if (rand_below(2) != 0) {
                color = 0x7F097A46;
            }
            particle = particle_spawn_spinning_sprite(&point, &velocity, 0x25, rand_int(-2, 2), color, 0xCF88, 0,
                                  green_burst_sprite_size * 0.5f * 210000.0f, green_burst_sprite_size * 210000.0f, D_L10_001DE910);
            if (particle != 0) {
                particle[2] = *particle_texture_lists_zeldrin.f10;
                particle[3] = rand_below(2) ? 0x48 : 0x44;
            }
            if (rand_below(3) == 0) {
                particle = particle_spawn_spinning_sprite(&point, &velocity, 0x25, rand_int(-2, 2), 0x7F4DBE8A, 0x4DBE8A, 0,
                                      green_burst_second_sprite_size * 0.7f * 210000.0f, green_burst_second_sprite_size * 210000.0f, D_L10_001DE914);
                if (particle != 0) {
                    particle[2] = *particle_texture_lists_zeldrin.fD4;
                    particle[3] = rand_below(2) ? 0x48 : 0x44;
                }
            }
        }
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C75E8 */

/* localdecomp:start func_L10_003C78B8 */
typedef int u128_t_3C78B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C78B8;
__asm__(".extern D_L10_001DE918, 4");
extern f32 breakable_spray_downward_height;
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Sprays two particle bursts from random points on the moby's plane of its first two axes, with
   random downward velocities, then stores a random delay of 75 to 150 frames at pvars+0. */
void breakable_prop_spray_downward(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    V4_3C78B8 base_offset;
    V4_3C78B8 point;
    V4_3C78B8 velocity;
    V4_3C78B8 temp;
    f32 scale;
    s32 i;
    s32 count;

    *(u128_t_3C78B8 *)&point = 0;
    point.z = breakable_spray_downward_height;
    base_offset = point;
    scale = 5.05025f;
    vec_scale(&base_offset, &base_offset, scale);
    for (i = 0; i < 2; i++) {
        vec_scale(&velocity, moby + 0xC0, rand_range(-1.7f, 1.7f) * scale);
        vec_add_ab(&point, &velocity, &base_offset);
        vec_scale(&velocity, moby + 0xD0, rand_range(-0.6f, 0.6f) * scale);
        vec_add_ab(&point, &velocity, &point);
        *(u128_t_3C78B8 *)&temp = 0;
        temp.x = rand_range(-1.0f, 1.0f);
        temp.y = rand_range(-1.0f, 1.0f);
        temp.z = rand_range(-2.0f, 0.0f);
        velocity = temp;
        vec_scale(&temp, moby + 0xE0, -1.0f);
        vec_add_ab(&velocity, &temp, &velocity);
        vec_set_length(&velocity, &velocity, rand_range(1.5f, 3.0f) * 0.020000001f);
        count = rand_int(3, 6);
        moby_particle_spray(moby, &point, 0.0f, &velocity, count, (i & 1) ? 3 : 0, 0.040000003f, scale * 0.5f, 15.0f, 1.0f, 0);
    }
    *pvars = (rand_int(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L10_003C78B8 */
