#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "common.h"

/* localdecomp:start func_L01_00376328 */
#include "vu0.h"
__asm__(".extern D_L01_001DDAE0_00376328, 4");
__asm__(".extern D_L01_001DDAE4_00376328, 4");
__asm__(".extern D_L01_001DDAF0_00376328, 4");
extern vu0_v4 hero_gravity_down_us;
__asm__(".extern D_L01_001DDAB0, 4");
extern vu0_v4 rift_trail_spark_offsets_us[] __attribute__((section(".sdata")));
extern f32 D_L01_001DDAE0_00376328;
extern f32 D_L01_001DDAE4_00376328;
extern f32 D_L01_001DDAF0_00376328;
extern f32 D_L01_001DDAF4_00376328;
extern f32 D_L01_001DDAF8_00376328;
extern f32 D_L01_001E1DE0_00376328[] __attribute__((section(".sdata")));
extern u8 *particle_type_textures_us[];
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern s32 random_next_us(void);
extern void vec_jitter_us(void *, f32);
extern struct RiftFlightTrailRecord *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern struct RiftFlightTrailRecord *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern struct RiftFlightTrailRecord *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Leaves the rift's trail while it flies: embers every 0.1 units between its old and new
   positions, an occasional fire puff in its first 60 frames, and three particles around it from
   points that rotate over time. */
void rift_flight_trail_us(struct Moby *a0, vu0_v4 *a1, vu0_v4 *a2) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 d;
    vu0_v4 m[3];
    vu0_v4 q;
    struct RiftVars *s;
    f32 len;
    s32 n;
    s32 i;
    s32 k = 0;

    from = *a1;
    s = a0->pvar;
    to = *a2;
    len = vec_length_us(s);
    pos = to;
    vec_sub_ab(&step, &from, &to);
    n = len / 0.1f;
    vec_set_length_us(&step, &step, len / (f32)n);
    for (i = 0; i < n; i++) {
        s32 spin = (s32)rand_range_signed_us(1.0f, 3.0f);
        s32 life;
        s32 alpha;
        s32 rgb;
        struct RiftFlightTrailRecord *p;
        f32 r = rand_range_us(0.1f, 0.2f);
        vec_scale_us(&vel, &hero_gravity_down_us, -(r * 0.0166666675f));
        life = rand_int_us(3, 6);
        if (random_next_us() & 2) {
            alpha = 0x60;
            rgb = 0xFF7F40;
        } else {
            alpha = 0x7F;
            rgb = 0xFF4040;
        }
        p = particle_spawn_ember_us(&pos, &vel, (life), alpha, rgb, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (p != 0) {
            p->unk_02 = *particle_type_textures_us[0x5C / 4];
            p->unk_03 = (alpha == 0x40) ? 0x48 : 0x44;
        }
    }
    if (s->timer < 0x3c && rand_below_us(2)) {
        s32 c;
        struct RiftFlightTrailRecord *p;
        vec_scale_us(&d, s, -0.0333333351f);
        c = 0x7F80DFFF;
        vec_jitter_us(&d, 0.100000009f);
        d.z += 0.0500000045f;
        if (rand_below_us(2)) {
            c = 0x7F407FFF;
        }
        p = particle_spawn_fire_puff_us(&a0->position, &d, c, 0xFF, rand_int_us(10, 0x14), 0, -1, -1, 0, 94500.0f);
        if (p != 0) {
            p->unk_2C = 0.00166666671f;
            p->unk_02 = *particle_type_textures_us[0xD4 / 4];
        }
    }
    D_L01_001E1DE0_00376328[0] = angle_add_us(D_L01_001E1DE0_00376328[0], D_L01_001DDAF0_00376328 * 0.017453292f * 0.0166666675f);
    D_L01_001E1DE0_00376328[1] = angle_add_us(D_L01_001E1DE0_00376328[1], D_L01_001DDAF4_00376328 * 0.017453292f * 0.0166666675f);
    D_L01_001E1DE0_00376328[2] = angle_add_us(D_L01_001E1DE0_00376328[2], D_L01_001DDAF8_00376328 * 0.017453292f * 0.0166666675f);
    mat3_from_euler_vu0_us(m, D_L01_001E1DE0_00376328);
    for (k = 0; k < 3; k++) {
        struct RiftFlightTrailRecord *p;
        vec_rotate_by_matrix_us(&q, &rift_trail_spark_offsets_us[k], m);
        if (s->timer >= 6) {
            vec_set_length_us(&q, &q, D_L01_001DDAE0_00376328);
        } else {
            vec_set_length_us(&q, &q, 0.0f);
        }
        vec_add_ab(&q, &q, &a0->position);
        vec_sub_ab(&d, &q, &a0->position);
        vec_set_length_us(&d, &d, D_L01_001DDAE4_00376328 * 0.0166666675f);
        p = particle_spawn_sprite_us(&q, &d, 0xf, 0x801020, (s32)rand_range_signed_us(2.0f, 5.0f), 0x6F,
                              0, 63000.004f, rand_range_us(0.119999997f, 0.180000007f) * 210000.0f, 0.0f, 6);
        if (p != 0) {
            p->unk_03 = rand_below_us(4) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_00376328 */
