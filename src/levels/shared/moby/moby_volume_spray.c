#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_volume_spray.h"

/* localdecomp:start func_L01_00449BA8 */
#include "vu0.h"

typedef struct {
    vu0_v4 a;
    vu0_v4 b;
} SprayVolume;
typedef struct { u8 pad0[0x1A0]; u8 *tex; } SprayTextureTable;
extern SprayTextureTable particle_type_textures;
extern s32 func_003C2B88(void *, s32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 moby_random_volume_points(void *, s32, void *, void *, f32);

/* Sprays sprite particles from a moby's volumes: one per volume record, or else from up to 8
   random points inside them. Each gets a small random velocity added to drift and a life between
   min_life and max_life (in 60ths). */
void moby_volume_spray(void *moby, vu0_v4 *drift, void *mask, s32 colour, s32 min_life, s32 max_life) {
    vu0_v4 a, b, c, d;
    vu0_v4 points[8];
    s32 count;
    s32 n;
    s32 i;
    f32 r1, r2;
    u8 *particle;
    SprayVolume *volume;

    count = func_003C2B88(moby, 0);
    if (count) {
        volume = (SprayVolume *)0x70000000;
        for (n = 0; n < count; n++, volume++) {
            if (volume->b.w == 0.0f) {
                *(vu0_q *)&a = *(vu0_q *)&volume->a;
                a.w = 1.0f;
                r1 = rand_angle();
                r2 = rand_angle();
                dir_from_angles(&c, 0.008f, r1, r2);
                vec_add_ab(&c, &c, drift);
                c.z += 0.008f;
                rand_direction(&b, 0.0f, volume->a.w);
                vec_add_ab(&a, &a, &b);
                particle = particle_spawn_sprite(&a, &c, (rand_int(min_life, max_life) * 5 + 2) / 6, colour, rand_below(10), 0x2F, 0, 63000.00390625f, 105000.0f, 0.0f, 1);
            } else {
                *(vu0_q *)&a = *(vu0_q *)&volume->a;
                *(vu0_q *)&b = *(vu0_q *)&volume->b;
                a.w = 1.0f;
                b.w = 1.0f;
                vec3_lerp(&c, &a, &b, rand_range(0.0f, 1.0f));
                c.x += rand_range(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                c.y += rand_range(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                c.z += rand_range(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                r1 = rand_angle();
                r2 = rand_angle();
                dir_from_angles(&d, 0.008f, r1, r2);
                vec_add_ab(&d, &d, drift);
                d.z += 0.008f;
                particle = particle_spawn_sprite(&c, &d, (rand_int(min_life, max_life) * 5 + 2) / 6, colour, rand_below(10), 0x2F, 0, 63000.00390625f, 105000.0f, 0.0f, 1);
            }
            if (particle) {
                particle[3] = 0x48;
                particle[2] = particle_type_textures.tex[rand_below(4)];
            }
        }
    } else {
        count = moby_random_volume_points(moby, 8, points, mask, 6.0f);
        if (count) {
            for (i = 0; i < count; i++) {
                r1 = rand_angle();
                r2 = rand_angle();
                dir_from_angles(&a, 0.008f, r1, r2);
                vec_add_ab(&a, &a, drift);
                a.z += 0.008f;
                particle = particle_spawn_sprite(&points[i], &a, (rand_int(min_life, max_life) * 5 + 2) / 6, colour, rand_below(10), 0x2F, 0, 42000.0f, 84000.0f, 0.0f, 1);
                if (particle) {
                    particle[3] = 0x48;
                    particle[2] = particle_type_textures.tex[rand_below(4)];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00449BA8 */
