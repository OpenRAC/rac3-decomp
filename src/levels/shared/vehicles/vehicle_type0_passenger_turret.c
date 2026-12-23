#include "common.h"

/* declared by functions of L39_00530DE0.c, which this file was cut from */
typedef int Q_00530798 __attribute__((mode(TI)));

/* localdecomp:start func_L39_00530E18 */
#include "vu0.h"

extern void func_L39_00530DE0(int, Q_00530798 *);
extern void func_L39_00570200(s32, void *, void *, s32, s32, s32);
extern void func_L01_00412E70(void *, void *, f32, f32, u8 *);
extern f32 func_0038CEA8(void *);
extern void func_L39_00648258();
extern void func_L39_00595C18(void *, void *, void *, void *, void *, s32, f32);
extern void func_L39_00596E58(void *, s32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038D750(void *, s32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L39_005BE878(s32, void *, s32);
extern void func_L01_003F6F20(s32, void *, u32, void *, s32, f32, f32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_0038DBD8(f32, u32, u32);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_L07_003CAE10(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void func_L39_005F33E0(s32, s32, void *);
extern int func_L01_003F1F20(unsigned int, int);
extern s32 func_L39_0066E010(void *, s32, void *, s32, void *);
extern s32 func_0038CB00(void *);
extern void func_L01_003EB5E0(s32, s32);
extern f32 func_L01_00448728(s32, f32, s32, f32, f32, f32, s32);

typedef struct {
    u8 pad[0xA4];
    u8 fA4[4];
} G_00530E18;
extern G_00530E18 D_001A5810;
__asm__(".extern D_L39_00242930, 16");
extern s32 D_L39_00242930;
__asm__(".extern D_L39_0024AC34, 4");
extern f32 D_L39_0024AC34;
__asm__(".extern D_L39_0024AC38, 4");
extern f32 D_L39_0024AC38;
__asm__(".extern D_L39_0024AC3C, 4");
extern f32 D_L39_0024AC3C;
extern vu0_q D_L39_0024AC40 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AC40, 8");
__asm__(".extern D_L39_0024AC50, 4");
extern f32 D_L39_0024AC50;
__asm__(".extern D_L39_0024ABDC, 4");
extern f32 D_L39_0024ABDC;
__asm__(".extern D_L39_0024AB38, 4");
extern s32 D_L39_0024AB38;

/* The passenger's turret: while a local passenger is aboard it sets up and aims the turret
   camera from the pad, marks the target and fires alternately from two muzzle joints every 8
   frames; without one it eases the turret back to rest. */
void func_L39_00530E18(u8 *moby) {
    vu0_v4 muzzle;
    vu0_v4 shot_velocity;
    Q_00530798 seat_pos;
    vu0_q target_point;
    vu0_q lead;
    s32 colors;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *vehicle = *(u8 **)(pvars + 0x6D0);
    u8 *passenger = *(u8 **)(vehicle + 0x2DC);
    f32 lock_blend;
    f32 fov;
    f32 scale;
    f32 pitch;
    f32 yaw;
    void *vehicle_moby;
    f32 marker_alpha;
    f32 r;
    f32 target_distance;
    s32 marker_color;

    if (passenger[0x1A14] != 0 && *(f32 *)(vehicle + 0x308) > 0.0f && moby[0xBC] != 10 && moby[0xBC] != 11 &&
        moby[0xBC] != 7 && moby[0xBC] != 8) {
        if (*(s32 *)(pvars + 0x72C) == -1 || *(s32 *)(pvars + 0x72C) == 99) {
            if (*(f32 *)(pvars + 0x724) == -999.0f) {
                *(f32 *)(pvars + 0x724) = *(f32 *)(moby + 0xF8);
            }
            *(f32 *)(vehicle + 0x220) = 0.0f;
            *(f32 *)(vehicle + 0x224) = *(f32 *)(pvars + 0x728);
            *(f32 *)(vehicle + 0x228) = *(f32 *)(pvars + 0x724);
            *(vu0_q *)(vehicle + 0x210) = *(vu0_q *)(vehicle + 0x220);
            *(s32 *)(pvars + 0x72C) = passenger[0x24C9];
            func_L39_00570200(passenger[0x24C9], *(u8 **)(passenger + 0x2530), *(u8 **)(passenger + 0x2530) + 0x10, 3, 60, 0);
            *(s32 *)(pvars + 0x730) = 0;
            func_L39_00530DE0((int)moby, &seat_pos);
            func_L01_00412E70(pvars + 0x70, &seat_pos, *(f32 *)(moby + 0xF8), 0.0f, moby);
            *(s16 *)(pvars + 0x150) = 1;
            if (D_001A5810.fA4[*(s32 *)(passenger + 0x2544)] != 2) {
                *(s16 *)(pvars + 0x150) = 9;
            }
            pitch = D_L39_0024AC38 * 0.017453292f;
            yaw = D_L39_0024AC34 * 0.017453292f;
            *(f32 *)(pvars + 0x190) = 75.0f;
            *(f32 *)(pvars + 0x124) = pitch;
            *(f32 *)(pvars + 0x128) = yaw;
            fov = func_0038CEA8(&D_L39_0024AC40);
            scale = D_L39_0024AC50;
            *(f32 *)(pvars + 0x194) = fov;
            *(f32 *)(pvars + 0xD8) *= scale;
            *(f32 *)(pvars + 0xB8) *= scale;
            *(f32 *)(pvars + 0xBC) *= scale;
            *(s16 *)(pvars + 0x152) = *(u16 *)(passenger + 0x1282);
            *(void **)(pvars + 0x154) = func_L39_00648258;
            *(s32 *)(pvars + 0x19C) = passenger[0x24C9];
            *(s32 *)(pvars + 0x1A8) = *(s32 *)(passenger + 0x2544);
            *(u8 **)(pvars + 0x1A0) = passenger;
            *(vu0_q *)(pvars + 0x130) = D_L39_0024AC40;
            *(vu0_q *)(pvars + 0x140) = *(vu0_q *)&D_L39_00242930;
            *(f32 *)(pvars + 0x144) = D_L39_0024AC3C * 0.017453292f;
            return;
        }
        func_L39_00530DE0((int)moby, &seat_pos);
        func_L39_00595C18(pvars + 0x70, *(void **)(passenger + 0x2534), &seat_pos, pvars + 0x620, &seat_pos,
                          D_001A5810.fA4[*(s32 *)(passenger + 0x2544)] == 2 ? 2 : -1, 1.0f);
        lock_blend = 0.0f;
        func_L39_00596E58(pvars + 0x70, *(s32 *)(pvars + 0x72C));
        *(f32 *)(pvars + 0x724) = *(f32 *)(pvars + 0xB0);
        *(f32 *)(pvars + 0x728) = *(f32 *)(pvars + 0xD0);
        r = func_0038DB00(*(f32 *)(pvars + 0x724), *(f32 *)(moby + 0xF8));
        func_0038D750(pvars + 0x570, 2, r);
        func_0038D750(pvars + 0x5B0, 1, *(f32 *)(pvars + 0x728));
        *(vu0_q *)(pvars + 0x5F0) = *(vu0_q *)(pvars + 0x5B0);
        func_003C2F58(moby, vehicle[0x2FF] ? 0x12 : 0x11, &muzzle);
        if (*(f32 *)(pvars + 0x120) >= 0.85f) {
            lock_blend = (*(f32 *)(pvars + 0x120) - 0.85f) / (1.0f - 0.85f);
        }
        if (lock_blend != 0.0f) {
            func_L39_005BE878(*(s32 *)(pvars + 0xFC), &target_point, 0);
            if (passenger[0x1A14] != 0) {
                func_L01_003F6F20(passenger[0x24C9], moby, 0x800F0FFF, 0, 0x21, 0.7f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            marker_color = func_0038DBD8(lock_blend, 0xFF0FFFFF, 0xFF0F0FFF);
            target_distance = func_0038CF00(&muzzle, &target_point);
            marker_alpha = fabs_asm(0.9f - target_distance * 0.65f / 150.0f);
            vehicle_moby = *(void **)(vehicle + 0x2D0);
            if (passenger[0x1A14] != 0) {
                func_L01_003F6F20(passenger[0x24C9], vehicle_moby, marker_color, &target_point, 0x26, marker_alpha, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            func_0038CE20(&lead, pvars + 0x110, target_distance / 1.8000001f * lock_blend);
            vec_add_ba(&target_point, &target_point, &lead);
            vec_sub_ab(&shot_velocity, &target_point, &muzzle);
        } else {
            if (passenger[0x1A14] != 0) {
                func_L01_003F6F20(passenger[0x24C9], moby, 0x800FFF0F, 0, 0x21, 0.7f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
            vec_sub_ab(&shot_velocity, pvars + 0x180, &muzzle);
        }
        if (func_0038CE68(&shot_velocity, pvars + 0x70) > 0.0f) {
            func_0038CF68(&shot_velocity, &shot_velocity, 1.8000001f);
        } else {
            func_0038CF68(&shot_velocity, pvars + 0x70, 1.8000001f);
        }
        if (*(s16 *)(passenger + 0x320) == 0 && (*(s32 *)(*(u8 **)(passenger + 0x2534) + 0x1A0) & 0x28) &&
            *(s16 *)(pvars + 0x716) <= 0) {
            u8 *bolt;
            s32 controller;
            controller = *(s32 *)(passenger + 0x2544);
            colors = 0x80000000;
            bolt = func_L07_003CAE10(&muzzle, &shot_velocity, moby, 1, &colors, controller, 0xFFFFFFFF, 4.0f, D_L39_0024ABDC);
            func_L39_005F33E0(3, 0, moby);
            func_L01_003F1F20(D_L39_0024AB38, *(s32 *)(passenger + 0x2534));
            if (bolt != 0) {
                s32 r = func_L39_0066E010(passenger, 7, bolt, *(s32 *)(pvars + 0xFC), &shot_velocity);
                *(s32 *)(*(u8 **)(bolt + 0x68) + 0x44) = r;
                *(s32 *)(*(u8 **)(bolt + 0x68) + 0x24) = 50;
                *(f32 *)(*(u8 **)(bolt + 0x68) + 0x28) = 0.016666668f;
                vehicle[0x2FF] ^= 1;
                *(s16 *)(pvars + 0x716) = 8;
            }
        }
        func_0038CB00(pvars + 0x716);
        *(f32 *)(vehicle + 0x214) = *(f32 *)(pvars + 0x728);
        *(f32 *)(vehicle + 0x218) = *(f32 *)(pvars + 0x724);
        return;
    }
    if (*(s32 *)(pvars + 0x72C) == -1) {
        if (*(f32 *)(pvars + 0x724) == -999.0f) {
            *(f32 *)(pvars + 0x724) = *(f32 *)(moby + 0xF8);
        }
        *(f32 *)(vehicle + 0x220) = 0.0f;
        *(f32 *)(vehicle + 0x224) = *(f32 *)(pvars + 0x728);
        *(f32 *)(vehicle + 0x228) = *(f32 *)(pvars + 0x724);
        *(s32 *)(pvars + 0x72C) = 99;
        *(s32 *)(pvars + 0x730) = 0;
        return;
    }
    if (*(s32 *)(pvars + 0x72C) != 99 && moby[0xBC] == 9) {
        func_L39_00530DE0((int)moby, &seat_pos);
        *(s32 *)(*(u8 **)(passenger + 0x2534) + 0x108) = 0;
        *(s32 *)(*(u8 **)(passenger + 0x2534) + 0x10C) = 0;
        *(s32 *)(*(u8 **)(passenger + 0x2534) + 0x100) = 0;
        *(s32 *)(*(u8 **)(passenger + 0x2534) + 0x104) = 0;
        func_L39_00595C18(pvars + 0x70, *(void **)(passenger + 0x2534), &seat_pos, pvars + 0x620, &seat_pos, -1, 1.0f);
        func_L39_00596E58(pvars + 0x70, *(s32 *)(pvars + 0x72C));
    }
    if (moby[0xBC] == 11 && *(s32 *)(pvars + 0x72C) != 99) {
        func_L01_003EB5E0(*(s32 *)(pvars + 0x72C), 0);
    }
    func_L01_00448728((s32)(pvars + 0x724), *(f32 *)(vehicle + 0x228), (s32)(pvars + 0x740), 0.020943953f,
                      0.0034906587f, 0.10471976f, 0);
    func_L01_00448728((s32)(pvars + 0x728), *(f32 *)(vehicle + 0x224), (s32)(pvars + 0x744), 0.020943953f,
                      0.0034906587f, 0.06981318f, 0);
    r = func_0038DB00(*(f32 *)(pvars + 0x724), *(f32 *)(moby + 0xF8));
    func_0038D750(pvars + 0x570, 2, r);
    func_0038D750(pvars + 0x5B0, 1, *(f32 *)(pvars + 0x728));
    *(vu0_q *)(pvars + 0x5F0) = *(vu0_q *)(pvars + 0x5B0);
}
/* localdecomp:end func_L39_00530E18 */
