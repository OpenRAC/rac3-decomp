#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0036BB68 */
#include "vu0.h"


extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, s32, void *, f32, u32, s32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 colour_swap_channels(u32, s32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

extern struct Hero hero_us;
/* Muzzle effects of one Shock Blaster shot: a fan of smoke puffs and embers around the aim
   direction, two fire puffs, all carried along by the hero's velocity where that applies. */
void shock_blaster_muzzle_us(u8 *self, vu0_v4 *pos) {
    vu0_v4 q;
    vu0_v4 dir;
    vu0_v4 up = { 0.3f, -1.0f, 0.0f };
    vu0_v4 center;
    vu0_v4 step;
    vu0_v4 p60;
    vu0_v4 drift;
    vu0_v4 off;
    vu0_v4 p90;
    u8 *p;
    f32 ang;
    f32 life;
    f32 scale;
    s32 i;
    s32 j;
    s32 n;
    struct Particle *e;
    SmokeData *sub;

    up.w = 1.0f;
    ang = 0.0f;
    center = *pos;
    vec_rotate_axis_us(&up, hero_us.aim_matrix, &hero_us.aim_matrix[1], DEG_TO_RAD(20.0f));
    dir = up;
    qzero(&drift);
    if (hero_us.ground_frames != 0) {
        vec_scale_us(&drift, &hero_us.vel, 1.7f);
    }
    vec_scale_us(&off, hero_us.aim_matrix, 0.4f);
    vec_add_ab(&center, &center, &off);
    for (i = 0; i < 20; i++) {
        ang = angle_add_us(ang, rand_range_us(0.0f, DEG_TO_RAD(36.0f)));
        vec_scale_us(&step, &dir, rand_range_us(0.200000018f, 0.266666681f));
        vec_add_ab(&step, &step, &drift);
        p60.x = center.x + rand_range_signed_us(0.0f, 0.3f);
        p60.y = center.y + rand_range_signed_us(0.0f, 0.3f);
        p60.z = center.z + rand_range_signed_us(0.0f, 0.3f);
        n = rand_range_signed_us(1.0f, 2.0f);
        e = particle_spawn_smoke_us(&p60, 0.0f, 1.0f, 1.01f, n, &hero_us.vel,
                              rand_range_us(0.2f, 0.75f) * 210000.0f, 0x7FFFFFFF, 0);
        if (e != 0) {
            e->blend = 0x48;
            e->timer = 60;
            e->draw_range = 0x44;
            sub = &e->data.smoke;
            sub->drift.w = 5.0f;
            sub->state = 3;
            sub->alpha = 0x30;
            sub->fade_frames = e->timer;
        }
        p60.x = center.x + rand_range_signed_us(0.0f, 0.6f);
        p60.y = center.y + rand_range_signed_us(0.0f, 0.6f);
        p60.z = center.z + rand_range_signed_us(0.0f, 0.6f);
        life = rand_range_us(0.2f, 1.75f);
        vec_sub_ab(&p60, &p60, &step);
        particle_spawn_ember_us(&p60, &step, 6, 0x7F, 0x404040, n, life * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        if (fabs_asm(ang) > 1e-5f) {
            quaternion_from_axis_angle_us(&q, hero_us.aim_matrix, ang);
            quat_rotate_vec_us(&dir, &up, &q);
        }
    }
    {
        f32 k = rand_range_us(8.0f, 12.0f) * NTSC_FRAME_TIME;
        vec_scale_us(&up, hero_us.aim_matrix, k);
    }
    scale = 0.5f;
    for (j = 0; j < 2; j++) {
        f32 pitch = rand_range_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(80.0f));
        f32 yaw = rand_angle_us();
        dir_from_angles_us(&p90, scale * (rand_range_us(7.0f, 10.5f) * NTSC_FRAME_TIME), yaw, pitch);
        vec_add_ab(&p90, &p90, &up);
        p90.z += 0.0500000045f;
        {
            s32 c0 = colour_swap_channels(0x4F007FFF, 0);
            s32 c1 = colour_swap_channels(0x1F00007F, 0);
            particle_spawn_fire_puff_us(pos, &p90, c0, c1, rand_int_us(60, 120), 1, -1, -1, 0, scale * 40000.0f);
        }
    }
}
/* localdecomp:end func_L01_0036BB68 */
