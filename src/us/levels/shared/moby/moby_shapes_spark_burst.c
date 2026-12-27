#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L08_004038A8 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ vu0_v4 a, b;
} MobyShape;
typedef struct {
    /* 0x00 */ u8 pad[0xD4];
    /* 0xD4 */ u8 *bytes;
} G_00406AB0;
extern G_00406AB0 D_L08_0021EB18_004038A8;
extern u8 D_L08_001D66B0_004038A8;
extern s32 moby_shadow_shapes_build_to_us(void *, s32);
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Scatters two sprites of the two colors, count times in each of the moby's shapes (spheres, or
   segments when the second point's w is set; probably its collision volume). low and high bound
   the random size, scale stretches their lifetime. Returns 0 if the moby has no shapes. */
s32 moby_shapes_spark_burst_us(void *source, s32 color1, s32 color2, s32 count, f32 low, f32 high, f32 scale) {
    vu0_v4 a, b, c;
    s32 total = moby_shadow_shapes_build_to_us(source, 0);
    s32 lo, hi, i, j;
    f32 inv;
    struct Particle *out;
    MobyShape *p;

    if (total != 0) {
        lo = (s32)(scale * 10.0f);
        hi = (s32)(scale * 15.0f);
        inv = 1.0f / scale;
        p = (MobyShape *)0x70000000;
        for (i = 0; i < total; i++, p++) {
            for (j = 0; j < count; j++) {
                if (p->b.w == 0.0f) {
                    s32 n, k;
                    f32 size;
                    a = p->a;
                    a.w = 1.0f;
                    rand_direction_us(&b, 0.0f, p->a.w);
                    vec_add_ab(&a, &a, &b);
                    n = (s32)rand_range_signed_us(2.0f, 5.0f);
                    size = rand_range_us(low, high) * p->a.w;
                    k = rand_int_us(lo, hi);
                    particle_spawn_sprite_us(&a, &D_L08_001D66B0_004038A8, k, color1, n, 127, 127, size * 210000.0f, 2100.0f, inv * -3.0f * 0.00027777778f, 1);
                    n = -(n * 2);
                    k = rand_int_us(lo, hi);
                    out = particle_spawn_sprite_us(&a, &D_L08_001D66B0_004038A8, k, color2, n, 48, 48, size * 6.0f * 210000.0f, 4200.0f, inv * -3.0f * 0.00027777778f, 0);
                    if (out) {
                        out->texture = D_L08_0021EB18_004038A8.bytes[0];
                    }
                } else {
                    s32 n, k;
                    f32 size;
                    a = p->a;
                    b = p->b;
                    a.w = 1.0f;
                    b.w = 1.0f;
                    vec3_lerp_us(&c, &a, &b, rand_range_us(0.0f, 1.0f));
                    c.x += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
                    c.y += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
                    c.z += rand_range_us(-p->a.w * 0.4f, p->a.w * 0.4f);
                    n = (s32)rand_range_signed_us(2.0f, 5.0f);
                    size = inv * (rand_range_us(low, high) * p->a.w);
                    k = rand_int_us(lo, hi);
                    particle_spawn_sprite_us(&c, &D_L08_001D66B0_004038A8, k, color1, n, 127, 127, size * 210000.0f, 2100.0f, inv * -3.0f * 0.00027777778f, 1);
                    n = -(n * 2);
                    k = rand_int_us(lo, hi);
                    out = particle_spawn_sprite_us(&c, &D_L08_001D66B0_004038A8, k, color2, n, 48, 48, size * 6.0f * 210000.0f, 4200.0f, inv * -3.0f * 0.00027777778f, 0);
                    if (out) {
                        out->texture = D_L08_0021EB18_004038A8.bytes[0];
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L08_004038A8 */
