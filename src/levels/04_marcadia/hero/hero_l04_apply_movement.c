#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"

/* localdecomp:start func_L04_004FFC48 */

extern struct Hero hero;
extern void hero_platform_carry(s32, void *, void *);
extern f32 hero_frame_length_xy(void *);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern f32 hero_up_component(void *);
extern void hero_set_up_component(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void hero_remove_up_component(void *, void *);
extern void hero_collide_with_rewind(void);
extern void hero_l04_ground_probe(void);
extern void hero_ease_to_ground(void);
extern f32 hero_forward_dot(void *);

/* Moves the hero for this frame: caps his velocity, adds it and any push to his position,
   resolves collision (again after any platform carry) and records how far he actually moved and
   the speeds and slope derived from that. */
void hero_l04_apply_movement(void) {
    vu0_v4 start_pos;
    vu0_v4 tmp;
    vu0_v4 up_part;
    s32 state;

    *(vu0_q *)&start_pos = *(vu0_q *)&hero.pos;
    hero_platform_carry((s32)hero.ledge_moby, &hero.carry_accum, &hero.rot);
    state = hero.state;
    if (state == 0x14 || state == 0x5F || state == 0x5C || state == 0xA2 || state == 0x86) {
        if (hero.no_cap_timer == 0) {
            f32 length = hero_frame_length_xy(&hero.intended_vel);
            f32 max_move = hero.radius - 0.02f;
            if (max_move < length) {
                hero_frame_set_length_xy(&hero.intended_vel, &hero.intended_vel, max_move);
            }
        }
        {
            f32 up_speed = hero_up_component(&hero.intended_vel);
            if (up_speed < 0.0f) {
                f32 ground_drop = -hero.ground_clearance;
                if (up_speed < ground_drop) {
                    f32 min_up_speed = ground_drop - 0.1f;
                    if (up_speed < min_up_speed) {
                        up_speed = min_up_speed;
                    }
                    if (0.0f < up_speed) {
                        up_speed = 0.0f;
                    }
                    hero_set_up_component(&hero.intended_vel, &hero.intended_vel, up_speed);
                }
            }
        }
        if (hero.state == 0x14) {
            f32 length = vec_length(&hero.intended_vel);
            f32 max_move = hero.radius - 0.02f;
            if (max_move < length) {
                vec_scale(&hero.intended_vel, &hero.intended_vel, max_move / length);
            }
        }
    } else if (hero.state_type == 0xD) {
    } else if (hero.state_type == 0xE) {
    } else if (state == 0x44) {
    } else if (hero.no_cap_timer == 0) {
        f32 length = vec_length(&hero.intended_vel);
        f32 max_move = hero.radius - 0.02f;
        if (max_move < length) {
            vec_set_length(&hero.intended_vel, &hero.intended_vel, max_move);
        }
    }
    vec_add_ab(&hero.pos, &hero.pos, &hero.intended_vel);
    /* A one-frame push, cleared once applied. */
    vec_add_ab(&hero.pos, &hero.pos, &hero.move_impulse);
    qzero(&hero.move_impulse);
    hero.wall_hit = 0;
    hero.moby_touched = 0;
    if (vec_length(&hero.carry_accum) <= 0.0001f) {
        hero_collide_with_rewind();
        hero_l04_ground_probe();
        vec_sub_ab(&hero.vel, &hero.pos, &start_pos);
        hero_ease_to_ground();
    } else {
        hero_l04_ground_probe();
    }
    vec_sub_ba(&hero.resolved_velocity, &hero.pos, &start_pos);
    *(vu0_q *)&hero.level_velocity = *(vu0_q *)&hero.resolved_velocity;
    *(vu0_q *)&hero.vertical_velocity = *(vu0_q *)&hero.resolved_velocity;
    vec_set_length(&hero.resolved_velocity, &hero.resolved_velocity, 1.0f);
    {
        f32 along = vec3_dot(&hero.resolved_velocity, &hero.intended_vel);
        if (along < 0.0f) {
            along = 0.0f;
        }
        vec_set_length(&hero.resolved_velocity, &hero.intended_vel, along);
    }
    *(vu0_q *)&tmp = *(vu0_q *)&hero.intended_vel;
    hero_remove_up_component(&tmp, &tmp);
    hero_remove_up_component(&hero.level_velocity, &hero.level_velocity);
    vec_set_length(&hero.level_velocity, &hero.level_velocity, 1.0f);
    {
        f32 along = vec3_dot(&hero.level_velocity, &tmp);
        if (along < 0.0f) {
            along = 0.0f;
        }
        vec_set_length(&hero.level_velocity, &tmp, along);
    }
    *(vu0_q *)&up_part = *(vu0_q *)&hero.intended_vel;
    hero_frame_set_length_xy(&up_part, &up_part, 0.0f);
    hero_frame_set_length_xy(&hero.vertical_velocity, &hero.vertical_velocity, 0.0f);
    vec_set_length(&hero.vertical_velocity, &hero.vertical_velocity, 1.0f);
    {
        f32 along = vec3_dot(&hero.vertical_velocity, &up_part);
        if (along < 0.0f) {
            along = 0.0f;
        }
        vec_set_length(&hero.vertical_velocity, &up_part, along);
    }
    hero.speed_own_a = vec_length(&hero.resolved_velocity);
    hero.speed_own_b = hero_frame_length_xy(&hero.resolved_velocity);
    *(vu0_q *)&tmp = *(vu0_q *)&hero.resolved_velocity;
    hero.forward_speed = hero_forward_dot(&tmp);
    hero.up_speed = hero_up_component(&hero.resolved_velocity);
    if (hero.forward_speed < 0.0f) {
        hero.forward_speed = 0.0f;
    }
    *(vu0_q *)&tmp = *(vu0_q *)&hero.pos;
    if (0.0001f < vec_length(&hero.carry_accum)) {
        f32 carry_w;
        vec_add_ba(&hero.pos, &hero.pos, &hero.carry_accum);
        carry_w = hero.carry_accum.w;
        qzero(&hero.carry_accum);
        hero.carry_accum.w = carry_w;
        hero_collide_with_rewind();
        hero_l04_ground_probe();
        vec_sub_ab(&hero.vel, &hero.pos, &start_pos);
        hero_ease_to_ground();
    }
    vec_sub_ba(&hero.carried, &hero.pos, &tmp);
    hero.carried_distance = vec_length(&hero.carried);
    hero.carried.w = hero.carry_accum.w;
    hero.carry_accum.w = 0.0f;
    vec_sub_ba(&hero.vel, &hero.pos, &start_pos);
    hero.move_slope = 0.0f;
    if (0.004f < hero.speed_own_b) {
        f32 slope_ratio = hero.vel.z / hero.speed_own_b;
        hero.move_slope = slope_ratio;
        if (0.5f < slope_ratio) {
            hero.move_slope = 0.5f;
        } else if (slope_ratio < -0.5f) {
            hero.move_slope = -0.5f;
        }
    }
    if (1.0400001f < hero.speed_own_a) {
        vec_scale(&hero.vel, &hero.vel, 1.0400001f / hero.speed_own_a);
        hero.speed_own_a = 1.0400001f;
    }
}
/* localdecomp:end func_L04_004FFC48 */
