#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_volume_spray_textured.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/particle.h"

extern s32 moby_shadow_shapes_build_to(void *, s32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 moby_random_volume_points(void *, s32, void *, void *, f32);

/* localdecomp:start func_L01_0044A030 */
extern u8 *particle_type_textures[];

/* Sprays sprite particles from a moby's volumes like `moby_volume_spray`, with the texture picked
   by index and offset, the random speed scaled by strength, and type as the blend mode (0 picks
   one at random). */
void moby_volume_spray_textured(struct Moby *moby, vu0_v4 *drift, void *mask, s32 colour, s32 min_life, s32 max_life, s32 texture_list, s32 texture_slot, f32 strength, s32 type) {
    vu0_v4 a, b, c, d;
    vu0_v4 points[8];
    s32 count;
    s32 n, i;
    f32 r1, r2;
    struct Particle *particle;
    TexturedSprayVolume *volume;

    count = moby_shadow_shapes_build_to(moby, 0);
    if (count) {
        volume = (TexturedSprayVolume *)0x70000000;
        for (n = 0; n < count; n++, volume++) {
            if (volume->b.w == 0.0f) {
                a = volume->a;
                a.w = 1.0f;
                rand_direction(&b, 0.0f, volume->a.w);
                vec_add_ba(&a, &a, &b);
                r1 = rand_angle();
                r2 = rand_angle();
                dir_from_angles(&c, strength * 0.020000001f, r1, r2);
                vec_add_ab(&c, &c, drift);
                c.z += 0.004f;
                particle = particle_spawn_sprite(&a, &c, (rand_int(min_life, max_life) * 5 + 2) / 6, colour, 1, 0x2F, 0, 84000.0f, 168000.0f, 0.0f, 1);
                if (particle) {
                    particle->blend = type ? type : (rand_below(2) ? 0x48 : 0x44);
                    particle->texture = particle_type_textures[texture_list][texture_slot];
                }
            } else {
                a = volume->a;
                b = volume->b;
                a.w = 1.0f;
                b.w = 1.0f;
                vec3_lerp(&c, &a, &b, rand_range(0.0f, 1.0f));
                c.x += rand_range(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                c.y += rand_range(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                c.z += rand_range(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                r1 = rand_angle();
                r2 = rand_angle();
                dir_from_angles(&d, strength * 0.020000001f, r1, r2);
                vec_add_ab(&d, &d, drift);
                d.z += 0.004f;
                particle = particle_spawn_sprite(&c, &d, (rand_int(min_life, max_life) * 5 + 2) / 6, colour, 1, 0x2F, 0, 63000.00390625f, 126000.0078125f, 0.0f, 1);
                if (particle) {
                    particle->blend = type ? type : (rand_below(3) ? 0x48 : 0x44);
                    particle->texture = particle_type_textures[texture_list][texture_slot];
                }
            }
        }
    } else {
        count = moby_random_volume_points(moby, 8, points, mask, 6.0f);
        if (count) {
            for (i = 0; i < count; i++) {
                r1 = rand_angle();
                r2 = rand_angle();
                dir_from_angles(&a, 0.036000002f, r1, r2);
                vec_add_ab(&a, &a, drift);
                a.z += 0.008f;
                particle = particle_spawn_sprite(&points[i], &a, (rand_int(12, 18) * 5 + 2) / 6, colour, 1, 0x2F, 0, 84000.0f, 168000.0f, 0.0f, 1);
                if (particle) {
                    particle->blend = type ? type : (rand_below(2) ? 0x48 : 0x44);
                    particle->texture = particle_type_textures[texture_list][texture_slot];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0044A030 */

LINKER_REMNANT("asm/levels", func_L01_0044A530);
