#include "common.h"

/* localdecomp:start func_L24_0034F040 */
#include "vu0.h"
typedef struct {
    u8 p0[0x80];
    vu0_q position;
    vu0_q rotation;
    u8 pA0[0x30];
    vu0_q xD0;
    u8 pE0[0x108 - 0xE0];
    f32 x108;
    u8 p10C[0x19E0 - 0x10C];
    s32 x19E0;
    s16 x19E4;
    u8 p19E6[0x25C0 - 0x19E6];
    u8 *moby;
    u8 p25C4[0x25E5 - 0x25C4];
    u8 x25E5;
} S_34F040;
extern S_34F040 D_001A4BE0;

/* Carries the hero on the vehicle: copies its position and rotation to the hero moby and the
   hero's own copies. */
void func_L24_0034F040(u8 *moby) {
    S_34F040 *hero = &D_001A4BE0;
    *(vu0_q *)(hero->moby + 0x10) = *(vu0_q *)(moby + 0x10);
    hero->position = *(vu0_q *)(hero->moby + 0x10);
    *(vu0_q *)(hero->moby + 0xF0) = *(vu0_q *)(moby + 0xF0);
    hero->rotation = *(vu0_q *)(hero->moby + 0xF0);
    hero->xD0 = *(vu0_q *)(moby + 0x10);
}
/* localdecomp:end func_L24_0034F040 */

/* localdecomp:start func_L24_0034F080 */
#include "vu0.h"
typedef struct {
    vu0_q x0;
    u8 p10[0x2540 - 0x10];
    u8 *moby;
} S_34F080;
extern S_34F080 D_001A4C60;
extern vu0_q D_L24_001E21A0;
extern vu0_q D_L24_001E8F60;
extern s32 func_L24_0041CE48(s32, s32, s32);
extern s32 func_L01_005003D0(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);

/* Puts the hero off the vehicle: returns it to normal control and places it 2.5 units to one
   side, pulled back if a wall is in the way. */
void func_L24_0034F080(u8 *moby) {
    S_34F040 *hero;
    f32 exit_position[4];
    vu0_q a, c, r;

    func_L24_0041CE48(0, 0, 1);
    hero = &D_001A4BE0;
    hero->x25E5 = 0;
    func_L01_005003D0(0, 1);
    *(vu0_q *)exit_position = D_L24_001E21A0;
    hero->x19E4 = -1;
    hero->x108 = 0.20000002f;
    hero->x19E0 = 0;
    exit_position[2] = 0.0f;
    func_0038CF68(exit_position, exit_position, 2.5f);
    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(moby + 0x10)));
    *(s32 *)(moby + 0x98) = 0;
    exit_position[2] = 0.7f;
    __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_v4 *)exit_position));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(c));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)exit_position) : "j"(r));
    if (func_003D3CB0(&hero->position, exit_position, 2, hero->moby, 0) != 0) {
        *(vu0_q *)exit_position = D_L24_001E8F60;
        if (func_L01_003FB640(exit_position, 2, hero->moby, 0.4f) != 0) {
            *(vu0_q *)exit_position = D_L24_001E8F60;
        }
    }
    D_001A4C60.x0 = *(vu0_q *)exit_position;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    *(s32 *)(D_001A4C60.moby + 0x9C) = 0;
}
/* localdecomp:end func_L24_0034F080 */

/* localdecomp:start func_L24_0034F1B8 */
#include "vu0.h"
extern void func_0038CE20(f32 *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern void func_L01_004455E8(void *, void *, f32, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_0040E728(void *, void *, f32);
extern s32 func_L24_0034ED28(u8 *);
extern void func_L24_0034E6F8(void *, s32);
extern u8 *D_001D52FC;
extern vu0_q D_L24_001E21A0;
__asm__(".extern D_L24_001DD3F0, 4");
__asm__(".extern D_L24_001DD3F4, 4");
__asm__(".extern D_L24_001DD3F8, 4");
__asm__(".extern D_L24_001DD3FC, 4");
__asm__(".extern D_L24_001DD400, 4");
__asm__(".extern D_L24_001DD404, 4");
__asm__(".extern D_L24_001DD408, 4");
__asm__(".extern D_L24_001DD40C, 4");
__asm__(".extern D_L24_001DD410, 4");
__asm__(".extern D_L24_001DD414, 4");
__asm__(".extern D_L24_001DD418, 4");
__asm__(".extern D_L24_001DD41C, 4");
__asm__(".extern D_L24_001DD4BC, 4");
__asm__(".extern D_L24_001DD4C0, 4");
extern f32 D_L24_001DD3F0;
extern f32 D_L24_001DD3F4;
extern f32 D_L24_001DD3F8;
extern f32 D_L24_001DD3FC;
extern f32 D_L24_001DD400;
extern f32 D_L24_001DD404;
extern f32 D_L24_001DD408;
extern f32 D_L24_001DD40C;
extern f32 D_L24_001DD410;
extern f32 D_L24_001DD414;
extern f32 D_L24_001DD418;
extern f32 D_L24_001DD41C;
extern f32 D_L24_001DD4BC;
extern f32 D_L24_001DD4C0;

typedef struct {
    u8 p0[0x100];
    f32 x100;
    f32 x104;
    f32 x108;
    f32 x10C;
    u8 p110[0x118 - 0x110];
    f32 x118;
    u8 p11C[0x140 - 0x11C];
    f32 yaw;
    f32 yaw_speed;
    f32 pitch;
    f32 pitch_speed;
    u8 p150[0x1A0 - 0x150];
    u8 *watched;
} S_0034F1B8;

typedef struct {
    u8 p0[0x100];
    f32 x100;
    f32 x104;
    f32 x108;
    f32 x10C;
} H_0034F1B8;

/* Stores a + b (x, y, z) in both d1 and d2. */
static __inline__ void vadd2_34F1B8(void *dest, void *copy, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(qr));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)copy) : "j"(qr));
}

/* Drives the vehicle from the pad: the sticks give thrust, turn rate and camera pitch (ignored
   while the camera watches another moby), then it moves with friction and hover physics and
   updates the camera. Returns whether it is grounded. */
s32 func_L24_0034F1B8(void *moby_arg) {
    u8 *moby = (u8 *)moby_arg;
    S_0034F1B8 *pvars = *(S_0034F1B8 **)(moby + 0x68);
    f32 thrust[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    f32 z_velocity;
    f32 velocity_yaw;
    f32 turn_input;
    f32 pitch_input;
    f32 side_input;
    f32 forward_input;
    f32 target_pitch;
    u8 *watched;
    H_0034F1B8 *pad;
    s32 grounded;

    pvars->x118 = pvars->x118 * D_L24_001DD410;
    pvars->yaw_speed = pvars->yaw_speed * D_L24_001DD414;
    z_velocity = pvars->x108 * D_L24_001DD41C;
    side_input = 0.0f;
    func_0038CE20(&pvars->x100, &pvars->x100, D_L24_001DD418);
    pvars->x108 = z_velocity;
    turn_input = 0.0f;
    pitch_input = 0.0f;
    forward_input = 0.0f;
    watched = pvars->watched;
    if (watched == 0 || watched[0x20] == 0xFE || watched[0x20] == 0xFD) {
        pvars->watched = 0;
        pad = (H_0034F1B8 *)D_001D52FC;
        forward_input = -pad->x10C;
        side_input = -pad->x108;
        pitch_input = -(pad->x104 - 0.25f);
        turn_input = pad->x100;
        side_input *= D_L24_001DD3F4 * 0.00040000002f;
        forward_input *= D_L24_001DD3F8 * 0.00040000002f;
        turn_input *= D_L24_001DD408 * 0.017453292f * 0.00040000002f;
    }
    velocity_yaw = func_0038D160(pvars->x100, pvars->x104);
    pvars->yaw_speed = func_0038DAB8(pvars->yaw_speed, turn_input);
    target_pitch = 0.0f;
    if (pitch_input < 0.0f) {
        target_pitch = D_L24_001DD4BC * 0.017453292f * pitch_input;
    } else if (0.0f < pitch_input) {
        target_pitch = D_L24_001DD4C0 * 0.017453292f * pitch_input;
    }
    func_L01_00448890(&pvars->pitch, &pvars->pitch_speed, 0, target_pitch, D_L24_001DD3FC * 0.017453292f * 0.00040000002f, D_L24_001DD3FC * 0.017453292f * 0.00040000002f, D_L24_001DD404 * 0.017453292f * 0.020000001f);
    {
        f32 lim = D_L24_001DD40C * 0.017453292f * 0.020000001f;
        if (lim < pvars->yaw_speed) {
            pvars->yaw_speed = lim;
        } else if (pvars->yaw_speed < -lim) {
            pvars->yaw_speed = -lim;
        }
    }
    func_L01_004455E8(moby, &pvars->x118, velocity_yaw, D_L24_001DD3FC * 0.017453292f * 0.00040000002f, D_L24_001DD400 * 1.44f, D_L24_001DD404 * 0.017453292f * 0.020000001f);
    pvars->yaw = func_0038DAB8(pvars->yaw, pvars->yaw_speed);
    pvars->yaw = func_0038DB00(pvars->yaw, pvars->x118);
    thrust[0] = forward_input;
    thrust[1] = side_input;
    thrust[2] = 0.0f;
    func_0038D000(thrust, thrust, &D_L24_001E21A0);
    thrust[2] = 0.0f;
    vadd2_34F1B8(&pvars->x100, t, &pvars->x100, thrust);
    func_L01_0040E728(&pvars->x100, &pvars->x100, D_L24_001DD3F0 * 0.020000001f);
    vadd2_34F1B8(moby + 0x10, t, moby + 0x10, &pvars->x100);
    grounded = func_L24_0034ED28(moby);
    func_L24_0034E6F8(moby, 0);
    return grounded;
}
/* localdecomp:end func_L24_0034F1B8 */

LINKER_REMNANT("asm/levels", func_L24_0034F4D8);

/* localdecomp:start func_L24_0034F4E0 */
#include "vu0.h"
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_0044EBA0(void *, void *, void *, f32, f32, f32);
__asm__(".extern D_L24_001DD474, 4");
__asm__(".extern D_L24_001DD478, 4");
__asm__(".extern D_L24_001DD47C, 4");
__asm__(".extern D_L24_001DD480, 4");
__asm__(".extern D_L24_001DD484, 4");
extern f32 D_L24_001DD474;
extern f32 D_L24_001DD478;
extern f32 D_L24_001DD47C;
extern f32 D_L24_001DD480;
extern f32 D_L24_001DD484;

/* Idle motion of the vehicle: bobs its height on a sine wave and wobbles and spins it, all
   scaled by the engine power at pvars+0x154. */
void func_L24_0034F4E0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 phase;
    f32 z;
    f32 phase_step;
    f32 old_phase;
    f32 amplitude;
    f32 wobble_accel;
    f32 wobble_speed;

    phase_step = D_L24_001DD478 * 0.017453292f * 0.020000001f;
    z = *(f32 *)(moby + 0x18);
    phase_step = phase_step * *(f32 *)(pvars + 0x154);
    old_phase = *(f32 *)(pvars + 0x130);
    *(f32 *)(pvars + 0x150) = z;
    phase = func_0038DAB8(old_phase, phase_step);
    *(f32 *)(pvars + 0x130) = phase;
    phase = func_0038D0B0(phase);
    wobble_accel = D_L24_001DD480 * 0.017453292f * 0.020000001f;
    wobble_speed = D_L24_001DD484 * 0.017453292f * 0.020000001f;
    amplitude = D_L24_001DD47C * 0.017453292f;
    *(f32 *)(pvars + 0x134) = phase * D_L24_001DD474 * *(f32 *)(pvars + 0x154);
    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0x134) * *(f32 *)(pvars + 0x154);
    func_L01_0044EBA0(moby, pvars + 0x138, pvars + 0x13C, amplitude, wobble_accel * *(f32 *)(pvars + 0x154), wobble_speed * *(f32 *)(pvars + 0x154));
    vec_add_ab(moby + 0xF0, moby + 0xF0, pvars + 0x120);
}
/* localdecomp:end func_L24_0034F4E0 */

/* localdecomp:start func_L24_0034F5D8 */
#include "vu0.h"
extern u8 *D_0021C7A0[];
extern u8 *func_00382348(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);

/* Picks the lock-on target: among live targetable mobys within range and within the yaw and
   pitch limits of the aim angles, with a clear line of sight, returns the one with the best
   angle and distance score, or 0. */
u8 *func_L24_0034F5D8(f32 *origin, f32 *aim, f32 yaw_max, f32 pitch_max, f32 range) {
    s32 i;
    u8 *moby;
    u8 *record;
    u8 *best;
    f32 best_score;
    f32 distance;
    f32 angle;
    f32 score;
    f32 aim_point[4];

    best = 0;
    best_score = 1e9f;
    for (i = 0; (moby = D_0021C7A0[i]) != 0; i++) {
        if (*(s16 *)(moby + 0x32) == 0) continue;
        if (*(u8 *)(moby + 0x31) == 0) continue;
        record = func_00382348(moby);
        if (record == 0) continue;
        if (*(f32 *)record < 0.0f) continue;
        if (moby == 0) continue;
        if (*(u8 **)(moby + 0x24) == 0) continue;
        if (*(u8 *)(*(u8 **)(moby + 0x24) + 0x46) != 5) continue;
        distance = func_0038CF38(origin, moby + 0x10);
        if (!(distance < range)) continue;
        *(vu0_q *)aim_point = *(vu0_q *)(moby + 0x10);
        aim_point[2] = aim_point[2] + (*(f32 *)(record + 0x10) + 0.1f);
        angle = func_0038DBA0(aim[2], func_0038D160(aim_point[0] - origin[0], aim_point[1] - origin[1]));
        score = angle * angle;
        if (score < yaw_max * yaw_max) {
            angle = func_0038DBA0(aim[1], func_0038D160(distance, aim_point[2] - origin[2]));
            angle = angle * angle;
            if (angle < pitch_max * pitch_max) {
                if (5.0f < distance) {
                    score = score * angle * distance;
                    score = score + distance;
                } else {
                    score = distance / 5.0f;
                }
                if (score < best_score && func_003D3CB0(origin, aim_point, 2, moby, 0) == 0) {
                    best_score = score;
                    best = moby;
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L24_0034F5D8 */

/* localdecomp:start func_L24_0034F828 */
#include "vu0.h"
extern void func_0038D590(void *, void *);
extern void func_0038D5B0(void *, void *);
extern s32 func_0038CB00(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_00382348(void *);
extern u8 *func_L24_0034F5D8(f32 *, f32 *, f32, f32, f32);
extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *D_001D52FC;
extern u8 D_L24_001E2040[];
extern f32 D_L24_001E2180[];
extern vu0_q D_L24_001E2190;
__asm__(".extern D_L24_001DD49C, 4");
__asm__(".extern D_L24_001DD4A0, 4");
__asm__(".extern D_L24_001DD4A4, 4");
extern f32 D_L24_001DD49C;
extern f32 D_L24_001DD4A0;
extern f32 D_L24_001DD4A4;

/* Keeps the vehicle's lock-on: when no fire button is held it drops a dead or expired target,
   looks for a new one and marks it with a reticle. The moby's collision is off meanwhile so the
   sight line ignores itself. */
void func_L24_0034F828(u8 *moby) {
    u8 *pvars;
    u8 *target;
    u8 *found;
    u8 *record;
    u8 view_matrix[0x30];
    u8 view_matrix_inverse[0x40];
    f32 point[4];
    f32 muzzle[4];
    f32 distance_factor;

    *(s32 *)(moby + 0x98) = 0;
    pvars = *(u8 **)(moby + 0x68);
    func_0038D590(view_matrix, D_L24_001E2040);
    func_0038D5B0(view_matrix_inverse, view_matrix);
    if ((*(s32 *)(D_001D52FC + 0x1A0) & 0xC3) == 0) {
        if (func_0038CB00(pvars + 0x164) != 0 || *(u8 **)(pvars + 0x15C) == 0 || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x20) == 0xFE
            || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x20) == 0xFD || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x31) == 0) {
            *(u8 **)(pvars + 0x15C) = 0;
            *(f32 *)(pvars + 0x160) = 0.0f;
        }
        *(vu0_q *)point = D_L24_001E2190;
        point[1] = 0.0f;
        func_003C2F58(moby, 2, muzzle);
        found = func_L24_0034F5D8(muzzle, point, D_L24_001DD49C, D_L24_001DD4A0, D_L24_001DD4A4);
        if ((found != 0 && *(u8 **)(pvars + 0x15C) == 0) || *(u8 **)(pvars + 0x15C) == 0 || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x20) == 0xFE
            || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x20) == 0xFD || *(u8 *)(*(u8 **)(pvars + 0x15C) + 0x31) == 0) {
            *(f32 *)(pvars + 0x160) = 0.0f;
            *(s16 *)(pvars + 0x164) = 0x11;
            *(u8 **)(pvars + 0x15C) = found;
            record = func_00382348(found);
            if (record != 0) {
                *(f32 *)(pvars + 0x160) = *(f32 *)(record + 0x10);
            }
        }
        if (*(u8 **)(pvars + 0x15C) != 0 && func_0038CB00(pvars + 0x168) != 0) {
            target = *(u8 **)(pvars + 0x15C);
            if (target == 0 || *(u8 *)(target + 0x20) == 0xFE || *(u8 *)(target + 0x20) == 0xFD) {
                *(u8 **)(pvars + 0x15C) = 0;
                *(f32 *)(pvars + 0x160) = 0.0f;
            } else {
                distance_factor = func_0038CF00(D_L24_001E2180, target + 0x10) / 150.0f;
                *(vu0_q *)point = *(vu0_q *)(*(u8 **)(pvars + 0x15C) + 0x10);
                point[2] = point[2] + *(f32 *)(pvars + 0x160);
                *(vu0_q *)(pvars + 0x170) = *(vu0_q *)point;
                func_L01_003F6F20(0, moby, 0xFF0FFF0F, point, 0x23, -1, 4, fabs_asm(0.9f - distance_factor * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
    }
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
}
/* localdecomp:end func_L24_0034F828 */

/* localdecomp:start func_L24_0034FA98 */
#include "vu0.h"
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5B0(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern s32 func_L24_00350980(u8 *, void *, s32, f32, f32, f32, f32, f32, f32, f32);
__asm__(".extern D_L24_001DD4B0, 4");
__asm__(".extern D_L24_001DD498, 2");
extern f32 D_L24_001DD4B0;
extern s16 D_L24_001DD498;

/* Fires a homing missile from the vehicle's muzzle at the locked target and starts the fire
   cooldown. */
void func_L24_0034FA98(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 muzzle[4];
    f32 aim[4];
    f32 boost[4];
    f32 angles[4];
    u8 m1[0x30];
    u8 m2[0x40];
    f32 local_velocity[4];

    *(vu0_q *)aim = 0;
    qzero(angles);
    angles[2] = func_0038DAB8(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8));
    angles[1] = *(f32 *)(pvars + 0x148);
    func_00382760(aim, 1.0f, func_0038DAB8(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8)), -*(f32 *)(pvars + 0x148));
    func_0038CE20(boost, pvars + 0x100, 3.0f);
    vec_add_ab(aim, aim, boost);
    func_003C2F58(moby, 2, muzzle);
    func_0038D308(m1, angles);
    func_0038D5B0(m2, m1);
    func_0038D028(local_velocity, pvars + 0x100, m2);
    if (func_L24_00350980(moby, muzzle, *(s32 *)(pvars + 0x15C), angles[2], angles[1], *(f32 *)(pvars + 0x160), angles[2], angles[1], local_velocity[0], D_L24_001DD4B0) != 0) {
        *(s16 *)(pvars + 0x168) = (D_L24_001DD498 * 5 + 2) / 6;
    }
}
/* localdecomp:end func_L24_0034FA98 */

/* localdecomp:start func_L24_0034FBE8 */
#include "vu0.h"
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L24_00351448(void *, void *, void *, f32, f32, f32, s32, s32, f32);
__asm__(".extern D_L24_001DD4D8, 4");
__asm__(".extern D_L24_001DD4DC, 4");
__asm__(".extern D_L24_001DD4E0, 4");
__asm__(".extern D_L24_001DD4E4, 2");
extern f32 D_L24_001DD4D8;
extern f32 D_L24_001DD4DC;
extern f32 D_L24_001DD4E0;
extern s16 D_L24_001DD4E4;

/* Fires a lobbed shell from the vehicle's muzzle along its aim and starts the fire cooldown. */
void func_L24_0034FBE8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 muzzle[4];
    f32 velocity[4];
    f32 angles[4];
    f32 speed;

    *(vu0_q *)velocity = 0;
    qzero(angles);
    angles[2] = func_0038DAB8(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8));
    angles[1] = *(f32 *)(pvars + 0x148);
    speed = D_L24_001DD4D8 * 0.020000001f;
    func_00382760(velocity, speed, func_0038DAB8(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8)), -*(f32 *)(pvars + 0x148));
    vec_add_ab(velocity, velocity, pvars + 0x100);
    func_003C2F58(moby, 2, muzzle);
    if (func_L24_00351448(muzzle, moby, velocity, D_L24_001DD4DC, D_L24_001DD4E0, 2.0f, 2, 3, 2.0f) != 0) {
        *(s16 *)(pvars + 0x168) = (D_L24_001DD4E4 * 5 + 2) / 6;
    }
}
/* localdecomp:end func_L24_0034FBE8 */

/* localdecomp:start func_L24_0034FCF8 */
typedef int u128_t __attribute__((mode(TI)));
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);

/* Line collision test from a1 to a2 that carries damage: fills a damage record with a push along
   the moby's facing (or its velocity) and returns the result of coll_line. */
s32 func_L24_0034FCF8(u8 *moby, void *from, void *to, void *damage_type, s32 b0, s32 b1, s32 coll_flags, f32 damage, f32 push_scale) {
    f32 push[4];
    u8 record[0x30];

    if (*(u16 *)(moby + 0x34) & 0x100) {
        *(u128_t *)push = *(u128_t *)(moby + 0xC0);
    } else {
        push[0] = func_0038D098(*(f32 *)(moby + 0xF8));
        push[1] = func_0038D0B0(*(f32 *)(moby + 0xF8));
        push[2] = 0.0f;
    }
    func_0038CE20(push, push, push_scale);
    push[2] = 1.0f;
    push[3] = 5627.925f;
    func_L01_00446760(record, moby, (s32)damage_type, damage, push);
    record[0x18] = b0;
    record[0x19] = b1;
    *(u16 *)(record + 0x1A) = *(u16 *)(moby + 0xAA);
    return func_003D3CB0(from, to, coll_flags, moby, record);
}
/* localdecomp:end func_L24_0034FCF8 */

/* localdecomp:start func_L24_0034FE28 */
#include "vu0.h"
extern void func_003C2EC0(void *, s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_00446780(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_L24_0034FCF8(u8 *, void *, void *, void *, s32, s32, s32, f32, f32);
extern f32 func_0038CF38(void *, void *);
extern u8 *func_L01_00464EC8(void *, void *, f32, u8);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003C4C18(f32 *, f32);
extern f32 func_003824E0(f32, f32);
extern vu0_q D_L24_001E8F60;
extern u8 D_001D66B0;
__asm__(".extern D_001D66B0, 16");
__asm__(".extern D_L24_001DD4B4, 4");
__asm__(".extern D_L24_001DD4C4, 4");
__asm__(".extern D_L24_001DD4C8, 4");
__asm__(".extern D_L24_001DD4CC, 4");
extern f32 D_L24_001DD4B4;
extern f32 D_L24_001DD4C4;
extern s32 D_L24_001DD4C8;
extern f32 D_L24_001DD4CC;


/* Fires the vehicle's short-range stream, probably a flamethrower: damages along the nozzle
   direction, adds an impact effect where the line hits, and emits particles with extra damage
   balls along the way. */
void func_L24_0034FE28(void *moby_arg) {
    u8 *moby = (u8 *)moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 joint_matrix[16];
    f32 direction[4];
    f32 nozzle[4];
    f32 reach[4];
    f32 particle_velocity[4];
    f32 point[4];
    f32 step[4];
    f32 t[4];
    f32 length;
    f32 k;
    u8 *particle;
    u8 *impact;
    s32 i;
    vu0_q acc;

    func_003C2EC0(moby, 2, joint_matrix);
    *(vu0_q *)direction = *(vu0_q *)joint_matrix;
    func_003C2F58(moby, 2, nozzle);
    func_0038CF68(reach, direction, D_L24_001DD4CC);
    length = D_L24_001DD4CC;
    func_0038CF68(particle_velocity, direction, D_L24_001DD4C4 * 0.020000001f);
    vec_add_ba(particle_velocity, particle_velocity, pvars + 0x100);
    func_L01_00446780(moby, nozzle, 0.3f, 0x8110000, D_L24_001DD4B4, 1.0f, 9, 1, 0);
    vec_add_ab(point, reach, nozzle);
    func_L01_00446780(moby, point, 0.6f, 0x8110000, D_L24_001DD4B4, 1.0f, 9, 1, 0);
    if (((s32 (*)(u8 *, void *, void *, s32, s32, s32, s32, f32, f32))func_L24_0034FCF8)(moby, nozzle, point, 0x8110000, 9, 1, 0, D_L24_001DD4B4, 1.0f) != 0) {
        *(vu0_q *)reach = D_L24_001E8F60;
        length = func_0038CF38(nozzle, reach);
        impact = func_L01_00464EC8(reach, &D_001D66B0, 0.2f, 0);
        if (impact != 0) {
            *(f32 *)(impact + 0xC) *= 4.0f;
        }
    }
    func_0038CE20(step, particle_velocity, 1.0f / (f32)D_L24_001DD4C8);
    for (i = 0; i < D_L24_001DD4C8; i++) {
        func_003C4C18(nozzle, (f32)i * 0.02f);
        particle = func_L01_00464EC8(nozzle, particle_velocity, length, i);
        if (particle != 0) {
            *(s16 *)(particle + 0xA) = (s32)(length / (D_L24_001DD4C4 * 0.020000001f)) + 6;
            particle[0x3D] = particle[0xA];
        }
        {
            vu0_q tmp;
            __asm__("lqc2 %0, %1" : "=j"(tmp) : "m"(*(vu0_v4 *)step));
            __asm__("lqc2 %0, %1" : "=j"(acc) : "m"(*(vu0_v4 *)nozzle));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(acc) : "j"(acc), "j"(tmp));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)nozzle) : "j"(acc));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)t) : "j"(acc));
        }
        k = func_003824E0(0.1f, 0.9f);
        func_0038CE20(point, reach, k);
        {
            vu0_q tmp;
            __asm__("lqc2 %0, %1" : "=j"(acc) : "m"(*(vu0_v4 *)point));
            __asm__("lqc2 %0, %1" : "=j"(tmp) : "m"(*(vu0_v4 *)nozzle));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(acc) : "j"(acc), "j"(tmp));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)point) : "j"(acc));
        }
        {
            f32 size = 0.3f;
            size *= k + 1.0f;
            func_L01_00446780(moby, point, size, 0x8110000, D_L24_001DD4B4, 1.0f, 9, 1, 0);
        }
    }
}
/* localdecomp:end func_L24_0034FE28 */

/* localdecomp:start func_L24_00350190 */
#include "vu0.h"
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_004C7A18(f32, void *, void *, void *, void *, void *, s32, s32);
__asm__(".extern D_L24_001DD4D8, 4");
__asm__(".extern D_L24_001DD4DC, 4");
extern f32 D_L24_001DD4D8;
extern f32 D_L24_001DD4DC;

/* Predicts where a lobbed shell fired now would land, storing the point in the pvars for the
   marker and camera; pvars+0x1A4 says whether one was found. */
void func_L24_00350190(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 muzzle[4];
    f32 velocity[4];
    f32 angles[4];
    f32 speed;

    *(u128_t *)velocity = 0;
    qzero(angles);
    angles[2] = func_0038DAB8(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8));
    angles[1] = *(f32 *)(pvars + 0x148);
    speed = D_L24_001DD4D8 * 0.020000001f;
    func_00382760(velocity, speed, func_0038DAB8(*(f32 *)(pvars + 0x140), *(f32 *)(moby + 0xF8)), -*(f32 *)(pvars + 0x148));
    vec_add_ba(velocity, velocity, pvars + 0x100);
    func_003C2F58(moby, 2, muzzle);
    pvars[0x1A4] = func_L01_004C7A18(D_L24_001DD4DC * 0.00040000002f, muzzle, velocity, pvars + 0x170, pvars + 0x180, moby, 0, 0);
}
/* localdecomp:end func_L24_00350190 */

/* localdecomp:start func_L24_00350288 */
extern void func_L24_0034F828(u8 *);
extern void func_L24_0034FA98(u8 *);
extern void func_L24_0034FE28(void *);
extern void func_L24_0034FBE8(u8 *);
extern void func_L24_00350190(u8 *);
extern void func_L24_0034E6B0(void *);
extern void func_L01_00404A10(void *, void *);
extern u8 *D_001D52FC;

/* Weapon controls of the vehicle while it is ridden: circle or R1 fires a missile, cross or R2
   the flame stream, holding square or L2 aims a lobbed shell and releasing fires it. */
void func_L24_00350288(u8 *moby) {
    u8 *pvars;

    *(s32 *)(moby + 0x98) = 0;
    pvars = *(u8 **)(moby + 0x68);
    func_L24_0034F828(moby);
    if ((*(s32 *)(D_001D52FC + 0x1A0) & 0x28) != 0 && *(s16 *)(pvars + 0x168) == 0) {
        func_L24_0034FA98(moby);
    } else if ((*(s32 *)(D_001D52FC + 0x1A0) & 0x42) != 0 && *(s16 *)(pvars + 0x168) == 0) {
        func_L24_0034FE28(moby);
    } else if ((*(s32 *)(D_001D52FC + 0x1A8) & 0x81) != 0 && *(s16 *)(pvars + 0x168) == 0) {
        func_L24_0034FBE8(moby);
    } else if ((*(s32 *)(D_001D52FC + 0x1A0) & 0x81) != 0 && *(s16 *)(pvars + 0x168) == 0) {
        func_L24_00350190(moby);
        func_L01_00404A10(func_L24_0034E6B0, moby);
    } else if ((*(s32 *)(D_001D52FC + 0x1A4) & 4) == 0 || *(s16 *)(pvars + 0x168) != 0 || !(*(f32 *)(pvars + 0x148) < -0.6981317f)) {
        pvars[0x1A4] = 0;
    } else if (*(u8 **)(pvars + 0x1A0) != 0 && (*(u8 **)(pvars + 0x1A0))[0x20] != 0xFE && (*(u8 **)(pvars + 0x1A0))[0x20] != 0xFD) {
        pvars[0x1A4] = 0;
    }
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
}
/* localdecomp:end func_L24_00350288 */

/* localdecomp:start func_L24_003503F0 */
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_0044ABD0(void *, void *);
extern void func_003C4A40(void *, void *);
extern u8 D_L24_001E2200[];
extern f32 D_001A65CC[];

/* Damage handling of the vehicle: flashes and subtracts health for each new hit, and sets mode 6
   (destroyed) when health runs out. */
void func_L24_003503F0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *attacker;
    s32 attacker_class;

    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L24_001E2200, moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x1E;
        }
    }
    if (moby[0x95] != 0) {
        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x150);
        hit = (u8 *)func_L01_00447490(moby, 1, 0);
        if (hit != 0 && *(u8 **)(hit + 0x20) != 0) {
            attacker = *(u8 **)(hit + 0x20);
            attacker_class = *(s16 *)(attacker + 0xAA);
            if (attacker_class != 0x15D4 && attacker_class != 0) {
                if (attacker != *(u8 **)(pvars + 0x48) || *(s16 *)(pvars + 0x36) == 0) {
                    pvars[0x77] = 0xD2;
                    pvars[0x78] = 0xD2;
                    pvars[0x79] = 0xD2;
                    func_003C4A40(moby, pvars + 0x70);
                    *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) - *(f32 *)(hit + 0x2C);
                    D_001A65CC[0] = *(f32 *)(pvars + 0x30);
                    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
                        moby[0x95] = 6;
                    }
                    *(u8 **)(pvars + 0x48) = *(u8 **)(hit + 0x20);
                    *(s16 *)(pvars + 0x36) = 8;
                }
            }
        }
        moby[0xA8] = 0xFF;
    } else {
        *(f32 *)(pvars + 0x150) = *(f32 *)(moby + 0x18);
    }
    func_L01_0044ABD0(moby, pvars + 0x70);
}
/* localdecomp:end func_L24_003503F0 */

/* localdecomp:start func_L24_00350560 */
__asm__(".extern D_L24_001DD3D0, 4");
__asm__(".extern D_L24_001DD488, 4");
__asm__(".extern D_L24_001DD3E8, 4");
__asm__(".extern D_L24_001DD3EC, 4");
extern f32 D_L24_001DD3D0;
extern f32 D_L24_001DD488;
extern f32 D_L24_001DD3E8;
extern s32 D_L24_001DD3EC;
extern void func_L24_003503F0(u8 *);
extern void func_L24_0034EC40(void *);
extern s32 func_L01_0038B988(void *);
extern f32 func_L18_0044E098(void *, void *);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_L24_0034F040(u8 *);
extern s32 func_L24_0034E370(void);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L24_0034E6F8(void *, s32);
extern s32 func_L24_0034F1B8(void *);
extern void func_L24_00350288(u8 *);
extern void func_L24_0034EBF8(void *);
extern void func_L24_0034F080(u8 *);
extern void func_L24_0034F4E0(u8 *);
extern void func_L01_0044AF78(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);

/* Main update of the rideable hover vehicle. The mode in moby+0x95 goes through: initialize,
   grow to full size, wait for the hero to board with triangle, start the camera, drive and shoot
   until triangle, dismount, and blow up. */
void func_L24_00350560(u8 *moby) {
    u8 *pvars;
    u8 *hero;
    u8 *other;
    s32 ready;
    s32 prompt_shown;
    f32 scale;

    pvars = *(u8 **)(moby + 0x68);
    func_L24_003503F0(moby);
    switch (moby[0x95]) {
    case 0:
        func_L24_0034EC40(moby);
        break;
    case 1:
        ready = func_L01_0038B988(moby);
        scale = D_L24_001DD3D0;
        *(f32 *)(moby + 0x2C) += (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * scale - *(f32 *)(moby + 0x2C)) * 0.060000002f;
        if (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * scale * 0.98f < *(f32 *)(moby + 0x2C) && ready != 0) {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * scale;
            func_L01_004450F0(moby, 0, 2);
        }
        break;
    case 2:
        *(f32 *)(pvars + 0x154) -= D_L24_001DD488 * 1.2f;
        if (*(f32 *)(pvars + 0x154) < 0.0f) {
            *(f32 *)(pvars + 0x154) = 0.0f;
        }
        func_L01_0038B988(moby);
        hero = (u8 *)&D_001A4BE0;
        other = *(u8 **)(hero + 0x35C);
        if (other != 0 && *(s16 *)(other + 0xAA) == 0xF51) {
            break;
        }
        if (func_L18_0044E098(moby, *(u8 **)(hero + 0x25C0)) < D_L24_001DD3E8 && *(s32 *)(hero + 0x25C4) != 0x31) {
            prompt_shown = func_L01_00452560(0, 8, 0x855, 1, 0, 0, 0) != 0;
            if ((*(s32 *)(D_001D52FC + 0x1A4) & 0x10) && prompt_shown) {
                func_L01_005003D0(0x31, 0);
                func_L01_0050FB40(D_L24_001DD3EC, 0, 15.0f);
                func_L24_0034F040(moby);
                *(u8 **)(hero + 0x19E0) = moby;
                *(f32 *)(hero + 0x19EC) = *(f32 *)(pvars + 0x30);
                *(f32 *)(hero + 0x19F0) = *(s16 *)(pvars + 0x34);
                func_L24_0041CE48(0, (s32)func_L24_0034E370, 1);
                *(s32 *)(*(u8 **)(hero + 0x25C0) + 0x9C) = -1;
                func_L01_004450F0(moby, 0, 3);
            }
        }
        break;
    case 3:
        *(f32 *)(pvars + 0x154) = D_L24_001DD488 * 1.2f;
        func_L01_0038B988(moby);
        func_L24_0034F040(moby);
        func_L24_0034E6F8(moby, 1);
        func_L01_004450F0(moby, 0, 4);
        break;
    case 4:
        *(f32 *)(pvars + 0x154) += D_L24_001DD488 * 1.2f;
        if (1.0f < *(f32 *)(pvars + 0x154)) {
            *(f32 *)(pvars + 0x154) = 1.0f;
        }
        func_L24_0034F1B8(moby);
        func_L24_0034F040(moby);
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
            func_L01_004450F0(moby, 0, 5);
        } else {
            func_L24_00350288(moby);
        }
        break;
    case 5:
        *(f32 *)(pvars + 0x154) -= D_L24_001DD488 * 1.2f;
        if (*(f32 *)(pvars + 0x154) < 0.0f) {
            *(f32 *)(pvars + 0x154) = 0.0f;
        }
        func_L24_0034EBF8(moby);
        func_L24_0034F080(moby);
        func_L01_0038B988(moby);
        func_L01_004450F0(moby, 0, 2);
        break;
    case 6:
        func_L24_0034EBF8(moby);
        func_L01_0044AF78(moby, pvars + 0x100, 0, 2.0f, 4.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, -1, 1, 1, -1, 0, 0x1010001);
        func_L24_0034F080(moby);
        func_L01_0038B988(moby);
        func_003C2880(moby);
        return;
    }
    func_0038CB00(pvars + 0x166);
    func_0038CB00(pvars + 0x168);
    func_0038CB00(pvars + 0x16A);
    func_L24_0034F4E0(moby);
}
/* localdecomp:end func_L24_00350560 */

/* localdecomp:start func_L24_00350980 */
#include "vu0.h"
extern u8 *func_003C24B0(s32, s32);
extern u8 *func_00382348(void *);
extern void func_003C7C38(void *);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L01_0040E790(f32 *, f32 *, f32 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0044AF78(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern vu0_q D_L24_001E8F60;

/* Spawns a homing missile for the owner at the given position, aimed at the target with the
   given angles, speed and damage. If the line from the hero to the launch point is blocked it
   explodes at once and 0 is returned, else the moby. */
s32 func_L24_00350980(u8 *owner, void *position, s32 target, f32 start_yaw, f32 start_pitch, f32 target_height, f32 yaw, f32 pitch, f32 speed, f32 damage) {
    u8 *missile;
    u8 *pvars;
    u8 *record;
    f32 direction[4];
    f32 from[4];
    f32 velocity[4];

    missile = func_003C24B0(0x15DB, 0x80);
    if (missile != 0) {
        pvars = *(u8 **)(missile + 0x68);
        *(u8 *)(missile + 0x30) = 0xFF;
        *(s16 *)(missile + 0x32) = 0xFF;
        *(u8 *)(missile + 0x31) = 1;
        *(f32 *)(missile + 0xF8) = yaw;
        *(f32 *)(missile + 0xF4) = pitch;
        *(u8 *)(missile + 0x20) = 0;
        *(u8 **)(pvars + 0x10) = owner;
        *(vu0_q *)(missile + 0x10) = *(vu0_q *)position;
        *(f32 *)(pvars + 0x20) = speed;
        *(f32 *)(pvars + 0x38) = damage;
        *(s32 *)(pvars + 0x24) = 0;
        *(s32 *)(pvars + 0x28) = 0;
        *(s32 *)(pvars + 0x18) = target;
        *(f32 *)(missile + 0x2C) = *(f32 *)(*(u8 **)(missile + 0x24) + 0x24) * 0.25f;
        if (target != 0) {
            *(s32 *)(pvars + 0x34) = *(s16 *)((u8 *)target + 0xAA);
            record = func_00382348((void *)target);
            if (record != 0) {
                *(u16 *)(record + 0x1E) |= 0x80;
            }
            *(vu0_q *)pvars = *(vu0_q *)((u8 *)target + 0x10);
            *(f32 *)(pvars + 0x1C) = target_height;
            *(f32 *)(pvars + 8) = *(f32 *)(pvars + 8) + target_height;
        }
        *(f32 *)(pvars + 0x2C) = start_yaw;
        *(f32 *)(pvars + 0x30) = start_pitch;
        *(s32 *)(pvars + 0x14) = 0xD0;
        func_003C7C38(missile);
        func_003A52A0(1, 0, missile);
        *(vu0_q *)velocity = 0;
        velocity[2] = 0.16000001f;
        *(vu0_q *)from = *(vu0_q *)(D_001A4BE0.moby + 0x10);
        from[2] = ((f32 *)position)[2];
        if (func_003D3CB0(from, position, 0, *(void **)(pvars + 0x10), 0) != 0) {
            *(u8 *)(missile + 0xBC) = 2;
            *(vu0_q *)(missile + 0x10) = D_L24_001E8F60;
            func_00382760(direction, *(f32 *)(pvars + 0x20), *(f32 *)(missile + 0xF8), -*(f32 *)(missile + 0xF4));
            func_L01_0040E790(velocity, direction, (f32 *)((u8 *)&D_L24_001E8F60 + 0x20));
            func_0038CF68(velocity, velocity, 0.040000003f);
            func_L01_0044AF78(missile, velocity, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0, 0x1010001);

            func_003C2880(missile);
            return 0;
        }
    }
    return (s32)missile;
}
/* localdecomp:end func_L24_00350980 */

/* localdecomp:start func_L24_00350C30 */
#include "vu0.h"
extern u8 *func_00382348(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_L18_00457C10(f32, f32, f32 *, f32, f32, f32);
extern f32 func_L01_0040E4C0(void *);
extern void func_0038CE20(f32 *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_0038CFB8(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_L01_0040E790(f32 *, f32 *, f32 *);
extern void func_L01_0044AF78(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern s32 func_0038CAD0(void *);
extern u8 D_L24_001E8F40[];

typedef struct {
    f32 push[4];
    void *attacker;
    s32 flags;
    u8 x18;
    u8 x19;
    u16 x1A;
    f32 damage;
    s32 x20;
    u8 p24[0x30 - 0x24];
} S_350C30;

/* Update of the homing missile: speeds up, steers toward where the target will be, leaves a
   smoke trail, and explodes when its path hits something or its lifetime ends. */
void func_L24_00350C30(u8 *moby) {
    u8 *pvars;
    u8 *target;
    u8 *record;
    u8 *hit;
    u8 *hit_moby;
    f32 *previous;
    f32 a_coef;
    f32 b_coef;
    f32 length_sq;
    f32 root;
    f32 r1;
    f32 r2;
    f32 time;
    s32 life;
    f32 v20[4];
    f32 rebound[4];
    f32 v40[4];
    f32 velocity[4];

    if (moby == 0) return;
    pvars = *(u8 **)(moby + 0x68);
    if (pvars == 0) return;
    *(vu0_q *)rebound = 0;
    rebound[2] = 0.16000001f;
    *(f32 *)(moby + 0x2C) += (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) - *(f32 *)(moby + 0x2C)) * 0.060000002f;
    *(f32 *)(pvars + 0x20) += (1.2f - *(f32 *)(pvars + 0x20)) * 0.120000005f * 1.44f;
    if (*(u8 **)(pvars + 0x18) != 0) {
        record = func_00382348(*(u8 **)(pvars + 0x18));
        if (record != 0) {
            if (*(f32 *)record <= 0.0f) {
                *(u8 **)(pvars + 0x18) = 0;
            }
        } else if (4.0f < func_0038CF38(*(u8 **)(pvars + 0x18) + 0x10, pvars)) {
            *(u8 **)(pvars + 0x18) = 0;
        }
    }
    if (*(s32 *)(pvars + 0x14) < 0xCC) {
        target = *(u8 **)(pvars + 0x18);
        if (target == 0 || *(s16 *)(target + 0xAA) != *(s32 *)(pvars + 0x34) || target[0x20] == 0xFE || target[0x20] == 0xFD) {
            *(u8 **)(pvars + 0x18) = 0;
            *(f32 *)(moby + 0xF8) = func_L18_00457C10(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x2C), (f32 *)(pvars + 0x24), 0.037699115f, 0.0f, 0.0f);
            *(f32 *)(moby + 0xF4) = func_L18_00457C10(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x30), (f32 *)(pvars + 0x28), 0.037699115f, 0.0f, 0.0f);
        } else {
            f32 v60[4];
            f32 v70[4];
            f32 v80[4];
            f32 v90[4];
            vu0_q p;
            vu0_q a2;

            __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*(vu0_v4 *)(moby + 0x10)));
            *(vu0_q *)v80 = *(vu0_q *)(target + 0x10);
            v80[2] += *(f32 *)(pvars + 0x1C);
            vec_sub_ab(v70, v80, pvars);
            __asm__("lqc2 %0, %1" : "=j"(a2) : "m"(*(vu0_v4 *)v80));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(a2) : "j"(a2), "j"(p));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)v60) : "j"(a2));
            *(vu0_q *)pvars = *(vu0_q *)v80;
            length_sq = func_L01_0040E4C0(v70);
            b_coef = (v70[0] * v60[0] + v70[1] * v60[1] + v70[2] * v60[2]) * -2.0f;
            a_coef = *(f32 *)(pvars + 0x20) * *(f32 *)(pvars + 0x20) - length_sq;
            length_sq = func_L01_0040E4C0(v60);
            root = sqrt_asm(b_coef * b_coef - a_coef * 4.0f * -length_sq);
            r1 = (-b_coef + root) / (a_coef + a_coef);
            r2 = (-b_coef - root) / (a_coef + a_coef);
            if (0.0f < r1 && 0.0f < r2) {
                time = (r2 < r1) ? r1 : r2;
            } else if (0.0f < r1) {
                time = r1;
            } else if (0.0f < r2) {
                time = r2;
            } else {
                time = -1.0f;
            }
            if (0.0f < time) {
                func_0038CE20(v90, v70, time);
                vec_add_ab(v90, v90, v60);
                *(f32 *)(moby + 0xF8) = func_L18_00457C10(*(f32 *)(moby + 0xF8), func_0038D160(v90[0], v90[1]), (f32 *)(pvars + 0x24), 0.037699115f, 0.0f, 0.0f);
                *(f32 *)(moby + 0xF4) = func_L18_00457C10(*(f32 *)(moby + 0xF4), -func_0038D160(func_0038CED8(v90), v90[2]), (f32 *)(pvars + 0x28), 0.037699115f, 0.0f, 0.0f);
            }
        }
    } else {
        if (*(u8 **)(pvars + 0x18) != 0) {
            *(vu0_q *)pvars = *(vu0_q *)(*(u8 **)(pvars + 0x18) + 0x10);
        }
    }
    func_00382760(velocity, *(f32 *)(pvars + 0x20), *(f32 *)(moby + 0xF8), -*(f32 *)(moby + 0xF4));
    {
    {
        f32 v60[4];
        f32 v70[4];

        *(vu0_q *)v70 = 0;
        v70[0] = func_003824E0(-1.0f, 1.0f);
        v70[1] = func_003824E0(-1.0f, 1.0f);
        v70[2] = func_003824E0(-1.0f, 1.0f);
        *(vu0_q *)v60 = *(vu0_q *)v70;
        func_0038CF68(v60, v60, func_003824E0(0.1f, 0.2f) * 0.020000001f);
        func_0038CF68(v40, velocity, -func_003824E0(0.002f, 0.020000001f));
        vec_add_ba(v60, v60, v40);
        func_0038CF68(v40, velocity, func_003824E0(0.0f, 1.0f) * *(f32 *)(pvars + 0x20));
        vec_add_ba(v40, v40, moby + 0x10);
        life = (func_00382498(0x1C, 0x28) * 5 + 2) / 6;
        func_L01_004637C8(v40, v60, 0x6F00AFFF, 0x100000FF, life, 0x28, func_00382498(0x28, 0x46), 1);
    }
    }
    previous = v20;
    *(vu0_q *)previous = *(vu0_q *)(moby + 0x10);
    vec_add_ab(moby + 0x10, moby + 0x10, velocity);
    if (*(f32 *)(moby + 0x10) < 0.0f || *(f32 *)(moby + 0x14) < 0.0f || *(f32 *)(moby + 0x18) < 0.0f) {
        func_003C2880(moby);
        return;
    }
    {
        S_350C30 q;

        q.attacker = moby;
        q.flags = 0x01030000;
        q.damage = *(f32 *)(pvars + 0x38);
        q.x20 = 1;
        *(vu0_q *)q.push = *(vu0_q *)velocity;
        func_0038CFB8(q.push, q.push, 1.0f);
        q.push[2] = 1.0f;
        q.push[3] = 5627.925f;
        q.x18 = 3;
        q.x19 = 3;
        q.x1A = *(u16 *)(moby + 0xAA);
        if (func_003D3CB0(previous, moby + 0x10, 0, *(void **)(pvars + 0x10), &q) != 0) {
            hit = D_L24_001E8F40;
            hit_moby = *(u8 **)(hit + 0x18);
            if (hit_moby != 0) {
                if (hit_moby == D_001A4BE0.moby) return;
                if (hit_moby == *(u8 **)(pvars + 0x10)) return;
                if (*(s16 *)(hit_moby + 0xAA) == 0x15DB) return;
                if (*(s16 *)(hit_moby + 0xAA) == 0) return;
                moby[0xBC] = 2;
                *(vu0_q *)(moby + 0x10) = *(vu0_q *)(hit + 0x20);
                func_L01_0040E790(rebound, velocity, (f32 *)(hit + 0x40));
                func_0038CF68(rebound, rebound, 0.040000003f);
                func_L01_0044AF78(moby, rebound, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0, 0x1010001);
                func_003C2880(moby);
            } else {
                if (*(s32 *)(hit + 0x1C) <= 0) return;
                moby[0xBC] = 1;
                *(vu0_q *)(moby + 0x10) = *(vu0_q *)(hit + 0x20);
                func_L01_0040E790(rebound, velocity, (f32 *)(hit + 0x40));
                func_0038CF68(rebound, rebound, 0.040000003f);
                func_L01_0044AF78(moby, rebound, 0, 0.0f, *(f32 *)(pvars + 0x38), 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0, 0x1010001);
                func_003C2880(moby);
            }
        } else if (func_0038CAD0(pvars + 0x14) != 0 || 300.0f < func_0038CF38(moby + 0x10, D_001A4BE0.moby + 0x10)) {
            func_003C2880(moby);
        }
    }
}
/* localdecomp:end func_L24_00350C30 */

/* localdecomp:start func_L24_00351448 */
extern u8 *func_003C24B0(s32, s32);
extern void func_003C7C38(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_003A52A0(s32, s32, void *);

/* Spawns a lobbed shell with the given position, owner, velocity, gravity, damage, push, two
   damage record bytes and scale. Returns the moby, or 0. */
s32 func_L24_00351448(void *position, void *owner, void *velocity, f32 gravity, f32 damage, f32 push, s32 damage_b18, s32 damage_b19, f32 scale) {
    u8 *shell = func_003C24B0(0x15E2, 0x80);
    u8 *pvars;
    f32 *v = (f32 *)velocity;

    if (shell != 0) {
        shell[0x30] = 0xFF;
        *(s16 *)(shell + 0x32) = 0xFF;
        shell[0x31] = 1;
        shell[0x20] = 0;
        pvars = *(u8 **)(shell + 0x68);
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(u128_t *)(shell + 0x10) = *(u128_t *)position;
        *(f32 *)(shell + 0xF8) = func_0038D160(v[0], v[1]);
        *(f32 *)(shell + 0xF4) = -func_0038D160(func_0038CED8(v), v[2]);
        *(s32 *)(shell + 0xF0) = 0;
        *(void **)(pvars + 0x10) = owner;
        *(f32 *)(pvars + 0x20) = damage;
        *(s32 *)(pvars + 0x28) = damage_b18;
        *(s32 *)(pvars + 0x2C) = damage_b19;
        *(f32 *)(pvars + 0x24) = push;
        *(f32 *)(pvars + 0x18) = gravity * 0.00040000002f;
        *(f32 *)(shell + 0x2C) = *(f32 *)(*(u8 **)(shell + 0x24) + 0x24) * scale;
        *(f32 *)(pvars + 0x14) = scale;
        shell[0x20] = 0;
        func_003A52A0(0, 0, shell);
        func_003C7C38(shell);
    }
    return (s32)shell;
}
/* localdecomp:end func_L24_00351448 */

/* localdecomp:start func_L24_003515A8 */
#include "vu0.h"
typedef struct { vu0_v4 v; void *obj; s32 f14; u8 b18; u8 b19; u16 id; f32 f1C; s32 f20; } Q_3515A8;
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern u8 *func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L01_00451388(void *, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_0044AF78(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern void func_003C2880(void *);

/* Update of the lobbed shell: flies under gravity with a smoke trail and explodes with area
   damage when it hits something; it is removed if it leaves the level bounds. */
void func_L24_003515A8(u8 *moby) {
    vu0_v4 p20;
    vu0_v4 previous;
    u8 *position = moby + 0x10;
    u8 *pvars;
    f32 size;
    vu0_v4 work;
    vu0_v4 smoke_velocity;
    vu0_v4 r60;

    previous = p20 = *(vu0_v4 *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        {
            s32 n;

            *(vu0_q *)&r60 = 0;
            r60.x = func_003824E0(-1.0f, 1.0f);
            r60.y = func_003824E0(-1.0f, 1.0f);
            r60.z = func_003824E0(-1.0f, 1.0f);
            smoke_velocity = r60;
            func_0038CF68(&smoke_velocity, &smoke_velocity, func_003824E0(0.1f, 0.2f) * 0.020000001f);
            func_0038CF68(&work, pvars, -func_003824E0(0.002f, 0.020000001f));
            vec_add_ba(&smoke_velocity, &smoke_velocity, &work);
            func_0038CE20((f32 *)&work, pvars, func_003824E0(0.0f, 1.0f));
            vec_add_ab(&work, &work, position);
            n = (func_00382498(0x1C, 0x28) * 5 + 2) / 6;
            func_L01_004637C8(&work, &smoke_velocity, 0x6F00AFFF, 0x100000FF, n, 0x28, func_00382498(0x28, 0x46), 1);
        }
        vec_add_ba(position, position, pvars);
        *(f32 *)(moby + 0xF8) = func_0038D160(*(f32 *)(pvars + 0), *(f32 *)(pvars + 4));
        *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(pvars), *(f32 *)(pvars + 8));
        func_L01_00451388(moby, pvars, pvars, *(f32 *)(pvars + 0x18));
        {
            ((Q_3515A8 *)&work)->obj = moby;
            ((Q_3515A8 *)&work)->f14 = 0x10001;
            ((Q_3515A8 *)&work)->f1C = *(f32 *)(pvars + 0x20);
            ((Q_3515A8 *)&work)->f20 = 1;
            ((Q_3515A8 *)&work)->v = *(vu0_v4 *)pvars;
            func_0038CF68(&((Q_3515A8 *)&work)->v, &((Q_3515A8 *)&work)->v, *(f32 *)(pvars + 0x24));
            ((Q_3515A8 *)&work)->v.w = 5627.925f;
            ((Q_3515A8 *)&work)->b18 = pvars[0x28];
            ((Q_3515A8 *)&work)->b19 = pvars[0x2C];
            ((Q_3515A8 *)&work)->id = *(u16 *)(moby + 0xAA);
            if (func_003D3CB0(&previous, position, 0, *(void **)(pvars + 0x10), (Q_3515A8 *)&work) != 0
                || func_L01_003FB640(position, 0, *(u8 **)(pvars + 0x10), 0.2f) != 0) {
                func_003A52A0(0, 0, moby);
                size = *(f32 *)(pvars + 0x14);
                func_L01_0044AF78(moby, pvars, 0, 0.0f, 0.0f, (s32)(size * 5.0f), (s32)(size * 4.0f), (s32)(size * 10.0f),
                                  size * 4.0f, size + size, 9.0f, *(f32 *)(pvars + 0x14), size * 15.0f, -1, 1, 1, -1, 0, 0x1010001);
                func_003D4D00(position, 0x10, *(void **)(pvars + 0x10), (Q_3515A8 *)&work, *(f32 *)(pvars + 0x14) * 4.0f);
                func_003C2880(moby);
                return;
            }
        }
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10)
        || *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14)
        || *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L24_003515A8 */
