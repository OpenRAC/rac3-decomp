#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00455550 (src/levels/shared/L01_00454728.c). */
#include "common.h"
#include "vu0.h"
extern f32 moby_anim_frame_number(void *);
extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);

/* localdecomp:start func_L01_00452258 */
/* declared by func_L01_00454728's C before it went back to INCLUDE_ASM */
extern f32 func_003BEBF8(f32 *, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern f32 func_00388770(void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388730(void *, void *);
extern void func_00388BD0(void *, void *);
extern void func_00388EB8(void *, void *, void *);

typedef struct {
    u8 pad0[0x1A];
    u8 mode;
    u8 pad1B[0x11];
    f32 boundarySpeed;
    f32 probeRange;
    f32 probeOffset;
    u16 flags;
    u8 pad3A[2];
    f32 slideSpeed;
    f32 minimumHeight;
    u8 pad44[8];
    f32 speed;
    f32 slopeSpeed;
    f32 maxAnimation;
    u8 pad58[8];
    f32 animationThreshold;
    f32 turnTarget;
    f32 turnRate;
    u8 pad6C[0x14];
    vu0_v4 velocity;
} MoveState_00455550;

extern void func_L01_0044DF40_00452258(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern f32 height_above_ground(void *, s32, s32);
extern f32 func_00388730(void *, void *);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern f32 gravity_height_at(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
extern void func_L01_0044AEB8_00452258(void *, s32 *);
extern f32 moby_relative_yaw(void *, void *, s32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void func_00388BD0(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
typedef struct {
    u8 pad0[0x18];
    s32 obstacle;
    s32 kind;
    vu0_v4 hit;
    vu0_v4 corrected;
    vu0_v4 normal;
} Contact_00455550;
extern Contact_00455550 coll_result_us;

s32 moby_knockback_step_gravity(u8 *moby, MoveState_00455550 *state) {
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

    func_L01_0044DF40_00452258(((vu0_v4 *)(moby + 0x10)), &normal, 0);
    matrix_align_to_down(moby + 0xC0, &normal, 0);
    impact = height_above_ground(((vu0_v4 *)(moby + 0x10)), 0, 0);
    projected = -func_00388730((&state->velocity), &normal);

    if (state->mode == 0) {
        moby_offset_along_gravity(moby, (&state->velocity), (&state->velocity), state->speed);
        length = state->speed * func_00388770(&normal);
    } else {
        moby_offset_along_gravity(moby, (&state->velocity), (&state->velocity), state->slopeSpeed);
        length = state->slopeSpeed * func_00388770(&normal);
    }

    *(vu0_q *)&start = *(vu0_q *)(moby + 0x10);
    moby_offset_along_gravity(moby, &start, &start, -state->probeOffset);
    func_00388830(&tangent, &normal, -projected);
    vec_sub_ab((&state->velocity), (&state->velocity), &tangent);
    speed = func_00388770((&state->velocity));
    {
        f32 target = 0.0333333351f;
        if (state->mode >= 2) target = 0.0f;
        func_003BEBF8(&speed, target, state->boundarySpeed);
    }
    func_00388830((&state->velocity), (&state->velocity), speed);
    vec_add_ab((&state->velocity), (&state->velocity), &tangent);

    if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f || *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
        *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
        result = 1;
    }
    if (state->mode != 0 && gravity_height_at(((vu0_v4 *)(moby + 0x10))) < state->minimumHeight) {
        result |= 1;
    }

    if (state->animationThreshold > 0.0f && state->maxAnimation > 0.0f) {
        switch (state->mode) {
        case 0:
            {
            f32 distance = fabs_asm(projected / length);
            if (distance > 2.0f) {
                f32 speed = 2.0f * (state->maxAnimation - moby_anim_frame_number(moby)) / distance;
                if (speed > 0.0f) func_003BEBF8((f32 *)(moby + 0x48), speed, 0.100000001f);
            }
            }
            break;
        case 1:
            if (state->animationThreshold <= moby_anim_frame_number(moby)) {
                *(f32 *)(moby + 0x48) = 0.0f;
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
                func_003BEBF8((f32 *)(moby + 0x48), speed, 0.100000001f);
            }
            break;
        case 2:
            *(f32 *)(moby + 0x48) = 1.0f;
            func_00388830(&direction, &normal, -0.2f);
            vec_add_ba(&direction, &direction, ((vu0_v4 *)(moby + 0x10)));
            func_00388830(&slide, &normal, 1.0f);
            vec_add_ab(&slide, &slide, ((vu0_v4 *)(moby + 0x10)));
            if (!func_003CE740(&direction, &slide, 2, moby, 0)) state->mode = 1;
            break;
        }
    }

    func_L01_0044AEB8_00452258(&direction, (s32 *)&state->turnTarget);
    {
        f32 yaw = moby_relative_yaw(moby, &direction, 0);
        zero = 0.0f;
        angle_approach(&zero, &state->turnRate, 0, yaw, 0.0139626348f, 0.00349065871f, 3.14159274f);
    }
    qzero(&slide);
    slide.z = state->turnRate;
    func_00388BD0(transform.rotation, &slide);
    func_00388EB8(moby + 0xC0, moby + 0xC0, transform.rotation);

    vec_add_ab(((vu0_v4 *)(moby + 0x10)), ((vu0_v4 *)(moby + 0x10)), (&state->velocity));
    vec_add_ab(&probeEnd, &start, (&state->velocity));
    vec_add_ab(&direction, &probeEnd, (&state->velocity));
    ball_damage_pushed(moby, &direction, 0x8000000, state->probeRange, 1.0f, 1.0f, 0, 1, 0);

    if (state->probeRange < func_00388770((&state->velocity)) && func_003CE740(&start, &probeEnd, 0x24, moby, 0)) {
        *(vu0_q *)&probeEnd = *(vu0_q *)&coll_result_us.hit;
    }

    {
        s32 missed = coll_sphere_push(&probeEnd, 0x24, moby, state->probeRange);
        useHit = 0;
        if (!missed) {
            if (!func_003CE740(&probeEnd, ((vu0_v4 *)(moby + 0x10)), 0x24, moby, 0)) goto finish;
            useHit = 1;
        }
    }
    result |= 4;
    if (useHit) {
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)&coll_result_us.hit;
    } else {
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)&coll_result_us.corrected;
        func_00388830(&transform.vector.turn, &normal, state->probeOffset);
        vec_add_ab(((vu0_v4 *)(moby + 0x10)), ((vu0_v4 *)(moby + 0x10)), &transform.vector.turn);
    }

    length = 1.0f;
    func_00388830(&slide, &coll_result_us.normal, length);
    if (func_00388730(&slide, &normal) <= -0.707f) {
        f32 dot = func_00388730((&state->velocity), &slide);
        if (dot < 0.0f) {
            if (coll_result_us.obstacle == 0 || coll_result_us.kind > 0) {
                func_00388830(&transform.vector.rayStart, moby + 0xE0, 0.2f);
                func_00388830(&rayEnd, moby + 0xE0, -2.0f);
                vec_add_ba(&transform.vector.rayStart, &transform.vector.rayStart, ((vu0_v4 *)(moby + 0x10)));
                vec_add_ba(&rayEnd, &rayEnd, ((vu0_v4 *)(moby + 0x10)));
                if (func_003CE740(&transform.vector.rayStart, &rayEnd, 2, moby, 0)) state->mode = 2;
            }
            func_00388830(&transform.vector.slopeAdjustment, &slide, dot);
            vec_sub_ab((&state->velocity), (&state->velocity), &transform.vector.slopeAdjustment);
            if (state->mode == 2) {
                finalSpeed = func_00388770((&state->velocity));
                func_003BEBF8(&finalSpeed, 0.0f, state->slopeSpeed);
                func_00388830((&state->velocity), (&state->velocity), finalSpeed);
            }
        }
    } else {
        f32 dot = func_00388730((&state->velocity), &slide);
        if (dot < 0.0f) {
            dot = dot * -(state->slideSpeed + length);
            func_00388830(&transform.vector.slopeAdjustment, &slide, dot);
            vec_add_ab((&state->velocity), (&state->velocity), &transform.vector.slopeAdjustment);
        }
    }

finish:
    if (state->mode == 0 && projected < 0.0f) {
        state->mode = 1;
    } else if (state->flags & 2) {
        if ((result & 4) && projected <= 0.0f) result |= 1;
    } else if (moby[0x60] & 2) {
        result |= (state->flags & 1) ? 1 : 2;
    }
    return result;
}
/* localdecomp:end func_L01_00452258 */
