#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0045C510 */
extern void func_L01_0045CC18(void *, void *, s32, s32);
extern f32 func_L01_00451738(void *, s32, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_00451020(void *, void *, f32);
extern void func_L01_004510A8(void *, void *, void *, f32, s32);
extern f32 func_0038CE68(void *, void *);
extern void func_003C4BB0(void *, f32);
extern f32 func_L01_004510F8(void *, void *, s32);
extern f32 func_L01_00451580(void *);
extern void func_L01_00451388(void *, void *, void *, f32);
extern f32 func_003C50E8(void *, void *, s32);
extern void func_003C4360(f32 *, f32, f32, f32, f32);

/* The steering half of the gravity walker: turns towards direction, sets the wanted velocity
   (stopping short of goal) in the moby's gravity frame, accelerates or brakes towards it and
   applies gravity or the landing. t0 and t1 are unused. */
void func_L01_0045C510(u8 *moby, u8 *walker, void *goal, s32 direction, s32 t0, s32 t1, s32 frame) {
    f32 wanted_velocity[4] __attribute__((aligned(16)));
    f32 velocity_change[4] __attribute__((aligned(16)));
    f32 up_speed;
    f32 height;
    f32 facing_error;
    f32 distance;
    f32 speed;
    f32 stop_distance;
    f32 max_speed;

    if ((*(s32 *)(walker + 0x38) & 0x10) == 0) {
        func_L01_0045CC18(moby, walker, direction, frame);
    }
    facing_error = 0.0f;
    if ((*(s32 *)(walker + 0x38) & 0x10) == 0) {
        facing_error = func_L01_00451738(moby, direction, frame);
    }
    if (*(f32 *)(walker + 0x30) < facing_error) {
        qzero(wanted_velocity);
    } else {
        distance = func_0038CF00(moby + 0x10, goal);
        *(f32 *)(walker + 0xCC) = distance;
        stop_distance = *(f32 *)(walker + 0x34);
        if (distance <= stop_distance) {
            qzero(wanted_velocity);
        } else {
            max_speed = *(f32 *)(walker + 0x28);
            speed = sqrt_asm((distance - stop_distance + (distance - stop_distance)) * *(f32 *)(walker + 0x24));
            if (max_speed < speed) {
                speed = max_speed;
            }
            func_L01_00451020(moby, wanted_velocity, speed);
        }
    }
    vec_sub_ab(velocity_change, wanted_velocity, walker + 0xA0);
    func_L01_004510A8(moby, velocity_change, velocity_change, 0.0f, frame);
    if (0.0f < func_0038CE68(wanted_velocity, walker + 0xA0)) {
        func_003C4BB0(velocity_change, *(f32 *)(walker + 0x20));
    } else {
        func_003C4BB0(velocity_change, *(f32 *)(walker + 0x24));
    }
    vec_add_ab(walker + 0xA0, walker + 0xA0, velocity_change);
    *(f32 *)(walker + 0xB0) = func_L01_004510F8(moby, walker + 0xA0, frame);
    if ((*(s32 *)(walker + 0x38) & 4) == 0) {
        height = func_L01_00451580(moby + 0x10);
        if (*(f32 *)(walker + 0x90) < height) {
            func_L01_00451388(moby, walker + 0xA0, walker + 0xA0, *(f32 *)(walker + 0x2C));
            if (*(s16 *)(walker + 0xC0) == 0) {
                *(s32 *)(walker + 0x94) |= 0x20;
            }
        } else {
            up_speed = func_003C50E8(moby, walker + 0xA0, frame);
            if (*(f32 *)(walker + 0x90) - height < up_speed) {
                up_speed = *(f32 *)(walker + 0x90) - height;
            } else if (up_speed < 0.0f) {
                up_speed = 0.0f;
            }
            func_003C4360(&up_speed, *(f32 *)(walker + 0x90) - height, 0.016f, 0.016f, 1.0f);
            func_L01_004510A8(moby, walker + 0xA0, walker + 0xA0, up_speed, frame);
        }
    }
}
/* localdecomp:end func_L01_0045C510 */

/* localdecomp:start func_L01_0045C7A8 */
typedef int Q_0045C7A8 __attribute__((mode(TI)));
extern s32 func_L01_0045CCD8(void *, void *);
extern void func_L01_00451048(void *, void *, void *, s32, f32);
extern void func_L01_00450E48(void *, void *, f32, f32, f32);
extern s32 func_0038CAD0(void *);
extern vu0_v4 D_L01_001E0240_0045C7A8;

/* The movement half of the gravity walker: adds the velocity, collides in up to 8 passes, limits
   the velocity to its speed, snaps the moby up to the ground height and counts blocked frames. */
void func_L01_0045C7A8(u8 *moby, u8 *walker, void *goal, s32 frame) {
    Q_0045C7A8 start_position;
    s32 i;
    s32 hit_any;
    s32 hit;
    f32 moved;
    f32 height;
    f32 ground_height;

    vec_add_ab(moby + 0x10, moby + 0x10, walker + 0xA0);
    start_position = *(Q_0045C7A8 *)(moby + 0x10);
    *(s32 *)(walker + 0x84) = 0;
    qzero(walker + 0x60);
    hit_any = 0;
    for (i = 0; i < 8; i++) {
        hit = func_L01_0045CCD8(moby, walker);
        hit_any |= hit;
        if (hit == 0) {
            break;
        }
    }
    if (hit_any != 0) {
        vec_sub_ab(walker + 0xA0, moby + 0x10, &D_L01_001E0240_0045C7A8);
        moved = func_L01_004510F8(moby, walker + 0xA0, frame);
        if (*(f32 *)(walker + 0xB0) < moved) {
            func_L01_00451048(moby, walker + 0xA0, walker + 0xA0, frame, *(f32 *)(walker + 0xB0));
        } else {
            *(f32 *)(walker + 0xB0) = moved;
        }
        height = func_L01_00451580(moby + 0x10);
        ground_height = *(f32 *)(walker + 0x90);
        if (height <= ground_height) {
            func_L01_00450E48(moby, moby + 0x10, 0.0f, 0.0f, ground_height - height);
            func_L01_004510A8(moby, walker + 0xA0, walker + 0xA0, 0.0f, frame);
        }
        if (*(f32 *)(walker + 0xB0) < *(f32 *)(walker + 0x28) * 0.5f) {
            *(s32 *)(walker + 0x80) = *(s32 *)(walker + 0x80) + 1;
        } else {
            func_0038CAD0(walker + 0x80);
        }
    } else {
        func_0038CAD0(walker + 0x80);
    }
    vec_sub_ab(walker + 0x70, moby + 0x10, &start_position);
}
/* localdecomp:end func_L01_0045C7A8 */
