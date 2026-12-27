#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"

/* localdecomp:start func_L08_004D1D30 */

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
extern void hero_ground_probe(void);
extern void hero_ease_to_ground(void);
extern f32 hero_forward_dot(void *);

/* Applies the hero's movement for the frame: caps the velocity, moves and resolves him against
   the ground, adds the platform's carry, and records the speed actually achieved (total, across
   and along his up axis, forward) and the slope. */
void hero_apply_movement(void) {
    vu0_v4 old_position;
    vu0_v4 t1;
    vu0_v4 t2;
    s32 state;

    *(vu0_q *)&old_position = *(vu0_q *)&hero.pos;
    hero_platform_carry((s32)hero.ledge_moby, &hero.carry_accum, &hero.rot);
    state = hero.state;
    if (state == 0x14 || state == 0x5F || state == 0x5C || state == 0xA2 || state == 0x86) {
        if (hero.no_cap_timer == 0) {
            f32 len = hero_frame_length_xy(&hero.intended_vel);
            f32 limit = hero.radius - 0.02f;
            if (limit < len) {
                hero_frame_set_length_xy(&hero.intended_vel, &hero.intended_vel, limit);
            }
        }
        {
            f32 x = hero_up_component(&hero.intended_vel);
            if (x < 0.0f) {
                f32 lim = -hero.ground_clearance;
                if (x < lim) {
                    f32 lo = lim - 0.1f;
                    if (x < lo) {
                        x = lo;
                    }
                    if (0.0f < x) {
                        x = 0.0f;
                    }
                    hero_set_up_component(&hero.intended_vel, &hero.intended_vel, x);
                }
            }
        }
        if (hero.state == 0x14) {
            f32 len = vec_length(&hero.intended_vel);
            f32 limit = hero.radius - 0.02f;
            if (limit < len) {
                vec_scale(&hero.intended_vel, &hero.intended_vel, limit / len);
            }
        }
    } else if (hero.state == 0x44) {
    } else if (hero.no_cap_timer == 0) {
        f32 len = vec_length(&hero.intended_vel);
        f32 limit = hero.radius - 0.02f;
        if (limit < len) {
            vec_set_length(&hero.intended_vel, &hero.intended_vel, limit);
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
        hero_ground_probe();
        vec_sub_ab(&hero.vel, &hero.pos, &old_position);
        hero_ease_to_ground();
    } else {
        hero_ground_probe();
    }
    vec_sub_ba(&hero.resolved_velocity, &hero.pos, &old_position);
    *(vu0_q *)&hero.level_velocity = *(vu0_q *)&hero.resolved_velocity;
    *(vu0_q *)&hero.vertical_velocity = *(vu0_q *)&hero.resolved_velocity;
    vec_set_length(&hero.resolved_velocity, &hero.resolved_velocity, 1.0f);
    {
        f32 d = vec3_dot(&hero.resolved_velocity, &hero.intended_vel);
        if (d < 0.0f) {
            d = 0.0f;
        }
        vec_set_length(&hero.resolved_velocity, &hero.intended_vel, d);
    }
    *(vu0_q *)&t1 = *(vu0_q *)&hero.intended_vel;
    hero_remove_up_component(&t1, &t1);
    hero_remove_up_component(&hero.level_velocity, &hero.level_velocity);
    vec_set_length(&hero.level_velocity, &hero.level_velocity, 1.0f);
    {
        f32 d = vec3_dot(&hero.level_velocity, &t1);
        if (d < 0.0f) {
            d = 0.0f;
        }
        vec_set_length(&hero.level_velocity, &t1, d);
    }
    *(vu0_q *)&t2 = *(vu0_q *)&hero.intended_vel;
    hero_frame_set_length_xy(&t2, &t2, 0.0f);
    hero_frame_set_length_xy(&hero.vertical_velocity, &hero.vertical_velocity, 0.0f);
    vec_set_length(&hero.vertical_velocity, &hero.vertical_velocity, 1.0f);
    {
        f32 d = vec3_dot(&hero.vertical_velocity, &t2);
        if (d < 0.0f) {
            d = 0.0f;
        }
        vec_set_length(&hero.vertical_velocity, &t2, d);
    }
    hero.speed_own_a = vec_length(&hero.resolved_velocity);
    hero.speed_own_b = hero_frame_length_xy(&hero.resolved_velocity);
    *(vu0_q *)&t1 = *(vu0_q *)&hero.resolved_velocity;
    hero.forward_speed = hero_forward_dot(&t1);
    hero.up_speed = hero_up_component(&hero.resolved_velocity);
    if (hero.forward_speed < 0.0f) {
        hero.forward_speed = 0.0f;
    }
    *(vu0_q *)&t1 = *(vu0_q *)&hero.pos;
    if (0.0001f < vec_length(&hero.carry_accum)) {
        f32 w;
        vec_add_ba(&hero.pos, &hero.pos, &hero.carry_accum);
        w = hero.carry_accum.w;
        qzero(&hero.carry_accum);
        hero.carry_accum.w = w;
        hero_collide_with_rewind();
        hero_ground_probe();
        vec_sub_ab(&hero.vel, &hero.pos, &old_position);
        hero_ease_to_ground();
    }
    vec_sub_ba(&hero.carried, &hero.pos, &t1);
    hero.carried_distance = vec_length(&hero.carried);
    hero.carried.w = hero.carry_accum.w;
    hero.carry_accum.w = 0.0f;
    vec_sub_ba(&hero.vel, &hero.pos, &old_position);
    hero.move_slope = 0.0f;
    if (0.004f < hero.speed_own_b) {
        f32 q = hero.vel.z / hero.speed_own_b;
        hero.move_slope = q;
        if (0.5f < q) {
            hero.move_slope = 0.5f;
        } else if (q < -0.5f) {
            hero.move_slope = -0.5f;
        }
    }
    if (1.0400001f < hero.speed_own_a) {
        vec_scale(&hero.vel, &hero.vel, 1.0400001f / hero.speed_own_a);
        hero.speed_own_a = 1.0400001f;
    }
}
/* localdecomp:end func_L08_004D1D30 */
