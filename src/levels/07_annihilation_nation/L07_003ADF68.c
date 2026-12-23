#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L07_003ADF68 */
extern u8 D_L07_001D66B0[8];

extern void func_L07_003AE410(u8 *);
extern void func_L07_003AE618(u8 *);
extern s32 func_0038CB00(u8 *);
extern void func_L07_003AEAA0(s32, s32);
extern void func_L07_003AF010(u8 *, void *, void *);
extern void func_L07_003AEF58();
extern void func_L07_003AEF78(u8 *, void *);
extern void func_L07_003AF0B0(u8 *, void *, f32);
extern void func_L07_003AF2B8(u8 *, s32, f32);
extern s32 func_L07_003AED20(u8 *);
extern void func_L07_003AED80(u8 *);
extern s32 func_L07_00331008(u8 *, u8 *);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L03_0032FAF0(void *, void *, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void func_L07_003315B0(void *);
extern s32 func_003A52A0(s32, s32, void *);

/* Update of the arena's hovering enemy. It runs the state machine: fly into the arena, circle
   the controller until it gets the group's attack token, line up, spin up its animation, charge
   the target, and explode after being knocked away. */
void func_L07_003ADF68(u8 *moby) {
    u8 *pvars;
    vu0_v4 point;
    vu0_v4 *point_ptr;

    if (moby[0x20] == 0) {
        func_L07_003AE410(moby);
    }
    func_L07_003AE618(moby);
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        if (func_0038CB00(pvars + 0x24E) != 0) {
            func_L07_003AEAA0((s32)moby, 3);
        }
        break;
    case 3:
        func_L07_003AEAA0((s32)moby, 4);
        /* fall through */
    case 4:
        func_L07_003AF010(moby, pvars + 0x260, func_L07_003AEF58);
        if (func_L01_0040E570(moby + 0x10, *(u8 **)(pvars + 0x240) + 0x10) < 484.0f) {
            pvars[0x25E] = 1;
            func_L07_003AEAA0((s32)moby, 6);
        }
        break;
    case 6:
        func_L07_003AED80(moby);
        if (func_L07_00331008(*(u8 **)(pvars + 0x240), moby) != 0) {
            func_L07_003AEAA0((s32)moby, 7);
        }
        break;
    case 7:
        if (func_L07_003AED20(moby) != 0) {
            func_L03_0032FAF0(&point, pvars + 0x220, *(f32 *)(pvars + 0x254), 2.5f);
            func_L07_003AF010(moby, &point, func_L07_003AEF78);
            if (func_L01_0040E570(moby + 0x10, pvars + 0x220) < 9.0f) {
                func_L07_003AEAA0((s32)moby, 8);
            }
        }
        break;
    case 8:
        func_L07_003AF010(moby, moby + 0x10, func_L07_003AEF58);
        if (func_L07_003AED20(moby) != 0) {
            if (moby[0x60] & 2) {
                func_L07_003AEAA0((s32)moby, 9);
            }
        }
        break;
    case 9:
        func_L07_003AF010(moby, moby + 0x10, func_L07_003AEF58);
        *(f32 *)(moby + 0x48) = 1.0f - (f32) * (s16 *)(pvars + 0x284) / 42.0f;
        if (func_L07_003AED20(moby) != 0) {
            if (func_0038CB00(pvars + 0x284) != 0) {
                func_L07_003AEAA0((s32)moby, 10);
            }
        }
        break;
    case 10:
        if (func_L07_003AED20(moby) != 0) {
            func_L07_003AEF78(moby, pvars + 0x220);
            func_L07_003AF0B0(moby, D_L07_001D66B0, 0.0f);
            func_L07_003AF2B8(moby, 0, 0.0f);
            if (func_L01_0040E570(moby + 0x10, pvars + 0x220) > 225.0f) {
                func_L07_003AEAA0((s32)moby, 7);
            }
        }
        break;
    /* Knocked away: it flies along the velocity at pvars +0xD0, spinning, until the timer runs
       out or it hits something. */
    case 14: {
        u8 *position = moby + 0x10;
        *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.50265485f);
        point_ptr = &point;
        vec_add_ba(moby + 0x10, moby + 0x10, pvars + 0xD0);
        point = *(vu0_v4 *)(moby + 0x10);
        point.z = point.z + 0.8f;
        if (func_0038CB00(pvars + 0x284) != 0 || func_L01_003FB640(point_ptr, 0, moby, 0.9f) != 0) {
            func_L01_003303B8(position, 0, 5, 0xA, 0xA, 3, 0x14, 0, 0.3f, 0.0f, (f32)pvars[0x135], 1.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_00451FE0(moby, 0x1F, D_L07_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
                              1.0f, 1.0f, 0, 3);
            func_L07_003315B0(moby);
            func_003A52A0(2, 0, moby);
        }
        break;
    }
    }
}
/* localdecomp:end func_L07_003ADF68 */

/* localdecomp:start func_L07_003AE410 */
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    f32 f34;
    u8 pad38[8];
    f32 f40;
    u8 pad44[0x18];
    f32 f5c;
    f32 f60;
    u8 pad64[0xB8];
    s32 f11c;
    f32 hp;
    s16 life;
    u8 pad126[14];
    u8 d0;
    u8 d1;
    u8 d2;
    u8 pad137[0x39];
    u8 b170;
    u8 b171;
    u8 b172;
    u8 pad173[0x35];
    u8 b1a8;
    u8 pad1a9[0x9B];
    void (*cb244)(int *);
    void (*cb248)(s32);
    s16 h24c;
    u8 pad24e[15];
    u8 b25d;
    u8 pad25e[1];
    u8 b25f;
} Vars_003AE410;

extern s32 func_L07_003C1AF8(u8 *);
extern f32 func_L07_003C1B40(s32);
extern void func_L01_00446058(void *, s32, s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
void func_L07_003AECD8(int *);
void func_L07_003AECA8(s32);

/* Initializes the hovering enemy: scales health and damage by the arena mode (changing class in
   modes 1 and 3), sets its movement tuning and its activate and reset callbacks, then resets it. */
void func_L07_003AE410(u8 *moby) {
    Vars_003AE410 *pvars = *(Vars_003AE410 **)(moby + 0x68);
    s32 kind = func_L07_003C1AF8(moby);
    u8 *health_block = (u8 *)pvars + 0x120;
    f32 scale = func_L07_003C1B40(kind);

    *(s16 *)(health_block + 4) = pvars->life * scale;
    pvars->hp = *(s16 *)(health_block + 4);
    health_block[0x14] = pvars->d0 * scale;
    health_block[0x15] = pvars->d1 * scale;
    health_block[0x16] = pvars->d2 * scale;
    if (kind == 1 || kind == 3) {
        func_L01_00446058(moby, 0x1D88, 0x19D2);
    }
    health_block[0x28] = 20;
    *(f32 *)(health_block + 0x10) = 0.25f;
    health_block[9] = 0;
    health_block[0x2A] = 14;
    pvars->f11c = 0;
    pvars->b170 = 5;
    pvars->b1a8 = 255;
    pvars->b171 = 255;
    pvars->b172 = 255;
    pvars->f30 = 0.8f;
    pvars->f34 = -0.3f;
    pvars->f40 = 3.1415927f;
    pvars->f60 = 0.7853982f;
    pvars->f5c = 0.00392f;
    func_L01_0045BD78(moby, 0.0048f, 0.24000001f, 0.0025132743f, 0.12566371f);
    pvars->cb244 = func_L07_003AECD8;
    pvars->cb248 = func_L07_003AECA8;
    pvars->b25d = 6;
    pvars->h24c = -1;
    pvars->b25f = 7;
    func_L07_003AECA8((s32)moby);
}
/* localdecomp:end func_L07_003AE410 */

/* localdecomp:start func_L07_003AE618 */
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
extern u8 D_L07_001E1EC0[];
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L07_003333F8(s32, f32, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L07_003315B0(void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L01_004AAC98(s32, s32, void *, s32);
extern void func_L07_00331158(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
void func_L07_003AEAA0(s32, s32);

/* Per-frame upkeep of the hovering enemy: on losing all health it is either flung along the
   hit's push (state 14) or explodes at once. In states 8 to 10 it sinks towards half a unit
   above the controller. */
void func_L07_003AE618(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    f32 health_before;
    f32 pitch;
    f32 yaw;
    f32 max_pitch;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1 || moby[0x20] == 0xE) {
        return;
    }
    health_before = *(f32 *)(pvars + 0x120);
    hit = (u8 *)func_L01_00447490(moby, 0x10000, 0);
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        func_L07_003333F8(*(s32 *)(pvars + 0x240), health_before, *(f32 *)(pvars + 0x120));
    }
    if (*(s32 *)(pvars + 0x108) == 1) {
        func_L01_00451FE0(moby, 0x1F, D_L07_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_003303B8(moby + 0x10, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_L07_003315B0(moby);
    } else {
        if (*(f32 *)(pvars + 0x120) <= 0.0f) {
            if (hit != 0 && 0.0f < func_0038CE68(hit + 0x10, hit + 0x10)) {
                pitch = -func_0038D160(func_0038CED8(hit + 0x10), *(f32 *)(hit + 0x18));
                max_pitch = 0.34906584f;
                if (max_pitch < pitch) {
                    pitch = max_pitch;
                } else if (pitch < 0.0f) {
                    pitch = 0.0f;
                }
                yaw = func_0038D160(*(f32 *)(hit + 0x10), *(f32 *)(hit + 0x14));
                func_00382760(pvars + 0xD0, 1.2f, yaw, pitch);
                func_L07_003AEAA0((s32)moby, 0xE);
                return;
            }
            func_L01_003303B8(moby + 0x10, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_004AAC98(2, 0, moby, 0x19D2);
            func_L07_003315B0(moby);
            return;
        }
        if (pvars[0x14E] != 0 || pvars[0x150] != 0 || pvars[0x12E] == 2) {
            func_L07_003315B0(moby);
            return;
        }
    }
    func_L07_00331158(moby);
    if ((u8)(moby[0x20] - 8) < 3) {
        if (*(f32 *)(*(u8 **)(pvars + 0x240) + 0x18) + 0.5f < *(f32 *)(moby + 0x18)) {
            *(f32 *)(pvars + 0x280) = *(f32 *)(pvars + 0x280) + 0.00392f;
            *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x280);
            if (*(f32 *)(moby + 0x18) < *(f32 *)(*(u8 **)(pvars + 0x240) + 0x18) + 0.5f) {
                *(f32 *)(moby + 0x18) = *(f32 *)(*(u8 **)(pvars + 0x240) + 0x18) + 0.5f;
            }
        } else {
            *(s32 *)(pvars + 0x280) = 0;
        }
    } else {
        *(s32 *)(pvars + 0x280) = 0;
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L07_001E1EC0, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L07_003AE618 */

/* localdecomp:start func_L07_003AEAA0 */
typedef int Quad_003AEAA0 __attribute__((mode(TI)));
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L07_003AF240(void *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Puts the hovering enemy into a state: sets its flight tuning, animation and timers to match.
   State 4 also aims it at the controller. */
void func_L07_003AEAA0(s32 moby_ptr, s32 state) {
    u8 *moby = (u8 *)moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);

    switch (state) {
    case 1:
        break;
    case 2:
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        break;
    case 3:
        break;
    case 4:
        *(s32 *)(pvars + 0x68) |= 0x404;
        *(f32 *)(pvars + 0x50) = 0.0048f;
        *(f32 *)(pvars + 0x54) = 0.0048f;
        *(f32 *)(pvars + 0x58) = 0.24000001f;
        *(u16 *)(moby + 0x34) |= 0x5000;
        *(Quad_003AEAA0 *)(pvars + 0x260) = *(Quad_003AEAA0 *)(*(u8 **)(pvars + 0x240) + 0x10);
        *(f32 *)(pvars + 0x268) = *(f32 *)(moby + 0x18);
        break;
    case 5:
        break;
    case 6:
        *(s32 *)(pvars + 0x68) |= 0x414;
        *(f32 *)(pvars + 0x50) = 0.0048f;
        *(f32 *)(pvars + 0x54) = 0.0048f;
        *(f32 *)(pvars + 0x58) = 0.24000001f;
        func_L07_003AF240(moby);
        break;
    case 7:
        *(s32 *)(pvars + 0x68) = (*(s32 *)(pvars + 0x68) | 0x404) & ~0x10;
        *(f32 *)(pvars + 0x50) = 0.024f;
        *(f32 *)(pvars + 0x58) = 0.6f;
        *(f32 *)(pvars + 0x54) = 0.024f;
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 2);
        }
        break;
    case 8:
        if (moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, 2);
        }
        break;
    case 9:
        if (moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, 2);
        }
        *(s16 *)(pvars + 0x284) = 42;
        break;
    case 10:
        *(f32 *)(pvars + 0x50) = 0.0016000001f;
        *(f32 *)(pvars + 0x58) = 0.060000002f;
        *(f32 *)(pvars + 0x54) = 0.0016000001f;
        if (moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, 2);
        }
        break;
    case 11:
    case 12:
    case 13:
        break;
    case 14:
        *(s16 *)(pvars + 0x284) = 25;
        break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L07_003AEAA0 */
