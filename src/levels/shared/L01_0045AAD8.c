#include "common.h"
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
extern void func_L01_00448890(void *, f32, f32, f32, f32, void *, s32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CE68(void *, void *);
extern void func_003C4BB0(void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CED8(void *);
extern void func_003C4360(void *, f32, f32, f32, f32);

/* Steers a walker towards goal: turns the moby to the yaw, accelerates or brakes its velocity
   towards the wanted speed (stopping short of the goal, and standing still while facing too far
   away), then applies gravity and landing. */
void func_L01_0045AAD8(u8 *moby, u8 *walker, f32 *goal, f32 yaw) {
    f32 wanted_velocity[4];
    f32 velocity_change[4];
    f32 yaw_error;
    f32 angle;
    f32 away_yaw;
    f32 speed;
    f32 max_speed;
    f32 *velocity;

    if ((*(u32 *)(walker + 0x38) & 0x10) == 0) {
        func_L01_00448890(moby + 0xF8, yaw, *(f32 *)(walker + 0x14), *(f32 *)(walker + 0x18), *(f32 *)(walker + 0x1C), walker + 0xB4, 0);
    }
    yaw_error = func_0038DBA0(*(f32 *)(moby + 0xF8), yaw);
    if ((*(u32 *)(walker + 0x38) & 0x10) == 0 && *(f32 *)(walker + 0x30) < yaw_error) {
        qzero(wanted_velocity);
        if (*(f32 *)(walker + 0xB4) * 25.0f < yaw_error - *(f32 *)(walker + 0x30)) {
            *(u32 *)(walker + 0x9C) |= 2;
        }
    } else {
        *(s32 *)(walker + 0x9C) &= -3;
        if (*(u32 *)(walker + 0x38) & 0x400) {
            *(f32 *)(walker + 0xCC) = func_0038CF00(moby + 0x10, goal);
        } else {
            *(f32 *)(walker + 0xCC) = func_0038CF38(moby + 0x10, goal);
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
                angle = func_0038D160(*(f32 *)(walker + 0x60) - *(f32 *)(moby + 0x10), *(f32 *)(walker + 0x64) - *(f32 *)(moby + 0x14));
                away_yaw = func_0038DAB8(angle, 3.14159012f);
                yaw = func_0038DB00(yaw, away_yaw);
                if (D_L01_001D7DD0_45AAD8 < yaw) yaw = D_L01_001D7DD0_45AAD8;
                else if (yaw < -D_L01_001D7DD0_45AAD8) yaw = -D_L01_001D7DD0_45AAD8;
                yaw = func_0038DAB8(yaw, away_yaw);
            }
            if (*(u32 *)(walker + 0x38) & 0x400) {
                vec_sub_ab(wanted_velocity, goal, moby + 0x10);
                func_0038CF68(wanted_velocity, wanted_velocity, speed);
            } else {
                wanted_velocity[0] = func_0038D098(yaw) * speed;
                wanted_velocity[1] = func_0038D0B0(yaw) * speed;
                *(s32 *)&wanted_velocity[2] = 0;
            }
        }
    }
    vec_sub_ab(velocity_change, wanted_velocity, walker + 0xA0);
    velocity = (f32 *)(walker + 0xA0);
    if ((*(u32 *)(walker + 0x38) & 0x400) == 0) *(s32 *)&velocity_change[2] = 0;
    if (func_0038CE68(wanted_velocity, velocity) > 0.0f) {
        func_003C4BB0(velocity_change, *(f32 *)(walker + 0x20));
    } else {
        func_003C4BB0(velocity_change, *(f32 *)(walker + 0x24));
    }
    vec_add_ab(walker + 0xA0, walker + 0xA0, velocity_change);
    if (*(u32 *)(walker + 0x38) & 0x400) {
        *(f32 *)(walker + 0xB0) = func_0038CEA8(velocity);
    } else {
        *(f32 *)(walker + 0xB0) = func_0038CED8(velocity);
    }
    if ((*(u32 *)(walker + 0x38) & 4) == 0) {
        f32 ground_z = *(f32 *)(walker + 0x90);
        f32 moby_z = *(f32 *)(moby + 0x18);
        if (ground_z < moby_z) {
            if (*(s16 *)(walker + 0xC2) < 2) {
                if (moby_z - ground_z < 0.15f) {
                    u8 *ground_normal = walker + 0x50;
                    angle = func_0038D160(*(f32 *)(walker + 0x58), func_0038CED8(ground_normal));
                    if (0.08726646f < angle) {
                        if (-func_0038CE68(velocity, ground_normal) < *(f32 *)(walker + 0xA8)) {
                            *(f32 *)(walker + 0xA8) = -func_0038CE68(velocity, ground_normal);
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
            func_003C4360(walker + 0xA8, *(f32 *)(walker + 0x90) - *(f32 *)(moby + 0x18), 0.016000001f, 0.016000001f, 1.0f);
        }
    }
}
/* localdecomp:end func_L01_0045AAD8 */
