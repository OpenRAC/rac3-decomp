#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/particle.h"

#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void impact_burst_spawn_us(void *, s32, s32, s32, void *);
extern f32 rand_angle_us(void);

/* localdecomp:start func_L19_003D0B20 */
__asm__(".extern D_L19_001DEC78, 4");
__asm__(".extern D_L19_001DEC80_003D0B20, 4");
__asm__(".extern D_L19_001DEC84, 4");
__asm__(".extern D_L19_001DEC88, 4");
__asm__(".extern D_L19_001DEC8C, 4");
__asm__(".extern D_L19_001DEC90_003D0B20, 4");
__asm__(".extern D_L19_001DEC94, 4");
__asm__(".extern D_L19_001DEC98, 4");
extern s32 thran_impact_colour_us;
extern s32 thran_impact_glow_end_colour_us;
extern f32 D_L19_001DEC80_003D0B20;
extern f32 thran_impact_spark_speed_max_us;
extern f32 thran_impact_spark_rise_min_us;
extern f32 thran_impact_spark_rise_max_us;
extern f32 D_L19_001DEC90_003D0B20;
extern f32 thran_impact_spark_size_min_us;
extern f32 thran_impact_spark_size_max_us;
extern vu0_v4 D_L19_001E2080_003D0B20;
extern vu0_v4 hero_gravity_down_us;
extern u8 *D_L19_0021EED8_003D0B20[];
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern void vec_rotate_axis_us(void *, f32, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern struct Particle *particle_spawn_glow_us(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/* Spawns effect particles at the given position: n1 sparkles spraying away from a rotated
 * direction, then n2 more particles (smoke, glow) around it, with random sizes, speeds and spin. */
void impact_burst_spawn_us(void *p, s32 n2, s32 n1, s32 flag, void *obj) {
    vu0_v4 *pos = p;
    vu0_v4 axis;
    vu0_v4 vel;
    vu0_v4 dir;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 d;
    s32 spin;
    s32 k;
    s32 i, j;
    s32 one;
    s32 life;
    f32 sz;
    f32 ang;
    f32 el;
    struct Particle *r;
    SmokeData *t;
    struct Particle *q;

    *(vu0_q *)&axis = 0;
    axis.z = 1.0f;
    axis.w = 1.0f;
    vec_sub_ab(&dir, &D_L19_001E2080_003D0B20, pos);
    for (i = 0; i < n1; i++) {
        {
            a = *pos;
            a.x += rand_range_signed_us(0.0f, 0.05f);
            a.y += rand_range_signed_us(0.0f, 0.05f);
            a.z += rand_range_signed_us(0.0f, 0.05f);
            spin = rand_below_us(2);
            if (spin == 0)
                spin--;
            vec_rotate_axis_us(&vel, rand_range_us(-DEG_TO_RAD(60.0f), DEG_TO_RAD(60.0f)), &dir, &axis);
            vec_set_length_us(&vel, &vel, rand_range_us(D_L19_001DEC80_003D0B20, thran_impact_spark_speed_max_us) * NTSC_FRAME_TIME);
            vel.z = rand_range_us(thran_impact_spark_rise_min_us, thran_impact_spark_rise_max_us) * NTSC_FRAME_TIME;
            particle_spawn_sparkle((u8 *)&a, 0x3C, rand_range_us(thran_impact_spark_size_min_us, thran_impact_spark_size_max_us), thran_impact_spark_size_max_us,
                              thran_impact_colour_us, 0, spin, &vel, D_L19_001DEC90_003D0B20, 0);
        }
    }
    for (j = 0; j < n2; j++) {
        {
            vec_scale_us(&a, &hero_gravity_down_us, -(rand_range_us(0.1f, 1.5f) * NTSC_FRAME_TIME));
            k = (s32)rand_range_signed_us(1.0f, 2.0f);
            sz = rand_range_us(0.15f, 0.35f) * 210000.0f;
            c.x = pos->x + rand_range_signed_us(0.0f, 0.1f);
            c.y = pos->y + rand_range_signed_us(0.0f, 0.1f);
            c.z = pos->z + rand_range_signed_us(0.0f, 0.1f);
            r = particle_spawn_smoke_us(&c, 0.0f, 1.0f, 1.01f, sz, k, &a, 0x7F202020, 0);
            if (r != 0) {
                r->timer = 0x5A;
                t = &r->data.smoke;
                r->blend = 0x44;
                r->draw_range = 0x44;
                t->drift.w = 5.0f;
                t->state = 3;
                t->alpha = 0x30;
                t->fade_frames = r->timer;
            }
        }
    }
    one = 1;
    for (j = 0; j < 2; j++) {
        el = rand_range_us(-DEG_TO_RAD(55.0f), -DEG_TO_RAD(80.0f));
        ang = rand_angle_us();
        dir_from_angles_us(&a, rand_range_us(0.0f, 0.5f) * NTSC_FRAME_TIME, ang, el);
        vec_sub_ab(&c, &D_L19_001E2080_003D0B20, pos);
        vec_set_length_us(&c, &c, 0.3f);
        vec_add_ba(pos, pos, &c);
        sz = rand_range_us(20000.0f, 75000.0f);
        d.x = pos->x + rand_range_signed_us(0.0f, 0.02f);
        d.y = pos->y + rand_range_signed_us(0.0f, 0.02f);
        d.z = pos->z + rand_range_signed_us(0.01f, 0.05f);
        if (flag)
            q = particle_spawn_glow_us(&d, &a, thran_impact_colour_us, thran_impact_glow_end_colour_us, sz, 0.1f, rand_int_us(10, 20), 1, 1, -1, one);
        else
            q = particle_spawn_glow_us(&d, &a, thran_impact_colour_us, thran_impact_glow_end_colour_us, sz, 0.1f, rand_int_us(25, 60), 1, 1, -1, one);
        if (q != 0)
            q->texture = D_L19_0021EED8_003D0B20[0x16C / 4][1];
    }
}
/* localdecomp:end func_L19_003D0B20 */
