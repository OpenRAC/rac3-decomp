#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00446480 */
#include "vu0.h"
extern u8 D_L01_001D66B0_00446480;
__asm__(".extern D_L01_001D66B0_00446480, 16");
extern u8 *particle_type_textures_us[];
extern s32 moby_shadow_shapes_build_to_us(void *, s32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 moby_random_volume_points(void *, s32, void *, void *, f32);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 vec3_dot_us(void *, void *);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Like `moby_volume_flames`, spawning particles over a moby's volumes, but the ones on volume
   records are tinted 0xAF8080, rise more slowly and use a random one of three textures. */
void moby_burn_particles_tinted_us(u8 *obj, s32 unused, void *a2) {
    vu0_v4 va;
    vu0_v4 vb;
    vu0_v4 vc;
    vu0_v4 pts[8];
    s32 n;
    s32 m;

    n = moby_shadow_shapes_build_to_us(obj, 0);
    if (n != 0) {
        volatile FlameVolume *vr = (volatile FlameVolume *)0x70000000;
        FlameVolume *r = (FlameVolume *)vr;
        s32 i;
        for (i = 0; i < n; i++, r++) {
            struct Particle *b;
            s32 v;
            if (r->b.w == 0.0f) {
                va = r->a;
                va.w = 1.0f;
                rand_direction_us(&vb, 0.0f, r->a.w);
                vec_add_ab(&va, &va, &vb);
                {
                s32 life = rand_int_us(10, 20);
                s32 ang = rand_int_us(-10, 10);
                b = particle_spawn_flame(&va, &D_L01_001D66B0_00446480, life, 0xAF8080, ang, 0x40, 0, 0,
                                      r->a.w * 189000.0f, r->a.w * 420000.0f,
                                      rand_range_us(-1.0f, -2.0f) * 0.00027777779f);
                }
                if (b != 0) {
                    v = rand_int_us(0, 3);
                    if (v == 0) {
                        b->texture = *particle_type_textures_us[0x198 / 4];
                    } else if (v == 1) {
                        b->texture = *particle_type_textures_us[0x5C / 4];
                    } else if (v > 1) {
                        b->texture = particle_type_textures_us[0x184 / 4][0xA];
                    }
                }
            } else {
                va = r->a;
                vb = r->b;
                va.w = 1.0f;
                vb.w = 1.0f;
                vec3_lerp_us(&vc, &va, &vb, rand_range_us(0.0f, 1.0f));
                vc.x += rand_range_us(-r->a.w * 0.4f, r->a.w * 0.4f);
                vc.y += rand_range_us(-r->a.w * 0.4f, r->a.w * 0.4f);
                vc.z += rand_range_us(-r->a.w * 0.4f, r->a.w * 0.4f);
                {
                s32 life = rand_int_us(10, 20);
                s32 ang = rand_int_us(-10, 10);
                b = particle_spawn_flame(&vc, &D_L01_001D66B0_00446480, life, 0xAF8080, ang, 0x40, 0, 0,
                                      r->a.w * 189000.0f, r->a.w * 420000.0f,
                                      rand_range_us(-1.0f, -2.0f) * 0.00027777779f);
                }
                if (b != 0) {
                    v = rand_int_us(0, 3);
                    if (v == 0) {
                        b->texture = *particle_type_textures_us[0x198 / 4];
                    } else if (v == 1) {
                        b->texture = *particle_type_textures_us[0x5C / 4];
                    } else if (v > 1) {
                        b->texture = particle_type_textures_us[0x184 / 4][0xA];
                    }
                }
            }
        }
    } else {
        struct DamageRecord *h = moby_damage_record_us(obj);
        if (h != 0 && h->aim_height > 5.0f) {
            return;
        }
        m = moby_random_volume_points(obj, 8, pts, a2, 6.0f);
        if (m != 0) {
            s32 i;
            for (i = 0; i < m; i++) {
                s32 add;
                s32 j;
                vec_sub_ba(&va, &pts[i], obj + 0x10);
                vec_length_us(&va);
                vec_scale_us(&va, &va, 0.8f);
                vec_add_ab(&pts[i], &va, obj + 0x10);
                vec_set_length_us(&vb, &va, 1.0f);
                {
                    f32 d = vec3_dot_us(&vb, obj + 0xE0);
                    add = (s32)(d * d * d * d * d * d * 20.0f);
                }
                for (j = 0; j >= 0; j--) {
                    struct Particle *b;
                    {
                s32 life = rand_int_us(10, 20) + add;
                    s32 ang = rand_int_us(-10, 10);
                    b = particle_spawn_flame(&pts[i], &D_L01_001D66B0_00446480, life, 0x808080, ang, 0x40, 0, 0,
                                          63000.004f, 210000.0f,
                                          rand_range_us(-4.0f, -10.0f) * 0.00027777779f);
                }
                    if (b != 0) {
                        if (rand_below_us(3) != 0) {
                            b->texture = particle_type_textures_us[0x16C / 4][4];
                            b->blend = rand_below_us(4) != 0 ? 0x44 : 0x48;
                        } else {
                            b->texture = *particle_type_textures_us[0x16C / 4];
                            b->blend = 0x48;
                        }
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00446480 */
