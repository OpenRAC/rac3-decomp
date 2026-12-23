#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_0045AAD8 */
typedef struct {
    u8 p0[0x10];
    f32 x10;
    f32 y14;
    f32 z18;
    u8 p1C[0x8C];
    f32 yaw;      /* 0xA8? see below */
} Dummy_004577D0;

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
void walker_move_to(u8 *moby, u8 *walker, f32 *goal, f32 yaw) {
    f32 wanted_velocity[4];
    f32 velocity_change[4];
    f32 yaw_error;
    f32 angle;
    f32 away_yaw;
    f32 speed;
    f32 max_speed;
    f32 *velocity;

    if ((*(u32 *)(walker + 0x38) & 0x10) == 0) {
        angle_approach(moby + 0xF8, yaw, *(f32 *)(walker + 0x14), *(f32 *)(walker + 0x18), *(f32 *)(walker + 0x1C), walker + 0xB4, 0);
    }
    yaw_error = angle_between(*(f32 *)(moby + 0xF8), yaw);
    if ((*(u32 *)(walker + 0x38) & 0x10) == 0 && *(f32 *)(walker + 0x30) < yaw_error) {
        qzero(wanted_velocity);
        if (*(f32 *)(walker + 0xB4) * 25.0f < yaw_error - *(f32 *)(walker + 0x30)) {
            *(u32 *)(walker + 0x9C) |= 2;
        }
    } else {
        *(s32 *)(walker + 0x9C) &= -3;
        if (*(u32 *)(walker + 0x38) & 0x400) {
            *(f32 *)(walker + 0xCC) = vec_distance(moby + 0x10, goal);
        } else {
            *(f32 *)(walker + 0xCC) = vec_distance_xy(moby + 0x10, goal);
        }
        if (*(f32 *)(walker + 0xCC) <= *(f32 *)(walker + 0x34)) {
            qzero(wanted_velocity);
        } else {
            speed = sqrt_asm((*(f32 *)(walker + 0xCC) - *(f32 *)(walker + 0x34)) * 2.0f * *(f32 *)(walker + 0x24));
            max_speed = *(f32 *)(walker + 0x28);
            if (max_speed < speed) speed = max_speed;
            /* A blocked walker keeps its heading within a limit of the direction away from the
               last contact. */
            if (*(s32 *)(walker + 0x80) != 0 && *(s16 *)(moby + 0xAA) != 0x16BD) {
                angle = fast_atan2(*(f32 *)(walker + 0x60) - *(f32 *)(moby + 0x10), *(f32 *)(walker + 0x64) - *(f32 *)(moby + 0x14));
                away_yaw = angle_add(angle, 3.14159012f);
                yaw = angle_sub(yaw, away_yaw);
                if (D_L01_001D7DD0_45AAD8 < yaw) yaw = D_L01_001D7DD0_45AAD8;
                else if (yaw < -D_L01_001D7DD0_45AAD8) yaw = -D_L01_001D7DD0_45AAD8;
                yaw = angle_add(yaw, away_yaw);
            }
            if (*(u32 *)(walker + 0x38) & 0x400) {
                vec_sub_ab(wanted_velocity, goal, moby + 0x10);
                vec_set_length(wanted_velocity, wanted_velocity, speed);
            } else {
                wanted_velocity[0] = fast_cos(yaw) * speed;
                wanted_velocity[1] = fast_sin(yaw) * speed;
                *(s32 *)&wanted_velocity[2] = 0;
            }
        }
    }
    vec_sub_ab(velocity_change, wanted_velocity, walker + 0xA0);
    velocity = (f32 *)(walker + 0xA0);
    if ((*(u32 *)(walker + 0x38) & 0x400) == 0) *(s32 *)&velocity_change[2] = 0;
    if (vec3_dot(wanted_velocity, velocity) > 0.0f) {
        vec_clamp_length(velocity_change, *(f32 *)(walker + 0x20));
    } else {
        vec_clamp_length(velocity_change, *(f32 *)(walker + 0x24));
    }
    vec_add_ab(walker + 0xA0, walker + 0xA0, velocity_change);
    if (*(u32 *)(walker + 0x38) & 0x400) {
        *(f32 *)(walker + 0xB0) = vec_length(velocity);
    } else {
        *(f32 *)(walker + 0xB0) = vec_length_xy(velocity);
    }
    if ((*(u32 *)(walker + 0x38) & 4) == 0) {
        f32 ground_z = *(f32 *)(walker + 0x90);
        f32 moby_z = *(f32 *)(moby + 0x18);
        if (ground_z < moby_z) {
            if (*(s16 *)(walker + 0xC2) < 2) {
                if (moby_z - ground_z < 0.15f) {
                    u8 *ground_normal = walker + 0x50;
                    angle = fast_atan2(*(f32 *)(walker + 0x58), vec_length_xy(ground_normal));
                    if (0.08726646f < angle) {
                        if (-vec3_dot(velocity, ground_normal) < *(f32 *)(walker + 0xA8)) {
                            *(f32 *)(walker + 0xA8) = -vec3_dot(velocity, ground_normal);
                        }
                    }
                }
            }
            *(f32 *)(walker + 0xA8) = *(f32 *)(walker + 0xA8) - *(f32 *)(walker + 0x2C);
            if (*(s16 *)(walker + 0xC0) == 0) {
                *(u32 *)(walker + 0x94) |= 0x20;
            }
        } else {
            f32 height_to_ground = ground_z - moby_z;
            if (height_to_ground < *(f32 *)(walker + 0xA8)) *(f32 *)(walker + 0xA8) = height_to_ground;
            else if (*(f32 *)(walker + 0xA8) < 0.0f) *(f32 *)(walker + 0xA8) = 0.0f;
            approach_eased_speed(walker + 0xA8, *(f32 *)(walker + 0x90) - *(f32 *)(moby + 0x18), 0.016000001f, 0.016000001f, 1.0f);
        }
    }
}
/* localdecomp:end func_L01_0045AAD8 */
