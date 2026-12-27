#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern f32 hero_up_component(void *);
#include "vu0.h"
#include "structs/hero_types.h"
extern struct Hero hero_us;

/* localdecomp:start func_L01_004ECDA0 */
typedef struct {
    u8 unk_00[0x80]; vu0_v4 pos;
    vu0_v4 rot;
    u8 unk_A0[0xF0 - 0xA0]; vu0_v4 intended_vel;
    vu0_v4 carry_accum;
    vu0_v4 vel;
    vu0_v4 resolved_velocity;
    vu0_v4 vertical_velocity;
    vu0_v4 level_velocity;
    vu0_v4 carried;
    u8 momentum[0x170 - 0x160]; f32 speed_own_a, speed_own_b, forward_speed, move_slope, up_speed, length;
    u8 unk_188[0x1F0 - 0x188]; s16 no_cap_timer;
    u8 unk_1F2[0x284 - 0x1F2]; f32 radius;
    u8 unk_288[0x28C - 0x288]; s32 moby_touched;
    u8 unk_290[0x2A7 - 0x290]; u8 wall_hit;
    u8 unk_2A8[0x33C - 0x2A8]; f32 ground_clearance;
    u8 unk_340[0x538 - 0x340]; s32 ledge_moby;
    u8 unk_53C[0x9E0 - 0x53C]; vu0_v4 move_impulse;
    u8 unk_9F0[0x25C4 - 0x9F0]; s32 state;
    u8 unk_25C8[0x25CC - 0x25C8]; s32 state_type;
} Hero_004F0B78;
/* The hero's move for one frame: caps the intended velocity to just under his radius, adds it and
   any push, then runs collision, the ground probe and ground snapping. Afterwards it derives the
   actual velocity, speeds and climb rate, and applies a platform carry as a second collided move.
   */
void hero_move_step_us(void) {
    extern void hero_platform_carry_us(s32, void *, void *);
    extern f32 hero_frame_length_xy(void *);
    extern void hero_frame_set_length_xy(void *, void *, f32);
    extern f32 hero_up_component(void *);
    extern void hero_set_up_component(void *, void *, f32);
    extern f32 vec_length_us(void *);
    extern void vec_scale_us(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern f32 vec_length_xy_us(void *);
    extern void set_vector_length_xy_us(void *, void *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void hero_collide_with_rewind(void);
    extern void func_L01_004EBA68_004ECDA0(void);
    extern void hero_ease_to_ground_us(void);
    extern f32 vec3_dot_us(void *, void *);
    extern void hero_remove_up_component(void *, void *);
    extern f32 hero_forward_dot(vu0_q *);
    vu0_v4 previous, temp, vertical;
    s32 state;
    f32 magnitude, limit, dot;
    *(vu0_q *)&previous = *(vu0_q *)&hero_us.pos;
    hero_platform_carry_us((s32)hero_us.ledge_moby, &hero_us.carry_accum, &hero_us.rot);
    state = hero_us.state;
    if (state == 20 || state == 95 || state == 92 || state == 162 || state == 134) {
        if (hero_us.no_cap_timer == 0) {
            magnitude = hero_frame_length_xy(&hero_us.intended_vel);
            limit = hero_us.radius - 0.02f;
            if (limit < magnitude) hero_frame_set_length_xy(&hero_us.intended_vel, &hero_us.intended_vel, limit);
        }
        {
            f32 component = hero_up_component(&hero_us.intended_vel);
            if (component < 0.0f && component < -hero_us.ground_clearance) {
                if (component < -hero_us.ground_clearance - 0.1f)
                    component = -hero_us.ground_clearance - 0.1f;
                if (component > 0.0f) component = 0.0f;
                hero_set_up_component(&hero_us.intended_vel, &hero_us.intended_vel, component);
            }
        }
        if (hero_us.state == 20) {
            f32 mag2 = vec_length_us(&hero_us.intended_vel);
            f32 lim2 = hero_us.radius - 0.02f;
            if (lim2 < mag2) vec_scale_us(&hero_us.intended_vel, &hero_us.intended_vel, lim2 / mag2);
        }
    } else {
        s32 stype = hero_us.state_type;
        if (stype == 15) {
            if (hero_us.no_cap_timer == 0) {
                magnitude = vec_length_xy_us(&hero_us.intended_vel);
                limit = hero_us.radius - 0.02f;
                if (limit < magnitude) set_vector_length_xy_us(&hero_us.intended_vel, &hero_us.intended_vel, limit);
            }
        } else if (stype == 13) {
        } else if (stype == 14) {
        } else if (state != 68 && hero_us.no_cap_timer == 0) {
            magnitude = vec_length_us(&hero_us.intended_vel);
            limit = hero_us.radius - 0.02f;
            if (limit < magnitude) vec_set_length_us(&hero_us.intended_vel, &hero_us.intended_vel, limit);
        }
    }
    {
        vec_add_ab(&hero_us.pos, &hero_us.pos, &hero_us.intended_vel);
        vec_add_ab(&hero_us.pos, &hero_us.pos, &hero_us.move_impulse);
        qzero(&hero_us.move_impulse);
        hero_us.wall_hit = 0;
        hero_us.moby_touched = 0;
        if (vec_length_us(&hero_us.carry_accum) <= 0.00009999999747378752f) {
            hero_collide_with_rewind();
            func_L01_004EBA68_004ECDA0();
            vec_sub_ab(&hero_us.vel, &hero_us.pos, &previous);
            hero_ease_to_ground_us();
        } else func_L01_004EBA68_004ECDA0();
    }
    {
        vec_sub_ba(&hero_us.resolved_velocity, &hero_us.pos, &previous);
        *(vu0_q *)&((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->level_velocity = *(vu0_q *)&((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->resolved_velocity;
        *(vu0_q *)&((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->vertical_velocity = *(vu0_q *)&((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->resolved_velocity;
        vec_set_length_us(&hero_us.resolved_velocity, &hero_us.resolved_velocity, 1.0f);
        dot = vec3_dot_us(&hero_us.resolved_velocity, &hero_us.intended_vel);
        if (dot < 0.0f) dot = 0.0f;
        vec_set_length_us(&hero_us.resolved_velocity, &hero_us.intended_vel, dot);
        *(vu0_q *)&temp = *(vu0_q *)&hero_us.intended_vel;
        hero_remove_up_component(&temp, &temp);
        hero_remove_up_component(&hero_us.level_velocity, &hero_us.level_velocity);
        vec_set_length_us(&hero_us.level_velocity, &hero_us.level_velocity, 1.0f);
        dot = vec3_dot_us(&hero_us.level_velocity, &temp);
        if (dot < 0.0f) dot = 0.0f;
        vec_set_length_us(&hero_us.level_velocity, &temp, dot);
        *(vu0_q *)&vertical = *(vu0_q *)&hero_us.intended_vel;
        hero_frame_set_length_xy(&vertical, &vertical, 0.0f);
        hero_frame_set_length_xy(&hero_us.vertical_velocity, &hero_us.vertical_velocity, 0.0f);
        vec_set_length_us(&hero_us.vertical_velocity, &hero_us.vertical_velocity, 1.0f);
        dot = vec3_dot_us(&hero_us.vertical_velocity, &vertical);
        if (dot < 0.0f) dot = 0.0f;
        vec_set_length_us(&hero_us.vertical_velocity, &vertical, dot);
        hero_us.speed_own_a = vec_length_us(&hero_us.resolved_velocity);
        hero_us.speed_own_b = hero_frame_length_xy(&hero_us.resolved_velocity);
        *(vu0_q *)&temp = *(vu0_q *)&((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->resolved_velocity;
        ((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->forward_speed = hero_forward_dot((vu0_q *)&temp);
        ((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->up_speed = hero_up_component(&hero_us.resolved_velocity);
        if (((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->forward_speed < 0.0f) ((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->forward_speed = 0.0f;
        *(vu0_q *)&temp = *(vu0_q *)&hero_us.pos;
        if (vec_length_us(&hero_us.carry_accum) > 0.00009999999747378752f) {
            vec_add_ba(&hero_us.pos, &hero_us.pos, &hero_us.carry_accum);
            { f32 saved_w = hero_us.carry_accum.w;
              qzero(&hero_us.carry_accum);
              hero_us.carry_accum.w = saved_w;
            }
            hero_collide_with_rewind();
            func_L01_004EBA68_004ECDA0();
            vec_sub_ab(&hero_us.vel, &hero_us.pos, &previous);
            hero_ease_to_ground_us();
        }
        vec_sub_ba(&hero_us.carried, &hero_us.pos, &temp);
        ((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->length = vec_length_us(&hero_us.carried);
        hero_us.carried.w = hero_us.carry_accum.w;
        hero_us.carry_accum.w = 0.0f;
        vec_sub_ba(&hero_us.vel, &hero_us.pos, &previous);
        ((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->move_slope = 0.0f;
        if (hero_us.speed_own_b > 0.004000000189989805f) {
            ((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->move_slope = hero_us.vel.z / hero_us.speed_own_b;
            if (((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->move_slope > 0.5f) ((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->move_slope = 0.5f;
            else if (((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->move_slope < -0.5f) ((Hero_004F0B78 *)&(*(struct Hero *)&hero_us))->move_slope = -0.5f;
        }
    }
    if (hero_us.speed_own_a > 0.866666734f) {
        vec_scale_us(&hero_us.vel, &hero_us.vel, 0.866666734f / hero_us.speed_own_a);
        hero_us.speed_own_a = 0.866666734f;
    }
}
/* localdecomp:end func_L01_004ECDA0 */
