#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L36_003A7F38 */
__asm__(".extern D_L36_001DEA9C, 4");
__asm__(".extern D_L36_001DEA4C, 4");
__asm__(".extern D_L36_001DEA54, 4");
__asm__(".extern D_L36_001DEA80, 4");
__asm__(".extern D_L36_001DEA50, 4");
__asm__(".extern D_L36_001DEAA8, 4");
__asm__(".extern D_L36_001DEA64, 4");
__asm__(".extern D_L36_001DEA58, 4");
__asm__(".extern D_L36_001DEAAC, 4");
__asm__(".extern D_L36_001DEA60, 4");
__asm__(".extern D_L36_001DEAA0, 4");
__asm__(".extern D_L36_001DEA6C, 4");
__asm__(".extern D_L36_001DEA74, 4");
__asm__(".extern D_L36_001DEA70, 4");
__asm__(".extern D_L36_001DEA78, 4");
__asm__(".extern D_L36_001DEA7C, 4");
__asm__(".extern D_L36_001DEAA4, 4");
__asm__(".extern D_L36_001DEA5C, 4");
__asm__(".extern D_L36_001DEAB0, 4");
__asm__(".extern D_L36_001DEA68, 4");
__asm__(".extern D_L36_001DEA94, 4");
__asm__(".extern D_L36_001DEA90, 4");
__asm__(".extern D_L36_001DEA88, 4");
__asm__(".extern D_L36_001DEA84, 4");
__asm__(".extern D_L36_001DEA8C, 4");
extern s32 D_L36_001DEA9C;
extern f32 D_L36_001DEA4C;
extern s32 D_L36_001DEA54;
extern f32 D_L36_001DEA80;
extern f32 D_L36_001DEA50;
extern f32 D_L36_001DEAA8;
extern f32 D_L36_001DEA64;
extern f32 D_L36_001DEA58;
extern f32 D_L36_001DEAAC;
extern f32 D_L36_001DEA60;
extern s32 D_L36_001DEAA0;
extern s32 D_L36_001DEA6C;
extern s32 D_L36_001DEA74;
extern f32 D_L36_001DEA70;
extern f32 D_L36_001DEA78;
extern f32 D_L36_001DEA7C;
extern s32 D_L36_001DEAA4;
extern f32 D_L36_001DEA5C;
extern f32 D_L36_001DEAB0;
extern s32 D_L36_001DEA68;
extern f32 D_L36_001DEA94;
extern f32 D_L36_001DEA90;
extern s32 D_L36_001DEA88;
extern f32 D_L36_001DEA84;
extern f32 D_L36_001DEA8C;
extern s32 D_L36_001DF6C0;
extern u8 D_L36_001E9560[];
extern u8 D_001A4C60[];
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L01_00456250(u8 *);
extern void func_L01_00456230(u8 *, s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_L05_00441508(f32, f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_0038CAD0(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_003A52A0(s32, s32, u8 *);
extern f32 func_0038CEA8(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038CF00(u8 *, u8 *);
extern void func_L01_004AA7E8(u8 *, s32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L31_003478E8(u8 *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void func_L36_003A85A8(u8 *);
/* Updates a flying vid-comic enemy (probably): it waits to be triggered, patrols between random
   points, pauses facing the hero, charges past him, and is stunned when it hits something; after
   its last stun it goes back to waiting. */
void func_L36_003A7F38(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 point0, point1, delta, back;
    f32 scale, k;
    s32 hit;
    u8 state;
    func_003C2F58(moby, 0, &point0);
    func_003C2F58(moby, 1, &point1);
    switch (*(u8 *)(moby + 0x20)) {
    case 1: {
        f32 hero_yaw, yaw_gap, phase;
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(pvars + 0x7C) = D_L36_001DEA9C;
        }
        vec_sub_ba(&delta, D_001A4C60, moby + 0x10);
        func_0038CF68(&delta, &delta, 1.0f);
        hero_yaw = func_0038D160(delta.x, -delta.z);
        yaw_gap = fabs_asm(func_0038DB00(hero_yaw, *(f32 *)(pvars + 0x70)));
        if (yaw_gap < D_L36_001DEA4C) {
            *(f32 *)(pvars + 0x70) = hero_yaw;
        } else {
            *(f32 *)(pvars + 0x70) = func_L05_00441508(*(f32 *)(pvars + 0x70), hero_yaw, D_L36_001DEA4C / yaw_gap);
        }
        phase = (f32)(D_L36_001DF6C0 % D_L36_001DEA54) / (f32)D_L36_001DEA54;
        *(f32 *)(pvars + 0x74) = D_L36_001DEA80;
        scale = func_003C4088(D_L36_001DEA50, D_L36_001DEA50, func_0038D098(func_0038DB48(phase)) * 0.5f + 0.5f);
        k = D_L36_001DEAA8;
        if (func_0038CAD0(pvars + 0x7C) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
    /* Charge: the target is set beyond the hero; hitting something between the two model points
       stuns it. */
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            func_003A52A0(1, 0, moby);
            *(s32 *)(pvars + 0x7C) = 0;
            vec_sub_ba(&delta, D_001A4C60, moby + 0x10);
            func_0038CF68(&delta, &delta, func_0038CEA8(&delta) + D_L36_001DEA64);
            vec_add_ab(pvars + 0x60, &delta, moby + 0x10);
        }
        scale = D_L36_001DEA58;
        k = D_L36_001DEAAC;
        *(f32 *)(pvars + 0x74) = D_L36_001DEA80;
        if (func_003D3CB0(&point0, &point1, 2, moby, 0) == 0) {
            break;
        }
        if (*(s32 *)(pvars + 0x7C) == 0) {
            *(s32 *)(pvars + 0x7C) = 1;
            func_003A52A0(2, 0, moby);
        }
        if (D_L36_001DEA60 < func_0038CF00(D_L36_001E9560, (u8 *)&point1) / func_0038CF00((u8 *)&point0, (u8 *)&point1)) {
            qzero(pvars + 0x50);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    /* Stunned: shakes by pitching back and forth and counts down the stuns left. */
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            s32 hits_left;
            *(s32 *)(pvars + 0x7C) = D_L36_001DEAA0;
            hits_left = *(s32 *)(pvars + 0x78) - 1;
            *(s32 *)(pvars + 0x78) = hits_left;
            if (hits_left <= 0) {
                func_L01_004450F0(moby, 4, -1);
            }
        }
        k = 0.0f;
        scale = k;
        if (*(s32 *)(pvars + 0x7C) % D_L36_001DEA6C < D_L36_001DEA74) {
            f32 lim = D_L36_001DEA78;
            f32 y = *(f32 *)(pvars + 0x74) + D_L36_001DEA70;
            *(f32 *)(pvars + 0x74) = y;
            if (lim < y) {
                *(f32 *)(pvars + 0x74) = y + (D_L36_001DEA7C - lim);
            }
        } else {
            *(f32 *)(pvars + 0x74) = D_L36_001DEA80;
        }
        if (func_0038CAD0(pvars + 0x7C) != 0) {
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 0x42:
        func_L01_004561B8(moby);
        if (func_L01_00456250(moby) != 0) {
            func_L01_00456230(moby, 0);
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(pvars + 0x7C) = D_L36_001DEAA4;
        }
        k = 0.0f;
        scale = k;
        if (func_0038CAD0(pvars + 0x7C) != 0) {
            func_L01_004450F0(moby, 0x42, -1);
        }
        break;
    case 0:
        qzero(pvars + 0x50);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
        func_L01_004AA7E8(moby, 1);
        func_L01_004450F0(moby, 0x42, -1);
        break;
    /* Patrol: flies to random points in the hero's plane, bouncing off what it hits. */
    case 5:
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(pvars + 0x7C) = 0;
            func_003A52A0(1, 0, moby);
            *(u16 *)(moby + 0x96) = 0;
        }
        scale = D_L36_001DEA5C;
        k = D_L36_001DEAB0;
        func_0038CAD0(pvars + 0x90);
        hit = func_003D3CB0(&point0, &point1, 2, moby, 0);
        if (hit != 0 || *(s32 *)(pvars + 0x90) != 0) {
            vec_sub_ba(&back, &point0, &point1);
            vec_add_ab(pvars + 0x60, &point0, &back);
            func_0038CE20(pvars + 0x50, &back, func_0038CE68(&back, pvars + 0x50) / func_0038CE68(&back, &back));
            *(s32 *)(pvars + 0x7C) = 0;
            if (hit != 0) {
                *(s32 *)(pvars + 0x90) = D_L36_001DEA68;
            }
            *(f32 *)(pvars + 0x74) = D_L36_001DEA80;
        } else {
            if (*(s32 *)(pvars + 0x7C) == 0) {
                *(f32 *)(pvars + 0x60) = func_003824E0(*(f32 *)(pvars + 0x80), *(f32 *)(pvars + 0x84));
                *(f32 *)(pvars + 0x64) = *(f32 *)(D_001A4C60 + 4);
                *(f32 *)(pvars + 0x68) = *(f32 *)(pvars + 0x88);
                *(s32 *)(pvars + 0x7C) = 1;
            }
            if (func_0038D098(*(f32 *)(pvars + 0x70)) < 0.0f) {
                if (0.0f < func_0038D098(func_0038DB48(*(f32 *)(pvars + 0x70) + D_L36_001DEA94))) {
                    if ((*(u8 *)(moby + 0x34) ^ 1) & 1) {
                        func_003A52A0(0, 0, moby);
                    }
                }
            }
            if (func_0038CF00(moby + 0x10, pvars + 0x60) < D_L36_001DEA90 || D_L36_001DEA88 < *(u16 *)(moby + 0x96)) {
                func_L01_004450F0(moby, 1, -1);
            }
            {
                f32 hero_yaw = func_0038DB48(*(f32 *)(pvars + 0x70) + D_L36_001DEA94);
                *(f32 *)(pvars + 0x74) = D_L36_001DEA80;
                *(f32 *)(pvars + 0x70) = hero_yaw;
            }
        }
        *(u16 *)(moby + 0x96) += 1;
        break;
    }
    state = *(u8 *)(moby + 0x20);
    if (state != 0x42 && state != 4 && (*(u8 *)(moby + 0x94) != 0x42 || *(u16 *)(moby + 0x96) >= 2)) {
        vec_sub_ba(&delta, pvars + 0x60, moby + 0x10);
        func_0038CF68(&delta, &delta, scale);
        vec_add_ab(pvars + 0x50, pvars + 0x50, &delta);
        func_L31_003478E8(moby, moby + 0x10, pvars + 0x50, 0.0f, D_L36_001DEA84, k, k, k, D_L36_001DEA8C, 0.0f, 0);
    }
    func_L36_003A85A8(moby);
}
/* localdecomp:end func_L36_003A7F38 */

/* localdecomp:start func_L36_003A85A8 */
extern u8 D_001A4BE0[];
extern u8 *D_L36_001DFC00;
extern void func_0038CF68(void *, void *, f32);
extern void func_L32_00347FE8(u8 *, void *, f32, f32, s32, s32, s32, s32, s32);
extern s32 func_00382380(u8 *, s32, s32);
__asm__(".extern D_L36_001DEA98, 4");
extern f32 D_L36_001DEA98;
/* Common end of that enemy's update: keeps it in the hero's plane, applies its yaw and pitch,
   lets it affect the hero in most states, and puts it back at the center of its cuboid if it
   leaves it. */
void func_L36_003A85A8(u8 *moby) {
    u8 *hero_base = D_001A4BE0;
    u8 *pvars;
    u8 state;
    vu0_v4 to_hero;
    *(f32 *)(moby + 0x14) = *(f32 *)(hero_base + 0x84);
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(moby + 0xF4) = *(f32 *)(pvars + 0x70);
    *(f32 *)(moby + 0xF0) = *(f32 *)(pvars + 0x74);
    *(u16 *)(moby + 0x96) += 1;
    state = *(u8 *)(moby + 0x20);
    if (state != 0x42 && state != 4 && state != 0 && state != 5) {
        vec_sub_ba(&to_hero, hero_base + 0x80, moby + 0x10);
        func_0038CF68(&to_hero, &to_hero, 1.0f);
        func_L32_00347FE8(moby, &to_hero, (f32)*(u8 *)(pvars + 0x14), D_L36_001DEA98, 0, 1, 0, 0, 0);
    }
    if (func_00382380(moby + 0x10, *(s32 *)(pvars + 0x8C), 0) == 0) {
        *(u128_t *)(moby + 0x10) = *(u128_t *)(D_L36_001DFC00 + *(s32 *)(pvars + 0x8C) * 0x80 + 0x30);
    }
}
/* localdecomp:end func_L36_003A85A8 */

/* localdecomp:start func_L36_003A86B8 */
extern s32 D_L36_001DEAD4;
extern s32 func_L01_00456250(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L36_003A87C0(u8 *);
extern s32 func_0038CAD0(u8 *);
/* Updates a particle jet that can be switched off by triggering it: it emits, and while
   triggered it has no collision and winds down over its timer. */
void func_L36_003A86B8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        *(s32 *)(pvars + 0x10) = D_L36_001DEAD4;
        *(s32 *)(pvars + 0xC) = 0;
        *(u8 *)(moby + 0x31) = 0;
        *(u16 *)(moby + 0x34) |= 1;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_00456250(moby) != 0) {
            *(s32 *)(moby + 0x98) = 0;
            func_L01_004450F0(moby, 2, -1);
        }
        func_L36_003A87C0(moby);
        break;
    case 2:
        if (func_L01_00456250(moby) == 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            func_L01_004450F0(moby, 1, -1);
        }
        if (func_0038CAD0(pvars + 0x10) == 0) {
            func_L36_003A87C0(moby);
        }
        break;
    }
}
/* localdecomp:end func_L36_003A86B8 */

/* localdecomp:start func_L36_003A87C0 */
__asm__(".extern D_L36_001DEAC8, 4");
__asm__(".extern D_L36_001DEAD4, 4");
__asm__(".extern D_L36_001DEAB8, 4");
__asm__(".extern D_L36_001DEAC0, 4");
__asm__(".extern D_L36_001DEAD0, 4");
__asm__(".extern D_L36_001DEAC4, 4");
__asm__(".extern D_L36_001DEAB4, 4");
__asm__(".extern D_L36_001DEABC, 4");
__asm__(".extern D_L36_001DEACC, 4");
extern f32 D_L36_001DEAC8;
extern s32 D_L36_001DEAD4;
extern f32 D_L36_001DEAB8;
extern f32 D_L36_001DEAC0;
extern f32 D_L36_001DEAD0;
extern f32 D_L36_001DEAC4;
extern f32 D_L36_001DEAB4;
extern s32 D_L36_001DEABC;
extern s32 D_L36_001DEACC;
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Emits the jet's particles: a rate scaled by the remaining timer builds up, and each whole unit
   spawns one rising sprite near the moby in the color held in its pvars. */
void func_L36_003A87C0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 velocity, position;
    s32 color;
    f32 size;
    *(f32 *)(pvars + 0xC) = *(f32 *)(pvars + 0xC) + D_L36_001DEAC8 * (f32)*(s32 *)(pvars + 0x10) / (f32)D_L36_001DEAD4;
    if (1.0f < *(f32 *)(pvars + 0xC)) {
        do {
            f32 spread = D_L36_001DEAB8;
            *(f32 *)(pvars + 0xC) = *(f32 *)(pvars + 0xC) - 1.0f;
            *(u128_t *)&position = *(u128_t *)(moby + 0x10);
            position.x = position.x + func_003824E0(-spread, spread);
            position.z = position.z + func_003824E0(-D_L36_001DEAB8, D_L36_001DEAB8);
            qzero(&velocity);
            velocity.z = D_L36_001DEAD0;
            color = (*(s32 *)(pvars + 8) << 16) | (*(s32 *)(pvars + 4) << 8) | *(s32 *)pvars;
            size = func_003824E0(D_L36_001DEAC0, D_L36_001DEAC4);
            func_L01_004713C8(&position, &velocity, D_L36_001DEABC, color, func_00382498(-4, 4), 0x80, 0, size,
                              0.0f, D_L36_001DEAB4, D_L36_001DEACC);
        } while (1.0f < *(f32 *)(pvars + 0xC));
    }
}
/* localdecomp:end func_L36_003A87C0 */

/* localdecomp:start func_L36_003A8920 */
__asm__(".extern D_L36_001DEADC, 4");
__asm__(".extern D_L36_001DEAE0, 4");
__asm__(".extern D_L36_001DEAE4, 4");
__asm__(".extern D_L36_001DEAE8, 4");
__asm__(".extern D_L36_001DEAD8, 4");
extern s32 D_L36_001DEADC;
extern f32 D_L36_001DEAE0;
extern f32 D_L36_001DEAE4;
extern s32 D_L36_001DEAE8;
extern f32 D_L36_001DEAD8;
__asm__(".extern D_L36_001E1FB0, 16");
extern u8 D_L36_001E1FB0;
extern f32 D_L36_001E1FB4;
extern void func_L03_0034B218(f32, u8 *, s32, s32, s32, void *);
extern void func_L36_003A8AB0(u8 *, u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_003A52A0(s32, s32, u8 *);
extern s32 func_0038CAD0(u8 *);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L30_0034C8A8(u8 *, u8 *);
extern void func_L01_0044E820(u8 *, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L36_003A8CF8(u8 *);
/* Updates a destructible spinning particle source (probably): sets up the shared emitter once,
   spins, and when destroyed (state 0x42) emits for 67 frames while fading out. */
void func_L36_003A8920(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 emitter_ready;
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        emitter_ready = D_L36_001DEADC;
        *(s32 *)(pvars + 0x50) = 0;
        if (emitter_ready == 0) {
            D_L36_001DEADC = 1;
            func_L03_0034B218(D_L36_001DEAE0, &D_L36_001E1FB0, 0x11, 8, D_L36_001DEAE8, (void *)func_L36_003A8AB0);
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 0x42:
        if (func_L01_004561B8(moby) != 0) {
            func_003A52A0(1, 0, moby);
            *(s32 *)(pvars + 0x54) = 0x43;
        }
        if (func_0038CAD0(pvars + 0x54) == 0) {
            if (*(s32 *)(pvars + 0x54) == 0x32) {
                func_003A52A0(0, 0, moby);
            }
            *(u8 *)(moby + 0x23) = (s32)((f32)*(s32 *)(pvars + 0x54) * 128.0f / 80.0f);
            D_L36_001E1FB4 = func_003C4088(D_L36_001DEAE4, D_L36_001DEAE0, (f32)*(s32 *)(pvars + 0x54) / 80.0f);
            func_L30_0034C8A8(&D_L36_001E1FB0, moby);
        }
        break;
    case 1:
        if (*(s32 *)(pvars + 0x58) != 0) {
            func_L01_0044E820(moby, 0x80000080);
        }
        *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), D_L36_001DEAD8);
        break;
    }
    func_L36_003A8CF8(moby);
}
/* localdecomp:end func_L36_003A8920 */

/* localdecomp:start func_L36_003A8AB0 */
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382498(s32, s32);
extern f32 func_003C4088(f32, f32, f32);
/* Particle update for that emitter: places a particle at random in a disc above the owner, lets
   it rise, and sets its color (alpha from its remaining life) and size. */
void func_L36_003A8AB0(u8 *particle, u8 *info) {
    u8 *owner;
    u8 *pvars;
    f32 angle;
    f32 radius;
    vu0_v4 offset;
    s32 n;
    if (info == 0) {
        return;
    }
    owner = *(u8 **)info;
    n = *(s32 *)(info + 4);
    pvars = *(u8 **)(owner + 0x68);
    if (owner == 0 || n == 0) {
        return;
    }
    if (*(u16 *)(info + 0xA) & 1) {
        angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        radius = func_003824E0(0.0f, 1.5f);
        *(u128_t *)(particle + 0x10) = *(u128_t *)(owner + 0x10);
        *(f32 *)(particle + 0x18) = *(f32 *)(particle + 0x18) + 2.0f;
        offset.x = func_0038D098(angle) * radius;
        offset.z = func_0038D0B0(angle) * radius;
        offset.y = 0.0f;
        vec_add_ab(particle + 0x10, particle + 0x10, &offset);
    }
    *(f32 *)(particle + 0x18) = *(f32 *)(particle + 0x18) + 0.015f;
    if (*(u16 *)(info + 0xA) & 1) {
        if (*(s32 *)(pvars + 0x58) != 0) {
            s32 blue, green, red;
            blue = func_00382498(0, 0x40);
            green = func_00382498(0, 0x40);
            red = func_00382498(0x40, 0x80);
            *(s32 *)(particle + 4) = ((s32)((f32)*(s16 *)(particle + 0xA) * 128.0f / (f32)*(s16 *)(info + 8)) << 24) | (blue << 16) | (green << 8) | red;
        } else {
            s32 blue, green, red;
            blue = func_00382498(0, 0x40);
            green = func_00382498(0x60, 0x80);
            red = func_00382498(0, 0x40);
            *(s32 *)(particle + 4) = ((s32)((f32)*(s16 *)(particle + 0xA) * 128.0f / (f32)*(s16 *)(info + 8)) << 24) | (blue << 16) | (green << 8) | red;
        }
    }
    *(u8 *)(particle + 8) = (s32)(f32)*(u8 *)(info + 0xE);
    *(f32 *)(particle + 0xC) = func_003C4088(315000.0f, 42000.0f, (f32)*(s16 *)(particle + 0xA) / (f32)*(s16 *)(info + 8));
}
/* localdecomp:end func_L36_003A8AB0 */

/* localdecomp:start func_L36_003A8CF8 */
/* Ps2EeAs only uses $gp for this if it knows the size before the use. */
__asm__(".extern D_L36_001DEAEC, 4");
extern f32 D_L36_001DEAEC;
extern u8 D_001A4C60[];
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern void func_003C4A40(u8 *, u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern f32 func_0038CF00(u8 *, u8 *);
/* Applies pending damage to the moby's health (with a hit flash and cooldown) and switches it to
   state 0x42 when health runs out or the hero comes within D_L36_001DEAEC. */
void func_L36_003A8CF8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit = func_L01_00447490(moby, 0x10000, 0);
    f32 damage;
    if (hit != 0) {
        *(u8 *)(moby + 0xA8) = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (0.0f < damage) {
            if (*(u8 *)(moby + 0x20) != 0x42) {
                if (*(s32 *)(pvars + 0x50) <= 0) {
                    *(s32 *)(pvars + 0x50) = 0xC;
                    *(u8 *)(pvars + 0x47) = 0xFF;
                    *(f32 *)pvars = *(f32 *)pvars - damage;
                    func_003C4A40(moby, pvars + 0x40);
                    if (*(f32 *)pvars <= 0.0f) {
                        func_L01_004450F0(moby, 0x42, -1);
                    }
                }
            }
        }
    }
    if (func_0038CF00(D_001A4C60, moby + 0x10) < D_L36_001DEAEC) {
        if (*(u8 *)(moby + 0x20) != 0x42) {
            func_L01_004450F0(moby, 0x42, -1);
        }
    }
}
/* localdecomp:end func_L36_003A8CF8 */
