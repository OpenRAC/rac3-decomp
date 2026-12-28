#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/particle.h"
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "vu0.h"
extern u8 D_L01_001DDD20_00381730[8];

/* localdecomp:start func_L01_00381730 */

extern f32 D_L01_001DDD8C_00381730;
__asm__(".extern D_L01_001DDD8C_00381730, 4");
extern f32 ryno_smoke_position_jitter_us;
__asm__(".extern D_L01_001DDD90, 4");
extern s32 ryno_smoke_alpha_us;
__asm__(".extern D_L01_001DDD94, 4");
__asm__(".extern D_L01_001DDD20_00381730, 8");
extern f32 ryno_smoke_velocity_keep_us;
__asm__(".extern D_L01_001DDDA0, 4");
extern f32 ryno_smoke_speed_min_us;
__asm__(".extern D_L01_001DDDA4, 4");
extern f32 ryno_smoke_speed_max_us;
__asm__(".extern D_L01_001DDDA8, 4");
extern f32 ryno_smoke_size_min_us;
__asm__(".extern D_L01_001DDDAC, 4");
extern f32 ryno_smoke_size_max_us;
__asm__(".extern D_L01_001DDDB0, 4");
extern f32 ryno_smoke_growth_us;
__asm__(".extern D_L01_001DDDB4, 4");

extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern struct Hero hero_us;
extern u8 *particle_type_textures_us[];

/* Spawns the RY3NO's firing effects at the muzzle: ten fire streaks fanned around the hero's aim,
   then ten smoke embers that also carry some of the hero's velocity. */
void ryno_muzzle_smoke_us(struct Moby *a0) {
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern f32 angle_add_us(f32, f32);
    extern void vec_scale_us(vu0_q *, vu0_q *, f32);
    extern struct Particle *particle_spawn_fire_streak(void *, void *);
    extern void quaternion_from_axis_angle_us(void *, void *, f32);
    extern void quat_rotate_vec_us(void *, void *, void *);
    extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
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
    s32 j;

    *(vu0_q *)&v20 = 0;
    v20.x = 0.3f;
    v20.y = -1.0f;
    v20.w = 1.0f;
    j = 0x307F7F7F;
    vec_rotate_by_matrix_us(&v30, D_L01_001DDD20_00381730, a0->matrix);
    ang = 0.0f;
    vec_add_ab(&v30, &a0->position, &v30);
    a0->class_byte = 6;
    vec_rotate_axis_us(&v20, hero_us.aim_matrix, &hero_us.aim_matrix[1], DEG_TO_RAD(20.0f));
    v10 = v20;
    for (i = 0; i < 10; i++) {
        ang = angle_add_us(ang, rand_range_us(0.0f, DEG_TO_RAD(36.0f)));
        vec_scale_us((vu0_q *)&v40, (vu0_q *)&v10, rand_range_us(0.100000009f, 0.300000012f));
        p = particle_spawn_fire_streak(&v30, &v40);
        if (p != 0) {
            c = (vu0_v4 *)(&p->data.fire_streak.velocity);
            vec_scale_us((vu0_q *)&v40, (vu0_q *)&v10, 0.75f);
            vec_add_ab(&p->position, &v30, &v40);
            p->data.fire_streak.tail = v30;
            c->w = 2.0f;
            p->position.w = 0.05f;
            p->data.fire_streak.tail.w = 0.5f;
            p->color = j;
            *(s32 *)&p->size = j;
        }
        if (fabs_asm(ang) > 1e-5f) {
            quaternion_from_axis_angle_us(&q, hero_us.aim_matrix, ang);
            quat_rotate_vec_us(&v10, &v20, &q);
        }
    }
    vec_rotate_axis_us(&v20, hero_us.aim_matrix, &hero_us.aim_matrix[1], D_L01_001DDD8C_00381730 * DEG_TO_RAD(1.0f));
    ang = 0.0f;
    v10 = v20;
    qzero(&v60);
    if (hero_us.ground_frames != 0) {
        vec_scale_us((vu0_q *)&v60, &hero_us.vel, 1.7f);
    }
    for (j = 0; j < 10; j++) {
        ang = angle_add_us(ang, rand_range_us(0.0f, DEG_TO_RAD(36.0f)));
        vec_scale_us((vu0_q *)&v40, (vu0_q *)&v10, rand_range_us(ryno_smoke_speed_min_us * NTSC_FRAME_TIME, ryno_smoke_speed_max_us * NTSC_FRAME_TIME));
        vec_add_ab(&v40, &v40, &v60);
        spin = rand_range_signed_us(1.0f, 2.0f);
        v50.x = v30.x + rand_range_signed_us(0.0f, ryno_smoke_position_jitter_us);
        v50.y = v30.y + rand_range_signed_us(0.0f, ryno_smoke_position_jitter_us);
        v50.z = v30.z + rand_range_signed_us(0.0f, ryno_smoke_position_jitter_us);
        f = rand_range_us(ryno_smoke_size_min_us, ryno_smoke_size_max_us);
        vec_sub_ab(&v50, &v50, &v40);
        r = particle_spawn_ember_us(&v50, &v40, 12, ryno_smoke_alpha_us, 0x505070, spin,
                          f * 210000.0f, ryno_smoke_growth_us, ryno_smoke_velocity_keep_us, 0.0f, 0.0f);
        if (r != 0) {
            { s32 none = (weapon_table_l01_us + item_weapon_rows_us[0x97])->level == 0; r->texture = none ? particle_type_textures_us[0x5B][1] : particle_type_textures_us[0x5B][0]; }
        }
        if (fabs_asm(ang) > 1e-5f) {
            quaternion_from_axis_angle_us(&q, hero_us.aim_matrix, ang);
            quat_rotate_vec_us(&v10, &v20, &q);
        }
    }
}
/* localdecomp:end func_L01_00381730 */
