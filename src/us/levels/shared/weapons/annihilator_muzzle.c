#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/particle.h"
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0036D168 */
#include "vu0.h"

extern f32 annihilator_ember_cone_degrees_us;
__asm__(".extern D_L01_001DD910, 4");
extern f32 annihilator_ember_jitter_us;
__asm__(".extern D_L01_001DD914, 4");
extern s32 annihilator_ember_alpha_us;
__asm__(".extern D_L01_001DD918, 4");
extern s32 annihilator_ember_colour_us;
__asm__(".extern D_L01_001DD91C, 4");
extern s32 annihilator_ember_life_us;
__asm__(".extern D_L01_001DD920, 4");
extern f32 D_L01_001DD924;
__asm__(".extern D_L01_001DD924, 4");
extern f32 annihilator_ember_speed_min_us;
__asm__(".extern D_L01_001DD928, 4");
extern f32 annihilator_ember_speed_max_us;
__asm__(".extern D_L01_001DD92C, 4");
extern f32 annihilator_ember_size_min_us;
__asm__(".extern D_L01_001DD930, 4");
extern f32 annihilator_ember_size_max_us;
__asm__(".extern D_L01_001DD934, 4");
extern f32 D_L01_001DD938;
__asm__(".extern D_L01_001DD938, 4");

extern f32 rand_range_us(f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern struct Particle *particle_spawn_fire_streak(void *, void *);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern struct Hero hero_us;
extern u8 *particle_type_textures_us[];

/* One-off effects of an Annihilator shot: starts the 5-frame muzzle smoke and throws 20 fire
   streaks and 20 embers in a fan around the aim direction. */
void annihilator_muzzle_us(struct Moby *a0) {
    vu0_v4 q;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    struct Particle *p;
    struct Particle *r;
    s32 i;
    f32 ang;
    s32 life;
    s32 spin;
    f32 f;
    vu0_v4 *c;
    s32 col;

    *(vu0_q *)&v20 = 0;
    v20.x = 0.3f;
    v20.y = -1.0f;
    v20.w = 1.0f;
    col = 0x307F7F7F;
    vec_rotate_by_matrix_us(&v20, &v20, a0->matrix);
    ang = 0.0f;
    vec_add_ab(&v30, &a0->position, &v20);
    a0->class_byte = 6;
    vec_rotate_axis_us(&v20, hero_us.aim_matrix, &hero_us.aim_matrix[1], DEG_TO_RAD(20.0f));
    v10 = v20;
    for (i = 19; i >= 0; i--) {
        ang = angle_add_us(ang, rand_range_us(0.0f, DEG_TO_RAD(36.0f)));
        vec_scale_us(&v40, &v10, rand_range_us(0.100000009f, 0.300000012f));
        p = particle_spawn_fire_streak(&v30, &v40);
        if (p != 0) {
            c = (vu0_v4 *)(&p->data.fire_streak.velocity);
            vec_scale_us(&v40, &v10, 0.75f);
            vec_add_ab(&p->position, &v30, &v40);
            p->data.fire_streak.tail = v30;
            c->w = 2.0f;
            p->position.w = 0.05f;
            p->data.fire_streak.tail.w = 0.5f;
            p->color = col;
            *(s32 *)&p->size = col;
        }
        if (fabs_asm(ang) > 1e-5f) {
            quaternion_from_axis_angle_us(&q, hero_us.aim_matrix, ang);
            quat_rotate_vec_us(&v10, &v20, &q);
        }
    }
    vec_rotate_axis_us(&v20, hero_us.aim_matrix, &hero_us.aim_matrix[1], annihilator_ember_cone_degrees_us * DEG_TO_RAD(1.0f));
    ang = 0.0f;
    v10 = v20;
    qzero(&v60);
    if (hero_us.ground_frames != 0) {
        vec_scale_us(&v60, &hero_us.vel, 1.7f);
    }
    for (i = 0; i < 20; i++) {
        ang = angle_add_us(ang, rand_range_us(0.0f, DEG_TO_RAD(36.0f)));
        vec_scale_us(&v40, &v10, rand_range_us(annihilator_ember_speed_min_us * NTSC_FRAME_TIME, annihilator_ember_speed_max_us * NTSC_FRAME_TIME));
        vec_add_ab(&v40, &v40, &v60);
        life = (annihilator_ember_life_us * 6 + 2) / 6;
        spin = rand_range_signed_us(1.0f, 2.0f);
        v50.x = v30.x + rand_range_signed_us(0.0f, annihilator_ember_jitter_us);
        v50.y = v30.y + rand_range_signed_us(0.0f, annihilator_ember_jitter_us);
        v50.z = v30.z + rand_range_signed_us(0.0f, annihilator_ember_jitter_us);
        f = rand_range_us(annihilator_ember_size_min_us, annihilator_ember_size_max_us);
        vec_sub_ab(&v50, &v50, &v40);
        r = particle_spawn_ember_us(&v50, &v40, life, annihilator_ember_alpha_us, annihilator_ember_colour_us, spin,
                          f * 210000.0f, D_L01_001DD938, D_L01_001DD924, 0.0f, 0.0f);
        if (r != 0) {
            r->texture = particle_type_textures_us[0x5B][0];
        }
        if (fabs_asm(ang) > 1e-5f) {
            quaternion_from_axis_angle_us(&q, hero_us.aim_matrix, ang);
            quat_rotate_vec_us(&v10, &v20, &q);
        }
    }
}
/* localdecomp:end func_L01_0036D168 */
