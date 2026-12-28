#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/moby_types.h"
extern f32 moby_anim_frame_number(void *);
extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);

/* localdecomp:start func_L01_00452258 */
/* declared by `moby_knockback_step`'s C before it went back to INCLUDE_ASM */
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);


extern void func_L01_0044DF40_00452258(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern f32 height_above_ground(void *, s32, s32);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern f32 gravity_height_at(void *);
extern void func_L01_0044AEB8_00452258(void *, s32 *);
extern f32 moby_relative_yaw(void *, void *, s32);
extern struct CollResult coll_result_us;

/* The same knockback frame for levels with their own gravity, working along the local down
   direction. Returns the same kind of flags. */
s32 moby_knockback_step_gravity_us(struct Moby *moby, MoveState *state) {
    vu0_v4 probeEnd, start, normal, tangent, direction, slide;
    union {
        vu0_v4 rotation[3];
        struct { vu0_v4 turn, slopeAdjustment, rayStart; } vector;
    } transform;
    vu0_v4 rayEnd;
    f32 speed, root0, root1, zero, finalSpeed;
    f32 length, impact, projected;
    s32 result = 0;
    s32 useHit;

    func_L01_0044DF40_00452258((&moby->position), &normal, 0);
    matrix_align_to_down(moby->matrix, &normal, 0);
    impact = height_above_ground((&moby->position), 0, 0);
    projected = -vec3_dot_us((&state->velocity), &normal);

    if (state->mode == 0) {
        moby_offset_along_gravity(moby, (&state->velocity), (&state->velocity), state->speed);
        length = state->speed * vec_length_us(&normal);
    } else {
        moby_offset_along_gravity(moby, (&state->velocity), (&state->velocity), state->slopeSpeed);
        length = state->slopeSpeed * vec_length_us(&normal);
    }

    start = moby->position;
    moby_offset_along_gravity(moby, &start, &start, -state->probeOffset);
    vec_set_length_us(&tangent, &normal, -projected);
    vec_sub_ab((&state->velocity), (&state->velocity), &tangent);
    speed = vec_length_us((&state->velocity));
    {
        f32 target = 0.0333333351f;
        if (state->mode >= 2) target = 0.0f;
        approach_float_us(&speed, target, state->boundarySpeed);
    }
    vec_set_length_us((&state->velocity), (&state->velocity), speed);
    vec_add_ab((&state->velocity), (&state->velocity), &tangent);

    if (moby->position.x < 2.0f || moby->position.x > 1021.0f || moby->position.y < 2.0f || moby->position.y > 1021.0f ||
        moby->position.z < 2.0f || moby->position.z > 1021.0f) {
        result = 1;
    }
    if (state->mode != 0 && gravity_height_at((&moby->position)) < state->minimumHeight) {
        result |= 1;
    }

    if (state->animationThreshold > 0.0f && state->maxAnimation > 0.0f) {
        switch (state->mode) {
        case 0:
            {
            f32 distance = fabs_asm(projected / length);
            if (distance > 2.0f) {
                f32 speed = 2.0f * (state->maxAnimation - moby_anim_frame_number(moby)) / distance;
                if (speed > 0.0f) approach_float_us(&moby->anim_speed, speed, 0.100000001f);
            }
            }
            break;
        case 1:
            if (state->animationThreshold <= moby_anim_frame_number(moby)) {
                moby->anim_speed = 0.0f;
            } else {
                f32 acceleration = length * -0.5f;
                f32 speed;
                length = 60.0f;
                if (quadratic_solve(acceleration, projected - acceleration, impact, &root0, &root1) > 0 &&
                    root0 > 0.0f && root0 < length) {
                    length = root0;
                }
                if (length < 0.0001f) length = 0.0001f;
                speed = 2.0f * (state->animationThreshold - moby_anim_frame_number(moby)) / length;
                if (speed > 2.0f) speed = 2.0f;
                else if (speed < 0.0f) speed = 0.0f;
                approach_float_us(&moby->anim_speed, speed, 0.100000001f);
            }
            break;
        case 2:
            moby->anim_speed = 1.0f;
            vec_set_length_us(&direction, &normal, -0.2f);
            vec_add_ba(&direction, &direction, (&moby->position));
            vec_set_length_us(&slide, &normal, 1.0f);
            vec_add_ab(&slide, &slide, (&moby->position));
            if (!coll_line_us(&direction, &slide, 2, moby, 0)) state->mode = 1;
            break;
        }
    }

    func_L01_0044AEB8_00452258(&direction, (s32 *)&state->turnTarget);
    {
        f32 yaw = moby_relative_yaw(moby, &direction, 0);
        zero = 0.0f;
        angle_approach(&zero, &state->turnRate, 0, yaw, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, 3.14159274f);
    }
    qzero(&slide);
    slide.z = state->turnRate;
    mat3_from_euler_vu0_us(transform.rotation, &slide);
    matrix_multiply_us(moby->matrix, moby->matrix, transform.rotation);

    vec_add_ab((&moby->position), (&moby->position), (&state->velocity));
    vec_add_ab(&probeEnd, &start, (&state->velocity));
    vec_add_ab(&direction, &probeEnd, (&state->velocity));
    ball_damage_pushed(moby, &direction, 0x8000000, state->probeRange, 1.0f, 1.0f, 0, 1, 0);

    if (state->probeRange < vec_length_us((&state->velocity)) && coll_line_us(&start, &probeEnd, 0x24, moby, 0)) {
        *(vu0_q *)&probeEnd = *(vu0_q *)&coll_result_us.pos;
    }

    {
        s32 missed = coll_sphere_push(&probeEnd, 0x24, moby, state->probeRange);
        useHit = 0;
        if (!missed) {
            if (!coll_line_us(&probeEnd, (&moby->position), 0x24, moby, 0)) goto finish;
            useHit = 1;
        }
    }
    result |= 4;
    if (useHit) {
        *(vu0_q *)&moby->position = *(vu0_q *)&coll_result_us.pos;
    } else {
        *(vu0_q *)&moby->position = *(vu0_q *)&coll_result_us.corrected;
        vec_set_length_us(&transform.vector.turn, &normal, state->probeOffset);
        vec_add_ab((&moby->position), (&moby->position), &transform.vector.turn);
    }

    length = 1.0f;
    vec_set_length_us(&slide, &coll_result_us.normal, length);
    if (vec3_dot_us(&slide, &normal) <= -0.707f) {
        f32 dot = vec3_dot_us((&state->velocity), &slide);
        if (dot < 0.0f) {
            if (coll_result_us.moby == 0 || coll_result_us.surface > 0) {
                vec_set_length_us(&transform.vector.rayStart, &moby->matrix[2], 0.2f);
                vec_set_length_us(&rayEnd, &moby->matrix[2], -2.0f);
                vec_add_ba(&transform.vector.rayStart, &transform.vector.rayStart, (&moby->position));
                vec_add_ba(&rayEnd, &rayEnd, (&moby->position));
                if (coll_line_us(&transform.vector.rayStart, &rayEnd, 2, moby, 0)) state->mode = 2;
            }
            vec_set_length_us(&transform.vector.slopeAdjustment, &slide, dot);
            vec_sub_ab((&state->velocity), (&state->velocity), &transform.vector.slopeAdjustment);
            if (state->mode == 2) {
                finalSpeed = vec_length_us((&state->velocity));
                approach_float_us(&finalSpeed, 0.0f, state->slopeSpeed);
                vec_set_length_us((&state->velocity), (&state->velocity), finalSpeed);
            }
        }
    } else {
        f32 dot = vec3_dot_us((&state->velocity), &slide);
        if (dot < 0.0f) {
            dot = dot * -(state->slideSpeed + length);
            vec_set_length_us(&transform.vector.slopeAdjustment, &slide, dot);
            vec_add_ab((&state->velocity), (&state->velocity), &transform.vector.slopeAdjustment);
        }
    }

finish:
    if (state->mode == 0 && projected < 0.0f) {
        state->mode = 1;
    } else if (state->flags & 2) {
        if ((result & 4) && projected <= 0.0f) result |= 1;
    } else if (moby->anim_flags & 2) {
        result |= (state->flags & 1) ? 1 : 2;
    }
    return result;
}
/* localdecomp:end func_L01_00452258 */
