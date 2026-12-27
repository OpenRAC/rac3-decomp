#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

/* localdecomp:start func_L01_0045AAD8 */

extern f32 D_L01_001D7DD0_45AAD8;
__asm__(".extern D_L01_001D7DD0_45AAD8, 4");
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec3_dot(void *, void *);
extern void vec_clamp_length(void *, f32);
extern f32 vec_length(void *);
extern f32 vec_length_xy(void *);
extern void approach_eased_speed(void *, f32, f32, f32, f32);

/* Steers a walker towards goal: turns the moby to the yaw, accelerates or brakes its velocity
   towards the wanted speed (stopping short of the goal, and standing still while facing too far
   away), then applies gravity and landing. */
void walker_move_to(struct Moby *moby, struct WalkerRecord *walker, f32 *goal, f32 yaw) {
    f32 wanted_velocity[4];
    f32 velocity_change[4];
    f32 yaw_error;
    f32 angle;
    f32 away_yaw;
    f32 speed;
    f32 max_speed;
    f32 *velocity;

    if ((walker->flags & 0x10) == 0) {
        angle_approach(&moby->rotation.z, yaw, walker->goal, walker->slew, walker->accel, &walker->top, 0);
    }
    yaw_error = angle_between(moby->rotation.z, yaw);
    if ((walker->flags & 0x10) == 0 && walker->turn_limit < yaw_error) {
        qzero(wanted_velocity);
        if (walker->top * 25.0f < yaw_error - walker->turn_limit) {
            walker->unk_9C |= 2;
        }
    } else {
        walker->unk_9C &= -3;
        if (walker->flags & 0x400) {
            walker->goal_distance = vec_distance(&moby->position, goal);
        } else {
            walker->goal_distance = vec_distance_xy(&moby->position, goal);
        }
        if (walker->goal_distance <= walker->stop_distance) {
            qzero(wanted_velocity);
        } else {
            speed = sqrt_asm((walker->goal_distance - walker->stop_distance) * 2.0f * walker->max_length2);
            max_speed = walker->max_speed;
            if (max_speed < speed) speed = max_speed;
            /* A blocked walker keeps its heading within a limit of the direction away from the
               last contact. */
            if (walker->timer != 0 && moby->oclass != 0x16BD) {
                angle = fast_atan2(walker->position.x - moby->position.x, walker->position.y - moby->position.y);
                away_yaw = angle_add(angle, 3.14159012f);
                yaw = angle_sub(yaw, away_yaw);
                if (D_L01_001D7DD0_45AAD8 < yaw) yaw = D_L01_001D7DD0_45AAD8;
                else if (yaw < -D_L01_001D7DD0_45AAD8) yaw = -D_L01_001D7DD0_45AAD8;
                yaw = angle_add(yaw, away_yaw);
            }
            if (walker->flags & 0x400) {
                vec_sub_ab(wanted_velocity, goal, &moby->position);
                vec_set_length(wanted_velocity, wanted_velocity, speed);
            } else {
                wanted_velocity[0] = fast_cos(yaw) * speed;
                wanted_velocity[1] = fast_sin(yaw) * speed;
                *(s32 *)&wanted_velocity[2] = 0;
            }
        }
    }
    vec_sub_ab(velocity_change, wanted_velocity, &walker->height);
    velocity = &walker->height.x;
    if ((walker->flags & 0x400) == 0) *(s32 *)&velocity_change[2] = 0;
    if (vec3_dot(wanted_velocity, velocity) > 0.0f) {
        vec_clamp_length(velocity_change, walker->max_length);
    } else {
        vec_clamp_length(velocity_change, walker->max_length2);
    }
    vec_add_ab(&walker->height, &walker->height, velocity_change);
    if (walker->flags & 0x400) {
        walker->moved = vec_length(velocity);
    } else {
        walker->moved = vec_length_xy(velocity);
    }
    if ((walker->flags & 4) == 0) {
        f32 ground_z = walker->ground_z;
        f32 moby_z = moby->position.z;
        if (ground_z < moby_z) {
            if (walker->counter2 < 2) {
                if (moby_z - ground_z < 0.15f) {
                    u8 *ground_normal = &walker->normal;
                    angle = fast_atan2(walker->normal.z, vec_length_xy(ground_normal));
                    if (0.08726646f < angle) {
                        if (-vec3_dot(velocity, ground_normal) < walker->height.z) {
                            walker->height.z = -vec3_dot(velocity, ground_normal);
                        }
                    }
                }
            }
            walker->height.z = walker->height.z - walker->unk_2C;
            if (walker->counter == 0) {
                walker->unk_94 |= 0x20;
            }
        } else {
            f32 height_to_ground = ground_z - moby_z;
            if (height_to_ground < walker->height.z) walker->height.z = height_to_ground;
            else if (walker->height.z < 0.0f) walker->height.z = 0.0f;
            approach_eased_speed(&walker->height.z, walker->ground_z - moby->position.z, 0.016000001f, 0.016000001f, 1.0f);
        }
    }
}
/* localdecomp:end func_L01_0045AAD8 */
