#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "structs/particle.h"

typedef struct ShotTargetMoby ShotTargetMoby;
#include "vu0.h"

/* localdecomp:start func_L01_003CC4F0 */
__asm__(".extern D_L01_001DF1E0, 4");
__asm__(".extern D_L01_001DF1E8, 4");
__asm__(".extern D_L01_001DF1EC, 4");
__asm__(".extern D_L01_001DF1F0, 4");
__asm__(".extern D_L01_001DF1F4, 4");
__asm__(".extern D_L01_001DF1F8, 4");
__asm__(".extern D_L01_001DF1FC, 4");
__asm__(".extern D_L01_001DF200, 4");
__asm__(".extern D_L01_001DF204, 4");
__asm__(".extern D_L01_001DF208, 4");
__asm__(".extern D_L01_001DF20C, 4");
__asm__(".extern D_L01_001DF210, 4");
__asm__(".extern D_L01_001DF214, 4");
extern s32 arc_shot_impact_color_us;
extern s32 arc_shot_impact_glow_color_us;
extern s32 arc_shot_impact_sparkle_color_us;
extern f32 arc_shot_impact_speed_min_us;
extern f32 arc_shot_impact_speed_max_us;
extern f32 arc_shot_impact_rise_min_us;
extern f32 arc_shot_impact_rise_max_us;
extern f32 D_L01_001DF1FC;
extern f32 arc_shot_impact_size_min_us;
extern f32 arc_shot_impact_size_max_us;
extern f32 arc_shot_impact_glow_size_min_us;
extern f32 arc_shot_impact_glow_size_max_us;
extern f32 arc_shot_impact_smoke_size_min_us;
extern f32 arc_shot_impact_smoke_size_max_us;
extern vu0_v4 D_L01_001E2A40_003CC4F0;
extern vu0_v4 D_001A4EC0_003CC4F0;
extern u8 *particle_type_textures_us[];
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern void vec_rotate_axis_us(void *, f32, void *, void *);
extern void vec_set_length_us(f32 *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern struct Particle *particle_spawn_glow_us(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/* Impact effect like `bolt_shot_impact_effect` with its own tuning values: spark_count sparkles,
   smoke_count smoke puffs and, only if draw_glows is set, two glows. short_glow gives the glows a
   shorter life. Moves the point towards `camera_position` (probably the camera) when it places
   glows. */
void arc_shot_impact_effect_us(void *p, s32 n2, s32 n1, s32 flag, ShotTargetMoby *unused, s32 enable) {
    vu0_v4 *pos = p;
    vu0_v4 axis;
    vu0_v4 vel;
    vu0_v4 dir;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 d;
    s32 spin;
    s32 k;
    s32 i, j, m;
    s32 one;
    f32 sz;
    f32 ang;
    f32 el;
    struct Particle *r;
    SmokeData *t;
    struct Particle *q;

    *(vu0_q *)&axis = 0;
    axis.z = 1.0f;
    axis.w = 1.0f;
    vec_sub_ab(&dir, &D_L01_001E2A40_003CC4F0, pos);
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
            vec_set_length_us((f32 *)&vel, &vel, rand_range_us(arc_shot_impact_speed_min_us, arc_shot_impact_speed_max_us) * NTSC_FRAME_TIME);
            vel.z = rand_range_us(arc_shot_impact_rise_min_us, arc_shot_impact_rise_max_us) * NTSC_FRAME_TIME;
            particle_spawn_sparkle((u8 *)&a, 60, rand_range_us(arc_shot_impact_size_min_us, arc_shot_impact_size_max_us), arc_shot_impact_size_max_us,
                              arc_shot_impact_sparkle_color_us, 0, spin, &vel, D_L01_001DF1FC, 0);
        }
    }
    for (j = 0; j < n2; j++) {
        {
            vec_scale_us(&a, &D_001A4EC0_003CC4F0, -(rand_range_us(0.1f, 1.5f) * NTSC_FRAME_TIME));
            k = (s32)rand_range_signed_us(1.0f, 2.0f);
            sz = rand_range_us(arc_shot_impact_smoke_size_min_us, arc_shot_impact_smoke_size_max_us) * 210000.0f;
            c.x = pos->x + rand_range_signed_us(0.0f, 0.1f);
            c.y = pos->y + rand_range_signed_us(0.0f, 0.1f);
            c.z = pos->z + rand_range_signed_us(0.0f, 0.1f);
            r = particle_spawn_smoke_us(&c, 0.0f, 1.0f, 1.01f, sz, k, &a, 0x7F202020, 0);
            if (r != 0) {
                r->timer = 90;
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
    if (enable != 0) {
        for (m = 0; m < 2; m++) {
            el = rand_range_us(-DEG_TO_RAD(55.0f), -DEG_TO_RAD(80.0f));
            ang = rand_angle_us();
            dir_from_angles_us(&a, rand_range_us(0.0f, 0.5f) * NTSC_FRAME_TIME, ang, el);
            vec_sub_ab(&c, &D_L01_001E2A40_003CC4F0, pos);
            vec_set_length_us((f32 *)&c, &c, 0.3f);
            vec_add_ba(pos, pos, &c);
            sz = rand_range_us(arc_shot_impact_glow_size_min_us, arc_shot_impact_glow_size_max_us);
            d.x = pos->x + rand_range_signed_us(0.0f, 0.02f);
            d.y = pos->y + rand_range_signed_us(0.0f, 0.02f);
            d.z = pos->z + rand_range_signed_us(0.01f, 0.05f);
            one = 1;
            if (flag)
                q = particle_spawn_glow_us(&d, &a, arc_shot_impact_color_us, arc_shot_impact_glow_color_us, sz, 0.1f, rand_int_us(10, 20), 1, 1, -1, one);
            else
                q = particle_spawn_glow_us(&d, &a, arc_shot_impact_color_us, arc_shot_impact_glow_color_us, sz, 0.1f, rand_int_us(25, 60), 1, 1, -1, one);
            if (q != 0)
                q->texture = particle_type_textures_us[0x16C / 4][1];
        }
    }
}
/* localdecomp:end func_L01_003CC4F0 */
