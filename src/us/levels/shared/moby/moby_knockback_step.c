#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/moby_types.h"
#include "structs/globals_gameplay.h"
/* localdecomp:start func_L01_00451430 */
#include "vu0.h"


extern f32 vec_length_xy_us(void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void set_vector_length_xy_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 collision_hit_material_us(void);
extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
extern f32 func_L01_004408C0_00451430(f32, f32);
extern void func_L01_00467288_00451430(void *, void *, s32, f32, f32);
extern f32 func_L01_00440978_00451430(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 func_L01_00440848_00451430(s32);
extern s32 func_L01_00440878_00451430(s32, s32);
extern void particle_spawn_falling_us(void *, void *, s32, s32);
extern f32 ground_height_under(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 moby_anim_frame_number(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern f32 vec_length_us(void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern s32 spline_wall_push_xy(s32, f32, void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void angles_add(void *, void *);
extern s32 anim_frame_reached_us(void *, f32);

extern struct CollResult coll_result_us;


/* Moves a knocked-back moby one frame on an ordinary level: gravity, ground and wall collision,
   bouncing, turning and animation speed, with a splash by some classes on a surface of material 0
   (probably water). Returns flags: 1 left the world or died, 2 the motion has finished, 4 it hit
   something. */
s32 moby_knockback_step_us(struct Moby *moby, MobyKnockbackStepKnockbackMotion *state) {
    vu0_v4 candidate, origin, offset, end;
    union {
        vu0_v4 rotated[3];
        struct { vu0_v4 direction, adjustment, rayStart; } physics;
    } movement;
    vu0_v4 rayEnd;
    f32 speed, floor, root0, root1, finalSpeed;
    f32 distance;
    s32 result = 0;
    s32 contact;
    s32 snapped;
    s32 useHit;
    f32 response;

    if (state->mode == 0) state->velocity.z -= state->acceleration;
    else state->velocity.z -= state->fallAcceleration;
    speed = vec_length_xy_us((&state->velocity));
    {
        f32 target = NTSC_FRAME_TIME;
        if (state->mode >= 2) target = 0.0f;
        approach_float_us(&speed, target, state->damping);
    }
    set_vector_length_xy_us((&state->velocity), (&state->velocity), speed);
    contact = 0;

    qzero(&offset);
    offset.z = state->probeOffset;
    vec_rotate_by_matrix_us(&offset, &offset, (moby->matrix));
    vec_add_ab(&origin, &offset, (&moby->position));
    floor = raycast_down_height_us(&origin, 0, 0, 0.5f);
    if (!collision_hit_material_us()) {
        contact = 1;
        if (state->contactAge == 0 && floor <= origin.z && origin.z + (&state->velocity)->z < floor) {
            state->contactAge = 1;
            if (moby->oclass == 0x16AD || moby->oclass == 0x160E) {
                s32 i, j;
                end = moby->position;
                end.z = floor;
                fx_ring_spawn_level(&end, 3, 3.25f, 1.025f);
                for (i = 0; i < 3; i++) {
                    movement.physics.direction.x = moby->position.x + func_L01_004408C0_00451430(-0.3f, 0.3f);
                    movement.physics.direction.y = moby->position.y + func_L01_004408C0_00451430(-0.3f, 0.3f);
                    movement.physics.direction.z = floor;
                    func_L01_00467288_00451430(&movement.physics.direction, &floor, -1, func_L01_004408C0_00451430(0.5f, 0.75f), 5250.0f);
                }
                for (j = 0; j < 16; j++) {
                    f32 angle = func_L01_00440978_00451430();
                    f32 scale = func_L01_004408C0_00451430(0.0f, 0.0500000045f);
                    s32 type, life;
                    movement.physics.direction.x = fast_cos_us(angle) * scale;
                    movement.physics.direction.y = fast_sin_us(angle) * scale;
                    movement.physics.direction.z = func_L01_004408C0_00451430(0.0500000045f, 0.13333334f);
                    movement.physics.adjustment.x = moby->position.x + movement.physics.direction.x * 8.0f;
                    /* BUG: x is used where y is meant, so the drops start a little off. */
                    movement.physics.adjustment.y = moby->position.y + movement.physics.direction.x * 8.0f;
                    movement.physics.adjustment.z = floor - func_L01_004408C0_00451430(0.0f, 0.2f);
                    type = func_L01_00440848_00451430(2);
                    life = func_L01_00440878_00451430(90, 120);
                    particle_spawn_falling_us(&movement.physics.adjustment, &movement.physics.direction, type, life);
                }
            }
        }
        floor = ground_height_under((&moby->position));
    }

    if (state->contactAge != 0) {
        if (state->contactAge < 4) vec_scale_us((&state->velocity), (&state->velocity), 0.9f);
        if (state->contactAge < 7) {
            state->contactAge++;
            state->fallAcceleration *= 0.95f;
        }
    }

    if (moby->position.x < 2.0f || moby->position.x > 1021.0f || moby->position.y < 2.0f ||
        moby->position.y > 1021.0f || moby->position.z < 2.0f || moby->position.z > 1021.0f) {
        result = 1;
    }
    if (state->mode != 0 && moby->position.z < state->minimumHeight) {
        result |= 1;
    } else if (moby->cur_seq != state->endAnimation && state->endFrame > 0.0f && state->stopFrame > 0.0f) {
        switch (state->mode) {
        case 0:
            distance = fabs_asm((&state->velocity)->z / state->acceleration);
            if (distance > 2.0f) {
                f32 rate = 2.0f * (state->stopFrame - moby_anim_frame_number(moby)) / distance;
                if (rate > 0.0f) approach_float_us(&moby->anim_speed, rate, 0.349999994f);
            }
            break;
        case 1:
            if (state->endFrame <= moby_anim_frame_number(moby)) {
                moby->anim_speed = 0.0f;
            } else if (state->endAnimation != 255 && (floor == 0.0f ||
                       floor < state->minimumHeight || moby->position.z - floor > 10.0f)) {
                if (moby->cur_seq != state->endAnimation) {
                    moby_anim_blend_us(moby, state->endAnimation, 0, 5);
                }
                if (state->fallAcceleration > 0.00416666688f) state->fallAcceleration = 0.00416666688f;
            } else {
                f32 acceleration = state->fallAcceleration * -0.5f;
                f32 time = 60.0f;
                f32 rate;
                if (quadratic_solve(acceleration, (&state->velocity)->z - acceleration, moby->position.z - floor,
                                       &root0, &root1) > 0 && root0 > 0.0f && root0 < time) {
                    time = root0;
                }
                if (time < 0.0001f) time = 0.0001f;
                rate = 2.0f * (state->endFrame - moby_anim_frame_number(moby)) / time;
                if (rate > 2.0f) rate = 2.0f;
                else if (rate < 0.0f) rate = 0.0f;
                approach_float_us(&moby->anim_speed, rate, 0.349999994f);
            }
            break;
        case 2:
            end = moby->position;
            movement.physics.direction = moby->position;
            moby->anim_speed = 1.0f;
            movement.physics.direction.z -= 1.0f;
            end.z += 0.2f;
            if (!coll_line_us(&end, &movement.physics.direction, 2, moby, 0)) state->mode = 1;
            break;
        }
    }
    useHit = 0;
    snapped = 0;
    angle_approach((&moby->rotation.z), &state->turnRate, 0, state->turnTarget, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, 3.14f);
    vec_add_ba((&moby->position), (&moby->position), (&state->velocity));
    vec_add_ab(&candidate, &origin, (&state->velocity));
    {
        f32 ground = raycast_down_height_us((&moby->position), 0, 0, 0.5f);
        if (!(state->flags & 3)) {
            if (ground > 0.0f && (moby->mode_flags & 0x20)) {
                MobyKnockbackStepData *data = ((MobyKnockbackStepVarsView *)moby->pvar)->unk_1C;
                if (data != 0 && data->unk_10 <
                    fast_atan2_us(coll_result_us.normal.z, vec_length_xy_us(&coll_result_us.normal))) {
                    moby->position.x = origin.x;
                    moby->position.y = origin.y;
                    if (moby->position.z < floor) moby->position.z = floor;
                    candidate = moby->position;
                    (&state->velocity)->x = 0.0f;
                    (&state->velocity)->y = 0.0f;
                    snapped = 1;
                }
            }
            if (state->groundSnap > 0.0f && !contact && !snapped && state->groundSnap < floor - ground) {
                moby->position.x = origin.x;
                moby->position.y = origin.y;
                if (moby->position.z < floor) moby->position.z = floor;
                candidate = moby->position;
                (&state->velocity)->x = 0.0f;
                (&state->velocity)->y = 0.0f;
            }
        }
    }
    vec_scale_us(&end, (&state->velocity), 3.0f);
    vec_add_ab(&end, &end, &candidate);
    ball_damage_pushed(moby, &end, 0x8000000, state->probeRange, 1.0f, 1.0f, 0, 1, 0);
    if (state->probeRange < vec_length_us((&state->velocity)) && coll_line_us(&origin, &candidate, 0x24, moby, 0)) {
        *(vu0_q *)&candidate = *(vu0_q *)&coll_result_us.pos;
    }
    if (!coll_sphere_push(&candidate, 0x24, moby, state->probeRange)) {
        s32 hit = coll_line_us(&candidate, (&moby->position), 0x24, moby, 0);
        useHit = 1;
        if (!hit) goto afterCollision;
    }
    result |= 4;
    if (useHit) {
        *(vu0_q *)&moby->position = *(vu0_q *)&coll_result_us.pos;
    } else {
        vec_sub_ba((&moby->position), &coll_result_us.corrected, &offset);
    }

    response = 1.0f;
    vec_set_length_us(&movement.physics.direction, &coll_result_us.normal, response);
    if (movement.physics.direction.z >= 0.707f) {
        f32 dot = vec3_dot_us((&state->velocity), &movement.physics.direction);
        if (dot < 0.0f) {
            if (coll_result_us.moby == 0 || coll_result_us.surface > 0) {
                movement.physics.rayStart = moby->position;
                rayEnd = moby->position;
                movement.physics.rayStart.z += 0.2f;
                rayEnd.z -= 2.0f;
                if (coll_line_us(&movement.physics.rayStart, &rayEnd, 2, moby, 0)) state->mode = 2;
            }
            vec_set_length_us(&movement.physics.adjustment, &movement.physics.direction, dot);
            vec_sub_ab((&state->velocity), (&state->velocity), &movement.physics.adjustment);
            if (state->mode == 2) {
                if (coll_result_us.moby != 0 && coll_result_us.surface < 0) result |= state->flags & 1;
                finalSpeed = vec_length_us((&state->velocity));
                approach_float_us(&finalSpeed, 0.0f, state->fallAcceleration);
                vec_set_length_us((&state->velocity), (&state->velocity), finalSpeed);
            }
        }
    } else {
        f32 dot = vec3_dot_us((&state->velocity), &movement.physics.direction);
        if (dot < 0.0f) {
            dot = dot * -(state->repel + response);
            vec_set_length_us(&movement.physics.adjustment, &movement.physics.direction, dot);
            vec_add_ab((&state->velocity), (&state->velocity), &movement.physics.adjustment);
        }
    }

afterCollision:
    if (state->collisionId != -1) {
        spline_wall_push_xy(state->collisionId, state->probeRange, (&moby->position), (&moby->position));
    }
    if (state->mode == 0 && (&state->velocity)->z < 0.0f) {
        state->mode = 1;
    } else if (state->flags & 2) {
        if ((result & 4) && (&state->velocity)->z <= 0.0f) result |= 1;
        if (moby->mode_flags & 0x100) {
            mat3_from_euler_vu0_us(movement.rotated, &state->rotation);
            matrix_multiply_us((moby->matrix), (moby->matrix), movement.rotated);
        } else {
            angles_add(&moby->rotation, &state->rotation);
            mat3_from_euler_vu0_us((moby->matrix), &moby->rotation);
        }
        qzero(&movement.physics.direction);
        movement.physics.direction.z = state->probeOffset;
        vec_rotate_by_matrix_us(&movement.physics.direction, &movement.physics.direction, (moby->matrix));
        vec_sub_ba(&movement.physics.adjustment, &offset, &movement.physics.direction);
        vec_add_ba((&moby->position), (&moby->position), &movement.physics.adjustment);
    } else if ((!contact && state->finishFrame != 255 && moby->cur_seq == state->startAnimation &&
                anim_frame_reached_us(moby, (f32)state->finishFrame))) {
        result |= (state->flags & 1) ? 3 : 2;
    } else if (((moby->anim_flags & 2) && moby->cur_seq != state->endAnimation)) {
        result |= (state->flags & 1) ? 3 : 2;
    } else if ((state->mode == 2 && moby->cur_seq == state->endAnimation)) {
        result |= (state->flags & 1) ? 3 : 2;
    }
    if (speed < 0.0183333345f && state->stopFrame != -1.0f) {
        if (++state->idleTicks >= 60) {
            state->idleTicks = 60;
            result |= (state->flags & 1) ? 3 : 2;
        }
    } else {
        state->idleTicks = 0;
    }

    return result;
}
/* localdecomp:end func_L01_00451430 */
