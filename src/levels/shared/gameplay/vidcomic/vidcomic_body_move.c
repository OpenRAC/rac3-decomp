#include "common.h"
#include "vu0.h"

/* declared by functions of L31_00347868.c, which this file was cut from */
extern void func_L31_00347938(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32, f32, f32, f32, f32, f32, s32);

/* localdecomp:start func_L31_00347938 */
__asm__(".extern D_L31_001DCFCC, 4");
extern f32 D_L31_001DCFCC;
extern u8 D_L31_001E9180[];
extern vu0_v4 D_L31_001E91A0;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern s32 func_L31_00346838(void *, void *, void *, s32, f32, f32);
extern s32 func_L30_003445B8(u8 *);
extern s32 func_L30_00343830(u8 *, void *, void *, f32);
/* Moves a body with velocity mv under gravity along axis: checks for ground, damps sideways and
   falling speed past their limits, collides a sphere with the world and the moby touched, and
   updates pos. */
void func_L31_00347938(u8 *owner, vu0_v4 *pos, vu0_v4 *velocity, vu0_v4 *axis, f32 radius, f32 ground_speed_max, f32 air_speed_max, f32 fall_speed_max, f32 damping, f32 braking, f32 center_height, s32 force_ground) {
    vu0_v4 next, center, delta, along, across, s50, tmp;
    f32 speed_limit;
    s32 grounded, extra;
    u8 *moby;

    func_0038CE20(&along, axis, func_0038CE68(axis, velocity) / func_0038CE68(axis, axis));
    vec_sub_ab(&across, velocity, &along);
    grounded = func_L31_00346838(owner, pos, axis, force_ground, radius, center_height);
    if (grounded == 0 || func_0038CE68(axis, &along) < 0.0f) {
        vec_add_ab(&along, &along, axis);
        speed_limit = air_speed_max;
    } else {
        speed_limit = ground_speed_max;
        qzero(&along);
    }
    if (speed_limit < func_0038CEA8(&across)) {
        func_0038CE20(&across, &across, 1.0f - damping);
        func_0038CF68(&tmp, &across, braking);
        vec_sub_ab(&across, &across, &tmp);
    }
    if (fall_speed_max < func_0038CEA8(&along)) {
        func_0038CE20(&along, &along, 1.0f - damping);
        func_0038CF68(&tmp, &along, braking);
        vec_sub_ab(&along, &along, &tmp);
    }
    vec_add_ab(velocity, &along, &across);
    center = *pos;
    center.z += center_height;
    vec_add_ab(&next, &center, velocity);
    if (func_L01_003FB640(&next, 2, owner, radius + D_L31_001DCFCC) != 0) {
        moby = *(u8 **)(D_L31_001E9180 + 0x18);
        extra = 0;
        grounded = 0;
        if (moby != 0) {
            u8 *o2 = 0;
            if (func_L30_003445B8(moby) == 0) {
                return;
            }
            if (func_L30_00343830(moby, &tmp, &center, radius + D_L31_001DCFCC) == 0) {
                return;
            }
            if (*(u16 *)(moby + 0x34) & 0x20) {
                o2 = *(u8 **)(*(u8 **)(moby + 0x68) + 8);
            }
            if (o2 != 0 && func_0038CEA8(o2 + 0x10) > 0.0f) {
                vec_add_ab(&next, &next, o2 + 0x10);
                grounded = 1;
            }
        }
        if (!(func_0038CF00(&D_L31_001E91A0, &next) <= radius) && grounded == 0) {
            goto done;
        }
        vec_sub_ab(&s50, &next, &D_L31_001E91A0);
        func_0038CF68(&s50, &s50, 1.0f);
        func_0038CF68(&s50, &s50, radius);
        vec_add_ab(&next, &s50, &D_L31_001E91A0);
    }
done:
    vec_sub_ab(&delta, &next, &center);
    vec_add_ab(pos, &delta, pos);
    center = next;
}
/* localdecomp:end func_L31_00347938 */
