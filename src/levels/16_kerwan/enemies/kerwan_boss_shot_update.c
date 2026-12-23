#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/16_kerwan/enemies/kerwan_boss_shot_update.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L16_003E8580.c, which this file was cut from */
extern float rand_angle(void);

/* localdecomp:start func_L16_003E8690 */
#include "vu0.h"

typedef struct {
    vu0_v4 x0;
    vu0_v4 x10;
    s32 x20;
    s32 x24;
    f32 x28;
    f32 x2C;
    f32 x30;
} KerwanBossShotVars;

typedef struct {
    u8 pad0[0x18];
    u8 *x18;
    u8 pad1C[4];
    vu0_v4 x20;
} KerwanBossShotHit;

extern s32 kerwan_boss_shot_max_age;
extern f32 kerwan_boss_shot_speed;
extern s32 D_L16_001DF624;
extern f32 D_L16_001DF628;
extern f32 kerwan_boss_shot_aim_step_max;
extern f32 kerwan_boss_shot_hit_radius;
extern f32 kerwan_boss_shot_explosion_scale;
__asm__(".extern D_L16_001DF61C, 4");
__asm__(".extern D_L16_001DF620, 4");
__asm__(".extern D_L16_001DF624, 4");
__asm__(".extern D_L16_001DF628, 4");
__asm__(".extern D_L16_001DF62C, 4");
__asm__(".extern D_L16_001DF630, 4");
__asm__(".extern D_L16_001DF634, 4");
extern u8 *coll_hit_moby[];
extern KerwanBossShotHit coll_hit_result;
extern u8 *sphere_hit_mobys_kerwan[];
extern u8 *kerwan_ember_particle_textures[];
typedef struct {
    u8 pad0[0x35C];
    s32 x35C;
    u8 pad360[0x25C0 - 0x360];
    u8 *x25C0;
} KerwanBossShotHeroView;
extern KerwanBossShotHeroView hero;
extern u8 *hero_moby[];

extern f32 angle_add(f32, f32);
extern f32 vec_length(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_angle(void);
extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern s32 moby_moving_collision(u8 *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void agent_end(u8 *);
extern void moby_remove(void *);

/* Update of a homing shot: steers towards a moving target point with a capped step, leaves ember
   and line particles, and explodes on a collision, on arrival or after a maximum age, damaging
   what it touches. */
void kerwan_boss_shot_update(u8 *moby) {
    KerwanBossShotVars *pvars;
    vu0_v4 aim_point;
    vu0_v4 step;
    vu0_v4 velocity;
    vu0_v4 particle_pos;
    vu0_v4 streak_axis;
    f32 half_dist;
    f32 step_len;
    f32 radius;
    s32 explode;
    s32 hit_target;
    s32 hit;
    u8 *o;
    u8 *particle;
    u8 *ratchet_moby;
    u8 **pp;
    vu0_q qpos, qvel;

    pvars = *(KerwanBossShotVars **)(moby + 0x68);
    explode = 0;
    hit_target = 0;
    __asm__("lqc2 %0, %1" : "=j"(qpos) : "m"(*(vu0_v4 *)(moby + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(qvel) : "m"(pvars->x10));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qpos) : "j"(qpos), "j"(qvel));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(moby + 0x10)) : "j"(qpos));
    vec_add_ba(&pvars->x0, &pvars->x0, &pvars->x10);
    pvars->x2C = angle_add(pvars->x2C, 0.25132742f);
    {
        vu0_q qd;
        __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(pvars->x0));
        __asm__("lqc2 %0, %1" : "=j"(qpos) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qd), "j"(qpos));
        __asm__("sqc2 %1, %0" : "=m"(step) : "j"(qd));
    }
    half_dist = vec_length(&step) * 0.5f;
    if (half_dist < 0.2f) {
        explode = 1;
    }
    step_len = (f32)pvars->x24 / 8.666667f;
    /* MIN(`kerwan_boss_shot_aim_step_max`, MIN(half, lim)), a min macro expanded: retail evaluates the inner one twice */
    step_len = kerwan_boss_shot_aim_step_max < (half_dist < step_len ? half_dist : step_len) ? kerwan_boss_shot_aim_step_max : (half_dist < step_len ? half_dist : step_len);
    step_len = step_len * pvars->x28;
    qzero(&aim_point);
    aim_point.z = step_len;
    vec_rotate_axis(&aim_point, &aim_point, &step, pvars->x2C);
    vec_add_ab(&aim_point, &aim_point, &pvars->x0);
    vec_sub_ba(&step, &aim_point, moby + 0x10);
    vec_set_length(&step, &step, kerwan_boss_shot_speed);
    *(f32 *)(moby + 0xF8) = fast_atan2(step.x, step.y);
    *(f32 *)(moby + 0xF4) = -fast_atan2(vec_length_xy(&step), step.z);
    vec_add_ba(moby + 0x10, moby + 0x10, &step);
    *(vu0_q *)&particle_pos = 0;
    particle_pos.x = rand_range(-1.0f, 1.0f);
    particle_pos.y = rand_range(-1.0f, 1.0f);
    particle_pos.z = rand_range(-1.0f, 1.0f);
    velocity = particle_pos;
    vec_set_length(&velocity, &velocity, rand_range(0.1f, 0.2f) * 0.020000001f);
    vec_set_length(&particle_pos, &step, -rand_range(0.002f, 0.020000001f));
    vec_add_ba(&velocity, &velocity, &particle_pos);
    vec_add_ab(&velocity, &velocity, &pvars->x10);
    vec_set_length(&particle_pos, &step, rand_range(0.0f, kerwan_boss_shot_speed));
    vec_add_ab(&particle_pos, &particle_pos, moby + 0x10);
    particle = particle_spawn_ember(&particle_pos, &velocity, 0x32, 0x7F, 0x606060, 3, 40000.0f, 1000.0f, 1.0f, -0.0002f, 0.0f);
    if (particle != 0) {
        u8 c = kerwan_ember_particle_textures[0][0];
        particle[3] = 0x44;
        particle[2] = c;
    }
    particle_spawn_ember(moby + 0x10, &velocity, 5, 0x7F, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
    *(vu0_q *)&streak_axis = 0;
    streak_axis.z = 0.02f;
    vec_rotate_by_matrix(&streak_axis, &streak_axis, moby + 0xC0);
    vec_rotate_axis(&streak_axis, &streak_axis, moby + 0xC0, rand_angle());
    particle_spawn_trailing_spark(&particle_pos, &streak_axis, 0x4F007FFF, 0x1FFFFFFF, 4, 1, 20000.0f);
    radius = kerwan_boss_shot_hit_radius;
    /* The listed mobys get their collision back only for this test; a class 0x186D moby that the
       shot touches is switched to state 4. */
    moby_list_coll_on();
    hit = coll_sphere_push(moby + 0x10, 0, moby, radius);
    if (hit != 0) {
        o = coll_hit_moby[0];
        if (o != 0 && *(s16 *)(o + 0xAA) == 0x186D && o[0x20] != 2 && o[0x20] != 5) {
            o[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        u8 *q = coll_hit_result.x18;
        if (q == 0 || q != *(u8 **)(moby + 0xB8)) {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)&coll_hit_result.x20;
            explode = 1;
            if (coll_hit_result.x18 == hero.x25C0) {
                hit_target = hero.x35C;
            } else if (moby_moving_collision(coll_hit_result.x18) != 0) {
                hit_target = (s32)coll_hit_result.x18;
            }
        }
    }
    if (++pvars->x24 >= kerwan_boss_shot_max_age) {
        explode = 1;
    }
    if (explode) {
        explosion_spawn(moby + 0x10, 0, 6, 6, 6, 10, 5, 0, kerwan_boss_shot_explosion_scale, 0.0f, pvars->x30, D_L16_001DF628,
                          0, 1, 0, 0, 0, 0, D_L16_001DF624, hit_target, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        ratchet_moby = hero_moby[0];
        moby_list_coll_on();
        hit = ball_damage(moby + 0x10, 1, ratchet_moby, 0, 2.0f);
        if (hit != 0) {
            o = coll_hit_moby[0];
            if (o != 0 && *(s16 *)(o + 0xAA) == 0x186D && o[0x20] != 2 && o[0x20] != 5) {
                o[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit > 0) {
            pp = sphere_hit_mobys_kerwan;
            do {
                o = *pp;
                hit--;
                if (o != 0 && *(s16 *)(o + 0xAA) == 0x1ADA) {
                    agent_end(o);
                }
                pp++;
            } while (hit != 0);
        }
        moby_remove(moby);
    }
}
/* localdecomp:end func_L16_003E8690 */
