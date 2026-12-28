#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "pvars/shared_gameplay.h"
#include "structs/enemy.h"


/* declared by functions of L12_003D4B18.c, which this file was cut from */
extern f32 vec_length(void *);

/* localdecomp:start func_L12_003D5210 */
#include "vu0.h"
__asm__(".extern D_L12_001DEF6C, 4");
extern f32 homing_rocket_smoke_speed_scale;
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_smoke(void *, s32, void *, u32, s32, f32, f32, f32, f32);
extern void particle_spawn_growing_puff(void *, void *, s32, s32, s32, f32);

/* Spawns the rocket's exhaust for one frame: a smoke puff behind it and a second, grey puff
   halfway along the distance it travels. */
void homing_rocket_trail(struct Moby *moby, struct HomingRocketVars *velocity, vu0_v4 *next_pos) {
    vu0_v4 next;
    vu0_v4 smoke_velocity;
    vu0_v4 smoke_pos;
    vu0_v4 half_step;
    s32 shade;
    u32 color;
    f32 speed;
    f32 size;

    next = *next_pos;
    smoke_pos = *(vu0_v4 *)&moby->position;
    vec_scale(&smoke_pos, moby->matrix, -1.2f);
    vec_add_ab(&smoke_pos, &smoke_pos, &moby->position);
    speed = vec_length(velocity) * homing_rocket_smoke_speed_scale;
    vec_scale(&smoke_velocity, moby->matrix, speed);
    shade = rand_int(0x20, 0x40);
    color = 0x7F000000 | ((shade + 8) << 16) | (shade << 8) | shade;
    particle_spawn_smoke(&smoke_pos, rand_int(0, 2) - 1, &smoke_velocity, color, 0, 0.25f, 0.8f, 1.01f, rand_range(0.75f, 1.0f) * 210000.0f);
    vec_sub_ba(&half_step, &moby->position, &next);
    vec_scale(&half_step, &half_step, 0.5f);
    vec_add_ab(&smoke_pos, &smoke_pos, &half_step);
    shade = rand_int(0x40, 0x80);
    color = 0x40000000 | (shade << 16) | (shade << 8) | shade;
    size = rand_range(1.25f, 1.75f) * 210000.0f;
    particle_spawn_growing_puff(&smoke_pos, &smoke_velocity, color, 0x101010, (rand_int(0x19, 0x1E) * 5 + 2) / 6, size);
}
/* localdecomp:end func_L12_003D5210 */

/* localdecomp:start func_L12_003D5418 */

extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 StepAngleTowardTarget(void *, s32, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);

/* Steers the rocket toward a point: eases its pitch and yaw at speed (faster for pitch in states
   2 and 3) and rebuilds its velocity from the new facing. */
void homing_rocket_turn(void *moby_ptr, void *velocity_ptr, void *point, f32 speed) {
    struct Moby *moby = moby_ptr;
    struct MiniturretVars *velocity = velocity_ptr;
    vu0_v4 target;
    vu0_v4 delta;
    f32 pitch_rate;
    f32 yaw;

    target = *(vu0_v4 *)point;
    vec_sub_ba(&delta, &target, &moby->position);
    pitch_rate = speed * 1.3f;
    if (moby->state == 3) {
        pitch_rate *= 1.5f;
        yaw = DEG_TO_RAD(90.0f);
    } else {
        yaw = -fast_atan2(vec_length_xy(&delta), delta.z);
        if (moby->state == 2) {
            pitch_rate *= 0.75f;
        }
    }
    StepAngleTowardTarget(&moby->rotation.y, 0, yaw, pitch_rate);
    if (moby->state == 3) {
        speed *= 0.25f;
    } else if (moby->state == 2) {
        speed *= 0.5f;
    }
    yaw = fast_atan2(delta.x, delta.y);
    StepAngleTowardTarget(&moby->rotation.z, 0, yaw, speed);
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    vec_scale(velocity, moby->matrix, velocity->forward.z);
}
/* localdecomp:end func_L12_003D5418 */

/* localdecomp:start func_L12_003D5570 */
#include "vu0.h"
extern struct Hero hero;
extern vu0_v4 hero_beam_target_block;
extern vu0_v4 hero_lead_velocity;
__asm__(".extern D_L12_001DEF74, 4");
extern f32 homing_rocket_cruise_turn_rate;
__asm__(".extern D_L12_001DEF78, 4");
extern f32 homing_rocket_cruise_step;
__asm__(".extern D_L12_001DEF7C, 4");
extern f32 homing_rocket_approach_distance;
__asm__(".extern D_L12_001DEF80, 4");
extern f32 homing_rocket_approach_height;
__asm__(".extern D_L12_001DEF88, 4");
extern f32 homing_rocket_approach_turn_rate;
__asm__(".extern D_L12_001DEF8C, 4");
extern f32 homing_rocket_final_distance;
__asm__(".extern D_L12_001DEF94, 4");
extern f32 homing_rocket_vehicle_turn_rate;
__asm__(".extern D_L12_001DEF98, 4");
extern f32 homing_rocket_hover_turn_rate;
__asm__(".extern D_L12_001DEF9C, 4");
extern f32 homing_rocket_hover_direct_distance;
__asm__(".extern D_L12_001DEFA0, 4");
extern f32 homing_rocket_hover_step;
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern struct DamageRecord *moby_damage_record(void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void homing_rocket_turn(void *, void *, void *, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x6D0];
    /* 0x6D0 */ u8 *unk_6D0;
} HomingRocketHomeVarsView;


/* Picks the point the rocket heads for this frame, leading a moving hero and keeping some height
   while far away, sets its state from the remaining distance and steers it. It drops the target
   if it is gone or, in state 1, already passed. */
void homing_rocket_home(struct Moby *moby, struct HomingRocketVars *pvars) {
    vu0_v4 target_velocity;
    vu0_v4 to_goal;
    vu0_v4 goal;
    vu0_v4 aim_point;
    u8 *target;
    struct Moby *vehicle;
    struct DamageRecord *health_record;
    struct Moby *target_moby;
    s32 in_hover_vehicle;
    s32 in_other_vehicle;
    f32 distance;
    f32 flat_distance;
    f32 turn_rate;

    in_hover_vehicle = 0;
    in_other_vehicle = 0;
    target = (u8 *)pvars->target;
    if (target == 0) {
        if ((u32)(moby->state - 2) >= 2) {
            return;
        }
        goal = pvars->goal;
    } else {
        struct Hero *h = &hero;

        if (target == (u8 *)h->body_moby) {
            if (h->health <= 0) {
                pvars->target = 0;
                return;
            }
            vehicle = h->vehicle_moby;
            if (vehicle != 0) {
                goal = h->body_center;
                if (vehicle->oclass == 0x1A17) {
                    in_hover_vehicle = 1;
                } else {
                    in_other_vehicle = 1;
                }
            }
            if (in_hover_vehicle == 0 && (in_other_vehicle != 0 || moby->state == 3 || moby->state == 2)) {
                goal = hero_beam_target_block;
            } else {
                if (in_hover_vehicle != 0) {
                    struct Hero *ratchet = &hero;

                    vec_scale(&target_velocity, ((HomingRocketHomeVarsView *)ratchet->vehicle_moby->pvar)->unk_6D0 + 0xC0, 0.5f);
                } else {
                    target_velocity = hero_lead_velocity;
                }
                distance = vec_distance(&hero_beam_target_block, &moby->position);
                vec_scale(&to_goal, &target_velocity, distance / pvars->unk_38);
                to_goal.z = 0.0f;
                vec_add_ab(&goal, &hero_beam_target_block, &to_goal);
                vec_sub_ab(&to_goal, &goal, &moby->position);
                vec_sub_ab(&target_velocity, &hero_beam_target_block, &moby->position);
                if (vec3_dot(&to_goal, &target_velocity) < 0.3f) {
                    goal = hero_beam_target_block;
                }
            }
        } else {
            health_record = moby_damage_record(target);
            if (health_record != 0 && *(f32 *)health_record <= 0.0f) {
                pvars->target = 0;
                return;
            }
            target_moby = (struct Moby *)pvars->target;
            if (target_moby == 0 || target_moby->state == 0xFE || target_moby->state == 0xFD) {
                pvars->target = 0;
                return;
            }
            goal = target_moby->position;
            if (health_record != 0) {
                goal.z = goal.z + health_record->aim_height;
            }
        }
        pvars->goal = goal;
    }
    vec_sub_ab(&to_goal, &goal, &moby->position);
    if (in_hover_vehicle == 0 && moby->state == 1) {
        if (vec3_dot(&to_goal, moby->matrix) < 0.0f) {
            pvars->target = 0;
            if (pvars->timer_24 >= 0x22) {
                pvars->timer_24 = rand_int(0x11, 0x21);
            }
            return;
        }
    }
    if (in_hover_vehicle != 0) {
        if (vec_length_xy(&to_goal) < homing_rocket_hover_direct_distance) {
            aim_point = goal;
        } else {
            vec_set_length(&aim_point, &to_goal, homing_rocket_hover_step);
            vec_add_ab(&aim_point, &aim_point, &moby->position);
            aim_point.z = goal.z + homing_rocket_hover_step;
        }
        turn_rate = homing_rocket_hover_turn_rate;
    } else if (in_other_vehicle != 0) {
        aim_point = goal;
        turn_rate = homing_rocket_vehicle_turn_rate;
    } else {
        flat_distance = vec_length_xy(&to_goal);
        if (flat_distance < homing_rocket_final_distance) {
            if (moby->state != 3) {
                moby_set_state(moby, 3, -1);
            }
            aim_point = goal;
            turn_rate = homing_rocket_approach_turn_rate;
        } else if (flat_distance < homing_rocket_approach_distance) {
            if (moby->state == 1) {
                moby->collision = 0;
                moby_set_state(moby, 2, -1);
            }
            vec_set_length(&aim_point, &to_goal, homing_rocket_cruise_step);
            vec_add_ab(&aim_point, &aim_point, &moby->position);
            aim_point.z = goal.z + homing_rocket_approach_height;
            turn_rate = homing_rocket_approach_turn_rate;
        } else {
            if (homing_rocket_approach_distance + 0.25f < flat_distance) {
                if (moby->state == 2) {
                    moby_set_state(moby, 1, -1);
                }
            }
            vec_set_length(&aim_point, &to_goal, homing_rocket_cruise_step);
            vec_add_ab(&aim_point, &aim_point, &moby->position);
            aim_point.z = goal.z + homing_rocket_cruise_step;
            turn_rate = homing_rocket_cruise_turn_rate;
        }
    }
    homing_rocket_turn(moby, pvars, &aim_point, turn_rate);
}
/* localdecomp:end func_L12_003D5570 */
