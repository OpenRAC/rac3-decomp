#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_gravity_steer.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

/* localdecomp:start func_L01_0045C510 */
extern void walker_gravity_turn(void *, void *, s32, s32);
extern f32 moby_relative_yaw_abs(void *, s32, s32);
extern f32 vec_distance(void *, void *);
extern void moby_axis_vector(void *, void *, f32);
extern void moby_vec_set_vertical(void *, void *, void *, f32, s32);
extern f32 vec3_dot(void *, void *);
extern void vec_clamp_length(void *, f32);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern f32 gravity_height_at(void *);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern f32 vec_moby_space_z(void *, void *, s32);
extern void approach_eased_speed(f32 *, f32, f32, f32, f32);

/* The steering half of the gravity walker: turns towards direction, sets the wanted velocity
   (stopping short of goal) in the moby's gravity frame, accelerates or brakes towards it and
   applies gravity or the landing. t0 and t1 are unused. */
void walker_gravity_steer(struct Moby *moby, struct WalkerRecord *walker, void *goal, s32 direction, s32 t0, s32 t1, s32 frame) {
    f32 wanted_velocity[4] __attribute__((aligned(16)));
    f32 velocity_change[4] __attribute__((aligned(16)));
    f32 up_speed;
    f32 height;
    f32 facing_error;
    f32 distance;
    f32 speed;
    f32 stop_distance;
    f32 max_speed;

    if ((walker->flags & 0x10) == 0) {
        walker_gravity_turn(moby, walker, direction, frame);
    }
    facing_error = 0.0f;
    if ((walker->flags & 0x10) == 0) {
        facing_error = moby_relative_yaw_abs(moby, direction, frame);
    }
    if (walker->turn_limit < facing_error) {
        qzero(wanted_velocity);
    } else {
        distance = vec_distance(&moby->position, goal);
        walker->goal_distance = distance;
        stop_distance = walker->stop_distance;
        if (distance <= stop_distance) {
            qzero(wanted_velocity);
        } else {
            max_speed = walker->max_speed;
            speed = sqrt_asm((distance - stop_distance + (distance - stop_distance)) * walker->brake);
            if (max_speed < speed) {
                speed = max_speed;
            }
            moby_axis_vector(moby, wanted_velocity, speed);
        }
    }
    vec_sub_ab(velocity_change, wanted_velocity, &walker->velocity);
    moby_vec_set_vertical(moby, velocity_change, velocity_change, 0.0f, frame);
    if (0.0f < vec3_dot(wanted_velocity, &walker->velocity)) {
        vec_clamp_length(velocity_change, walker->accel);
    } else {
        vec_clamp_length(velocity_change, walker->brake);
    }
    vec_add_ab(&walker->velocity, &walker->velocity, velocity_change);
    walker->speed = moby_vec_horizontal_length(moby, &walker->velocity, frame);
    if ((walker->flags & 4) == 0) {
        height = gravity_height_at(&moby->position);
        if (walker->ground_z < height) {
            moby_offset_along_gravity(moby, &walker->velocity, &walker->velocity, walker->gravity);
            if (walker->ground_frames == 0) {
                walker->status |= 0x20;
            }
        } else {
            up_speed = vec_moby_space_z(moby, &walker->velocity, frame);
            if (walker->ground_z - height < up_speed) {
                up_speed = walker->ground_z - height;
            } else if (up_speed < 0.0f) {
                up_speed = 0.0f;
            }
            approach_eased_speed(&up_speed, walker->ground_z - height, 0.016f, 0.016f, 1.0f);
            moby_vec_set_vertical(moby, &walker->velocity, &walker->velocity, up_speed, frame);
        }
    }
}
/* localdecomp:end func_L01_0045C510 */

/* localdecomp:start func_L01_0045C7A8 */
extern s32 walker_gravity_collide_sphere(void *, void *);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern s32 timer_tick(void *);
extern vu0_v4 walker_saved_position;

/* The movement half of the gravity walker: adds the velocity, collides in up to 8 passes, limits
   the velocity to its speed, snaps the moby up to the ground height and counts blocked frames. */
void walker_gravity_apply_velocity(struct Moby *moby, struct WalkerRecord *walker, void *goal, s32 frame) {
    vu0_q start_position;
    s32 i;
    s32 hit_any;
    s32 hit;
    f32 moved;
    f32 height;
    f32 ground_height;

    vec_add_ab(&moby->position, &moby->position, &walker->velocity);
    start_position = *(vu0_q *)&moby->position;
    walker->contact_moby = 0;
    qzero(&walker->contact);
    hit_any = 0;
    for (i = 0; i < 8; i++) {
        hit = walker_gravity_collide_sphere(moby, walker);
        hit_any |= hit;
        if (hit == 0) {
            break;
        }
    }
    if (hit_any != 0) {
        vec_sub_ab(&walker->velocity, &moby->position, &walker_saved_position);
        moved = moby_vec_horizontal_length(moby, &walker->velocity, frame);
        if (walker->speed < moved) {
            moby_vec_set_horizontal_length(moby, &walker->velocity, &walker->velocity, frame, walker->speed);
        } else {
            walker->speed = moved;
        }
        height = gravity_height_at(&moby->position);
        ground_height = walker->ground_z;
        if (height <= ground_height) {
            moby_add_local_offset(moby, &moby->position, 0.0f, 0.0f, ground_height - height);
            moby_vec_set_vertical(moby, &walker->velocity, &walker->velocity, 0.0f, frame);
        }
        if (walker->speed < walker->max_speed * 0.5f) {
            walker->blocked_frames = walker->blocked_frames + 1;
        } else {
            timer_tick(&walker->blocked_frames);
        }
    } else {
        timer_tick(&walker->blocked_frames);
    }
    vec_sub_ab(&walker->push, &moby->position, &start_position);
}
/* localdecomp:end func_L01_0045C7A8 */
