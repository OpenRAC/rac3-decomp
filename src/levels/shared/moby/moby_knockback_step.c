#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001dfc4c.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/moby/moby_knockback_step.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_moby_records.h"
#include "structs/veldin_records.h"
#include "structs/moby_types.h"
#include "structs/globals_gameplay.h"

typedef struct FollowerMoby {
    u8 pad0[16];
    vu0_q moby_position;
    u8 pad20[16];
    u8 update_dist;
    u8 in_view;
    u16 draw_dist;
    u8 pad34[4];
    unsigned long light_bytes;
    u8 pad40[120];
    struct FollowerMoby *parent_moby;
    u8 padBC[52];
    vu0_q moby_angles;
} FollowerMoby;
typedef struct {
    u8 pad0[0x2F];
    u8 infected;
} TargetDamageRecord;

typedef struct {
    u8 pad0[0x10];
    s16 polygon_count;
    s16 cuboid_count;
    s16 sphere_count;
    s16 cylinder_count;
    u8 pad18[4];
    s32 *polygon_indices;
    s32 *cuboid_indices;
    s32 *sphere_indices;
    s32 *cylinder_indices;
} ShapeGroup;

/* localdecomp:start func_L01_00454728 */
#include "vu0.h"


extern f32 vec_length_xy(void *);
extern f32 approach_float(f32 *, f32, f32);
extern void set_vector_length_xy(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 collision_hit_material(void);
extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
extern f32 rand_range(f32, f32);
extern void particle_spawn_ripple(void *, void *, s32, f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_falling(void *, void *, s32, s32);
extern f32 ground_height_under(void *);
extern void vec_scale(void *, void *, f32);
extern f32 moby_anim_frame_number(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern f32 vec_length(void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 spline_wall_push_xy(s32, f32, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void angles_add(void *, void *);
extern s32 anim_frame_reached(void *, f32);

extern struct CollResult coll_result_00454728;


/* Moves a knocked-back moby one frame on an ordinary level: gravity, ground and wall collision,
   bouncing, turning and animation speed, with a splash by some classes on a surface of material
   0 (probably water). Returns flags: 1 left the world or died, 2 the motion has finished, 4 it
   hit something. */
s32 moby_knockback_step(struct Moby *moby, MobyKnockbackStepKnockbackMotion *state) {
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
    speed = vec_length_xy((&state->velocity));
    {
        f32 target = 0.0200000014f;
        if (state->mode >= 2) target = 0.0f;
        approach_float(&speed, target, state->damping);
    }
    set_vector_length_xy((&state->velocity), (&state->velocity), speed);
    contact = 0;

    qzero(&offset);
    offset.z = state->probeOffset;
    vec_rotate_by_matrix(&offset, &offset, (moby->matrix));
    vec_add_ab(&origin, &offset, (&moby->position));
    floor = raycast_down_height_front(&origin, 0, 0, 0.5f);
    if (!collision_hit_material()) {
        contact = 1;
        if (state->contactAge == 0 && floor <= origin.z && origin.z + (&state->velocity)->z < floor) {
            state->contactAge = 1;
            if (moby->oclass == 0x16AD || moby->oclass == 0x160E) {
                s32 i, j;
                end = moby->position;
                end.z = floor;
                fx_ring_spawn_level(&end, 3, 3.25f, 1.025f);
                for (i = 0; i < 3; i++) {
                    movement.physics.direction.x = moby->position.x + rand_range(-0.3f, 0.3f);
                    movement.physics.direction.y = moby->position.y + rand_range(-0.3f, 0.3f);
                    movement.physics.direction.z = floor;
                    particle_spawn_ripple(&movement.physics.direction, &floor, -1, rand_range(0.5f, 0.75f), 5250.0f);
                }
                for (j = 0; j < 16; j++) {
                    f32 angle = rand_angle();
                    f32 scale = rand_range(0.0f, 0.0600000024f);
                    s32 type, life;
                    movement.physics.direction.x = fast_cos(angle) * scale;
                    movement.physics.direction.y = fast_sin(angle) * scale;
                    movement.physics.direction.z = rand_range(0.0600000024f, 0.1600000113f);
                    movement.physics.adjustment.x = moby->position.x + movement.physics.direction.x * 8.0f;
                    /* BUG: x is used where y is meant, so the drops start a little off. */
                    movement.physics.adjustment.y = moby->position.y + movement.physics.direction.x * 8.0f;
                    movement.physics.adjustment.z = floor - rand_range(0.0f, 0.2f);
                    type = rand_below(2);
                    life = rand_int(90, 120);
                    particle_spawn_falling(&movement.physics.adjustment, &movement.physics.direction, type, life);
                }
            }
        }
        floor = ground_height_under((&moby->position));
    }

    if (state->contactAge != 0) {
        if (state->contactAge < 4) vec_scale((&state->velocity), (&state->velocity), 0.9f);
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
                if (rate > 0.0f) approach_float(&moby->anim_speed, rate, 0.4200000167f);
            }
            break;
        case 1:
            if (state->endFrame <= moby_anim_frame_number(moby)) {
                moby->anim_speed = 0.0f;
            } else if (state->endAnimation != 255 && (floor == 0.0f ||
                       floor < state->minimumHeight || moby->position.z - floor > 10.0f)) {
                if (moby->cur_seq != state->endAnimation) {
                    moby_anim_blend(moby, state->endAnimation, 0, 4);
                }
                if (state->fallAcceleration > 0.006f) state->fallAcceleration = 0.006f;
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
                approach_float(&moby->anim_speed, rate, 0.4200000167f);
            }
            break;
        case 2:
            end = moby->position;
            movement.physics.direction = moby->position;
            moby->anim_speed = 1.0f;
            movement.physics.direction.z -= 1.0f;
            end.z += 0.2f;
            if (!coll_line(&end, &movement.physics.direction, 2, moby, 0)) state->mode = 1;
            break;
        }
    }
    useHit = 0;
    snapped = 0;
    angle_approach((&moby->rotation.z), &state->turnRate, 0, state->turnTarget, 0.02010619454f, 0.005026548635f, 3.14f);
    vec_add_ba((&moby->position), (&moby->position), (&state->velocity));
    vec_add_ab(&candidate, &origin, (&state->velocity));
    {
        f32 ground = raycast_down_height_front((&moby->position), 0, 0, 0.5f);
        if (!(state->flags & 3)) {
            if (ground > 0.0f && (moby->mode_flags & 0x20)) {
                MobyKnockbackStepData *data = ((MobyKnockbackStepVarsView *)moby->pvar)->unk_1C;
                if (data != 0 && data->unk_10 <
                    fast_atan2(coll_result_00454728.normal.z, vec_length_xy(&coll_result_00454728.normal))) {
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
    vec_scale(&end, (&state->velocity), 3.0f);
    vec_add_ab(&end, &end, &candidate);
    ball_damage_pushed(moby, &end, 0x8000000, state->probeRange, 1.0f, 1.0f, 0, 1, 0);
    if (state->probeRange < vec_length((&state->velocity)) && coll_line(&origin, &candidate, 0x24, moby, 0)) {
        *(vu0_q *)&candidate = *(vu0_q *)&coll_result_00454728.pos;
    }
    if (!coll_sphere_push(&candidate, 0x24, moby, state->probeRange)) {
        s32 hit = coll_line(&candidate, (&moby->position), 0x24, moby, 0);
        useHit = 1;
        if (!hit) goto afterCollision;
    }
    result |= 4;
    if (useHit) {
        *(vu0_q *)&moby->position = *(vu0_q *)&coll_result_00454728.pos;
    } else {
        vec_sub_ba((&moby->position), &coll_result_00454728.corrected, &offset);
    }

    response = 1.0f;
    vec_set_length(&movement.physics.direction, &coll_result_00454728.normal, response);
    if (movement.physics.direction.z >= 0.707f) {
        f32 dot = vec3_dot((&state->velocity), &movement.physics.direction);
        if (dot < 0.0f) {
            if (coll_result_00454728.moby == 0 || coll_result_00454728.count > 0) {
                movement.physics.rayStart = moby->position;
                rayEnd = moby->position;
                movement.physics.rayStart.z += 0.2f;
                rayEnd.z -= 2.0f;
                if (coll_line(&movement.physics.rayStart, &rayEnd, 2, moby, 0)) state->mode = 2;
            }
            vec_set_length(&movement.physics.adjustment, &movement.physics.direction, dot);
            vec_sub_ab((&state->velocity), (&state->velocity), &movement.physics.adjustment);
            if (state->mode == 2) {
                if (coll_result_00454728.moby != 0 && coll_result_00454728.count < 0) result |= state->flags & 1;
                finalSpeed = vec_length((&state->velocity));
                approach_float(&finalSpeed, 0.0f, state->fallAcceleration);
                vec_set_length((&state->velocity), (&state->velocity), finalSpeed);
            }
        }
    } else {
        f32 dot = vec3_dot((&state->velocity), &movement.physics.direction);
        if (dot < 0.0f) {
            dot = dot * -(state->repel + response);
            vec_set_length(&movement.physics.adjustment, &movement.physics.direction, dot);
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
            mat3_from_euler_vu0(movement.rotated, &state->rotation);
            matrix_multiply((moby->matrix), (moby->matrix), movement.rotated);
        } else {
            angles_add(&moby->rotation, &state->rotation);
            mat3_from_euler_vu0((moby->matrix), &moby->rotation);
        }
        qzero(&movement.physics.direction);
        movement.physics.direction.z = state->probeOffset;
        vec_rotate_by_matrix(&movement.physics.direction, &movement.physics.direction, (moby->matrix));
        vec_sub_ba(&movement.physics.adjustment, &offset, &movement.physics.direction);
        vec_add_ba((&moby->position), (&moby->position), &movement.physics.adjustment);
    } else if ((!contact && state->finishFrame != 255 && moby->cur_seq == state->startAnimation &&
                anim_frame_reached(moby, (f32)state->finishFrame))) {
        result |= (state->flags & 1) ? 3 : 2;
    } else if (((moby->anim_flags & 2) && moby->cur_seq != state->endAnimation)) {
        result |= (state->flags & 1) ? 3 : 2;
    } else if ((state->mode == 2 && moby->cur_seq == state->endAnimation)) {
        result |= (state->flags & 1) ? 3 : 2;
    }
    if (speed < 0.02200000174f && state->stopFrame != -1.0f) {
        if (++state->idleTicks >= 50) {
            state->idleTicks = 50;
            result |= (state->flags & 1) ? 3 : 2;
        }
    } else {
        state->idleTicks = 0;
    }
    
    return result;
}
/* localdecomp:end func_L01_00454728 */

/* localdecomp:start func_L01_00455550 */
/* declared by `moby_knockback_step`'s C before it went back to INCLUDE_ASM */


extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern f32 height_above_ground(void *, s32, s32);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern f32 gravity_height_at(void *);
extern void vec_unpack_biased_bytes(void *, s32 *);
extern f32 moby_relative_yaw(void *, void *, s32);
extern struct CollResult coll_result;

/* The same knockback frame for levels with their own gravity, working along the local down
   direction. Returns the same kind of flags. */
s32 moby_knockback_step_gravity(struct Moby *moby, MoveState *state) {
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

    gravity_direction((&moby->position), &normal, 0);
    matrix_align_to_down(moby->matrix, &normal, 0);
    impact = height_above_ground((&moby->position), 0, 0);
    projected = -vec3_dot((&state->velocity), &normal);

    if (state->mode == 0) {
        moby_offset_along_gravity(moby, (&state->velocity), (&state->velocity), state->speed);
        length = state->speed * vec_length(&normal);
    } else {
        moby_offset_along_gravity(moby, (&state->velocity), (&state->velocity), state->slopeSpeed);
        length = state->slopeSpeed * vec_length(&normal);
    }

    start = moby->position;
    moby_offset_along_gravity(moby, &start, &start, -state->probeOffset);
    vec_set_length(&tangent, &normal, -projected);
    vec_sub_ab((&state->velocity), (&state->velocity), &tangent);
    speed = vec_length((&state->velocity));
    {
        f32 target = 0.04000000283f;
        if (state->mode >= 2) target = 0.0f;
        approach_float(&speed, target, state->boundarySpeed);
    }
    vec_set_length((&state->velocity), (&state->velocity), speed);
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
                if (speed > 0.0f) approach_float(&moby->anim_speed, speed, 0.1200000048f);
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
                approach_float(&moby->anim_speed, speed, 0.1200000048f);
            }
            break;
        case 2:
            moby->anim_speed = 1.0f;
            vec_set_length(&direction, &normal, -0.2f);
            vec_add_ba(&direction, &direction, (&moby->position));
            vec_set_length(&slide, &normal, 1.0f);
            vec_add_ab(&slide, &slide, (&moby->position));
            if (!coll_line(&direction, &slide, 2, moby, 0)) state->mode = 1;
            break;
        }
    }

    vec_unpack_biased_bytes(&direction, (s32 *)&state->turnTarget);
    {
        f32 yaw = moby_relative_yaw(moby, &direction, 0);
        zero = 0.0f;
        angle_approach(&zero, &state->turnRate, 0, yaw, 0.02010619454f, 0.005026548635f, 3.14159274f);
    }
    qzero(&slide);
    slide.z = state->turnRate;
    mat3_from_euler_vu0(transform.rotation, &slide);
    matrix_multiply(moby->matrix, moby->matrix, transform.rotation);

    vec_add_ab((&moby->position), (&moby->position), (&state->velocity));
    vec_add_ab(&probeEnd, &start, (&state->velocity));
    vec_add_ab(&direction, &probeEnd, (&state->velocity));
    ball_damage_pushed(moby, &direction, 0x8000000, state->probeRange, 1.0f, 1.0f, 0, 1, 0);

    if (state->probeRange < vec_length((&state->velocity)) && coll_line(&start, &probeEnd, 0x24, moby, 0)) {
        *(vu0_q *)&probeEnd = *(vu0_q *)&coll_result.pos;
    }

    {
        s32 missed = coll_sphere_push(&probeEnd, 0x24, moby, state->probeRange);
        useHit = 0;
        if (!missed) {
            if (!coll_line(&probeEnd, (&moby->position), 0x24, moby, 0)) goto finish;
            useHit = 1;
        }
    }
    result |= 4;
    if (useHit) {
        *(vu0_q *)&moby->position = *(vu0_q *)&coll_result.pos;
    } else {
        *(vu0_q *)&moby->position = *(vu0_q *)&coll_result.corrected;
        vec_set_length(&transform.vector.turn, &normal, state->probeOffset);
        vec_add_ab((&moby->position), (&moby->position), &transform.vector.turn);
    }

    length = 1.0f;
    vec_set_length(&slide, &coll_result.normal, length);
    if (vec3_dot(&slide, &normal) <= -0.707f) {
        f32 dot = vec3_dot((&state->velocity), &slide);
        if (dot < 0.0f) {
            if (coll_result.moby == 0 || coll_result.count > 0) {
                vec_set_length(&transform.vector.rayStart, &moby->matrix[2], 0.2f);
                vec_set_length(&rayEnd, &moby->matrix[2], -2.0f);
                vec_add_ba(&transform.vector.rayStart, &transform.vector.rayStart, (&moby->position));
                vec_add_ba(&rayEnd, &rayEnd, (&moby->position));
                if (coll_line(&transform.vector.rayStart, &rayEnd, 2, moby, 0)) state->mode = 2;
            }
            vec_set_length(&transform.vector.slopeAdjustment, &slide, dot);
            vec_sub_ab((&state->velocity), (&state->velocity), &transform.vector.slopeAdjustment);
            if (state->mode == 2) {
                finalSpeed = vec_length((&state->velocity));
                approach_float(&finalSpeed, 0.0f, state->slopeSpeed);
                vec_set_length((&state->velocity), (&state->velocity), finalSpeed);
            }
        }
    } else {
        f32 dot = vec3_dot((&state->velocity), &slide);
        if (dot < 0.0f) {
            dot = dot * -(state->slideSpeed + length);
            vec_set_length(&transform.vector.slopeAdjustment, &slide, dot);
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
/* localdecomp:end func_L01_00455550 */

/* localdecomp:start func_L01_00455E18 */
/* declared by `moby_knockback_step`'s C before it went back to INCLUDE_ASM */
extern CameraYawView game_camera;
extern u8 bangle_debris_update[];
extern f32 bangle_debris_spin_degrees;
__asm__(".extern D_L01_001D7CB0, 4");
/* Breaks bangles off a moby as its health falls, throwing each as a piece. On first use it marks
   which bangles can break from the health thresholds. Returns 1 if any broke. */
s32 moby_bangles_break_by_health(struct Moby *moby, MobyBangleBreakState *state, MobyHealth *health) {
    extern void moby_class_bangles(struct Moby *, s32 *, s32 *);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 rand_range(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 *debris_moby_spawn(struct Moby *, s32, s32, s32, void *, void *, vu0_v4 *, s32, f32, f32, s32, s32, s32);
    extern void level_sound_play(s32, s32, s32);
    vu0_v4 velocity;
    s32 mask, unused;
    s32 result = 0;
    if (state->previous == 0.0f && health->value != 0.0f) {
        s32 i;
        f32 v;
        u8 threshold;
        moby_class_bangles(moby, &mask, &unused);
        v = health->value;
        if (v < 0.0f) v = 0.0f;
        threshold = (s32)(v / health->maximum * 255.0f);
        for (i = 0; i < 15; i++) {
            s32 bit = 1 << i;
            if ((bit & mask) && state->thresholds[i] && state->thresholds[i] < threshold) {
                moby->bangles |= bit;
            }
        }
    }
    if (health->value < state->previous) {
        s32 i, bit;
        f32 v;
        u8 threshold;
        v = health->value;
        if (v < 0.0f) v = 0.0f;
        threshold = (s32)(v / health->maximum * 255.0f);
        for (bit = 1, i = 0; i < 15; i++, bit <<= 1) {
            if ((moby->bangles & bit) && threshold < state->thresholds[i]) {
                f32 angle, speed;
                struct Moby *piece;
                angle = angle_add(rand_range_signed(90.0f, 120.0f) * 0.0174532924f, game_camera.yaw);
                speed = rand_range(2.0f, 4.0f) * 0.0200000014f;
                velocity.x = fast_cos(angle) * speed;
                velocity.y = fast_sin(angle) * speed;
                velocity.z = 0.0f;
                velocity.z = rand_range(5.0f, 8.0f) * 0.0200000014f;
                piece = debris_moby_spawn(moby, 1, moby->oclass, i, &moby->position, &moby->rotation, &velocity, 255, bangle_debris_spin_degrees, 15.0f, 180, 0, 128);
                if (piece) piece->update = bangle_debris_update;
                moby->bangles &= ~bit;
                if (!result) level_sound_play(7, 0, 0);
                result = 1;
            }
        }
    }
    state->previous = health->value;
    return result;
}
/* localdecomp:end func_L01_00455E18 */

LINKER_REMNANT("asm/levels", func_L01_00456130);

/* localdecomp:start func_L01_00456160 */
extern void moby_update_bounds(FollowerMoby *);
/* Sets the child's +0x30 and +0x32 to 255 and +0x31 to 1 and, with a parent, links it and copies
   the parent's position, angles and lights. */
void moby_follow_parent(FollowerMoby *child, FollowerMoby *parent) {
    child->update_dist = 255;
    child->draw_dist = 255;
    child->in_view = 1;
    if (parent != 0) {
        child->parent_moby = parent;
        child->moby_position = parent->moby_position;
        child->moby_angles = parent->moby_angles;
        child->light_bytes = parent->light_bytes;
        moby_update_bounds(child);
    }
}
/* localdecomp:end func_L01_00456160 */

/* localdecomp:start func_L01_004561B8 */
/* from rac2-decomp's func_002B3868, renamed */
s32 moby_state_entered(struct Moby *moby) {
 u8 flags=moby->pending_flags;
 if(((flags^1)&1)!=0) {moby->pending_flags=flags|1;return 1;}
 return 0;
}
/* localdecomp:end func_L01_004561B8 */

/* localdecomp:start func_L01_004561E0 */
/* Returns 1 only the first time it is called after the moby's sub-state was set (bit 1 of
   +0xBE). */
int moby_substate_entered(struct Moby *moby)
{
    if (!(moby->pending_flags & 2)) {
        moby->pending_flags |= 2;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004561E0 */

/* localdecomp:start func_L01_00456208 */
/* Returns 1 only the first time it is called after the moby's phase was set (bit 5 of +0xBE). */
int moby_phase_entered(struct Moby *moby)
{
    if (!(moby->pending_flags & 0x20)) {
        moby->pending_flags |= 0x20;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00456208 */

/* localdecomp:start func_L01_00456230 */
/* Sets or clears the moby's triggered bit (4 of +0xBE), which other mobys use to signal it. */
void moby_set_triggered(struct Moby *moby, s32 on) {
    if (on) moby->pending_flags |= 4;
    else moby->pending_flags &= ~4;
}
/* localdecomp:end func_L01_00456230 */

/* localdecomp:start func_L01_00456250 */
/* Returns non-zero while the moby's triggered bit (4 of +0xBE) is set. */
s32 moby_is_triggered(struct Moby *moby) {
    return moby->pending_flags & 4;
}
/* localdecomp:end func_L01_00456250 */

LINKER_REMNANT("asm/levels", func_L01_00456268);

/* localdecomp:start func_L01_00456270 */
typedef struct {
    /* 0x00 */ u8 pad0[0x1A];
    /* 0x1A */ s16 stamp;
} Rec;
typedef struct {
    /* 0x00 */ void *first;
    /* 0x04 */ u8 count;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ s32 last;
} ZoneTargetList;
extern char *shape_group_table;
extern u8 *zone_target_lists;
extern s32 frame_counter;                     /* the frame counter */
extern u16 frame_counter_00456270;            /* its low half, read for the compare */
extern s16 D_L01_001E0180_00456270[32] __attribute__((section(".sdata")));   /* [0] = count, then moby indices */
extern s16 qwack_duck_moby_list[32] __attribute__((section(".sdata")));
extern u8 *moby_array;
extern s32 enemy_roster_count;
extern void *enemy_roster_mobys[];
extern int enemy_roster_teams[];
extern struct HeroPosition hero_position[];
extern s32 point_in_shape_group(void *, s32);
extern void enemy_zone_targets_add(void *, s32, s32);

/* Rebuilds, at most once a frame, the list of possible targets inside a zone: the hero, class
   0xCB mobys in state 3, the enemy roster and class 0x1BC3 mobys, each with its team. */
void enemy_zone_targets_refresh(s32 zone)
{
    Rec *rec = (Rec *)(shape_group_table + (zone * 0x30 + 0x20));
    ZoneTargetList *cache;
    struct Moby *moby;
    s32 i;

    if (rec->stamp == frame_counter_00456270) return;
    rec->stamp = frame_counter;
    cache = (ZoneTargetList *)(zone_target_lists + zone * 0xE0);
    cache->first = 0;
    cache->count = 0;
    cache->last = 0;
    if (point_in_shape_group(hero_position, zone)) {
        enemy_zone_targets_add(hero_position->moby, zone, 1);
    }
    for (i = 1; i <= D_L01_001E0180_00456270[0]; i++) {
        moby = (struct Moby *)(moby_array + (D_L01_001E0180_00456270[i] << 8));
        if (moby != 0 && moby->oclass == 0xCB && moby->state != 0xFE && moby->state != 0xFD && moby->state == 3) {
            if (point_in_shape_group((u8 *)&moby->position, zone)) {
                enemy_zone_targets_add(moby, zone, 2);
            }
        }
    }
    for (i = 0; i < enemy_roster_count; i++) {
        if (point_in_shape_group((u8 *)enemy_roster_mobys[i] + 0x10, zone)) {
            enemy_zone_targets_add(enemy_roster_mobys[i], zone, enemy_roster_teams[i]);
        }
    }
    for (i = 1; i <= qwack_duck_moby_list[0]; i++) {
        moby = (struct Moby *)(moby_array + (qwack_duck_moby_list[i] << 8));
        if (moby != 0 && moby->oclass == 0x1BC3 && moby->state != 0xFE && moby->state != 0xFD) {
            if (point_in_shape_group((u8 *)&moby->position, zone)) {
                enemy_zone_targets_add(moby, zone, 4);
            }
        }
    }
}
/* localdecomp:end func_L01_00456270 */

/* localdecomp:start func_L01_00456500 */
extern s32 *map_path_table[];
extern s32 point_in_sphere_xyzw(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_sphere(void *, s32);
extern s32 point_in_cylinder(void *, s32);
extern s32 point_in_polygon_xy(void *, s32 *, s32);

/* Returns 1 when the point is inside zone index: after a test on the zone's bounds, inside any
   of its cuboids, spheres, cylinders or polygons. */
s32 point_in_shape_group(void *point, s32 zone) {
    char *base;
    ShapeGroup *group;
    s32 off;
    s32 i;
    s32 *p;

    if (zone < 0)
        return 0;
    base = shape_group_table;
    if (zone >= *(s32 *)base)
        return 0;
    off = zone * 0x30 + 0x20;
    if (point_in_sphere_xyzw(point, base + off) == 0)
        return 0;
    group = (ShapeGroup *)(shape_group_table + off);
    for (i = 0; i < group->cuboid_count; i++) {
        if (point_in_cuboid(point, group->cuboid_indices[i], 0) != 0)
            return 1;
    }
    for (i = 0; i < group->sphere_count; i++) {
        if (point_in_sphere(point, group->sphere_indices[i]) != 0)
            return 1;
    }
    for (i = 0; i < group->cylinder_count; i++) {
        if (point_in_cylinder(point, group->cylinder_indices[i]) != 0)
            return 1;
    }
    for (i = 0; i < group->polygon_count; i++) {
        p = map_path_table[group->polygon_indices[i]];
        if (point_in_polygon_xy(point, p + 4, *p) != 0)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00456500 */

/* localdecomp:start func_L01_004566A8 */

/* Appends a moby and its team to the zone's target list. */
void enemy_zone_targets_add(void *moby, s32 zone, s32 team) {
    u8 *list;
    struct EnemyZoneTargetsAddEntry *entry;

    if (moby != 0) {
        list = zone_target_lists + zone * 0xE0;
        list[4]++;
        entry = list + (list[4] * 8 - 8);
        *(void **)entry = moby;
        entry->team = team;
        entry->unk_06 = 0;
    }
}
/* localdecomp:end func_L01_004566A8 */

/* localdecomp:start func_L01_004566F8 */


extern s32 level_custom_gravity;
extern struct Moby *hero_moby[];
extern f32 vec_distance_xy(void *a, void *b);
extern f32 vec_distance(void *a, void *b);
extern f32 fast_atan2(f32 x, f32 y);
extern f32 angle_between(f32 a, f32 b);
extern TargetDamageRecord *moby_damage_record(struct Moby *m);
extern s32 coll_line(void *a, void *b, s32 c, void *m, s32 e);

/* Scores a target for a seeking enemy, lower being better: distance, plus on ordinary levels its
   angle off the seeker's facing times distance and facing_weight. The hero is normally favored
   by 20; the flags can push the hero or a blocked target far down the list. */
f32 enemy_target_score(struct Moby *seeker, struct Moby *target, s32 exclude_hero, s32 avoid_hero, s32 check_line, s32 no_hero_bonus, f32 facing_weight) {
    f32 dist;
    f32 r;
    TargetDamageRecord *v;

    r = vec_distance_xy(&seeker->position.x, &target->position.x);
    if (level_custom_gravity != 0) {
        r = vec_distance(&seeker->position.x, &target->position.x);
    }
    dist = r;
    if (level_custom_gravity == 0) {
        dist += angle_between(fast_atan2(target->position.x - seeker->position.x, target->position.y - seeker->position.y), seeker->rotation.z) * dist * facing_weight;
    }
    if (target == hero_moby[0]) {
        v = moby_damage_record(seeker);
        if (exclude_hero != 0) {
            dist = 9999999.0f;
        } else if ((v != 0 && v->infected != 0) || avoid_hero != 0) {
            dist = 999999.0f;
        } else {
            if (!(seeker->oclass >= 6503 && seeker->oclass <= 6505) && no_hero_bonus == 0) {
                dist -= 20.0f;
                if (dist < 0.0f) {
                    dist = 0.0f;
                }
            }
        }
        if (seeker->oclass == 6598) {
            dist += 900.0f;
        }
    }
    if (check_line != 0 && coll_line(&seeker->position.x, &target->position.x, 2, seeker, 0) != 0) {
        dist = 999999.0f;
    }
    if (target->oclass == 6598 && seeker->oclass == target->oclass) {
        dist += 10000.0f;
    }
    return dist;
}
/* localdecomp:end func_L01_004566F8 */

/* localdecomp:start func_L01_00456910 */
extern s32 frame_counter;
extern void enemy_zone_targets_refresh(s32);
extern f32 enemy_target_score(struct Moby *a, struct Moby *b, s32 c, s32 d, s32 e, s32 g, f32 scale);
extern struct Hero hero;

/* Returns the best target in a zone for the seeker, with its team in out: the only entry, or the
   lowest scoring one, optionally limited to one team (the hero always counts) and to a clear
   line of sight. Returns 0 when there is none. */
struct Moby *enemy_find_target_in_zone(struct Moby *seeker, s32 zone, s32 *out_team, s32 team, s32 exclude_hero, s32 avoid_hero, s32 check_line, s32 no_hero_bonus, f32 facing_weight)
{
    u8 *rec;
    s32 count;
    s32 i;
    struct Moby *item;
    struct Moby *best;
    void *pos;
    f32 dist;
    if (zone < 0 || zone >= *(s32 *)shape_group_table) return 0;
    if (frame_counter < 2) return 0;
    pos = 0;
    if (check_line) pos = &seeker->position.x;
    enemy_zone_targets_refresh(zone);
    rec = zone_target_lists + zone * 0xE0;
    count = rec[4];
    if (count == 0) return 0;
    if (count == 1) {
        void *other;
        struct Moby *single = *(struct Moby **)rec;
        if (single == 0) return 0;
        other = &single->position.x;
        if (!check_line) other = 0;
        *out_team = rec[5];
        if (team != 0) {
            if (!check_line || coll_line(pos, other, 2, seeker, 0)) {
                struct Moby *m = *(struct Moby **)rec;
                if (*out_team == team || m == hero_moby[0]) return m;
            }
        } else {
            if (!check_line || coll_line(pos, other, 2, seeker, 0)) return *(struct Moby **)rec;
        }
        return 0;
    }
    dist = 9999999.0f;
    best = 0;
    for (i = 0; i < count; i++) {
        item = *(struct Moby **)rec;
        if (item != 0) {
            f32 v = ((f32 (*)(struct Moby *, struct Moby *, s32, s32, f32, s32, s32))enemy_target_score)(seeker, item, exclude_hero, avoid_hero, facing_weight, check_line, no_hero_bonus);
            if (v < dist && item != seeker) {
                if (team != 0) {
                    s32 t = rec[5];
                    if (t == team || item == hero.body_moby) {
                        best = *(struct Moby **)rec;
                        dist = v;
                        *out_team = t;
                    }
                } else {
                    s32 t = rec[5];
                    dist = v;
                    best = *(struct Moby **)rec;
                    *out_team = t;
                }
            }
        }
        rec += 8;
    }
    return best;
}
/* localdecomp:end func_L01_00456910 */

/* localdecomp:start func_L01_00456B40 */
/* Returns 1 when the point is within range of the moby horizontally and within height of it
   vertically. */
int enemy_target_in_range(struct Moby *moby, struct CameraFollowLookState *point, f32 range, f32 height) {
    f32 v = vec_distance_xy(point, &moby->position);
    s32 in_range = 1;

    if (!(v < range)) {
        in_range = 0;
    } else if (!(__builtin_fabsf(point->target_0.z - moby->position.z) < height)) {
        in_range = 0;
    }
    return in_range;
}
/* localdecomp:end func_L01_00456B40 */

LINKER_REMNANT("asm/levels", func_L01_00456BC8);

/* localdecomp:start func_L01_00456BD0 */
typedef void (*fn_t)(int);
extern int enemy_roster_signup_count[] __attribute__((section(".sdata")));
extern fn_t enemy_roster_signup_mobys[];

/* from rac2-decomp's func_0027CDC8, renamed */
void enemy_roster_add(fn_t moby, int team) {
    int index = enemy_roster_signup_count[0];
    if (index < 64) {
        enemy_roster_signup_mobys[index] = moby;
        enemy_roster_teams[index] = team;
        enemy_roster_signup_count[0] = index + 1;
    }
}
/* localdecomp:end func_L01_00456BD0 */

/* localdecomp:start func_L01_00456C20 */
/* the roster: up to 64 {moby, team}, signed up each frame by enemy_roster_add */
extern s32 frame_counter;                     /* the frame counter */
extern s32 enemy_roster_swap_frame;                     /* the frame of the last swap */
extern s32 enemy_roster_signup_count_00456C20;            /* mobys signed up this frame */
extern s32 enemy_roster_count;                     /* mobys in the roster */
extern void *enemy_roster_mobys[];                 /* the roster's mobys */
extern void *enemy_roster_signup_mobys_00456C20[];        /* the mobys signed up this frame */

/*
 * Once a frame (from the hero's update), the mobys signed up become the roster the target finder
 * reads, and signing up starts again.
 */
void enemy_roster_swap(void) {
    s32 signed_up;
    s32 i;

    if (frame_counter == enemy_roster_swap_frame) return;
    signed_up = enemy_roster_signup_count_00456C20;
    enemy_roster_swap_frame = frame_counter;
    enemy_roster_count = 0;
    for (i = 0; i < signed_up; i++) {
        enemy_roster_mobys[enemy_roster_count] = enemy_roster_signup_mobys_00456C20[enemy_roster_count];
        enemy_roster_count++;
    }
    enemy_roster_signup_count_00456C20 = 0;
}
/* localdecomp:end func_L01_00456C20 */
