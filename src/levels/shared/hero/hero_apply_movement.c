#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L08_004D1D30 */
typedef struct HeroMovementView {
    u8 pad0[0x80];
    vu0_v4 position;
    vu0_v4 v90;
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
    s16 h1F0;
    u8 pad1F2[0x284 - 0x1F2];
    f32 f284;
    u8 pad288[4];
    s32 w28C;
    u8 pad290[0x2A7 - 0x290];
    u8 b2A7;
    u8 pad2A8[0x33C - 0x2A8];
    f32 f33C;
    u8 pad340[0x538 - 0x340];
    s32 w538;
    u8 pad53C[0x9E0 - 0x53C];
    vu0_v4 push;
    u8 pad9F0[0x25C4 - 0x9F0];
    s32 state;
    u8 pad25C8[4];
    s32 w25CC;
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

    *(vu0_q *)&old_position = *(vu0_q *)&hero.position;
    hero_platform_carry(hero.w538, &hero.platform_carry, &hero.v90);
    state = hero.state;
    if (state == 0x14 || state == 0x5F || state == 0x5C || state == 0xA2 || state == 0x86) {
        if (hero.h1F0 == 0) {
            f32 len = hero_frame_length_xy(&hero.velocity);
            f32 limit = hero.f284 - 0.02f;
            if (limit < len) {
                hero_frame_set_length_xy(&hero.velocity, &hero.velocity, limit);
            }
        }
        {
            f32 x = hero_up_component(&hero.velocity);
            if (x < 0.0f) {
                f32 lim = -hero.f33C;
                if (x < lim) {
                    f32 lo = lim - 0.1f;
                    if (x < lo) {
                        x = lo;
                    }
                    if (0.0f < x) {
                        x = 0.0f;
                    }
                    hero_set_up_component(&hero.velocity, &hero.velocity, x);
                }
            }
        }
        if (hero.state == 0x14) {
            f32 len = vec_length(&hero.velocity);
            f32 limit = hero.f284 - 0.02f;
            if (limit < len) {
                vec_scale(&hero.velocity, &hero.velocity, limit / len);
            }
        }
    } else if (hero.state == 0x44) {
    } else if (hero.h1F0 == 0) {
        f32 len = vec_length(&hero.velocity);
        f32 limit = hero.f284 - 0.02f;
        if (limit < len) {
            vec_set_length(&hero.velocity, &hero.velocity, limit);
        }
    }
    vec_add_ab(&hero.position, &hero.position, &hero.velocity);
    /* A one-frame push, cleared once applied. */
    vec_add_ab(&hero.position, &hero.position, &hero.push);
    qzero(&hero.push);
    hero.b2A7 = 0;
    hero.w28C = 0;
    if (vec_length(&hero.platform_carry) <= 0.0001f) {
        hero_collide_with_rewind();
        hero_ground_probe();
        vec_sub_ab(&hero.displacement, &hero.position, &old_position);
        hero_ease_to_ground();
    } else {
        hero_ground_probe();
    }
    vec_sub_ba(&hero.moved_velocity, &hero.position, &old_position);
    *(vu0_q *)&hero.level_velocity = *(vu0_q *)&hero.moved_velocity;
    *(vu0_q *)&hero.vertical_velocity = *(vu0_q *)&hero.moved_velocity;
    vec_set_length(&hero.moved_velocity, &hero.moved_velocity, 1.0f);
    {
        f32 d = vec3_dot(&hero.moved_velocity, &hero.velocity);
        if (d < 0.0f) {
            d = 0.0f;
        }
        vec_set_length(&hero.moved_velocity, &hero.velocity, d);
    }
    *(vu0_q *)&t1 = *(vu0_q *)&hero.velocity;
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
    *(vu0_q *)&t2 = *(vu0_q *)&hero.velocity;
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
    hero.speed = vec_length(&hero.moved_velocity);
    hero.level_speed = hero_frame_length_xy(&hero.moved_velocity);
    *(vu0_q *)&t1 = *(vu0_q *)&hero.moved_velocity;
    hero.forward_speed = hero_forward_dot(&t1);
    hero.up_speed = hero_up_component(&hero.moved_velocity);
    if (hero.forward_speed < 0.0f) {
        hero.forward_speed = 0.0f;
    }
    *(vu0_q *)&t1 = *(vu0_q *)&hero.position;
    if (0.0001f < vec_length(&hero.platform_carry)) {
        f32 w;
        vec_add_ba(&hero.position, &hero.position, &hero.platform_carry);
        w = hero.platform_carry.w;
        qzero(&hero.platform_carry);
        hero.platform_carry.w = w;
        hero_collide_with_rewind();
        hero_ground_probe();
        vec_sub_ab(&hero.displacement, &hero.position, &old_position);
        hero_ease_to_ground();
    }
    vec_sub_ba(&hero.carried_move, &hero.position, &t1);
    hero.carried_distance = vec_length(&hero.carried_move);
    hero.carried_move.w = hero.platform_carry.w;
    hero.platform_carry.w = 0.0f;
    vec_sub_ba(&hero.displacement, &hero.position, &old_position);
    hero.slope = 0.0f;
    if (0.004f < hero.level_speed) {
        f32 q = hero.displacement.z / hero.level_speed;
        hero.slope = q;
        if (0.5f < q) {
            hero.slope = 0.5f;
        } else if (q < -0.5f) {
            hero.slope = -0.5f;
        }
    }
    if (1.0400001f < hero.speed) {
        vec_scale(&hero.displacement, &hero.displacement, 1.0400001f / hero.speed);
        hero.speed = 1.0400001f;
    }
}
/* localdecomp:end func_L08_004D1D30 */
