#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/shared_ui_records.h"
#include "structs/globals_camera.h"
#include "structs/ui_types.h"
#include "structs/particle.h"
#include "structs/enemy.h"


/*
 * NTSC-U version of `death_flames_spawn` in src/levels/shared/ui/death_list_update.c: particle
 * lifetimes and rates use 60 Hz.
 */
/* localdecomp:start func_L01_003148F0 */
typedef struct {
    /* 0x00 */ vu0_v4 a, b;
} DeathFlamesSpawnScratch;
extern u8 zero_vector_us_l01[8];
extern u8 particle_type_textures_us[];
extern s32 current_view_index_us;
extern struct CameraTransform camera_transform_us[];
extern f32 D_L01_001DC7C0;
__asm__(".extern D_L01_001DC7C0, 4");
extern s32 death_flames_smoke_texture_type_us;
__asm__(".extern D_L01_001DC7CC, 4");
extern s32 death_flames_smoke_color_us;
__asm__(".extern D_L01_001DC7C8, 4");

/* Spawns flames on a dying moby, on its collision shapes or surface points: orange and red
   sparks, with dark smoke particles on capsules. Does nothing when the moby has no record at
   pvars+0x10; `colors` and `t` are not used. */
void death_flames_spawn_us(u8 *obj, DeathColorPair *colors, f32 t) {
    extern struct HitReaction *moby_reaction_vars(void *);
    extern s32 moby_shadow_shapes_build_to_us(void *, s32);
    extern void rand_direction_us(void *, f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern s32 moby_random_volume_points(void *, s32, void *, s32, f32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 pts[16];
    struct HitReaction *r;
    s32 count;
    s32 num;
    s32 k;
    s32 n;
    struct DeathFlamesSpawnRecord *g;

    r = moby_reaction_vars(obj);
    if (r == 0) {
        return;
    }
    count = moby_shadow_shapes_build_to_us(obj, 0);
    if (count != 0) {
        DeathFlamesSpawnScratch *e = (DeathFlamesSpawnScratch *)0x70000000;

        for (k = 0; k < count; k++, e++) {
            f32 size;

            g = particle_type_textures_us;
            if (e->b.w == 0.0f) {
                struct Particle *p;

                a = e->a;
                a.w = 1.0f;
                rand_direction_us(&b, 0.0f, e->a.w);
                vec_add_ab(&a, &a, &b);
                n = rand_range_signed_us(2.0f, 5.0f);
                size = rand_range_us(0.7f, 1.0f) * e->a.w;
                particle_spawn_sprite_us(&a, zero_vector_us_l01, rand_int_us(10, 15), 0x407FFF, n, 0x7F,
                                  0x7F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                p = particle_spawn_sprite_us(&a, zero_vector_us_l01, rand_int_us(10, 15), 0x20FF, n, 0x30,
                                      0x30, BY_VERSION((size *= 6.0f) * 210000.0f, (size *= 6.0f) * 210000.0f, size * 6.0f * 210000.0f), 0.02f * 210000.0f, -0.00083333335f, 0);
                if (p != 0) {
                    p->texture = *(u8 *)g->unk_198;
                }
            } else {
                struct Particle *p;

                a = e->a;
                b = e->b;
                a.w = 1.0f;
                b.w = 1.0f;
                vec3_lerp_us(&c, &a, &b, rand_range_us(0.0f, 1.0f));
                c.x += rand_range_us(-e->a.w * 0.4f, e->a.w * 0.4f);
                c.y += rand_range_us(-e->a.w * 0.4f, e->a.w * 0.4f);
                c.z += rand_range_us(-e->a.w * 0.4f, e->a.w * 0.4f);
                n = rand_range_signed_us(2.0f, 5.0f);
                size = rand_range_us(0.7f, 1.0f) * e->a.w;
                p = particle_spawn_sprite_us(&c, zero_vector_us_l01, rand_int_us(10, 15), 0, n, 0x4F,
                                      0x4F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                if (p != 0) {
                    p->texture = *((u8 **)g)[death_flames_smoke_texture_type_us];
                    p->blend = 0x44;
                }
                p = particle_spawn_sprite_us(&c, zero_vector_us_l01, rand_int_us(10, 15), death_flames_smoke_color_us, n, 0x20,
                                      0x10, size * 4.0f * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (p != 0) {
                    p->texture = *(u8 *)g->unk_D4;
                }
            }
        }
        return;
    }
    num = moby_random_volume_points(obj, 0x10, pts, r->effect_amount, D_L01_001DC7C0);
    {
        f32 ang;
        f32 speed;
        f32 dir;
        s32 j;
        struct DeathFlamesSpawnRecord *g2;

        ang = fast_atan2_us(camera_transform_us[current_view_index_us].pos - ((vu0_v4 *)(obj + 0x10))->x,
                            camera_transform_us[current_view_index_us].y - ((vu0_v4 *)(obj + 0x10))->y);
        for (j = 0; j < num; j++) {
            f32 size;
            struct Particle *p;
            n = rand_range_signed_us(2.0f, 5.0f);
            size = rand_range_us(0.6f, 1.0f) * 0.1f;
            speed = rand_range_us(9.0f, 12.0f);
            dir = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
#ifdef VERSION_KR
            a.x = fast_cos_us(dir) * NTSC_FRAME_TIME;
            a.x *= speed;
            a.y = fast_sin_us(dir) * NTSC_FRAME_TIME;
            a.y *= speed;
#else
            speed *= NTSC_FRAME_TIME;
            a.x = fast_cos_us(dir) * speed;
            a.y = fast_sin_us(dir) * speed;
#endif
            a.z = 0.0f;
            a.z = rand_range_us(0.0f, 12.0f) * NTSC_FRAME_TIME;
            particle_spawn_sprite_us(&pts[j], zero_vector_us_l01, rand_int_us(30, 50), 0x407FFF, n, 0x7F,
                              0x7F, size * 210000.0f, 0.01f * 210000.0f, 0.00083333335f, 1);
            g2 = particle_type_textures_us;
            n *= -2;
            p = particle_spawn_sprite_us(&pts[j], zero_vector_us_l01, rand_int_us(30, 50), 0x20FF, n, 0x30,
                                  0x30, BY_VERSION((size *= 6.0f) * 210000.0f, (size *= 6.0f) * 210000.0f, size * 6.0f * 210000.0f), 0.02f * 210000.0f, 0.00083333335f, 0);
            if (p != 0) {
                p->texture = *(u8 *)g2->unk_D4;
            }
        }
    }
}
/* localdecomp:end func_L01_003148F0 */
