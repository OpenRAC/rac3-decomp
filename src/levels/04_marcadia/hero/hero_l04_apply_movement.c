#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_004FFC48 */
typedef struct HeroMovementView {
    u8 pad0[0x80];
    vu0_v4 position;
    vu0_v4 rotation;
    u8 padA0[0xF0 - 0xA0];
    vu0_v4 velocity;
    vu0_v4 platform_carry;
    vu0_v4 displacement;
    vu0_v4 moved_velocity;
    vu0_v4 vertical_velocity;
    vu0_v4 level_velocity;
    vu0_v4 carried_move;
    u8 pad160[0x10];
    f32 speed;
    f32 level_speed;
    f32 forward_speed;
    f32 slope;
    f32 up_speed;
    f32 carried_distance;
    u8 pad188[0x1F0 - 0x188];
    s16 no_cap_timer;
    u8 pad1F2[0x284 - 0x1F2];
    f32 radius;
    u8 pad288[4];
    s32 moby_touched;
    u8 pad290[0x2A7 - 0x290];
    u8 b2A7;
    u8 pad2A8[0x33C - 0x2A8];
    f32 ground_clearance;
    u8 pad340[0x538 - 0x340];
    s32 platform;
    u8 pad53C[0x9E0 - 0x53C];
    vu0_v4 push;
    u8 pad9F0[0x25C4 - 0x9F0];
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
} HeroMovementView;

extern HeroMovementView hero;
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

    *(vu0_q *)&start_pos = *(vu0_q *)&hero.position;
    hero_platform_carry(hero.platform, &hero.platform_carry, &hero.rotation);
    state = hero.state;
    if (state == 0x14 || state == 0x5F || state == 0x5C || state == 0xA2 || state == 0x86) {
        if (hero.no_cap_timer == 0) {
            f32 length = hero_frame_length_xy(&hero.velocity);
            f32 max_move = hero.radius - 0.02f;
            if (max_move < length) {
                hero_frame_set_length_xy(&hero.velocity, &hero.velocity, max_move);
            }
        }
        {
            f32 up_speed = hero_up_component(&hero.velocity);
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
                    hero_set_up_component(&hero.velocity, &hero.velocity, up_speed);
                }
            }
        }
        if (hero.state == 0x14) {
            f32 length = vec_length(&hero.velocity);
            f32 max_move = hero.radius - 0.02f;
            if (max_move < length) {
                vec_scale(&hero.velocity, &hero.velocity, max_move / length);
            }
        }
    } else if (hero.state_type == 0xD) {
    } else if (hero.state_type == 0xE) {
    } else if (state == 0x44) {
    } else if (hero.no_cap_timer == 0) {
        f32 length = vec_length(&hero.velocity);
        f32 max_move = hero.radius - 0.02f;
        if (max_move < length) {
            vec_set_length(&hero.velocity, &hero.velocity, max_move);
        }
    }
    vec_add_ab(&hero.position, &hero.position, &hero.velocity);
    /* A one-frame push, cleared once applied. */
    vec_add_ab(&hero.position, &hero.position, &hero.push);
    qzero(&hero.push);
    hero.b2A7 = 0;
    hero.moby_touched = 0;
    if (vec_length(&hero.platform_carry) <= 0.0001f) {
        hero_collide_with_rewind();
        hero_l04_ground_probe();
        vec_sub_ab(&hero.displacement, &hero.position, &start_pos);
        hero_ease_to_ground();
    } else {
        hero_l04_ground_probe();
    }
    vec_sub_ba(&hero.moved_velocity, &hero.position, &start_pos);
    *(vu0_q *)&hero.level_velocity = *(vu0_q *)&hero.moved_velocity;
    *(vu0_q *)&hero.vertical_velocity = *(vu0_q *)&hero.moved_velocity;
    vec_set_length(&hero.moved_velocity, &hero.moved_velocity, 1.0f);
    {
        f32 along = vec3_dot(&hero.moved_velocity, &hero.velocity);
        if (along < 0.0f) {
            along = 0.0f;
        }
        vec_set_length(&hero.moved_velocity, &hero.velocity, along);
    }
    *(vu0_q *)&tmp = *(vu0_q *)&hero.velocity;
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
    *(vu0_q *)&up_part = *(vu0_q *)&hero.velocity;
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
    hero.speed = vec_length(&hero.moved_velocity);
    hero.level_speed = hero_frame_length_xy(&hero.moved_velocity);
    *(vu0_q *)&tmp = *(vu0_q *)&hero.moved_velocity;
    hero.forward_speed = hero_forward_dot(&tmp);
    hero.up_speed = hero_up_component(&hero.moved_velocity);
    if (hero.forward_speed < 0.0f) {
        hero.forward_speed = 0.0f;
    }
    *(vu0_q *)&tmp = *(vu0_q *)&hero.position;
    if (0.0001f < vec_length(&hero.platform_carry)) {
        f32 carry_w;
        vec_add_ba(&hero.position, &hero.position, &hero.platform_carry);
        carry_w = hero.platform_carry.w;
        qzero(&hero.platform_carry);
        hero.platform_carry.w = carry_w;
        hero_collide_with_rewind();
        hero_l04_ground_probe();
        vec_sub_ab(&hero.displacement, &hero.position, &start_pos);
        hero_ease_to_ground();
    }
    vec_sub_ba(&hero.carried_move, &hero.position, &tmp);
    hero.carried_distance = vec_length(&hero.carried_move);
    hero.carried_move.w = hero.platform_carry.w;
    hero.platform_carry.w = 0.0f;
    vec_sub_ba(&hero.displacement, &hero.position, &start_pos);
    hero.slope = 0.0f;
    if (0.004f < hero.level_speed) {
        f32 slope_ratio = hero.displacement.z / hero.level_speed;
        hero.slope = slope_ratio;
        if (0.5f < slope_ratio) {
            hero.slope = 0.5f;
        } else if (slope_ratio < -0.5f) {
            hero.slope = -0.5f;
        }
    }
    if (1.0400001f < hero.speed) {
        vec_scale(&hero.displacement, &hero.displacement, 1.0400001f / hero.speed);
        hero.speed = 1.0400001f;
    }
}
/* localdecomp:end func_L04_004FFC48 */
