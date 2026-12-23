#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L40_003EBB98.c, which this file was cut from */
extern f32 func_0038CF38(void *, void *);

/* localdecomp:start func_L40_003ED360 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003ED360;

extern u8 *D_L40_0025B980[];
extern V_003ED360 D_L40_0025B9A0;
extern f32 func_0038CF00(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CF38(void *, void *);

/* ball_bot_pick_waypoint: picks the Ball Bot's next waypoint (pVar +0x260) on its way to the goal (pVar +0x270): when a line to the goal (raised by pVar +0x78) is clear
 * and shorter than 30 it goes straight; otherwise it casts lines (coll_line, mask 0x10) to points swung 10 to 100 degrees either side of the direct heading, and takes the first clear one.
 * It also remembers the farthest blocked point (+0x290, distance +0x2A8) as a fallback.
 * @param moby the Ball Bot */
void func_L40_003ED360(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_003ED360 from;
    V_003ED360 goal;
    V_003ED360 probe;
    V_003ED360 to_goal;
    V_003ED360 to_hit;
    f32 swing_degrees;
    f32 heading;
    f32 reach;
    f32 swing;
    f32 hit_distance;
    u8 *hit_moby;

    *(u128_t *)(pvars + 0x260) = *(u128_t *)(pvars + 0x270);
    from = *(V_003ED360 *)(moby + 0x10);
    goal = *(V_003ED360 *)(pvars + 0x270);
    from.z += *(f32 *)(pvars + 0x78);
    goal.z += *(f32 *)(pvars + 0x78);
    if (func_0038CF00(&from, &goal) < 30.0f && func_003D3CB0(&from, &goal, 0x10, moby, 0) == 0) {
        return;
    }
    if (D_L40_0025B980[6] != 0 && D_L40_0025B980[6] == *(u8 **)(pvars + 0x230)) {
        return;
    }

    for (swing_degrees = 10.0f; swing_degrees <= 100.0f; swing_degrees += 10.0f) {
        vec_sub_ab(&to_goal, &goal, &from);
        heading = func_0038D160(to_goal.x, to_goal.y);
        reach = func_0038CED8(&to_goal);
        if (reach < 15.0f) {
            reach = 15.0f;
        }

        swing = swing_degrees * 0.017453292f;
        probe.x = func_0038D098(func_0038DAB8(swing, heading)) * reach;
        probe.y = func_0038D0B0(func_0038DAB8(swing, heading)) * reach;
        probe.z = 0.0f;
        vec_add_ab(&probe, &from, &probe);
        if (probe.x < 0.0f) {
            probe.x = 0.5f;
        }
        if (probe.y < 0.0f) {
            probe.y = 0.5f;
        }
        if (probe.z < 0.0f) {
            probe.z = 0.5f;
        }
        if (func_0038CF00(&from, &probe) < 30.0f && func_003D3CB0(&from, &probe, 0x10, moby, 0) == 0) {
            *(V_003ED360 *)(pvars + 0x260) = probe;
            return;
        }
        hit_moby = D_L40_0025B980[6];
        if (hit_moby != 0 && hit_moby == *(u8 **)(pvars + 0x230)) {
            *(V_003ED360 *)(pvars + 0x260) = probe;
        } else if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(V_003ED360 *)(pvars + 0x260) = *(V_003ED360 *)(moby + 0x10);
            return;
        }
        vec_sub_ab(&to_hit, moby + 0x10, &D_L40_0025B9A0);
        hit_distance = func_0038CED8(&to_hit);
        if (*(f32 *)(pvars + 0x2A8) < hit_distance && swing_degrees < 60.0f &&
            func_0038CF38(&D_L40_0025B9A0, pvars + 0x270) < func_0038CF38(pvars + 0x290, pvars + 0x270)) {
            *(f32 *)(pvars + 0x2A8) = hit_distance;
            *(V_003ED360 *)(pvars + 0x290) = D_L40_0025B9A0;
        }

        swing = -(swing_degrees * 0.017453292f);
        probe.x = func_0038D098(func_0038DAB8(swing, heading)) * reach;
        probe.y = func_0038D0B0(func_0038DAB8(swing, heading)) * reach;
        probe.z = 0.0f;
        vec_add_ab(&probe, &from, &probe);
        if (probe.x < 0.0f) {
            probe.x = 0.5f;
        }
        if (probe.y < 0.0f) {
            probe.y = 0.5f;
        }
        if (probe.z < 0.0f) {
            probe.z = 0.5f;
        }
        if (func_0038CF00(&from, &probe) < 30.0f && func_003D3CB0(&from, &probe, 0x10, moby, 0) == 0) {
            *(V_003ED360 *)(pvars + 0x260) = probe;
            return;
        }
        hit_moby = D_L40_0025B980[6];
        if (hit_moby != 0 && hit_moby == *(u8 **)(pvars + 0x230)) {
            *(V_003ED360 *)(pvars + 0x260) = probe;
        } else if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(V_003ED360 *)(pvars + 0x260) = *(V_003ED360 *)(moby + 0x10);
            return;
        }
        vec_sub_ab(&to_hit, moby + 0x10, &D_L40_0025B9A0);
        hit_distance = func_0038CED8(&to_hit);
        if (*(f32 *)(pvars + 0x2A8) < hit_distance && swing_degrees < 60.0f) {
            *(f32 *)(pvars + 0x2A8) = hit_distance;
            *(V_003ED360 *)(pvars + 0x290) = D_L40_0025B9A0;
        }
    }
}
/* localdecomp:end func_L40_003ED360 */
