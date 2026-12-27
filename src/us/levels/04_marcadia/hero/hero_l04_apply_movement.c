#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L04_004FBB28 */

extern struct Hero hero_us;
extern void hero_platform_carry_us(s32, void *, void *);
extern f32 hero_frame_length_xy(void *);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern f32 hero_up_component(void *);
extern void hero_set_up_component(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void hero_remove_up_component(void *, void *);
extern void hero_collide_with_rewind(void);
extern void hero_l04_ground_probe_us(void);
extern void hero_ease_to_ground_us(void);
extern f32 hero_forward_dot(void *);

/* Moves the hero for this frame: caps his velocity, adds it and any push to his position,
   resolves collision (again after any platform carry) and records how far he actually moved and
   the speeds and slope derived from that. */
void hero_l04_apply_movement_us(void) {
    vu0_v4 old;
    vu0_v4 t1;
    vu0_v4 t2;
    s32 st;

    *(vu0_q *)&old = *(vu0_q *)&hero_us.pos;
    hero_platform_carry_us((s32)hero_us.ledge_moby, &hero_us.carry_accum, &hero_us.rot);
    st = hero_us.state;
    if (st == 0x14 || st == 0x5F || st == 0x5C || st == 0xA2 || st == 0x86) {
        if (hero_us.no_cap_timer == 0) {
            f32 len = hero_frame_length_xy(&hero_us.intended_vel);
            f32 k = hero_us.radius - 0.02f;
            if (k < len) {
                hero_frame_set_length_xy(&hero_us.intended_vel, &hero_us.intended_vel, k);
            }
        }
        {
            f32 x = hero_up_component(&hero_us.intended_vel);
            if (x < 0.0f) {
                f32 lim = -hero_us.ground_clearance;
                if (x < lim) {
                    f32 lo = lim - 0.1f;
                    if (x < lo) {
                        x = lo;
                    }
                    if (0.0f < x) {
                        x = 0.0f;
                    }
                    hero_set_up_component(&hero_us.intended_vel, &hero_us.intended_vel, x);
                }
            }
        }
        if (hero_us.state == 0x14) {
            f32 len = vec_length_us(&hero_us.intended_vel);
            f32 k = hero_us.radius - 0.02f;
            if (k < len) {
                vec_scale_us(&hero_us.intended_vel, &hero_us.intended_vel, k / len);
            }
        }
    } else if (hero_us.state_type == 0xD) {
    } else if (hero_us.state_type == 0xE) {
    } else if (st == 0x44) {
    } else if (hero_us.no_cap_timer == 0) {
        f32 len = vec_length_us(&hero_us.intended_vel);
        f32 k = hero_us.radius - 0.02f;
        if (k < len) {
            vec_set_length_us(&hero_us.intended_vel, &hero_us.intended_vel, k);
        }
    }
    vec_add_ab(&hero_us.pos, &hero_us.pos, &hero_us.intended_vel);
    vec_add_ab(&hero_us.pos, &hero_us.pos, &hero_us.move_impulse);
    qzero(&hero_us.move_impulse);
    hero_us.wall_hit = 0;
    hero_us.moby_touched = 0;
    if (vec_length_us(&hero_us.carry_accum) <= 0.0001f) {
        hero_collide_with_rewind();
        hero_l04_ground_probe_us();
        vec_sub_ab(&hero_us.vel, &hero_us.pos, &old);
        hero_ease_to_ground_us();
    } else {
        hero_l04_ground_probe_us();
    }
    vec_sub_ba(&hero_us.resolved_velocity, &hero_us.pos, &old);
    *(vu0_q *)&hero_us.level_velocity = *(vu0_q *)&hero_us.resolved_velocity;
    *(vu0_q *)&hero_us.vertical_velocity = *(vu0_q *)&hero_us.resolved_velocity;
    vec_set_length_us(&hero_us.resolved_velocity, &hero_us.resolved_velocity, 1.0f);
    {
        f32 d = vec3_dot_us(&hero_us.resolved_velocity, &hero_us.intended_vel);
        if (d < 0.0f) {
            d = 0.0f;
        }
        vec_set_length_us(&hero_us.resolved_velocity, &hero_us.intended_vel, d);
    }
    *(vu0_q *)&t1 = *(vu0_q *)&hero_us.intended_vel;
    hero_remove_up_component(&t1, &t1);
    hero_remove_up_component(&hero_us.level_velocity, &hero_us.level_velocity);
    vec_set_length_us(&hero_us.level_velocity, &hero_us.level_velocity, 1.0f);
    {
        f32 d = vec3_dot_us(&hero_us.level_velocity, &t1);
        if (d < 0.0f) {
            d = 0.0f;
        }
        vec_set_length_us(&hero_us.level_velocity, &t1, d);
    }
    *(vu0_q *)&t2 = *(vu0_q *)&hero_us.intended_vel;
    hero_frame_set_length_xy(&t2, &t2, 0.0f);
    hero_frame_set_length_xy(&hero_us.vertical_velocity, &hero_us.vertical_velocity, 0.0f);
    vec_set_length_us(&hero_us.vertical_velocity, &hero_us.vertical_velocity, 1.0f);
    {
        f32 d = vec3_dot_us(&hero_us.vertical_velocity, &t2);
        if (d < 0.0f) {
            d = 0.0f;
        }
        vec_set_length_us(&hero_us.vertical_velocity, &t2, d);
    }
    hero_us.speed_own_a = vec_length_us(&hero_us.resolved_velocity);
    hero_us.speed_own_b = hero_frame_length_xy(&hero_us.resolved_velocity);
    *(vu0_q *)&t1 = *(vu0_q *)&hero_us.resolved_velocity;
    hero_us.forward_speed = hero_forward_dot(&t1);
    hero_us.up_speed = hero_up_component(&hero_us.resolved_velocity);
    if (hero_us.forward_speed < 0.0f) {
        hero_us.forward_speed = 0.0f;
    }
    *(vu0_q *)&t1 = *(vu0_q *)&hero_us.pos;
    if (0.0001f < vec_length_us(&hero_us.carry_accum)) {
        f32 w;
        vec_add_ba(&hero_us.pos, &hero_us.pos, &hero_us.carry_accum);
        w = hero_us.carry_accum.w;
        qzero(&hero_us.carry_accum);
        hero_us.carry_accum.w = w;
        hero_collide_with_rewind();
        hero_l04_ground_probe_us();
        vec_sub_ab(&hero_us.vel, &hero_us.pos, &old);
        hero_ease_to_ground_us();
    }
    vec_sub_ba(&hero_us.carried, &hero_us.pos, &t1);
    hero_us.carried_distance = vec_length_us(&hero_us.carried);
    hero_us.carried.w = hero_us.carry_accum.w;
    hero_us.carry_accum.w = 0.0f;
    vec_sub_ba(&hero_us.vel, &hero_us.pos, &old);
    hero_us.move_slope = 0.0f;
    if (0.004f < hero_us.speed_own_b) {
        f32 q = hero_us.vel.z / hero_us.speed_own_b;
        hero_us.move_slope = q;
        if (0.5f < q) {
            hero_us.move_slope = 0.5f;
        } else if (q < -0.5f) {
            hero_us.move_slope = -0.5f;
        }
    }
    if (0.866666734f < hero_us.speed_own_a) {
        vec_scale_us(&hero_us.vel, &hero_us.vel, 0.866666734f / hero_us.speed_own_a);
        hero_us.speed_own_a = 0.866666734f;
    }
}
/* localdecomp:end func_L04_004FBB28 */
