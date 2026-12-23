#include "common.h"

typedef void (*fn_3C5D58)(u8 *);

typedef struct HrugisEffectCamera {
    char pad00[0x140];
    float position[4];
} HrugisEffectCamera;

typedef struct {
    f32 m[16];
} M_003CA6A8;
typedef struct {
    u8 pad0[0x1F0];
    M_003CA6A8 j[19];
    f32 a[4];
    f32 c[4];
} S_003CA6A8;

typedef struct {
    u8 p0[0x10];
    u8 f10[0x10];
    f32 f20;
    f32 f24;
    f32 f28;
    u8 p2C[0x14];
} M_003CA7E8;
typedef struct {
    u8 pad[0x1E0];
    M_003CA7E8 m[4];
    u8 pad2[0x3D0];
    f32 a[4];
    f32 b[4];
} S_003CA7E8;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C7568;

typedef int u128_t_003C7DF8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C7DF8;
typedef struct { u8 pad00[0x8C]; u8 *f8C; } S_003C7DF8;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003CA998;
typedef struct {
    u8 pad0[0xC0];
    V_003CA998 f270;
    u8 pad280[0x110 - 0xD0];
    s32 f2E8;
    u8 pad2EC[0x138 - 0x114];
    f32 f310;
} G_003CA998;
typedef struct {
    u8 pad0[0x2B0];
    u8 f2B0[0x100];
    u8 f3B0[0x6D0 - 0x3B0];
    G_003CA998 *f6D0;
    u8 pad6D4[0x6F0 - 0x6D4];
    f32 f6F0;
    f32 f6F4;
    u8 pad6F8[0x74C - 0x6F8];
    f32 f74C;
    f32 f750;
} P_003CA998;
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x20 - 0x1C];
    u8 f20;
    u8 pad21[0x68 - 0x21];
    P_003CA998 *f68;
    u8 pad6C[0xBC - 0x6C];
    u8 fBC;
    u8 padBD[3];
    V_003CA998 fC0;
    V_003CA998 fD0;
    V_003CA998 fE0;
    f32 fF0;
    f32 fF4;
} M_003CA998;

typedef struct {u8 a[0x19E0];int f19E0;short f19E4;u8 b[0x25C0-0x19E6];u8 *f25C0;int f25C4;u8 c[0x280C-0x25C8];int f280C;} Hero;
typedef struct {int a,b,c;} Other;

typedef int Q_003C5F38 __attribute__((mode(TI)));

/* localdecomp:start func_L09_003C5E78 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003C5E78;

extern u8 *D_L09_001E009C;
extern V_003C5E78 D_L09_001DE9E0 __attribute__((section(".sdata")));
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, int, int);
extern int func_00382498(int, int);
extern f32 func_L01_004395E0(void *);

/* Drives the gunner who rides the hover vehicle: keeps him seated on the vehicle's joint 14
   frame and picks his animation from what the vehicle is doing (turning, braking, airborne, a
   kill, idle fidgets). */
void func_L09_003C5E78(u8 *vehicle) {
    V_003C5E78 joints[4];
    f32 matrix[12] __attribute__((aligned(16)));
    V_003C5E78 seat_offset;
    u8 *pvars = *(u8 **)(vehicle + 0x68);
    u8 *gunner;
    s32 busy;

    if (*(s32 *)(pvars + 0x758) == -1) return;
    gunner = D_L09_001E009C + (*(s32 *)(pvars + 0x758) << 8);
    if (*(f32 *)(pvars + 0x30) <= 0.0f && vehicle[0xBC] != 9) {
        *(s32 *)(gunner + 0x98) = 0;
        *(u16 *)(gunner + 0x34) = (*(u16 *)(gunner + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(gunner, 1);
    }
    func_003C2EC0(vehicle, 14, joints);
    func_0038D810(pvars + 0x570, matrix);
    func_0038D5F0(gunner + 0xC0, vehicle + 0xC0, matrix);
    func_0038D000(&seat_offset, &D_L09_001DE9E0, gunner + 0xC0);
    vec_add_ab(gunner + 0x10, &joints[3], &seat_offset);
    busy = (gunner[0x20] == 7 || gunner[0x20] == 8);
    if (gunner[0x20] != 6 && *(u16 *)(gunner + 0x96) > 17 && *(s16 *)(pvars + 0x78E) >= 2) {
        if (*(s16 *)(pvars + 0x78E) >= 4) {
            func_003C3A10(gunner, 8, 0, 2);
            func_L01_004450F0(gunner, 8, -1);
        } else {
            func_003C3A10(gunner, 7, 0, 2);
            func_L01_004450F0(gunner, 7, -1);
        }
        *(s16 *)(pvars + 0x78E) = 0;
        busy = 1;
    }
    if (!busy && pvars[0x7AE] && gunner[0x20] != 6) {
        func_003C3A10(gunner, 6, 0, 2);
        func_L01_004450F0(gunner, 6, -1);
    }
    if (!busy && pvars[0x7AF] && *(f32 *)(*(u8 **)(pvars + 0x6D0) + 0x138) > 0.0400000028f &&
        (*(unsigned long *)(pvars + 0x7A8) & 0xF00000000000000UL)) {
        func_003C3A10(gunner, 3, 0, 2);
        busy = 1;
        func_L01_004450F0(gunner, 3, -1);
    }
    if (!busy && *(f32 *)(*(u8 **)(pvars + 0x6D0) + 0xD8) > 0.0244346112f) {
        func_003C3A10(gunner, 4, 0, 5);
        busy = 1;
        func_L01_004450F0(gunner, 4, -1);
    }
    if (!busy && *(f32 *)(*(u8 **)(pvars + 0x6D0) + 0xD8) < -0.0244346112f) {
        func_003C3A10(gunner, 5, 0, 5);
        busy = 1;
        func_L01_004450F0(gunner, 5, -1);
    }
    if (!busy && gunner[0x20] != 9 && *(s16 *)(*(u8 **)(pvars + 0x6D0) + 0x12A) >= 13) {
        func_003C3A10(gunner, 9, 0, 2);
        func_L01_004450F0(gunner, 9, -1);
    }
    pvars[0x7AE] = 0;
    switch (gunner[0x20]) {
    case 1:
        if (*(u16 *)(gunner + 0x96) > (*(s16 *)(pvars + 0x7AC) * 5 + 2) / 6) {
            func_003C3A10(gunner, 2, 0, 8);
            *(s16 *)(pvars + 0x7AC) = func_00382498(170, 300);
            func_L01_004450F0(gunner, 2, -1);
        }
        break;
    case 2:
        if (*(u16 *)(gunner + 0x96) > (*(s16 *)(pvars + 0x7AC) * 5 + 2) / 6) {
            func_003C3A10(gunner, 1, 0, 8);
            *(s16 *)(pvars + 0x7AC) = func_00382498(150, 300);
            func_L01_004450F0(gunner, 1, -1);
        }
        break;
    case 6:
        *(f32 *)(gunner + 0x48) = 1.5f;
        if (gunner[0x60] & 2) {
            *(f32 *)(gunner + 0x48) = 1.0f;
            func_003C3A10(gunner, 1, 0, 8);
            func_L01_004450F0(gunner, 1, -1);
        }
        break;
    case 9:
        if (*(s16 *)(*(u8 **)(pvars + 0x6D0) + 0x128)) {
            if (func_L01_004395E0(gunner) >= 4.0f) *(f32 *)(gunner + 0x48) = 0.0f;
            else *(f32 *)(gunner + 0x48) = 0.15f;
        } else {
            *(f32 *)(gunner + 0x48) = 1.0f;
        }
    case 7:
    case 8:
        if (gunner[0x60] & 2) {
            func_003C3A10(gunner, 1, 0, 8);
            func_L01_004450F0(gunner, 1, -1);
        }
        break;
    case 3:
    case 4:
    case 5:
        if (*(u16 *)(gunner + 0x96) > 25) {
            func_003C3A10(gunner, 1, 0, 8);
            func_L01_004450F0(gunner, 1, -1);
        }
        break;
    }
    ++*(u16 *)(gunner + 0x96);
}
/* localdecomp:end func_L09_003C5E78 */

/* localdecomp:start func_L09_003C6388 */
/* functional: high. Rewritten from the PAL assembly (NTSC draft differs: frame counter % 37, cooldown 8, scale 0.6f, other globals/callees); VU0 xyz subs as plain float ops. Compiles at level 09, same stack (0xA0); diffs are scheduling. Switch-free; D_001A4CC0+0x24E4 is the game-mode word the draft names as .state. */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C6388;
extern s32 D_L09_001DFBC0;
extern s32 D_001D545C;
extern f32 D_L09_001DA9F0;
extern u8 D_0014275B[];
extern f32 D_L09_002F1D50[];
extern V4_003C6388 D_001A4CC0;
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L01_004E9980(void *, f32, f32, f32, f32, s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_0038CB00(void *);
extern f32 *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_0041A4F0(void);
extern void func_003A52A0(s32, s32, void *);
extern u8 *func_L09_003DF890(void *, void *, void *, s32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void func_0038D750(void *, s32, f32);

/* Runs the hover vehicle's automatic turret: every 37 frames it picks a target, turns the turret
   joint toward it and fires alternately from its two muzzle points; with no target the turret
   wanders at random. */
void func_L09_003C6388(u8 *vehicle) {
    V4_003C6388 temp, direction, muzzle, target;
    V4_003C6388 *muzzle_ptr;
    u8 *pvars = *(u8 **)(vehicle + 0x68);
    u8 *near_target, *far_target;
    f32 *record, *fire_record;
    f32 aim_yaw, turn_gain, turn_damping, turn_cap, damage, wander, near_dist, far_dist;

    if (*(s32 *)(pvars + 0x758) == -1) {
        return;
    }
    if (D_L09_001DFBC0 % 37 == 0) {
        temp = D_001A4CC0;
        func_003C2F58(vehicle, *(s16 *)(pvars + 0x762) ? 18 : 17, &muzzle);
        muzzle_ptr = &muzzle;
        D_001A4CC0 = muzzle;
        if (*(s32 *)((u8 *)&D_001A4CC0 + 0x24E4) == 49) {
            near_target = func_L01_004E9980(&target, 18.0f, *(f32 *)(vehicle + 0xF8), 2.3561945f, 0.5f, 5, 1);
            far_target = func_L01_004E9980(&target, 30.0f, *(f32 *)(pvars + 0x724), 2.3561945f, 0.5f, 5, 1);
            if (near_target == 0) {
                *(u8 **)(pvars + 0x75C) = far_target;
            } else if (far_target == 0) {
                *(u8 **)(pvars + 0x75C) = near_target;
            } else {
                /* FAKEMATCH: do { } while (0) group; the group's loop notes make flow count these two reads of po at loop depth 2
                   (8 refs), so global alloc gives po $s3 before m, as retail; rac2 precedent for the
                   same effect: src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs
                   count deeper) */
                do {
                    far_dist = func_L01_0040E570(muzzle_ptr, far_target + 0x10);
                    near_dist = func_L01_0040E570(muzzle_ptr, near_target + 0x10);
                } while (0);
                if (near_dist < far_dist) {
                    *(u8 **)(pvars + 0x75C) = near_target;
                } else {
                    *(u8 **)(pvars + 0x75C) = far_target;
                }
            }
        } else {
            *(u8 **)(pvars + 0x75C) = func_L01_004E9980(&target, 30.0f, *(f32 *)(pvars + 0x724), 2.3561945f, 0.5f, 5, 1);
        }
        D_001A4CC0 = temp;
    }
    func_0038CB00(pvars + 0x716);
    if (*(u8 **)(pvars + 0x75C) != 0) {
        u8 *o = *(u8 **)(pvars + 0x75C);
        vec_sub_ab(&temp, o + 0x10, vehicle + 0x10);
        record = func_00382348(*(u8 **)(pvars + 0x75C));
        if (record != 0) {
            temp.z += record[4];
        }
        aim_yaw = func_0038D160(temp.x, temp.y);
        if (func_0038CEA8(&temp) > 30.0f) {
            *(u8 **)(pvars + 0x75C) = 0;
        }
        turn_gain = 2000.0f;
        turn_damping = 3000.0f;
        turn_cap = 300.0f;
        *(f32 *)(pvars + 0x764) = aim_yaw;
        if (*(s16 *)(pvars + 0x716) <= 0 && *(u8 **)(pvars + 0x75C) != 0) {
            {
                /* FAKEMATCH: register pins and an empty asm barrier; plain C ties a0/a2 in sched1 and moves a0 first (retail a2 first, a0 in the jal slot) */
                register void *r6 __asm__("$6") = muzzle_ptr = &muzzle;
                register s32 r5 __asm__("$5") = *(s16 *)(pvars + 0x762) ? 18 : 17;
                __asm__ volatile("" : "+r"(r6), "+r"(r5));
                func_003C2F58(vehicle, r5, r6);
            }
            fire_record = func_00382348(*(u8 **)(pvars + 0x75C));
            target = *(V4_003C6388 *)(*(u8 **)(pvars + 0x75C) + 0x10);
            if (fire_record != 0) {
                target.z += fire_record[4];
            }
            vec_sub_ab(&direction, &target, muzzle_ptr);
            func_0038CF68(&direction, &direction, 0.6f);
            damage = 10.0f;
            if (func_L01_0041A4F0() != 0) {
                damage = (D_001D545C == 7 && D_0014275B[0] != 0 ? D_L09_001DA9F0 : D_L09_002F1D50[D_001D545C]) * damage;
            }
            func_003A52A0(3, 0, vehicle);
            func_L09_003DF890(vehicle, muzzle_ptr, &direction, 0x10000, damage);
            *(s16 *)(pvars + 0x716) = 8;
            *(u8 *)(pvars + 0x7AE) = 1;
            *(u16 *)(pvars + 0x762) ^= 1;
        }
    } else {
        turn_gain = 200.0f;
        turn_damping = 5000.0f;
        turn_cap = 60.0f;
        *(s16 *)(pvars + 0x760) = *(s16 *)(pvars + 0x760) - 1;
        if (*(s16 *)(pvars + 0x760) <= 0) {
            wander = func_003824E0(-1.5707964f, 1.5707964f);
            if (wander > -0.5f && wander <= 0.0f) {
                wander = -0.5f;
            } else if (wander < 0.5f && wander > 0.0f) {
                wander = 0.5f;
            }
            *(f32 *)(pvars + 0x764) = func_0038DAB8(*(f32 *)(pvars + 0x764), wander);
            *(s16 *)(pvars + 0x760) = (func_00382498(30, 300) * 5 + 2) / 6;
        }
        *(f32 *)(pvars + 0x770) = func_0038DAB8(*(f32 *)(pvars + 0x770), 0.06981318f);
        wander = func_0038D098(*(f32 *)(pvars + 0x770)) * 0.019f;
        *(f32 *)(pvars + 0x764) += wander;
    }
    func_L01_00448728(pvars + 0x724, *(f32 *)(pvars + 0x764), pvars + 0x76C,
                      (turn_gain * 0.017453292f) * 0.00040000002f,
                      (turn_damping * 0.017453292f) * 0.00040000002f,
                      (turn_cap * 0.017453292f) * 0.020000001f, 0);
    aim_yaw = func_0038DB00(*(f32 *)(pvars + 0x724), *(f32 *)(vehicle + 0xF8));
    func_0038D750(pvars + 0x570, 2, aim_yaw);
}
/* localdecomp:end func_L09_003C6388 */

/* localdecomp:start func_L09_003C6890 */
typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 f28;
    s32 f2C;
    f32 f30;
    u8 p34[4];
    s32 f38;
    u8 p3C[4];
    f32 f40;
    u8 p44[4];
    s32 f48;
} G_003C6890;
extern G_003C6890 D_L09_001E2B80;
extern void func_L01_003F1F20(s32, s32);

/* Starts rumble pattern 18 and sets up a 20-frame shake in the camera data; used when the hover
   vehicle takes a hit. */
void func_L09_003C6890(void *vehicle) {
    ((s32 (*)(s32, s32))func_L01_003F1F20)(0x12, 0);
    D_L09_001E2B80.f20 = 0.3f;
    D_L09_001E2B80.f30 = 0.1f;
    D_L09_001E2B80.f40 = 0.01f;
    D_L09_001E2B80.f28 = 0x14;
    D_L09_001E2B80.f38 = 0x14;
    D_L09_001E2B80.f48 = 0x14;
    D_L09_001E2B80.f2C = 0;
}
/* localdecomp:end func_L09_003C6890 */

/* localdecomp:start func_L09_003C6900 */
#include "vu0.h"

typedef union { vu0_q q; f32 f[4]; } V_003C6900;
typedef struct { u8 p0[0xAA]; s16 hAA; } M_003C6900;
typedef struct { u8 p0[0x18]; M_003C6900 *p18; } G_003C6900;
extern u8 D_001A4BE0[];
extern G_003C6900 D_L09_001E98C0_003C6900;
extern V_003C6900 D_L09_001E98E0[];
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L01_00446E38(void *, void *, f32, s32, void *);
extern s32 func_L01_003FC480(void *, f32, f32, s32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Finds a spot to put the hero when he leaves the vehicle: tries up to 12 directions, 3.5 units
   out, sweeping the hero's collision sphere and checking for ground, and writes the best
   position to a1. Same routine as the multiplayer func_L39_00668660. */
void func_L09_003C6900(void *vehicle, void *exit_pos) {
    u8 *moby = vehicle;
    V_003C6900 *result = exit_pos;
    V_003C6900 from;
    V_003C6900 to;
    V_003C6900 offset;
    V_003C6900 best;
    V_003C6900 center;
    s32 tries;
    s32 searching;
    s32 blocked;
    f32 hero_radius;
    f32 hero_height;
    f32 angle;
    f32 frac;
    vu0_q q1, q2;
    u8 *hero;

    hero = D_001A4BE0;
    searching = 1;
    tries = 0;
    angle = 1.5707964f;
    center.q = *(vu0_q *)(moby + 0x10);
    center.f[2] += 1.5f;
    hero_radius = *(f32 *)(hero + 0x284);
    hero_height = *(f32 *)(hero + 0x270) - *(f32 *)(hero + 0x274);
    best.q = center.q;
    do {
        from.q = center.q;
        blocked = 0;
        frac = func_0038DAB8(angle, *(f32 *)(moby + 0xF8));
        offset.f[0] = func_0038D098(frac) * 3.5f;
        offset.f[1] = func_0038D0B0(frac) * 3.5f;
        offset.f[2] = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&offset));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&from));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&to) : "j"(q1));
        frac = func_L01_00446E38(&from, &to, hero_radius, 0x84, moby);
        if (frac > 0.9f) {
            func_0038CE20(&offset, &offset, frac);
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&from));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&offset));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&to) : "j"(q2));
            from.q = to.q;
            from.f[2] -= 2.5f;
            if (func_003D3CB0(&to, &from, 4, 0, 0)) {
                frac = func_L01_00446E38(&to, &from, hero_radius, 0x84, 0);
                if (frac > 0.0f) {
                    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&to));
                    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&from));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&offset) : "j"(q2));
                    func_0038CE20(&offset, &offset, frac);
                    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&to));
                    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&offset));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&from) : "j"(q1));
                    if (frac >= 1.0f) {
                        best.q = from.q;
                    } else {
                        if (hero_height < 0.05f) hero_height = 0.05f;
                        if (func_L01_003FC480(&from, hero_radius, hero_height, 4, 0)) {
                            M_003C6900 *o = D_L09_001E98C0_003C6900.p18;
                            V_003C6900 *n;
                            if (o == 0 || o->hAA == 0x1981) blocked = 1;
                            n = &D_L09_001E98E0[1];
                            best.q = n->q;
                            to.q = n->q;
                            from.q = n->q;
                            from.f[2] -= hero_radius + 0.05f;
                            if (!func_003D3CB0(&to, &from, 4, 0, 0)) goto next;
                            if (blocked) searching = 0;
                            result->q = best.q = D_L09_001E98E0[0].q;
                        } else {
                            result->q = best.q = from.q;
                        }
                    }
                }
            }
        }
    next:
        if (++tries >= 12) {
            result->q = best.q;
            searching = 0;
        }
        angle = func_0038DB00(angle, 0.5235988f);
    } while (searching);
}
/* localdecomp:end func_L09_003C6900 */

/* localdecomp:start func_L09_003C6C38 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_003C52C0.c */
#include "vu0.h"
extern void func_L09_003C6900(void *,void *);
extern void func_L01_004F50C8(void *,void *,int,int);
extern void func_L01_004450F0(void *,int,int);

extern Hero D_1A4BE0[];

extern Other D_L09_002D1E30[];
/* Takes the hero out of the hover vehicle: teleports him to a clear spot facing the vehicle's
   way, clears the ridden vehicle and camera request, and gives his moby its collision back. */
void func_L09_003C6C38(u8 *vehicle) {
    vu0_v4 exit_pos,exit_angles;
    u8 *pvars=*(u8 **)(vehicle+0x68);
    u8 *motion;
    u8 *hero_moby;
    *(vu0_q *)&exit_angles=*(vu0_q *)(vehicle+0xF0);
    exit_angles.x=0.0f;exit_angles.y=0.0f;
    func_L09_003C6900(vehicle,&exit_pos);
    if(D_1A4BE0[0].f25C4==49)func_L01_004F50C8(&exit_pos,&exit_angles,0,1);
    else func_L01_004F50C8(&exit_pos,&exit_angles,D_1A4BE0[0].f25C4,1);
    D_1A4BE0[0].f280C=0;
    D_1A4BE0[0].f19E0=0;
    D_1A4BE0[0].f19E4=-1;
    D_L09_002D1E30[0].a=5;
    D_L09_002D1E30[0].c=10;
    motion=*(u8 **)(pvars+0x6D0);
    if(*(float *)(motion+0x138)<=0.080000006f && *(short *)(motion+0x128)==0) {
        qzero(motion+0xC0);*(int *)(*(u8 **)(pvars+0x6D0)+0x138)=0;
    }
    hero_moby=D_1A4BE0[0].f25C0;
    *(int *)(hero_moby+0x98)=*(int *)(*(u8 **)(hero_moby+0x24)+0x10);
    func_L01_004450F0(vehicle,3,-1);
}
/* localdecomp:end func_L09_003C6C38 */

/* localdecomp:start func_L09_003C6D50 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, f32, f32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern void func_003C2F58(void *, int, void *);
extern f32 func_0038CF00(void *, void *);
extern f32 *func_00382348(void *);
extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_00382760(void *, float, float, float);
extern s32 func_L01_0041A4F0(void);
extern u8 *func_L09_003DF890(void *, void *, void *, s32, f32);
extern void func_003A52A0(s32, s32, void *);
extern void func_0038CB00(void *);
extern u8 *D_001D52FC;
extern s32 D_001D545C;
extern u8 D_0014275B[];
extern f32 D_L09_002F1D50[];
extern f32 D_L09_001DA9F0;
__asm__(".extern D_L09_001DA9F0, 4");
extern s32 D_L09_001DE97C;
__asm__(".extern D_L09_001DE97C, 4");
extern f32 D_L09_001DE980;
__asm__(".extern D_L09_001DE980, 4");
extern s32 D_L09_001DE8C0;
__asm__(".extern D_L09_001DE8C0, 4");

typedef struct {
    u8 pad0[0x6D0];
    u8 *f6D0;
    u8 pad6D4[0x716 - 0x6D4];
    s16 f716;
    u8 pad718[0x762 - 0x718];
    s16 f762;
} P_003C6D50;

/* Player-fired gun of the hover vehicle: aim-assists from the muzzle, marks the chosen target on
   screen, and on the fire button spawns a bullet from alternate muzzle points. */
void func_L09_003C6D50(u8 *vehicle) {
    vu0_v4 muzzle;
    vu0_v4 dir;
    vu0_v4 aim;
    vu0_v4 mark_pos;
    vu0_v4 at;
    P_003C6D50 *pvars;
    u8 *motion;
    u8 *target;
    f32 *record;
    f32 range_ratio;
    f32 target_height;
    f32 damage;

    pvars = *(P_003C6D50 **)(vehicle + 0x68);
    motion = pvars->f6D0;
    *(vu0_q *)&aim = *(vu0_q *)(vehicle + 0xC0);
    *(s32 *)(vehicle + 0x98) = 0;
    func_0038CE20(&muzzle, vehicle + 0xE0, 0.5f);
    vec_add_ab(&muzzle, &muzzle, vehicle + 0x10);
    target = func_L01_004501E8(&muzzle, &aim, 0.12217305f, 0.08726646f, 40.0f, 0.17453292f, 0.2617994f, &at,
                          0, 0, 0, 1, 0, 1, -1, 0);
    *(s32 *)(vehicle + 0x98) = *(s32 *)(*(u8 **)(vehicle + 0x24) + 0x10);
    func_003C2F58(vehicle, pvars->f762 ? 0x12 : 0x11, &muzzle);
    if (target != 0) {
        range_ratio = func_0038CF00(&D_L09_001E2B80, target + 0x10) / 150.0f;
        record = func_00382348(target);
        target_height = record ? record[4] : 0.1f;
        func_0038CE20(&mark_pos, target + 0xE0, target_height);
        vec_add_ba(&mark_pos, target + 0x10, &mark_pos);
        func_L01_003F6F20(0, vehicle, 0xFF0FFF0F, &mark_pos, 0x26, -1, 4, fabs_asm(0.9f - range_ratio * 0.65f), 0.0f, 90.0f,
                          0.5f, 0.5f, 40.0f, 40.0f);
        vec_sub_ab(&dir, &mark_pos, &muzzle);
        func_0038CF68(&dir, &dir, *(f32 *)(motion + 0x138) + 1.8000001f);
    } else {
        func_00382760(&dir, *(f32 *)(motion + 0x138) + 1.8000001f, *(f32 *)(vehicle + 0xF8), *(f32 *)(vehicle + 0xF4) + 0.03f);
    }
    if ((*(s32 *)(D_001D52FC + 0x1A0) & 0x28) && pvars->f716 <= 0) {
        pvars->f762 ^= 1;
        pvars->f716 = (D_L09_001DE97C * 5 + 2) / 6;
        damage = 12.0f;
        if (D_001D545C != 0x12) {
            damage = D_L09_001DE980;
        }
        if (func_L01_0041A4F0()) {
            if (D_001D545C == 7 && D_0014275B[0] != 0) {
                damage *= D_L09_001DA9F0;
            } else {
                damage *= D_L09_002F1D50[D_001D545C];
            }
        }
        func_L09_003DF890(vehicle, &muzzle, &dir, 0x10001, damage);
        func_003A52A0(3, 0, vehicle);
        func_L01_003F1F20(D_L09_001DE8C0, 0);
    }
    func_0038CB00(&pvars->f716);
}
/* localdecomp:end func_L09_003C6D50 */

/* localdecomp:start func_L09_003C70C0 */
extern HrugisEffectCamera D_L09_001E29C0;
extern void func_003C2F58(void *, int, void *);
extern float func_0038D160(float, float);
extern float func_L01_00443A18(float, float);
extern float func_003824E0(float, float);
extern float func_0038DAB8(float, float);
extern void func_00382760(void *, float, float, float);
extern unsigned char *func_L01_004669B0(float, float, float, float,
                                    void *, int, void *, int, int);
extern int func_00382498(int, int);

/* Spawns one dark smoke particle near one of the moby's class points, drifting roughly toward
   the camera's side; radius scales the spread, speed and size. A nonzero third argument gives a
   slower, flatter puff. */
void func_L09_003C70C0(char *moby, int point_index, int slow, float radius) {
    float point_pos[4], spawn_pos[4], velocity[4];
    float camera_yaw, speed, tilt, yaw;
    unsigned char *particle;
    unsigned char *particle_data;
    int one = 1;
    int r;
    func_003C2F58(moby, point_index, point_pos);
    camera_yaw = func_0038D160(D_L09_001E29C0.position[0] - *(float *)(moby + 0x10),
                            D_L09_001E29C0.position[1] - *(float *)(moby + 0x14));
    spawn_pos[0] = point_pos[0] + func_L01_00443A18(0, radius);
    spawn_pos[1] = point_pos[1] + func_L01_00443A18(0, radius);
    spawn_pos[2] = point_pos[2] + func_L01_00443A18(0, radius);
    if (slow != 0) {
        speed = func_003824E0(radius * 0.020000001f, radius * 2 * 0.020000001f);
        tilt = func_L01_00443A18(0, 1.3962634f);
    } else {
        speed = func_003824E0(radius * 2 * 0.020000001f, radius * 4.0f * 0.020000001f);
        tilt = func_L01_00443A18(0.69813168f, 0.87266463f);
    }
    yaw = func_0038DAB8(camera_yaw, func_L01_00443A18(0, 1.5707964f));
    func_00382760(velocity, speed, yaw, tilt);
    particle = func_L01_004669B0(0, 1.0f, 1.01f, radius * 210000.0f,
                             spawn_pos, -one, velocity, 0x101010, 0);
    if (particle != 0) {
        particle[3] = 0x44;
        *(short *)(particle + 0xA) = (func_00382498(40, 70) * 5 + 2) / 6;
        particle[9] = 0x64;
        particle_data = particle + 0x20;
        r = func_00382498(1, 10);
        *(int *)(particle_data + 4) = 3;
        particle_data[0xA] = 0x7F;
        *(float *)(particle_data + 0x1C) = (r * 5 + 2) / 6;
        particle_data[0xB] = particle[0xA];
    }
}
/* localdecomp:end func_L09_003C70C0 */

/* localdecomp:start func_L09_003C7338 */
extern HrugisEffectCamera D_L09_001E29C0;
extern void func_003C2F58(void *, int, void *);
extern float func_0038D160(float, float);
extern float func_L01_00443A18(float, float);
extern float func_003824E0(float, float);
extern float func_0038DAB8(float, float);
extern void func_00382760(void *, float, float, float);
extern unsigned char *func_L01_004669B0(float, float, float, float,
                                    void *, int, void *, int, int);
extern int func_00382498(int, int);
extern u8 *D_L09_00220184[];

/* Like the smoke puff before it, but orange-tinted, additive and slower, probably a flame; the
   third argument is unused. */
void func_L09_003C7338(char *moby, int point_index, int joint, float radius) {
    float point_pos[4], spawn_pos[4], velocity[4];
    float camera_yaw, speed, tilt, yaw;
    unsigned char *particle;
    unsigned char *particle_data;
    int r;

    func_003C2F58(moby, point_index, point_pos);
    camera_yaw = func_0038D160(D_L09_001E29C0.position[0] - *(float *)(moby + 0x10),
                            D_L09_001E29C0.position[1] - *(float *)(moby + 0x14));
    spawn_pos[0] = point_pos[0] + func_L01_00443A18(0, radius);
    spawn_pos[1] = point_pos[1] + func_L01_00443A18(0, radius);
    spawn_pos[2] = point_pos[2] + func_L01_00443A18(0, radius);
    speed = func_003824E0(radius * 0.5f * 0.020000001f, radius * 0.020000001f);
    tilt = func_L01_00443A18(0, 1.3962634f);
    yaw = func_0038DAB8(camera_yaw, func_L01_00443A18(0, 1.5707964f));
    func_00382760(velocity, speed, yaw, tilt);
    particle = func_L01_004669B0(0, 1.0f, 1.01f, radius * 210000.0f,
                             spawn_pos, -1, velocity, 0x306F6FAF, 0);
    if (particle != 0) {
        particle[3] = 0x48;
        *(short *)(particle + 0xA) = (func_00382498(40, 70) * 5 + 2) / 6;
        particle[9] = 100;
        particle_data = particle + 0x20;
        r = func_00382498(1, 10);
        *(int *)(particle_data + 4) = 3;
        particle_data[0xA] = 0x7F;
        *(float *)(particle_data + 0x1C) = (r * 5 + 2) / 6;
        particle_data[0xB] = particle[0xA];
        particle[2] = *D_L09_00220184[0];
    }
}
/* localdecomp:end func_L09_003C7338 */

/* localdecomp:start func_L09_003C7568 */
extern s32 D_L09_001DFBC0;
extern s32 func_L01_003303B8(void*, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00382468(s32 a);
extern float func_003824E0(float, float);
extern void func_003C2F58(void *a, int b, void *c);
extern void func_L09_003C70C0(char *object, int a1, int joint, float radius);
extern void func_L09_003C7338(char *object, int a1, int joint, float radius);

/* While the vehicle is wrecked (state 9), puffs smoke and flame at random from the n listed
   class points and sets off a small explosion at one of them every 30 frames. */
void func_L09_003C7568(u8 *vehicle, s32 point_count, s32 *points) {
    V4_003C7568 blast_pos;
    s32 i;
    if (vehicle[0xBC] == 9) {
    for (i = 0; i < point_count; i++) {
        if (func_00382468(2) != 0) {
            func_L09_003C70C0(vehicle, points[i], 0, func_003824E0(0.3f, 0.7f));
            func_L09_003C7338(vehicle, points[i], 0, func_003824E0(0.2f, 0.4f));
        }
    }
    if (D_L09_001DFBC0 % 30 == 0) {
        func_003C2F58(vehicle, points[func_00382468(point_count)], &blast_pos.x);
        func_L01_003303B8(&blast_pos, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    }
}
/* localdecomp:end func_L09_003C7568 */

/* localdecomp:start func_L09_003C7748 */

extern fn_3C5D58 *func_L01_0043B548(s32, s32);
extern void func_L09_003C6C38(u8 *);
extern void func_003C2880(u8 *);
extern u8 *D_001A65C0[];

/* If pvars +0x1D0 is set, runs the class 0x19E1 handlers on the vehicle (the second one too when
   a1 is nonzero), first dismounting the hero when a1 is zero and he is riding it; otherwise
   removes the vehicle. */
void func_L09_003C7748(u8 *vehicle, s32 respawning) {
    u8 *pvars = *(u8 **)(vehicle + 104);
    fn_3C5D58 *handlers;
    if (*(s32 *)(pvars + 464) != 0) {
        handlers = func_L01_0043B548(6625, 108);
        if (respawning == 0 && D_001A65C0[0] == vehicle) {
            func_L09_003C6C38(vehicle);
        }
        handlers[0](vehicle);
        if (respawning != 0) {
            handlers[1](vehicle);
        }
    } else {
        func_003C2880(vehicle);
    }
}
/* localdecomp:end func_L09_003C7748 */

/* localdecomp:start func_L09_003C77E8 */
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452310(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern u8 D_L09_001D66B0[8];

/* Blows the hover vehicle up: a large explosion plus thrown debris pieces. */
void func_L09_003C77E8(u8 *vehicle) {
    func_L01_003303B8(vehicle + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.5f, 10.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_L01_00452310(vehicle, 0x3FF, D_L09_001D66B0, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
}
/* localdecomp:end func_L09_003C77E8 */

/* localdecomp:start func_L09_003C7928 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_003C5F38.c */
#include "vu0.h"

extern u8 *D_L09_001E009C;
extern u8 D_L09_001DE890[8];
__asm__(".extern D_L09_001DE890, 8");
extern Hero D_1A4BE0[];
extern u8 *func_L01_00447490(void *, s32, s32);
extern void func_003E4D10(s32);
extern void func_0038CB00(void *);
extern void func_L09_003C6890(void *);
extern void func_L09_003C7748(u8 *, s32);
extern void func_L01_004450F0(void *,int,int);
extern void func_L09_003C7568(u8 *, s32, s32 *);
extern void func_L01_003F1F20(s32, s32);
extern void func_L09_003C77E8(u8 *);

/* Handles the hover vehicle's damage and life cycle: takes pending hits off its health, wrecks
   it at zero (state 9), blows it up and ejects the hero after 76 frames (state 10), and after
   168 more frames restores it at its spawn position. */
void func_L09_003C7928(u8 *vehicle) {
    u8 *pvars = *(u8 **)(vehicle + 0x68);
    u8 *hit = func_L01_00447490(vehicle, 1, 0);
    Q_003C5F38 zero;
    func_003E4D10(25);
    func_0038CB00(pvars + 0x36);
    if (hit != 0) {
        if (*(s16 *)(pvars + 0x36) <= 0) {
            if (vehicle[0xBC] != 9 && vehicle[0xBC] != 11 && vehicle[0xBC] != 10) {
                *(f32 *)(pvars + 0x30) -= *(f32 *)(hit + 0x2C);
                func_L09_003C6890(vehicle);
                *(s16 *)(pvars + 0x36) = 50;
                if (*(f32 *)(pvars + 0x30) < 0.0f) *(f32 *)(pvars + 0x30) = 0.0f;
                if (*(f32 *)(pvars + 0x30) <= 0.0f) {
                    vehicle[0xBC] = 9;
                    *(s16 *)(vehicle + 0x96) = 0;
                }
            }
        }
        vehicle[0xA8] = 255;
    }
    if (vehicle[0xBC] == 10) {
        if (*(u16 *)(vehicle + 0x96) >= 168) {
            s32 gunner_index;
            u8 *gunner;
            if (*(s32 *)(pvars + 0x7D4)) func_L09_003C7748(vehicle, 1);
            *(s32 *)(vehicle + 0x98) = *(s32 *)(*(u8 **)(vehicle + 0x24) + 0x10);
            *(u16 *)(vehicle + 0x34) &= 0xFFBE;
            vehicle[0xBC] = 0;
            func_L01_004450F0(vehicle, 1, -1);
            *(Q_003C5F38 *)(vehicle + 0x10) = *(Q_003C5F38 *)(*(u8 **)(pvars + 0x6D0) + 0xE0);
            *(Q_003C5F38 *)(vehicle + 0xF0) = *(Q_003C5F38 *)(*(u8 **)(pvars + 0x6D0) + 0xF0);
            *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
            gunner_index = *(s32 *)(pvars + 0x758);
            if (gunner_index != -1) {
                gunner = D_L09_001E009C + (gunner_index << 8);
                *(u16 *)(gunner + 0x34) &= 0xFFBE;
                *(u16 *)(gunner + 0x34) |= *(u16 *)(*(u8 **)(gunner + 0x24) + 0x44) & 0x1000;
                *(s32 *)(gunner + 0x98) = *(s32 *)(*(u8 **)(gunner + 0x24) + 0x10);
            }
        }
    } else if (vehicle[0xBC] == 9) {
        func_L09_003C7568(vehicle, 6, D_L09_001DE890);
        if (*(u16 *)(vehicle + 0x96) >= 76) {
            u8 *hero;
            vehicle[0xBC] = 10;
            func_L01_004450F0(vehicle, 4, -1);
            *(s32 *)(vehicle + 0x98) = 0;
            *(u16 *)(vehicle + 0x34) |= 0x41;
            hero = D_1A4BE0;
            if (*(u8 **)(hero + 0x19E0) == vehicle) {
                qzero(&zero);
                func_L09_003C6C38(vehicle);
                *(s32 *)(hero + 0x2850) = 0;
                *(s32 *)(pvars + 0x7D4) = 1;
                func_L01_003F1F20(0x1C, 0);
            } else {
                *(s32 *)(pvars + 0x7D4) = 0;
            }
            func_L09_003C77E8(vehicle);
        }
    }
}
/* localdecomp:end func_L09_003C7928 */

/* localdecomp:start func_L09_003C7B78 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003C7B78;

extern s32 D_001D545C;
__asm__(".extern D_L09_001DE8B0, 4");
extern f32 D_L09_001DE8B0;
__asm__(".extern D_L09_001DE8B4, 4");
extern f32 D_L09_001DE8B4;
__asm__(".extern D_L09_001DA9F8, 4");
extern f32 D_L09_001DA9F8;
extern u8 D_0014275B[];
extern f32 D_L09_002F1F30[];
extern f32 D_L09_001E22B8[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001E22B8, 16");
extern const f32 D_L09_001DE9C8_003C7B78[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9C8_003C7B78, 16");
extern const f32 D_L09_001DE9B8_003C7B78[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9B8_003C7B78, 16");
extern s32 func_L01_0041A4F0(void);
extern void func_L09_003CA6A8(S_003CA6A8 *, s32);
extern void func_L09_003CA7E8(S_003CA7E8 *, s32);
extern void func_003C3FC0(void *, void *);


typedef struct {
    u8 pad0[0xC0];
    V_003C7B78 fC0;
    u8 padD0[0x130 - 0xD0];
    f32 f130;
    f32 f134;
    f32 f138;
} G_003C7B78;

typedef struct {
    u8 pad0[0x2B0];
    u8 f2B0[0x100];
    u8 f3B0[0x10];
    u8 pad3C0[0x260];
    V_003C7B78 f620;
    V_003C7B78 f630;
    V_003C7B78 f640;
    V_003C7B78 f650;
    u8 pad660[0x40];
    V_003C7B78 f6A0;
    s32 f6B0[4];
    f32 f6C0[4];
    G_003C7B78 * f6D0;
    s32 f6D4;
    f32 f6D8;
    s32 f6DC;
    s32 f6E0;
    u8 pad6E4[0x4];
    s32 f6E8;
    u8 pad6EC[0x4];
    f32 f6F0;
    f32 f6F4;
    s32 f6F8;
    u8 pad6FC[0x4];
    f32 f700;
    s32 f704;
    s32 f708;
    s32 f70C;
    u16 f710;
    u8 pad712[0x1];
    u8 f713;
    u8 f714;
    u8 pad715[0x3];
    s16 f718;
    s16 f71A;
    s16 f71C;
    s16 f71E;
    u8 * f720;
    f32 f724;
    s32 f728;
    s32 f72C;
    s32 f730;
    u8 pad734[0x18];
    f32 f74C;
    f32 f750;
    u8 pad754[0x50];
    s32 f7A4;
    s32 f7A8;
} P_003C7B78;

/* Resets the hover vehicle's motion state to a standstill: health from the level's setting
   (scaled in challenge mode), velocities, timers and suspension, and poses its joints. */
void func_L09_003C7B78(void *moby) {
    u8 *vehicle = moby;
    V_003C7B78 angles;
    P_003C7B78 *pvars = *(P_003C7B78 **)(vehicle + 0x68);
    G_003C7B78 *motion = pvars->f6D0;
    u8 *handling;
    f32 health;
    s32 i;
    s32 *probe_flags;
    f32 *applied_depth;

    qzero(&motion->fC0);
    motion->f138 = 0.0f;
    if (D_001D545C == 0x12) health = D_L09_001DE8B4;
    else if (D_001D545C == 0x14) health = 200.0f;
    else health = D_L09_001DE8B0;
    motion->f130 = health;
    motion->f134 = health;
    if (func_L01_0041A4F0()) {
        motion->f130 = motion->f130 *
            ((D_001D545C == 7 && D_0014275B[0]) ? D_L09_001DA9F8 : D_L09_002F1F30[D_001D545C]);
        motion->f134 = motion->f134 *
            ((D_001D545C == 7 && D_0014275B[0]) ? D_L09_001DA9F8 : D_L09_002F1F30[D_001D545C]);
    }
    handling = pvars->f720;
    pvars->f700 = *(f32 *)(handling + 0x80);
    pvars->f6F8 = 0;
    qzero(&pvars->f620);
    qzero(&pvars->f6A0);
    pvars->f704 = 0;
    qzero(&pvars->f630);
    pvars->f708 = 0;
    qzero(&pvars->f640);
    pvars->f718 = 0;
    qzero(&pvars->f650);
    pvars->f71A = 0;
    pvars->f6DC = 0;
    pvars->f6D4 = 0;
    pvars->f6D8 = *(f32 *)(handling + 0x70);
    pvars->f710 &= 4;
    pvars->f714 = 0;
    pvars->f713 = 0;
    pvars->f7A4 = 0;
    pvars->f7A8 = 0;
    pvars->f6F0 = 0.0f;
    pvars->f6F4 = 0.0f;
    pvars->f74C = 0.0f;
    pvars->f750 = 0.0f;
    pvars->f70C = 0;
    pvars->f71C = 0;
    pvars->f71E = 0;
    pvars->f724 = *(f32 *)(vehicle + 0xF8);
    pvars->f728 = 0;
    pvars->f730 = 0;
    pvars->f72C = -1;
    pvars->f6E8 = 0;
    pvars->f6E0 = 0;
    probe_flags = pvars->f6B0;
    applied_depth = pvars->f6C0;
    for (i = 0; i < 4; i++) {
        probe_flags[i] = 0;
        applied_depth[i] = -1.0f;
        D_L09_001E22B8[i] = D_L09_001DE9C8_003C7B78[i] + fabs_asm(D_L09_001DE9B8_003C7B78[i]);
    }
    func_L09_003CA6A8((S_003CA6A8 *)pvars, 0);
    func_L09_003CA6A8((S_003CA6A8 *)pvars, 1);
    func_L09_003CA7E8((S_003CA7E8 *)pvars, 2);
    func_L09_003CA7E8((S_003CA7E8 *)pvars, 3);
    qzero(&angles);
    angles.x = pvars->f6F0;
    angles.y = pvars->f74C;
    func_003C3FC0(pvars->f2B0, &angles);
    qzero(&angles);
    angles.x = pvars->f6F0;
    angles.y = -pvars->f74C;
    func_003C3FC0(pvars->f3B0, &angles);
}
/* localdecomp:end func_L09_003C7B78 */

/* localdecomp:start func_L09_003C7DF8 */
#include "vu0.h"

__asm__(".extern D_L09_001DE994, 4");
__asm__(".extern D_L09_001DE998, 4");
extern f32 D_L09_001DE994;
extern f32 D_L09_001DE998;

extern S_003C7DF8 D_L09_00220018;
extern s32 func_L01_00459590(void *, s32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_003016B0(void *, s32, f32, f32);
extern void func_L01_0046A938(void *, void *, s32, f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* If the vehicle is near the view, spawns n1 rings, n2 ripples and n3 flying droplets around the
   point offset by a1, probably a splash while it sinks. */
void func_L09_003C7DF8(u8 *vehicle, f32 *offset, s32 ripple_count, s32 droplet_count, s32 ring_count) {
    V4_003C7DF8 bounds;
    V4_003C7DF8 v;
    V4_003C7DF8 vel;
    V4_003C7DF8 pos;
    f32 size, ang, spd;
    s32 i, j;
    u8 *particle;
    V4_003C7DF8 *pv;

    *(u128_t_003C7DF8 *)&bounds = *(u128_t_003C7DF8 *)(vehicle + 0x10);
    bounds.w = 5.0f;
    if (func_L01_00459590(&bounds, 0, 32.0f) > 0) {
        for (i = 0; i < ring_count; i++) {
            vec_add_ab(&v, offset, vehicle + 0x10);
            func_L01_003016B0(&v, 3, func_003824E0(D_L09_001DE994 * 0.75f, D_L09_001DE994 * 1.25f), 1.025f);
        }
        for (i = 0; i < ripple_count; i++) {
            pv = &v;
            v.x = *(f32 *)(vehicle + 0x10) + offset[0] + func_003824E0(-0.3f, 0.3f);
            v.y = *(f32 *)(vehicle + 0x14) + offset[1] + func_003824E0(-0.3f, 0.3f);
            v.z = *(f32 *)(vehicle + 0x18) + offset[2];
            size = func_003824E0(0.3f, 0.6f);
            func_L01_0046A938(pv, offset + 2, -1, size * D_L09_001DE994 * 0.5f, 5250.0f);
        }
        for (j = 0; j < droplet_count; j++) {
            ang = func_00382538();
            spd = func_003824E0(0.040000003f, 0.120000005f);
            vel.x = func_0038D098(ang) * spd;
            vel.y = func_0038D0B0(ang) * spd;
            vel.z = func_003824E0(0.10000001f, 0.16000001f);
            pos.x = *(f32 *)(vehicle + 0x10) + offset[0] + vel.x * 8.0f;
            pos.y = *(f32 *)(vehicle + 0x14) + offset[1] + vel.x * 8.0f;
            pos.z = *(f32 *)(vehicle + 0x18) + offset[2] - func_003824E0(0.0f, 0.2f);
            particle = func_L01_00475C60(&pos, &vel, (func_00382498(60, 120) * 5 + 2) / 6, 2, 0x80808080, 0x808080, 0,
                                  D_L09_001DE998 * 210000.0f,
                                  func_003824E0(D_L09_001DE998 * 0.5f, D_L09_001DE998) * 210000.0f, 10.0f);
            if (particle != 0) {
                particle[3] = 0x44;
                particle[2] = *D_L09_00220018.f8C;
            }
        }
    }
}
/* localdecomp:end func_L09_003C7DF8 */

/* localdecomp:start func_L09_003C8158 */
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D5630(void);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern void func_L01_004EDE10(void);
extern void func_L09_003C7B78(void *);
extern void func_0038D308(void *, void *);
extern void func_L01_004450F0(void *, int, int);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038D028(void *, void *, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern vu0_v4 D_L09_001D9B60 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001D9B60, 16");
extern f32 D_L09_001E22B8[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001E22B8, 16");
extern vu0_v4 D_L09_001DE8D0[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE8D0, 4");
extern u8 D_L09_001E98C0[];
extern f32 D_L09_001DE9C8[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9C8, 16");
extern f32 D_L09_001DE9B8[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9B8, 16");
extern Hero D_1A4BE0[];

/* the vehicle's four probe offsets */
static __inline__ vu0_v4 *probe_003C8158(s32 i) {
    return &D_L09_001DE8D0[i];
}

/* the last collision query's result */
static __inline__ u8 *coll_003C8158(void) {
    return D_L09_001E98C0;
}

/* the probes' ground depths in the vehicle's state */
static __inline__ f32 *depth_003C8158(u8 *h) {
    return (f32 *)(h + 0x6B0);
}

/* Hover suspension: casts four probes down from the vehicle's corners and pushes it up and tilts
   it by how compressed each is. Landing on certain surface types sends the vehicle back to its
   spawn point, ejecting the hero. */
void func_L09_003C8158(u8 *pvars) {
    vu0_v4 start, end, force, sample, gravity, local;
    s32 i;
    s32 offset;
    s32 was;
    u8 *motion;
    u8 *vehicle;
    f32 total_length;

    total_length = 0.0f;
    motion = *(u8 **)(pvars + 0x6D0);
    was = pvars[0x713];
    vehicle = *(u8 **)(motion + 0x100);
    func_0038CE20(&gravity, &D_L09_001D9B60, -0.002f);
    qzero(&force);
    if (*(s32 *)(pvars + 0x7A8)) {
        *(f32 *)(vehicle + 0x18) += *(f32 *)(pvars + 0x7A4);
        *(s32 *)(pvars + 0x7A8) = 0;
    }
    pvars[0x713] = 0;
    *(s16 *)(motion + 0x128) = 1;
    for (i = 0, offset = 0; i < 4; offset += 4, i++) {
        s32 material, type;
        f32 distance, depth, fraction, strength;
        u8 *obj;
        u8 *coll;
        *(vu0_q *)&sample = *(vu0_q *)probe_003C8158(i);
        func_0038D000(&start, &sample, vehicle + 0xC0);
        vec_add_ab(&start, &start, vehicle + 0x10);
        *(vu0_q *)&end = *(vu0_q *)&start;
        start.z += 1.5f;
        end.z -= D_L09_001E22B8[i];
        if (func_003D3CB0(&start, &end, 0xC24, vehicle, 0)) {
            material = func_003D5630();
            type = -1;
            coll = coll_003C8158();
            obj = *(u8 **)(coll + 0x18);
            if (obj) {
                type = *(s16 *)(obj + 0xAA);
            }
            if (type >= 0) {
                if (type == 0x1ADE) {
                    goto missed;
                }
                if (type == 0x1BAE) {
                    func_L01_00446A70(obj, vehicle, 1, coll + 0x20, motion + 0xC0,
                                      *(f32 *)(motion + 0x138) / *(f32 *)(*(u8 **)(pvars + 0x720) + 0xC) * 40.0f + 60.0f);
                }
            }
            if (!*(u8 **)(coll_003C8158() + 0x18) || type != 0x10C4) {
                if (material == 1 || material == 13 || material == 3 || material == 11) {
                    if (*(f32 *)(motion + 0x130) > 0.0f) {
                        *(u16 *)(pvars + 0x710) |= 8;
                        if (D_1A4BE0[0].f19E0 == (s32)vehicle) {
                            u8 *p;
                            D_1A4BE0[0].f280C = 0;
                            D_1A4BE0[0].f19E4 = -1;
                            D_1A4BE0[0].f19E0 = 0;
                            p = D_1A4BE0[0].f25C0;
                            *(s32 *)(p + 0x98) = *(s32 *)(*(u8 **)(p + 0x24) + 0x10);
                            func_L01_004EDE10();
                        }
                        func_L09_003C7B78(vehicle);
                        *(vu0_q *)(vehicle + 0x10) = *(vu0_q *)(motion + 0xE0);
                        *(vu0_q *)(vehicle + 0xF0) = *(vu0_q *)(motion + 0xF0);
                        func_0038D308(vehicle + 0xC0, vehicle + 0xF0);
                        func_L01_004450F0(vehicle, 1, -1);
                        return;
                    }
                }
            }
            *(vu0_q *)&sample = *(vu0_q *)(D_L09_001E98C0 + 0x40);
            func_0038CF68(&force, &sample, 1.0f);
            if (force.z < 0.707f) {
                continue;
            }
            if (pvars[0x715] == 1 && *(s16 *)(pvars + 0x71A) >= 0x26 && material == 5) {
                pvars[0x713] = 1;
            }
            *(s16 *)(motion + 0x128) = 0;
            vec_sub_ba(&sample, D_L09_001E98C0 + 0x20, &start);
            distance = func_0038CEA8(&sample) - 1.5f;
            if (distance < 0.0f) {
                *(f32 *)(vehicle + 0x18) -= distance;
                distance = 0.0f;
            }
            depth = *(f32 *)((u8 *)D_L09_001DE9C8 + offset) - distance;
            func_0038D028(&local, &force, motion);
            strength = D_L09_001E22B8[i] - distance;
            fraction = strength / D_L09_001E22B8[i];
            strength *= 0.025f;
            if (pvars[0x713] && i >= 2 && *(s16 *)(pvars + 0x71A) >= 0x26) {
                strength *= 0.5f;
            }
            func_0038CE20(&sample, &local, strength);
            vec_add_ba(pvars + 0x660 + i * 16, pvars + 0x660 + i * 16, &sample);
            func_0038CE20(&sample, &D_L09_001D9B60, strength * (fraction * 0.275f * fraction));
            vec_add_ab(pvars + 0x6A0, pvars + 0x6A0, &sample);
            *(f32 *)((u8 *)depth_003C8158(pvars) + offset) = depth;
        } else {
        missed:
            if (!was || *(s16 *)(motion + 0x12A) >= 9) {
                vec_add_ab(pvars + 0x660 + i * 16, pvars + 0x660 + i * 16, &gravity);
            }
            func_003C4138((f32 *)(pvars + 0x6B0) + i, *(f32 *)((u8 *)D_L09_001DE9B8 + offset), 0.040000003f);
        }
        total_length += D_L09_001E22B8[i] - *(f32 *)((u8 *)depth_003C8158(pvars) + offset);
    }
    if (was && *(s16 *)(motion + 0x128) && *(s16 *)(motion + 0x12A) < 0x25) {
        pvars[0x713] = 1;
    }
    if (*(s16 *)(pvars + 0x754) == 0) {
        *(s32 *)(pvars + 0x7A8) = 1;
        func_003C4138((f32 *)(pvars + 0x7A4), (1.0f - total_length * 0.25f / D_L09_001E22B8[0]) * -0.8f, 0.040000003f);
        *(f32 *)(vehicle + 0x18) -= *(f32 *)(pvars + 0x7A4);
    }
}
/* localdecomp:end func_L09_003C8158 */

/* localdecomp:start func_L09_003C8740 */
#include "vu0.h"
#define COLL_3C8740 ({ u8 *c_ = D_L09_001E98C0; c_; })

extern vu0_v4 D_L09_001DE910[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE910, 4");
extern vu0_v4 D_L09_001DE920[] __attribute__((section(".sdata")));
extern vu0_v4 D_L09_001DE930[] __attribute__((section(".sdata")));
extern vu0_v4 D_L09_001DE940[] __attribute__((section(".sdata")));
extern f32 D_L09_001DA9F0;
__asm__(".extern D_L09_001DA9F0, 4");
extern s32 D_001D545C;
extern u8 D_0014275B[];
extern void *D_001A71A0[];
extern u8 D_L09_001E98C0[];
extern vu0_v4 D_L09_001E98F0;
extern f32 D_L09_002F1D50[];
extern u8 D_L09_001D66B0[8];

extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern f32 func_L01_00446E38(void *, void *, f32, s32, void *);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern s32 func_003C4B50(void *);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern s32 func_L01_0041A4F0(void);
extern f32 *func_00382348(void *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);

/* Collides one corner of the hover vehicle with the world: sweeps a sphere along its velocity,
   damages or notifies what it hits, slides the velocity off the surface and adds the impact to
   that corner's push. Returns 1 if it touched anything. */
s32 func_L09_003C8740(u8 *vehicle, vu0_v4 *push, vu0_v4 *velocity, vu0_v4 *hit_point, s32 *unused, s32 corner, vu0_v4 *corner_pos,
                      f32 speed, f32 unusedf, f32 radius) {
    vu0_v4 delta, pos, end, tmp, normal, nearpos;
    u8 record[0x30] __attribute__((aligned(16)));
    u8 *pvars = *(u8 **)(vehicle + 0x68);
    u8 *motion = *(u8 **)(pvars + 0x6D0);
    u8 *object;
    s32 touched = 0, pass = 0, damaged;
    s32 mode = 0;
    f32 frac, damage, dotx, doty, dotz, length;
    f32 *hp;

    func_0038D000(&tmp, &D_L09_001DE910[corner], vehicle + 0xC0);
    vec_add_ba(&pos, &tmp, vehicle + 0x10);
    *(vu0_q *)corner_pos = *(vu0_q *)&pos;
    vec_add_ab(&tmp, &pos, velocity);
    *unused = 0;
    *(vu0_q *)&delta = *(vu0_q *)velocity;
    damaged = 0;
    vec_add_ab(&end, &pos, &delta);
    frac = func_L01_00446E38(&pos, &end, 1.0f, 0x84, vehicle);
    if (frac <= 0.0f) {
        if (func_L01_003FB640(&pos, 4, vehicle, 1.0f)) {
            vec_sub_ab(&tmp, &D_L09_001E98F0, &pos);
            vec_add_ba(push, push, &tmp);
        }
        goto final;
    }
    if (!(frac < 1.0f)) {
        goto final;
    }
again:
    if (vehicle[0x20] == 3) {
        qzero(motion + 0xC0);
        *(s32 *)(motion + 0x138) = 0;
    }
    touched = 1;
    *(vu0_q *)hit_point = *(vu0_q *)(D_L09_001E98C0 + 0x20);
    pvars[0x714] = touched;
    object = *(u8 **)(COLL_3C8740 + 0x18);
    if (object) {
        if (func_003C4B50(object)) {
            func_L01_00446A70(*(void **)(D_L09_001E98C0 + 0x18), vehicle, 0x10000, D_L09_001E98C0 + 0x20, D_L09_001D66B0, 5.0f);
            damaged = 1;
        } else if (!pass) {
            object = *(u8 **)(COLL_3C8740 + 0x18);
            if (*(s16 *)(object + 0xAA) == 0x1BAE || *(s16 *)(object + 0xAA) == 0x1E58) {
                damage = speed / *(f32 *)(*(u8 **)(pvars + 0x720) + 0xC) * 40.0f + 60.0f;
                if (func_L01_0041A4F0()) {
                    if (D_001D545C == 7 && D_0014275B[0] != 0) {
                        damage *= D_L09_001DA9F0;
                    } else {
                        damage *= D_L09_002F1D50[D_001D545C];
                    }
                }
                func_L01_00446A70(*(void **)(COLL_3C8740 + 0x18), vehicle, 1, D_L09_001E98C0 + 0x20, velocity, damage);
                damaged = 1;
            } else if (*(u8 **)(object + 0x24) && (*(u8 **)(object + 0x24))[0x46] == 5) {
                hp = func_00382348(object);
                if (hp && *hp > 0.0f) {
                    damage = 3.0f;
                    if (D_001D545C == 9) {
                        damage = speed / (*(f32 *)(*(u8 **)(pvars + 0x720) + 0xC) * 0.020000001f) * 17.0f + damage;
                    } else {
                        damage = speed / (*(f32 *)(*(u8 **)(pvars + 0x720) + 0xC) * 0.020000001f) * 80.0f + 20.0f;
                    }
                    if (func_L01_0041A4F0()) {
                        if (D_001D545C == 7 && D_0014275B[0] != 0) {
                            damage *= D_L09_001DA9F0;
                        } else {
                            damage *= D_L09_002F1D50[D_001D545C];
                        }
                    }
                    *(vu0_q *)&tmp = *(vu0_q *)velocity;
                    tmp.z = 0.0f;
                    func_0038CE20(&tmp, &tmp, 5.0f);
                    vec_sub_ba(&nearpos, *(u8 **)(COLL_3C8740 + 0x18) + 0x10, vehicle + 0x10);
                    func_0038CF68(&nearpos, &nearpos, 1.0f);
                    if (func_0038CE68(vehicle + 0xD0, &nearpos) > 0.0f) {
                        func_0038CE20(&nearpos, vehicle + 0xD0, 0.5f);
                    } else {
                        func_0038CE20(&nearpos, vehicle + 0xD0, -0.5f);
                    }
                    vec_add_ab(&tmp, &tmp, &nearpos);
                    tmp.w = 5627.9248f;
                    func_L01_00446760(record, D_001A71A0[0], 0x10000, damage, &tmp);
                    damaged = 1;
                    record[0x18] = 10;
                    record[0x19] = 2;
                    *(u16 *)(record + 0x1A) = *(u16 *)(vehicle + 0xAA);
                    func_L01_00446978(*(void **)(COLL_3C8740 + 0x18), record);
                    *hp -= damage;
                    if (*hp < 0.0f) {
                        *hp = 0.0f;
                    }
                }
            }
        }
        *(f32 *)(COLL_3C8740 + 0x48) = 0.0f;
    }
    if (*(f32 *)(COLL_3C8740 + 0x48) > 0.0f && D_001D545C != 24) {
        *(f32 *)(D_L09_001E98C0 + 0x48) = 0.0f;
    }
    func_0038CF68(&normal, D_L09_001E98C0 + 0x40, 1.0f);
    dotx = func_0038CE68(&normal, vehicle + 0xC0);
    doty = func_0038CE68(&normal, vehicle + 0xD0);
    dotz = func_0038CE68(&normal, vehicle + 0xE0);
    if (corner == 0) {
        if (dotx < 0.0f && doty > 0.0f && *(f32 *)(vehicle + 0xE8) < 0.707f) {
            func_0038CE20(&normal, vehicle + 0xC0, -1.0f);
        } else if (dotx > 0.0f && doty < 0.0f) {
            func_0038CE20(&normal, vehicle + 0xD0, -1.0f);
        } else if (dotz > 0.5f && doty > 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)(vehicle + 0xE0);
        }
    } else if (corner == 2) {
        if (dotx > 0.0f && doty > 0.0f) {
            func_0038CE20(&normal, vehicle + 0xC0, 1.0f);
        } else if (dotx < 0.0f && doty < 0.0f) {
            func_0038CE20(&normal, vehicle + 0xD0, -1.0f);
        } else if (dotz > 0.5f && doty > 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)(vehicle + 0xE0);
        }
    } else if (corner == 1) {
        if (dotx < 0.0f && doty < 0.0f && *(f32 *)(vehicle + 0xE8) < 0.707f) {
            func_0038CE20(&normal, vehicle + 0xC0, -1.0f);
        } else if (dotx > 0.0f && doty > 0.0f) {
            func_0038CE20(&normal, vehicle + 0xD0, 1.0f);
        } else if (dotz > 0.5f && doty < 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)(vehicle + 0xE0);
        }
    } else if (corner == 3) {
        if (dotx > 0.0f && doty < 0.0f) {
            func_0038CE20(&normal, vehicle + 0xC0, 1.0f);
        } else if (dotx < 0.0f && doty > 0.0f) {
            func_0038CE20(&normal, vehicle + 0xD0, 1.0f);
        } else if (dotz > 0.5f && doty < 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)(vehicle + 0xE0);
        }
    }
    damage = func_0038CE68(&delta, &normal) * -1.01f;
    func_0038CE20(&end, &delta, frac);
    vec_add_ba(&pos, &pos, &end);
    func_0038CE20(&tmp, &normal, damage * (1.0f - frac));
    vec_add_ba(push, push, &tmp);
    func_0038CE20(&tmp, &normal, damage);
    if (!damaged) {
        vec_add_ab(velocity, velocity, &tmp);
    }
    if (mode == 12 && velocity->z > 0.0f) {
        velocity->z = 0.0f;
    }
    length = func_0038CEA8(velocity);
    if (speed < length) {
        func_0038CE20(velocity, velocity, speed / length);
        length = speed;
    } else if (length < speed) {
        speed = length;
    }
    if (*(f32 *)(motion + 0x138) > 0.0f) {
        *(f32 *)(motion + 0x138) = length;
    } else if (length < speed) {
        *(f32 *)(motion + 0x138) = -length;
    }
    func_0038D028(&tmp, &normal, motion);
    func_0038CE20(&tmp, &tmp, length * 0.01f);
    vec_add_ba(pvars + 0x660 + corner * 16, pvars + 0x660 + corner * 16, &tmp);
    if (!pass) {
        func_0038CE20(&delta, velocity, 1.0f - frac);
        vec_add_ab(&end, &pos, &delta);
        frac = func_L01_00446E38(&pos, &end, radius, 0x84, vehicle);
        if (frac < 1.0f && frac >= 0.0f) {
            pass = 1;
            goto again;
        }
    }
final:
    *(vu0_q *)record = *(vu0_q *)&pos;
    switch (corner) {
    case 0:
        func_0038D000(&tmp, D_L09_001DE940, vehicle + 0xC0);
        break;
    case 1:
        func_0038D000(&tmp, D_L09_001DE930, vehicle + 0xC0);
        break;
    case 2:
        func_0038D000(&tmp, D_L09_001DE920, vehicle + 0xC0);
        break;
    case 3:
        func_0038D000(&tmp, &D_L09_001DE910[0], vehicle + 0xC0);
        break;
    }
    vec_add_ab(&nearpos, &tmp, vehicle + 0x10);
    frac = func_L01_00446E38(&nearpos, record, 1.0f, 0x84, vehicle);
    if (frac > 0.0f) {
        vec_sub_ba(&tmp, &nearpos, record);
        func_0038CE20(&tmp, &tmp, 1.0f - frac);
        vec_add_ba(push, push, &tmp);
    }
    return touched;
}
/* localdecomp:end func_L09_003C8740 */

/* localdecomp:start func_L09_003C92E0 */
extern s32 func_0038CB00_003C92E0(void *);
#include "vu0.h"

/* func_L09_003C92E0: the hover vehicle's per-frame physics (the player's vehicle). Same routine as
 * the multiplayer menu's func_L39_0052EE60 (src/levels/shared/L39_0052DF20.c), with the player
 * (hero globals) where that one has a rider pointer. */

extern u8 *D_L09_001E009C;
extern u8 *D_001D52FC;
extern s32 D_001D545C;
extern u8 D_001A4BE0[];
extern u8 *D_L09_001ED940[];
extern vu0_v4 D_L09_001D9B60 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001D9B60, 16");
extern vu0_v4 D_L09_001DE8D0[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE8D0, 4");
__asm__(".extern D_L09_001DE950, 8");
extern vu0_v4 D_L09_001DE950 __attribute__((section(".sdata")));

extern void func_0038D5B0(void *, void *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004482A0(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_L01_004451A8(f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_0040E728(void *, void *, f32);
extern void func_L01_0040E6B8(void *, void *, f32);
extern s32 func_003D4D00(void *, f32, s32, void *, s32);
extern s32 func_003C4B50(void *);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern void func_L09_003C8158(u8 *);
extern void func_0038CE90(void *, void *, void *);
extern void func_003C7C38(void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_L09_003C8740(u8 *m, vu0_v4 *result, vu0_v4 *velocity, vu0_v4 *hit, s32 *unused, s32 side, vu0_v4 *origin,
                             f32 speed, f32 unusedf, f32 radius);

typedef struct E_003C92E0 {
    u8 pad0[0x24];
    u8 *f24;
    u8 pad28[0x2C];
    struct E_003C92E0 *f54;
    u8 pad58[0x10];
    struct E_003C92E0 *f68;
    u8 pad6C[0x2C];
    s32 f98;
    s32 f9C;
    u8 padA0[0x60];
} E_003C92E0;
typedef struct M_003C92E0 {
    u8 pad0[0x1A0];
    s32 f1A0;
} M_003C92E0;
typedef struct H_003C92E0 {
    u8 pad0[0x80];
    vu0_v4 pos;
    vu0_v4 rot;
    u8 padA0[0x30];
    vu0_v4 campos;
    u8 padE0[0xC0];
    f32 yaw;
    u8 pad1A4[0x20BC];
    vu0_v4 vel;
    u8 pad2270[0x350];
    E_003C92E0 *f25C0;
    u8 pad25C4[0x274];
    f32 f2838;
} H_003C92E0;
typedef struct C_003C92E0 {
    u8 pad0[0xC0];
    vu0_v4 vel;
    u8 padD0[0x8];
    f32 fD8;
    u8 padDC[0x4C];
    s16 f128;
    s16 f12A;
    u8 pad12C[0xC];
    f32 f138;
} C_003C92E0;
typedef struct S_003C92E0 {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    f32 f68;
    f32 f6C;
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    f32 f84;
    f32 f88;
} S_003C92E0;
typedef struct G_003C92E0 {
    u8 pad0[0x620];
    vu0_v4 v620;
    u8 pad630[0x20];
    f32 f650;
    f32 f654;
    f32 f658;
    u8 pad65C[0x4];
    vu0_v4 v660[4];
    f32 f6A0;
    f32 f6A4;
    f32 f6A8;
    u8 pad6AC[0x24];
    C_003C92E0 *c;
    f32 f6D4;
    f32 f6D8;
    f32 f6DC;
    u8 pad6E0[0x18];
    f32 f6F8;
    u8 pad6FC[0x4];
    f32 f700;
    u8 pad704[0x8];
    f32 f70C;
    u16 f710;
    u8 pad712[0x1];
    u8 f713;
    u8 f714;
    u8 pad715[0x5];
    s16 f71A;
    s16 f71C;
    s16 f71E;
    S_003C92E0 *s;
    u8 pad724[0x68];
    u16 f78C;
    u8 pad78E[0x21];
    u8 f7AF;
    s32 f7B0;
    s32 f7B4[7];
} G_003C92E0;
typedef struct A_003C92E0 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 f20;
    u8 pad21[0x47];
    G_003C92E0 *g;
    u8 pad6C[0x50];
    u8 fBC;
    u8 padBD[0x3];
    vu0_v4 mtx[3];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} A_003C92E0;

typedef s32 (*Probe_003C92E0)(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32, s32 *, f32, s32, vu0_v4 *);

static __inline__ void vzero_003C92E0(vu0_v4 *v) {
    qzero(v);
}

void func_L09_003C92E0(u8 *moby) {
    vu0_v4 offset;
    vu0_v4 hit_point;
    vu0_v4 oldpos;
    vu0_v4 tilt;
    vu0_v4 vel;
    u8 *list[12];
    vu0_v4 shove;
    vu0_v4 outv[4];
    f32 tmp;
    s32 out;
    G_003C92E0 *pvars;
    /* FAKEMATCH: dead initialisers of o/c/yaw0 dropped so the extra pin insns keep the gcse hash bucket count (spill-slot order). */
    A_003C92E0 *vehicle;
    C_003C92E0 *motion;
    S_003C92E0 *handling = 0;
    M_003C92E0 *pad;
    E_003C92E0 *u = 0;
    u8 *e = 0;
    u8 *r = 0;
    u8 *base = 0;
    f32 *camera_yaw;
    s32 reversing;
    s32 i;
    s32 j = 0;
    s32 n = 0;
    f32 yaw0;
    f32 speed = 0.0f;
    f32 speed_ratio = 0.0f;
    f32 top_speed = 0.0f;
    f32 a = 0.0f;
    f32 b = 0.0f;
    f32 turn_rate = 0.0f;
    f32 turn_scale = 0.0f;

    vehicle = (A_003C92E0 *)moby;
    reversing = 0;
    pad = 0;
    camera_yaw = 0;
    pvars = vehicle->g;
    yaw0 = vehicle->fF8;
    motion = pvars->c;
    out = 0;
    if (pvars->s == 0) {
        return;
    }
    handling = pvars->s;
    if (vehicle->fBC == 0xB && (pvars->f710 & 8)) {
        return;
    }
    base = (u8 *)D_L09_001E009C;
    for (i = 0; i < 7; i++) {
        if (pvars->f7B4[i] != -1) {
            e = base + (pvars->f7B4[i] << 8);
            *(s32 *)(e + 0x98) = *(s32 *)(*(u8 **)(e + 0x24) + 0x10);
        }
    }
    if (pvars->f7B0 != -1) {
        u = ((E_003C92E0 *)(D_L09_001E009C + (pvars->f7B0 << 8)))->f68;
        if (u->f54 != 0) {
            u->f54->f98 = *(s32 *)(u->f54->f24 + 0x10);
            func_003C7C38(u->f54);
        }
    }
    if (vehicle->f20 == 3) {
        ((H_003C92E0 *)D_001A4BE0)->f25C0->f9C = -1;
        func_003C7C38(((H_003C92E0 *)D_001A4BE0)->f25C0);
    }
    /* FAKEMATCH: c/o->mtx pinned to $4/$5 and the vel copy through a $3 temp, with a volatile barrier before the
     * store, so retail's order (move a0; lq; addiu fp; lwc1 f20; lui/lw s2; jal; sq in the delay slot) comes out. */
    {
        register void *r4 __asm__("$4") = motion;
        register void *r5 __asm__("$5") = vehicle->mtx;
        register vu0_q t __asm__("$3") = *(vu0_q *)&((H_003C92E0 *)D_001A4BE0)->vel;
    a = ((H_003C92E0 *)D_001A4BE0)->f2838;
    camera_yaw = &((H_003C92E0 *)D_001A4BE0)->yaw;
    pad = (M_003C92E0 *)D_001D52FC;
        __asm__ volatile(""); /* FAKEMATCH: barrier, sq after the m load */
        *(vu0_q *)&vel = t;
        func_0038D5B0(r4, r5);
    }
    if (motion->f138 < 0.0f) {
        reversing = 1;
    }
    *(vu0_q *)&oldpos = *(vu0_q *)&vehicle->pos;
    for (j = 0; j < 4; j++) {
        vzero_003C92E0(&pvars->v660[j]);
    }
    top_speed = handling->f0C;
    if (vehicle->f20 == 2) {
        yaw0 = *camera_yaw;
        tmp = vel.x * a * handling->f18;
        if (motion->f128) {
            tmp = tmp * 0.15f;
        }
        if (reversing) {
            *camera_yaw = func_0038DB00(vehicle->fF8, tmp * 0.017453292f * 0.020000001f);
        } else {
            *camera_yaw = func_0038DAB8(vehicle->fF8, tmp * 0.017453292f * 0.020000001f);
        }
        if ((pad->f1A0 & 0x40) && !(pvars->f710 & 8)) {
            pvars->f78C += 1;
            a = handling->f30;
            b = handling->f34;
            if (D_001D545C == 0x15CC || D_001D545C == 0xBC2 || D_001D545C == 0x18) {
                if ((pad->f1A0 & 4) || (pvars->f710 & 2)) {
                    if (func_0038CB00_003C92E0(&pvars->f71E) != 0) { /* per-caller name: the file declares func_0038CB00 void, retail tests its return */
                        pvars->f710 &= ~2;
                    }
                    a = a + a;
                    top_speed = handling->f10;
                }
            }
            if (pad->f1A0 & 4) {
                top_speed = top_speed * 0.8f;
            }
            if (pvars->f713) {
                a = 0.12f;
                b = 0.1f;
                top_speed = 23.5f;
            }
            func_L01_004482A0(&motion->f138, &pvars->f6D4, top_speed * 0.020000001f, a * 1.44f, b * 1.44f, handling->f2C * 0.00040000002f);
        } else {
            pvars->f78C -= 2;
        }
        if (!(pvars->f710 & 1) && (pad->f1A0 & 4) && 0.05f < fabs_asm(vel.x)) {
            pvars->f710 |= 1;
            pvars->f70C = vehicle->fF8;
            pvars->f71C = 0;
        }
        if ((((pad->f1A0 & 0x80) && !(pvars->f710 & 8)) || ((pvars->f710 & 8) && 0.0f < motion->f138)) && motion->f128 == 0) {
            if (motion->f138 <= 0.0f) {
                func_L01_004482A0(&motion->f138, &pvars->f6D4, handling->f14 * 0.020000001f, handling->f3C * 1.44f, handling->f40 * 1.44f, handling->f38 * 0.00040000002f);
            } else if ((pad->f1A0 & 0x40) && !(pvars->f710 & 8)) {
                func_L01_004482A0(&motion->f138, &pvars->f6D4, handling->f0C * 0.6f * 0.020000001f, handling->f30 * 1.44f, handling->f34 * 1.44f, handling->f2C * 0.00040000002f);
            } else {
                func_L01_004482A0(&motion->f138, &pvars->f6D4, 0.0f, handling->f54 * 1.44f, handling->f58 * 1.44f, handling->f50 * 0.00040000002f);
            }
        }
        if (!(pad->f1A0 & 0xC0)) {
            func_L01_004482A0(&motion->f138, &pvars->f6D4, 0.0f, handling->f48 * 1.44f, handling->f4C * 1.44f, handling->f44 * 0.00040000002f);
        }
    } else if (motion->f128 == 0) {
        func_L01_004482A0(&motion->f138, &pvars->f6D4, 0.0f, handling->f54 * 1.44f, handling->f58 * 1.44f, handling->f50 * 0.00040000002f);
    }
    if (motion->f138 < 0.0f) {
        reversing = 1;
        speed = -motion->f138;
    } else {
        speed = motion->f138;
    }
    if ((reversing == 0 && motion->f138 < 0.0015f) || (vehicle->f20 != 2 && fabs_asm(motion->f138) < 0.0025f)) {
        speed = 0.0f;
        motion->f138 = speed;
    }
    speed_ratio = speed / (top_speed * 0.020000001f);
    if (1.0f < speed_ratio) {
        speed_ratio = 1.0f;
    }
    if (vehicle->f20 != 2) {
        a = handling->f70;
    } else if (motion->f128) {
        a = handling->f74;
    } else {
        tmp = func_L01_004451A8(fabs_asm(vel.x));
        if (pvars->f710 & 1) {
            pvars->f71C += 1;
            a = func_003C4088(handling->f70, handling->f74, tmp);
        } else if (pvars->f71A < 0x11 && pvars->f700 < handling->f80) {
            a = handling->f7C;
        } else if (0.5f < speed_ratio) {
            a = func_003C4088(handling->f70, handling->f78, tmp);
        } else {
            a = handling->f70;
        }
    }
    tmp = func_0038DBA0(vehicle->fF8, func_0038D160(motion->vel.x, motion->vel.y));
    if (a < pvars->f6D8) {
        func_003C4138(&pvars->f6D8, a, pvars->f700 * 5.0f * 1.44f);
    } else {
        func_003C4138(&pvars->f6D8, a, pvars->f700 * 1.44f);
    }
    a = handling->f1C * 1.44f;
    b = handling->f20 * 1.44f;
    if ((pvars->f710 & 1) && 17.0f < (f32)pvars->f71C) {
        if (motion->f12A >= 0x16 || speed_ratio < 0.5f || handling->f70 * 0.15f <= pvars->f6D8) {
            tmp = func_0038DBA0(vehicle->fF8, pvars->f70C);
            pvars->f710 &= ~1;
            if (pvars->f71C >= 9 && 0.43633232f < tmp) {
                pvars->f710 |= 2;
                pvars->f71E = 0x19;
            }
        }
    }
    turn_rate = func_003C4088(handling->f04 * 0.017453292f * 0.020000001f, handling->f00 * 0.017453292f * 0.020000001f, speed_ratio);
    turn_scale = (1.0f - speed_ratio) + 1.0f;
    if (1.9f < turn_scale) {
        turn_scale = 1.9f;
    }
    a = a * turn_scale;
    if (reversing) {
        a = a * 0.5f;
        turn_rate = turn_rate * 0.5f;
    }
    if (speed < handling->f08 * 0.020000001f) {
        tmp = speed / (handling->f08 * 0.020000001f);

        if (pvars->f714) {
            if (tmp < 0.7f) {
                tmp = 0.7f;
            }
        } else {
            if (tmp < 0.25f) {
                tmp = 0.25f;
            }
        }
        tmp = tmp * tmp;
        turn_rate = turn_rate * tmp;
    }
    if (pvars->f710 & 1) {
        a = a * 1.15f;
        turn_rate = turn_rate * 1.15f;
    }
    if (turn_rate < 0.00034906587f) {
        turn_rate = 0.00034906587f;
    }
    func_003C4138(&pvars->f6F8, turn_rate, 0.0069813174f);
    if (vehicle->f20 == 2) {
        if (motion->f128) {
            if (yaw0 == *camera_yaw) {
                motion->fD8 -= motion->fD8 * 0.020000001f;
                if (fabs_asm(motion->fD8) < 0.001f) {
                    motion->fD8 = 0.0f;
                }
                vehicle->fF8 = func_0038DAB8(vehicle->fF8, motion->fD8);
            } else {
                tmp = motion->fD8;
                func_L01_00448728(&vehicle->fF8, *camera_yaw, &tmp, a, b, pvars->f6F8, 0);
                if (tmp != 0.0f) {
                    motion->fD8 = tmp;
                }
            }
        } else {
            func_L01_00448728(&vehicle->fF8, *camera_yaw, &motion->fD8, a, b, pvars->f6F8, 0);
        }
    } else {
        motion->fD8 -= motion->fD8 * 0.020000001f;
        if (fabs_asm(motion->fD8) < 0.005f) {
            motion->fD8 = 0.0f;
        }
        vehicle->fF8 = func_0038DAB8(vehicle->fF8, motion->fD8);
    }
    vec_sub_ab(&motion->vel, &motion->vel, &pvars->f6A0);
    tmp = 0.0f;
    if (motion->f128) {
        a = func_0038D160(motion->vel.x, motion->vel.y);
    } else {
        tmp = -vehicle->fF4;
        if (reversing) {
            a = func_0038DAB8(vehicle->fF8, 3.1415927f);
        } else {
            a = vehicle->fF8;
        }
    }
    func_00382760(&offset, speed, a, tmp);
    func_0038CE20(&offset, &offset, pvars->f6D8);
    vec_add_ab(&motion->vel, &motion->vel, &offset);
    if (motion->f128) {
        a = 9.0f;
        if (pvars->f713 == 0) {
            a = handling->f24;
        }
        motion->vel.z -= a * 0.00040000002f;
        func_L01_0040E728(&motion->vel, &motion->vel, speed);
    } else {
        motion->vel.z -= handling->f28 * 0.00040000002f;
        if (motion->vel.z < handling->f28 * -3.0f * 0.020000001f) {
            motion->vel.z = handling->f28 * -3.0f * 0.020000001f;
        }
        func_L01_0040E6B8(&motion->vel, &motion->vel, speed);
    }
    *(vu0_q *)&pvars->v620 = *(vu0_q *)&motion->vel;
    pvars->f6A0 -= pvars->f6A0 * 0.07000001f;
    if (fabs_asm(pvars->f6A0) < 0.001f) {
        pvars->f6A0 = 0.0f;
    }
    pvars->f6A4 -= pvars->f6A4 * 0.07000001f;
    if (fabs_asm(pvars->f6A4) < 0.001f) {
        pvars->f6A4 = 0.0f;
    }
    pvars->f6A8 -= pvars->f6A8 * 0.07000001f;
    if (fabs_asm(pvars->f6A8) < 0.001f) {
        pvars->f6A8 = 0.0f;
    }
    vec_add_ab(&motion->vel, &motion->vel, &pvars->f6A0);
    n = func_003D4D00(&vehicle->pos, 4.0f, 0, moby, 0);
    for (i = 0; i < n; i++) {
        if (func_003C4B50(D_L09_001ED940[i]) != 0) {
            if (func_L01_0040E548(D_L09_001ED940[i] + 0x10, &vehicle->pos) < 4.0f) {
                shove.x = func_0038D098(vehicle->fF8) * 0.2f;
                shove.y = func_0038D0B0(vehicle->fF8) * 0.2f;
                shove.z = 0.0f;
                func_L01_00446A70(D_L09_001ED940[i], moby, 0x10000, &vehicle->pos, &shove, 1.0f);
            }
        }
    }
    pvars->f714 = 0;
    pvars->f7AF = 0;
    pvars->f7AF |= ((Probe_003C92E0)func_L09_003C8740)(moby, &vehicle->pos, &motion->vel, &hit_point, fabs_asm(motion->f138), 0.2f, &out, 1.5f, 0, &outv[0]);
    pvars->f7AF |= ((Probe_003C92E0)func_L09_003C8740)(moby, &vehicle->pos, &motion->vel, &hit_point, fabs_asm(motion->f138), 0.2f, &out, 1.5f, 1, &outv[1]) << 1;
    pvars->f7AF |= ((Probe_003C92E0)func_L09_003C8740)(moby, &vehicle->pos, &motion->vel, &hit_point, fabs_asm(motion->f138), 0.2f, &out, 1.5f, 2, &outv[2]) << 2;
    /* FAKEMATCH: a0, &v10 and the raw c->f138 pinned to $4/$7/$f12 and tied in one empty asm, so the fourth
     * probe call sets up lw a3; move a0; ...; lwc1 f12; addiu t1; lw t0; abs.s; jal; lw t2 as in retail. */
    {
        register u8 *r4 __asm__("$4") = moby;
        register vu0_v4 *r7 __asm__("$7") = &hit_point;
        register f32 f12 __asm__("$f12") = motion->f138;
        __asm__("" : "+r"(r4), "+r"(r7), "+f"(f12));
        pvars->f7AF |= ((Probe_003C92E0)func_L09_003C8740)(r4, &vehicle->pos, &motion->vel, r7, __builtin_fabsf(f12), 0.2f, &out, 1.5f, 3, &outv[3]) << 3;
    }
    vec_add_ab(&vehicle->pos, &vehicle->pos, &motion->vel);
    func_L09_003C8158((u8 *)pvars);
    if (motion->f128) {
        if (!reversing) {
            func_0038CE20(&offset, &D_L09_001D9B60, -0.0015f);
            vec_add_ba(&pvars->v660[0], &pvars->v660[0], &offset);
            vec_add_ab(&pvars->v660[1], &pvars->v660[1], &offset);
        }
        motion->f12A += 1;
        if (motion->f12A >= 0x12) {
            pvars->f71A = 0;
        }
    } else {
        pvars->f71A += 1;
        if (pvars->f71A > 1000) {
            pvars->f71A = 1000;
        }
        if (motion->f12A >= 0x1A) {
            pvars->f700 = handling->f84;
        }
        func_003C4138(&pvars->f700, handling->f80, handling->f88 * 0.020000001f);
        motion->f12A = 0;
        pvars->f6DC = vehicle->pos.z;
    }
    for (j = 0; j < 4; j++) {
        vec_sub_ba(&offset, &D_L09_001DE8D0[j], &D_L09_001DE950);
        func_0038CE90(&tilt, &pvars->v660[j], &offset);
        pvars->f650 = func_0038DAB8(pvars->f650, tilt.x);
        pvars->f654 = func_0038DAB8(pvars->f654, tilt.y);
        pvars->f658 = func_0038DAB8(pvars->f658, tilt.z);
    }
    pvars->f650 -= pvars->f650 * 0.40000004f;
    if (fabs_asm(pvars->f650) < 0.0005f) {
        pvars->f650 = 0.0f;
    }
    pvars->f654 -= pvars->f654 * 0.40000004f;
    if (fabs_asm(pvars->f654) < 0.0005f) {
        pvars->f654 = 0.0f;
    }
    pvars->f658 -= pvars->f658 * 0.20000002f;
    if (fabs_asm(pvars->f658) < 0.0005f) {
        pvars->f658 = 0.0f;
    }
    vehicle->fF0 = func_0038DAB8(vehicle->fF0, pvars->f650);
    if (0.9f < fabs_asm(vehicle->fF0)) {
        if (vehicle->fF0 < -0.9f) {
            vehicle->fF0 = -0.9f;
            if (pvars->f650 < 0.0f) {
                pvars->f650 = 0.0f;
            }
        } else if (0.9f < vehicle->fF0) {
            vehicle->fF0 = 0.9f;
            if (0.0f < pvars->f650) {
                pvars->f650 = 0.0f;
            }
        }
    }
    vehicle->fF4 = func_0038DAB8(vehicle->fF4, pvars->f654);
    if (0.9f < fabs_asm(vehicle->fF4)) {
        if (vehicle->fF4 < -0.9f) {
            vehicle->fF4 = -0.9f;
            if (pvars->f654 < 0.0f) {
                pvars->f654 = 0.0f;
            }
        } else if (0.9f < vehicle->fF4) {
            vehicle->fF4 = 0.9f;
            if (0.0f < pvars->f654) {
                pvars->f654 = 0.0f;
            }
        }
    }
    vehicle->fF8 = func_0038DAB8(vehicle->fF8, pvars->f658);
    if (vehicle->f20 == 2) {
        *(vu0_q *)&((H_003C92E0 *)D_001A4BE0)->pos = *(vu0_q *)&vehicle->pos;
        *(vu0_q *)&((H_003C92E0 *)D_001A4BE0)->rot = *(vu0_q *)&vehicle->fF0;
        *(vu0_q *)((u8 *)((H_003C92E0 *)D_001A4BE0)->f25C0 + 0x10) = *(vu0_q *)&vehicle->pos;
        *(vu0_q *)((u8 *)((H_003C92E0 *)D_001A4BE0)->f25C0 + 0xF0) = *(vu0_q *)&vehicle->fF0;
        *(vu0_q *)&((H_003C92E0 *)D_001A4BE0)->campos = *(vu0_q *)&vehicle->pos;
        ((H_003C92E0 *)D_001A4BE0)->campos.z += 0.5f;
    }
    if (pvars->f7B0 != -1) {
        r = *(u8 **)(D_L09_001E009C + (pvars->f7B0 << 8) + 0x68);
        if (*(u8 **)(r + 0x54) != 0) {
            *(s32 *)(*(u8 **)(r + 0x54) + 0x98) = 0;
        }
    }
    if (vehicle->f20 == 3) {
        ((H_003C92E0 *)D_001A4BE0)->f25C0->f9C = 0;
        func_003C7C38(((H_003C92E0 *)D_001A4BE0)->f25C0);
    }
    for (i = 0; i < 7; i++) {
        if (pvars->f7B4[i] != -1) {
            ((E_003C92E0 *)(D_L09_001E009C + (pvars->f7B4[i] << 8)))->f98 = 0;
        }
    }
}
/* localdecomp:end func_L09_003C92E0 */

/* localdecomp:start func_L09_003CA6A8 */
extern void func_0038D750(void *, s32, f32);


/* Poses the joints of hover pod i (0 or 1) from how far its suspension probe is compressed, when
   that value has changed. */
void func_L09_003CA6A8(S_003CA6A8 *pvars, s32 probe) {
    f32 compression;
    f32 sign;
    s32 first_joint;
    s32 t;
    f32 angle;
    s32 o;
    s32 q;
    s32 r;

    compression = pvars->a[probe];
    if (__builtin_fabsf(compression - pvars->c[probe]) < 0.0005f) {
        return;
    }
    sign = 1.0f;
    first_joint = 0;
    if (probe == 0) {
        first_joint = 8;
    } else if (probe == 1) {
        sign = -1.0f;
        first_joint = 0xB;
    }
    angle = compression * sign;
    pvars->c[probe] = pvars->a[probe];
    o = first_joint << 6;
    q = o + (s32)pvars;
    q += 0x1F0;
    func_0038D750((void *)q, 0, angle);
    q = o + (s32)pvars;
    q += 0x230;
    func_0038D750((void *)q, 0, -angle);
    r = o + (s32)pvars;
    r += 0x270;
    func_0038D750((void *)r, 0, compression * 0.42f);
    t = first_joint + 2;
    *(f32 *)((s32)pvars + (t << 6) + 0x200) = 1.0f;
    *(f32 *)((s32)pvars + (t << 6) + 0x204) = 1.0f;
    *(f32 *)((s32)pvars + (t << 6) + 0x208) = 1.0f - compression * 1.15f;
}
/* localdecomp:end func_L09_003CA6A8 */

/* localdecomp:start func_L09_003CA7E8 */
extern void func_0038D750(void *, s32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);


/* Same as the previous for suspension probes 2 and 3, with one of the joints following its angle
   through a spring. */
void func_L09_003CA7E8(S_003CA7E8 *pvars, s32 probe) {
    u8 *s = (u8 *)pvars;
    f32 compression;
    f32 sign;
    f32 angle;
    s32 joint;
    f32 *p;
    f32 *q;
    u8 *t;

    compression = pvars->a[probe];
    if (__builtin_fabsf(compression - pvars->b[probe]) < 0.001f) {
        return;
    }
    sign = 1.0f;
    joint = 0;
    p = 0;
    q = 0;
    if (probe == 2) {
        p = (f32 *)(s + 0x6E0);
        q = (f32 *)(s + 0x6E4);
    } else if (probe == 3) {
        sign = -1.0f;
        joint = 4;
        p = (f32 *)(s + 0x6E8);
        q = (f32 *)(s + 0x6EC);
    }
    angle = compression * sign;
    pvars->b[probe] = pvars->a[probe];
    func_0038D750(pvars->m[joint].f10, 0, angle);
    func_L01_00448728(p, angle * sign, q, 0.050400004f, 0.072000004f, 0.0f, 0);
    func_0038D750(pvars->m[joint + 1].f10, 2, *p);
    func_0038D750(pvars->m[joint + 2].f10, 1, compression * 0.32f);
    t = s + (joint + 2) * 64;
    *(f32 *)(t + 0x200) = 1.0f;
    *(f32 *)(t + 0x204) = 1.0f;
    *(f32 *)(t + 0x208) = 1.0f - compression * 1.15f;
}
/* localdecomp:end func_L09_003CA7E8 */

/* localdecomp:start func_L09_003CA998 */
#include "vu0.h"

__asm__(".extern D_L09_001DE9A0, 4");
extern f32 D_L09_001DE9A0;
__asm__(".extern D_L09_001DE9A4, 4");
extern f32 D_L09_001DE9A4;
__asm__(".extern D_L09_001DE9A8, 4");
extern f32 D_L09_001DE9A8;
__asm__(".extern D_L09_001DE9B0, 4");
extern f32 D_L09_001DE9B0;
__asm__(".extern D_L09_001DE9B4, 4");
extern f32 D_L09_001DE9B4;
extern f32 D_L09_001A6E40[];
extern void func_003A52A0(s32, s32, void *);
extern float func_003824E0(float, float);
extern void func_0038CE20(void *, void *, f32);
extern int func_00382498(int, int);
extern void func_L09_003C7DF8(u8*a0, f32*a1, s32 n2, s32 n3, s32 n1);
extern s32 func_0038CAD0(void *);
extern float func_0038DAB8(float, float);
extern f32 func_L01_00448728(void*, f32, void*, f32, f32, f32, s32);
extern void func_003C3FC0(void *, void *);
extern void func_L09_003CA6A8(S_003CA6A8*p, s32 i);
extern void func_L09_003CA7E8(S_003CA7E8*s0, s32 idx);
/* Updates the hover vehicle's moving parts each frame: eases the steering and lean angles onto
   their joints and poses the four pods. In state 11 it also tips the vehicle, lowers it and
   throws up splashes, probably as it sinks. */
void func_L09_003CA998(M_003CA998 *vehicle) {
    V_003CA998 offset;
    V_003CA998 part;
    P_003CA998 *pvars = vehicle->f68;
    G_003CA998 *motion = pvars->f6D0;

    if (vehicle->fBC == 11) {
        if (motion->f2E8 >= 0x94) {
            if (motion->f2E8 == 0x96) {
                func_003A52A0(10, 0, vehicle);
            }
            func_0038CE20(&offset, &vehicle->fC0, func_003824E0(-1.5f, 1.5f));
            func_0038CE20(&part, &vehicle->fD0, func_003824E0(-1.5f, 1.5f));
            vec_add_ba(&offset, &offset, &part);
            func_0038CE20(&part, &vehicle->fE0, func_003824E0(-1.0f, 0.0f));
            vec_add_ab(&offset, &offset, &part);
            func_L09_003C7DF8(vehicle, &offset, 5, func_00382498(0x14, 0x23), 2);
        }
        vehicle->fF0 += 0.003f;
        vehicle->fF4 += 0.003f;
        vehicle->f18 -= 0.01f;
        motion->f310 = 0.0f;
        qzero(&motion->f270);
        func_0038CAD0(&motion->f2E8);
    }
    pvars->f6F4 = motion->f310 * D_L09_001DE9A0;
    pvars->f6F0 = func_0038DAB8(pvars->f6F0, pvars->f6F4);
    if (vehicle->f20 == 2) {
        func_L01_00448728((s32)&pvars->f74C, D_L09_001A6E40[0] * D_L09_001DE9A8, (s32)&pvars->f750,
                          D_L09_001DE9B0 * 0.017453292f * 0.00040000002f, D_L09_001DE9B4 * 0.017453292f * 0.00040000002f, 0.0f, 0);
        if (D_L09_001DE9A4 < pvars->f74C) {
            pvars->f74C = D_L09_001DE9A4;
        }
        if (pvars->f74C < -D_L09_001DE9A4) {
            pvars->f74C = -D_L09_001DE9A4;
        }
    }
    qzero(&offset);
    offset.x = pvars->f6F0;
    offset.y = pvars->f74C;
    func_003C3FC0(pvars->f2B0, &offset);
    qzero(&offset);
    offset.x = pvars->f6F0;
    offset.y = -pvars->f74C;
    func_003C3FC0(pvars->f3B0, &offset);
    func_L09_003CA6A8(pvars, 0);
    func_L09_003CA6A8(pvars, 1);
    func_L09_003CA7E8(pvars, 2);
    func_L09_003CA7E8(pvars, 3);
}
/* localdecomp:end func_L09_003CA998 */
