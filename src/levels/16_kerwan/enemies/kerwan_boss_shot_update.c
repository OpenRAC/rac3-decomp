#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/16_kerwan/enemies/kerwan_boss_shot_update.h"
#include "pvars/kerwan.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_particles_records.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"
#include "structs/particle.h"


/* declared by functions of L16_003E8580.c, which this file was cut from */
extern float rand_angle(void);

/* localdecomp:start func_L16_003E8690 */
#include "vu0.h"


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
extern struct CollResult coll_hit_result;
extern u8 *sphere_hit_mobys_kerwan[];
extern u8 *kerwan_ember_particle_textures[];
extern struct Hero hero;
extern u8 *hero_moby[];

extern f32 angle_add(f32, f32);
extern f32 vec_length(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 rand_range(f32, f32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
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
extern void agent_end(struct Moby *);
extern void moby_remove(void *);

/* Update of a homing shot: steers towards a moving target point with a capped step, leaves ember
   and line particles, and explodes on a collision, on arrival or after a maximum age, damaging
   what it touches. */
void kerwan_boss_shot_update(struct Moby *moby) {
    struct KerwanBossShotVars *pvars;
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
    struct Moby *o;
    struct Particle *particle;
    struct Moby *ratchet_moby;
    u8 **pp;
    vu0_q qpos, qvel;

    pvars = moby->pvar;
    explode = 0;
    hit_target = 0;
    __asm__("lqc2 %0, %1" : "=j"(qpos) : "m"(moby->position));
    __asm__("lqc2 %0, %1" : "=j"(qvel) : "m"(pvars->unk_10));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qpos) : "j"(qpos), "j"(qvel));
    __asm__("sqc2 %1, %0" : "=m"(moby->position) : "j"(qpos));
    vec_add_ba(&((KerwanBossShotUpdateKerwanBossShotVars *)pvars)->unk_00, &((KerwanBossShotUpdateKerwanBossShotVars *)pvars)->unk_00, &pvars->unk_10);
    pvars->angle = angle_add(pvars->angle, 0.25132742f);
    {
        vu0_q qd;
        __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(pvars->unk_00));
        __asm__("lqc2 %0, %1" : "=j"(qpos) : "m"(moby->position));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qd), "j"(qpos));
        __asm__("sqc2 %1, %0" : "=m"(step) : "j"(qd));
    }
    half_dist = vec_length(&step) * 0.5f;
    if (half_dist < 0.2f) {
        explode = 1;
    }
    step_len = (f32)pvars->counter / 8.666667f;
    /* MIN(`kerwan_boss_shot_aim_step_max`, MIN(half, lim)), a min macro expanded: retail evaluates the inner one twice */
    step_len = kerwan_boss_shot_aim_step_max < (half_dist < step_len ? half_dist : step_len) ? kerwan_boss_shot_aim_step_max : (half_dist < step_len ? half_dist : step_len);
    step_len = step_len * pvars->unk_28;
    qzero(&aim_point);
    aim_point.z = step_len;
    vec_rotate_axis(&aim_point, &aim_point, &step, pvars->angle);
    vec_add_ab(&aim_point, &aim_point, &((KerwanBossShotUpdateKerwanBossShotVars *)pvars)->unk_00);
    vec_sub_ba(&step, &aim_point, &moby->position);
    vec_set_length(&step, &step, kerwan_boss_shot_speed);
    moby->rotation.z = fast_atan2(step.x, step.y);
    moby->rotation.y = -fast_atan2(vec_length_xy(&step), step.z);
    vec_add_ba(&moby->position, &moby->position, &step);
    *(vu0_q *)&particle_pos = 0;
    particle_pos.x = rand_range(-1.0f, 1.0f);
    particle_pos.y = rand_range(-1.0f, 1.0f);
    particle_pos.z = rand_range(-1.0f, 1.0f);
    velocity = particle_pos;
    vec_set_length(&velocity, &velocity, rand_range(0.1f, 0.2f) * 0.020000001f);
    vec_set_length(&particle_pos, &step, -rand_range(0.002f, 0.020000001f));
    vec_add_ba(&velocity, &velocity, &particle_pos);
    vec_add_ab(&velocity, &velocity, &pvars->unk_10);
    vec_set_length(&particle_pos, &step, rand_range(0.0f, kerwan_boss_shot_speed));
    vec_add_ab(&particle_pos, &particle_pos, &moby->position);
    particle = particle_spawn_ember(&particle_pos, &velocity, 0x32, 0x7F, 0x606060, 3, 40000.0f, 1000.0f, 1.0f, -0.0002f, 0.0f);
    if (particle != 0) {
        u8 c = kerwan_ember_particle_textures[0][0];
        particle->blend = 0x44;
        particle->texture = c;
    }
    particle_spawn_ember(&moby->position, &velocity, 5, 0x7F, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
    *(vu0_q *)&streak_axis = 0;
    streak_axis.z = 0.02f;
    vec_rotate_by_matrix(&streak_axis, &streak_axis, moby->matrix);
    vec_rotate_axis(&streak_axis, &streak_axis, moby->matrix, rand_angle());
    particle_spawn_trailing_spark(&particle_pos, &streak_axis, 0x4F007FFF, 0x1FFFFFFF, 4, 1, 20000.0f);
    radius = kerwan_boss_shot_hit_radius;
    /* The listed mobys get their collision back only for this test; a class 0x186D moby that the
       shot touches is switched to state 4. */
    moby_list_coll_on();
    hit = coll_sphere_push(&moby->position, 0, moby, radius);
    if (hit != 0) {
        o = coll_hit_moby[0];
        if (o != 0 && o->oclass == 0x186D && o->state != 2 && o->state != 5) {
            o->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        u8 *q = (u8 *)coll_hit_result.moby;
        if (q == 0 || q != (u8 *)moby->parent) {
            moby->position = coll_hit_result.pos;
            explode = 1;
            if (coll_hit_result.moby == hero.body_moby) {
                hit_target = (s32)hero.ground_moby;
            } else if (moby_moving_collision((u8 *)coll_hit_result.moby) != 0) {
                hit_target = (s32)coll_hit_result.moby;
            }
        }
    }
    if (++pvars->counter >= kerwan_boss_shot_max_age) {
        explode = 1;
    }
    if (explode) {
        explosion_spawn(&moby->position, 0, 6, 6, 6, 10, 5, 0, kerwan_boss_shot_explosion_scale, 0.0f, pvars->damage, D_L16_001DF628,
                          0, 1, 0, 0, 0, 0, D_L16_001DF624, hit_target, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        ratchet_moby = hero_moby[0];
        moby_list_coll_on();
        hit = ball_damage(&moby->position, 1, ratchet_moby, 0, 2.0f);
        if (hit != 0) {
            o = coll_hit_moby[0];
            if (o != 0 && o->oclass == 0x186D && o->state != 2 && o->state != 5) {
                o->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit > 0) {
            pp = sphere_hit_mobys_kerwan;
            do {
                o = *pp;
                hit--;
                if (o != 0 && o->oclass == 0x1ADA) {
                    agent_end(o);
                }
                pp++;
            } while (hit != 0);
        }
        moby_remove(moby);
    }
}
/* localdecomp:end func_L16_003E8690 */
