#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_0034D600 */
typedef union {
    vu0_v4 vector;
    vu0_q quad;
    f32 lane[4];
} EmitterVector;

extern vu0_v4 D_L01_001E2A40_0034D600;
extern struct Hero D_001A4BE0_0034E080;
extern vu0_v4 hero_gravity_center;
extern s32 level_custom_gravity_us;
extern f32 lightning_spark_size_min_us;
__asm__(".extern D_L01_001DD430, 4");
extern f32 lightning_spark_size_max_us;
__asm__(".extern D_L01_001DD434, 4");
extern f32 lightning_spark_speed_min_us;
__asm__(".extern D_L01_001DD41C, 4");
extern f32 lightning_spark_speed_max_us;
__asm__(".extern D_L01_001DD420, 4");
extern f32 lightning_spark_rise_speed_min_us;
__asm__(".extern D_L01_001DD424, 4");
extern f32 lightning_spark_rise_speed_max_us;
__asm__(".extern D_L01_001DD428, 4");
extern f32 lightning_bolt_long_swell_point_step;
__asm__(".extern D_L01_001DD42C, 4");

/* Throws count sparks from pos, fanned around the direction to the camera in the ground plane
   (the hero's plane when gravity is custom), each a colored sparkle with a smaller white one.
   Blue, or red while held item 47 is out; kind 0 makes them larger than other values. */
void shock_arc_sparks_us(void *pos, s32 count, s32 kind) {
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern s32 rand_below_us(s32);
    extern s32 random_next_us(void);
    extern void vec_set_length_us(vu0_v4 *, vu0_v4 *, f32);
    extern f32 vec3_dot_us(vu0_v4 *, vu0_v4 *);
    extern void vec_scale_us(f32 *, void *, f32);
    extern void vec_rotate_axis_us(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    extern Particle *particle_spawn_sparkle(vu0_q *, s32, u32, f32, f32, f32, s32, s32, f32 *, s32);
    const vu0_q *position = pos;
    EmitterVector v;
    EmitterVector at;
    vu0_v4 delta;
    vu0_v4 axis;
    EmitterVector toward;
    s32 i;
    s32 spin;
    u32 color;
    f32 size;
    f32 speed;
    f32 angle;
    Particle *p;

    vec_sub_ab(&delta, &D_L01_001E2A40_0034D600, pos);
    if (level_custom_gravity_us == 0) {
        delta.z = 0.0f;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        axis.w = 1.0f;
    } else {
        vec_sub_ab(&toward.vector, pos, &hero_gravity_center);
        vec_set_length_us(&axis, &toward.vector, 1.0f);
        vec_scale_us(toward.lane, &axis, vec3_dot_us(&axis, &delta));
        vec_sub_ab(&delta, &delta, &toward.vector);
    }
    for (i = 0; i < count; i++) {
        color = 0x7F800000;
        size = rand_range_us(lightning_spark_size_min_us, lightning_spark_size_max_us);
        spin = rand_below_us(2);
        if (spin == 0) {
            spin--;
        }
        angle = rand_range_us(-DEG_TO_RAD(60.0f), DEG_TO_RAD(60.0f));
        vec_rotate_axis_us(&v.vector, &delta, &axis, angle);
        speed = rand_range_us(lightning_spark_speed_min_us, lightning_spark_speed_max_us) * NTSC_FRAME_TIME;
        vec_set_length_us(&v.vector, &v.vector, speed);
        v.lane[2] = rand_range_us(lightning_spark_rise_speed_min_us, lightning_spark_rise_speed_max_us) * NTSC_FRAME_TIME;
        at.quad = *position;
        at.vector.x += rand_range_signed_us(0.0f, 0.15f);
        at.vector.y += rand_range_signed_us(0.0f, 0.15f);
        at.vector.z += rand_range_signed_us(0.0f, 0.15f);
        if (D_001A4BE0_0034E080.item_slots[0].item == 47) {
            color = 0x7F000080;
        }
        if (kind == 0) {
            if ((random_next_us() & 1) == 0) {
                f32 scale = 3.5f;

                vec_scale_us(v.lane, v.lane, 1.5f);
                p = particle_spawn_sparkle(&at.quad, 60, color, size * 0.1f * scale, size, lightning_bolt_long_swell_point_step, 0, spin, v.lane, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
                p = particle_spawn_sparkle(&at.quad, 60, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, lightning_bolt_long_swell_point_step, 1, -spin, v.lane, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
            } else {
                f32 scale;

                vec_sub_ba(&toward.vector, &D_L01_001E2A40_0034D600, &at.vector);
                scale = 20.5f;
                vec_set_length_us(&toward.vector, &toward.vector, speed);
                vec_add_ab(&v.vector, &v.vector, &toward.vector);
                p = particle_spawn_sparkle(&at.quad, 40, color, size * 0.1f * scale, size, lightning_bolt_long_swell_point_step, 0, spin, v.lane, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
                p = particle_spawn_sparkle(&at.quad, 40, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, lightning_bolt_long_swell_point_step, 1, -spin, v.lane, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
            }
        } else {
            if ((random_next_us() & 1) == 0) {
                f32 scale = 3.0f;

                vec_scale_us(v.lane, v.lane, 1.5f);
                p = particle_spawn_sparkle(&at.quad, 60, color, size * 0.1f * scale, size, lightning_bolt_long_swell_point_step, 0, spin, v.lane, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
                p = particle_spawn_sparkle(&at.quad, 60, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, lightning_bolt_long_swell_point_step, 1, -spin, v.lane, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
            } else {
                f32 scale;

                vec_sub_ba(&toward.vector, &D_L01_001E2A40_0034D600, &at.vector);
                scale = 2.5f;
                vec_set_length_us(&toward.vector, &toward.vector, speed);
                vec_add_ab(&v.vector, &v.vector, &toward.vector);
                p = particle_spawn_sparkle(&at.quad, 40, color, size * 0.1f * scale, size, lightning_bolt_long_swell_point_step, 0, spin, v.lane, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
                p = particle_spawn_sparkle(&at.quad, 40, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, lightning_bolt_long_swell_point_step, 1, -spin, v.lane, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0034D600 */
