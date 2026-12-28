#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_weapons.h"
#include "structs/moby_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00406CA0 */
#include "vu0.h"
extern u8 zero_vector_us_l01[8];
extern struct ParticleTypeTextures particle_type_textures_us[];
extern s32 moby_shadow_shapes_build_to_us(void *, void *);
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void vec3_lerp_us(void *, void *, void *, f32);
/* Gets points from `moby_shadow_shapes_build_to` in the scratchpad and spawns two sprite
   particles at each, a small one in core_colour and one six times larger in glow_colour. An entry
   with a second point puts them at a random spot between the two. Returns 0 when there are none.
   */
s32 moby_shape_sparks_spawn_us(void *moby, s32 arg1, s32 arg2) {
    vu0_v4 a, b, c;
    s32 count = moby_shadow_shapes_build_to_us(moby, 0);
    MobyShapePoint *p;
    s32 i;
    s32 t;
    s32 n;
    struct Particle *out;
    if (count == 0) return 0;
    p = (MobyShapePoint *)0x70000000;
    for (i = 0; i < count; i++, p++) {
        if (p->b.w == 0.0f) {
            f32 f, g;
            a = p->a;
            a.w = 1.0f;
            rand_direction_us(&b, 0.0f, p->a.w);
            vec_add_ab(&a, &a, &b);
            t = rand_range_signed_us(2.0f, 5.0f);
            f = rand_range_us(0.7f, 1.0f) * p->a.w;
            particle_spawn_sprite_us(&a, zero_vector_us_l01, (rand_int_us(10, 15)), arg1, t, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.000833333354f, 1);
            t = -(t * 2);
            n = rand_int_us(10, 15);
            g = f * 6.0f;
            out = particle_spawn_sprite_us(&a, zero_vector_us_l01, (n), arg2, t, 0x30, 0x30, BY_VERSION(g * 210000.0f, g * 210000.0f, f * 1260000.0f), 4200.0f, -0.000833333354f, 0);
            if (out) out->texture = *particle_type_textures_us[0].texture;
        } else {
            f32 f, g;
            a = p->a;
            b = p->b;
            a.w = 1.0f;
            b.w = 1.0f;
            vec3_lerp_us(&c, &a, &b, rand_range_us(0.0f, 1.0f));
            c.x += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
            c.y += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
            c.z += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
            t = rand_range_signed_us(2.0f, 5.0f);
            f = rand_range_us(0.7f, 1.0f) * p->a.w;
            particle_spawn_sprite_us(&c, zero_vector_us_l01, (rand_int_us(10, 15)), arg1, t, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.000833333354f, 1);
            t = -(t * 2);
            n = rand_int_us(10, 15);
            g = f * 6.0f;
            out = particle_spawn_sprite_us(&c, zero_vector_us_l01, (n), arg2, t, 0x30, 0x30, BY_VERSION(g * 210000.0f, g * 210000.0f, f * 1260000.0f), 4200.0f, -0.000833333354f, 0);
            if (out) out->texture = *particle_type_textures_us[0].texture;
        }
    }
    return 1;
}
/* localdecomp:end func_L01_00406CA0 */
