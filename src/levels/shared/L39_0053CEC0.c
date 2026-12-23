#include "common.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void func_L39_005FE358(u8 *, u8 *, void *, s32, f32);
extern u8 *D_L39_0024BF5C;
extern void func_0038CF68(void *, void *, f32);

/* declared by functions of L39_0053C2A0.c, which this file was cut from */
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);

/* localdecomp:start func_L39_0053CEC0 */
typedef struct { u8 b[8]; } S8_0053CEC0;
extern S8_0053CEC0 D_L39_0024ADF0 __attribute__((section(".data")));
extern void func_L39_005FF198(u8 *, u8 *, f32 *);
extern f32 func_0038CE68(void *, void *);
extern void func_L39_005FE358(u8 *, u8 *, void *, s32, f32);
extern s32 func_L39_00620CF8(u8 *, s32);
extern void func_003C2F58(u8 *, s32, u8 *);
extern f32 func_0038DAB8(f32, f32);
extern void func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
extern f32 func_L39_005B44C8(void);

/* Draw callback of the held weapon of class 0x10A5: draws the landing marker (in another color
   when the surface does not face up) and, while the weapon is out, the layered glows at its tip. */
void func_L39_0053CEC0(u8 *moby) {
    f32 up[4];
    S8_0053CEC0 colour;
    u8 tip[16];
    u8 *pvars;
    u8 *player;
    u8 *r;

    if (moby == 0) {
        return;
    }
    if (*(s16 *)(moby + 170) != 4261) {
        return;
    }
    if (moby[32] == 254) {
        return;
    }
    if (moby[32] == 253) {
        return;
    }
    pvars = *(u8 **)(moby + 104);
    if (pvars == 0) {
        return;
    }
    player = *(u8 **)(pvars + 80);
    func_L39_005FF198(player, pvars, up);
    if (func_0038CE68(pvars + 16, up) <= 0.9f) {
        *(s32 *)(pvars + 72) = 0;
    } else {
        *(s32 *)(pvars + 72) = 1;
    }
    colour = D_L39_0024ADF0;
    if (*(s32 *)(pvars + 68) != 0 && player[6676] != 0) {
        if (*(s32 *)(pvars + 72) != 0) {
            func_L39_005FE358(pvars, pvars + 16, 0, 1, 1.0f);
        } else {
            func_L39_005FE358(pvars, pvars + 16, &colour, 1, 1.0f);
        }
    }
    if (func_L39_00620CF8(player, -1) == 0) {
        return;
    }
    r = *(u8 **)(player + 9508);
    if (r == 0) {
        return;
    }
    if (((r[52] ^ 1) & 1) == 0) {
        return;
    }
    if (*(s16 *)(player + 9352) != 0) {
        return;
    }
    func_003C2F58(moby, 1, tip);
    *(f32 *)(pvars + 84) = func_0038DAB8(*(f32 *)(pvars + 84), 0.01745329238f);
    func_003D9508(tip, 57, 0x50505050, 1, 0.25f, 0.0f, func_0038DAB8(*(f32 *)(pvars + 84) * 2.5f, 0.0f));
    func_003D9508(tip, 42, 0x307F2040, 1, 0.25f, 0.0f, func_0038DAB8(-*(f32 *)(pvars + 84) * 1.5f, 0.0f));
    func_003D9508(tip, 44, 0x307F2040, 1, 0.25f, 0.0f, func_0038DAB8(*(f32 *)(pvars + 84), 0.0f));
    func_003D9508(tip, 49, 0x30FF7F00, 1, 0.18f, 0.0f, *(f32 *)(pvars + 84) * 0.5f);
    func_003D9508(tip, 49, 0x30FF7F, 1, 0.18f, 0.0f, *(f32 *)(pvars + 84) * -0.5f);
    func_003D9508(tip, 47, 0x607F7F7F, 1, 0.06f, 0.0f, func_L39_005B44C8());
}
/* localdecomp:end func_L39_0053CEC0 */

/* localdecomp:start func_L39_0053D1C0 */
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);

/* Fills the fire message of the class 0x10A5 weapon moby: two sequence bytes from the local
   player, and when message[3] is 8 also the throw velocity, limited to length 0.4. */
void func_L39_0053D1C0(u8 *moby, u8 *message) {
    u8 *pvars = *(u8 **)(moby + 104);
    u8 *player = *(u8 **)(pvars + 80);
    s32 d;
    s32 e;
    f32 *velocity;
    f32 *out_velocity;

    if (player != 0 && player[0x1A14] != 0) {
        e = player[0x44EE];
        d = player[0x44ED];
        if (e == 3) {
            d += 2;
        } else {
            d += 1;
        }
        d = d % 256;
        e = (e + 1) % 4;
        *(s32 *)(message + 8) = (d << 8) | e;
        if (message[3] == 8) {
            velocity = (f32 *)(pvars + 32);
            if (0.40000004f < func_0038CEA8(velocity)) {
                func_0038CF68(velocity, velocity, 0.40000004f);
            }
            out_velocity = (f32 *)(message + 24);
            out_velocity[0] = *(f32 *)(pvars + 32);
            out_velocity[1] = velocity[1];
            out_velocity[2] = velocity[2];
        }
    }
}
/* localdecomp:end func_L39_0053D1C0 */

/* localdecomp:start func_L39_0053D2C0 */
typedef int U128_0053D2C0 __attribute__((mode(TI)));
typedef union { U128_0053D2C0 q; f32 f[4]; } Vec4_0053D2C0;

extern s32 D_L39_00241128;
__asm__(".extern D_L39_00241128, 16");
extern u8 *D_L39_0024BF5C;
extern s32 D_001D72AC_sda;

extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
extern void func_L03_003DA010(s32);
extern void func_L01_00451290(void *, void *, s32);
extern void func_L01_004515D8(void *, void *, s32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L03_003F6A80(void *, void *, void *, s32, s32);
extern s32 func_L39_005BE900(void *, s32, f32);
extern void func_L01_00404A10(void (*)(void *), void *);
extern void func_L03_00300DA0(void *);
extern void func_L03_00300F50(void *);

/* Update of a placed object that may be tied to another moby (index at pvars +0x3C): while that
   moby is alive it is hidden with collision off, and it comes back once that moby is gone.
   Classes 0x323, 0x19C4 and 0x2F6 turn slowly; when in view it queues its draw callback. */
void func_L39_0053D2C0(u8 *moby) {
    u8 *pvars;
    u8 *linked;
    s32 i;
    s32 linked_index;
    u16 flags;
    Vec4_0053D2C0 v;
    s32 link_index;
    u8 *link;
    pvars = *(u8 **)(moby + 0x68);
    if (D_L39_00241128 == 2) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        flags = *(u16 *)(moby + 0x34) | 0x1000;
        *(u16 *)(moby + 0x34) = flags;
        if (*(s32 *)(pvars + 0x30) != -1 ||
            !((linked_index = *(s32 *)(pvars + 0x3C)) == -1 || (linked = D_L39_0024BF5C + linked_index * 256) == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD)) {
            moby[0x30] = 0xFF;
            *(u16 *)(moby + 0x34) = flags | 0x41;
            moby[0x20] = 2;
        } else {
            func_L01_0043B9E8(moby, 0xC0, 0xC0, 0xC0);
            for (i = 0; i < 4; i++) {
                func_L03_003DA010(i);
            }
            if (D_001D72AC_sda != 0) {
                *(u16 *)(moby + 0x34) |= 0x100;
                func_L01_00451290(moby, &v, 1);
                func_L01_004515D8(moby + 0xC0, &v, 0);
            }
            moby[0x20] = 1;
        }
        break;
    case 1:
        if (*(s16 *)(moby + 0xAA) == 0x323 || *(s16 *)(moby + 0xAA) == 0x19C4 || *(s16 *)(moby + 0xAA) == 0x2F6) {
            *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.062831856f);
        }
        break;
    case 2:
        link_index = *(s32 *)(pvars + 0x3C);
        if (link_index != -1) {
            link = D_L39_0024BF5C + link_index * 256;
            if (link == 0 || link[0x20] == 0xFE || link[0x20] == 0xFD) {
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x1000) & 0xFFBE;
                func_L03_003F6A80(moby, moby + 0x10, moby + 0xF0, 0, 0);
                *(s32 *)(pvars + 0x30) = -1;
                moby[0x20] = 0;
            }
        }
        break;
    }
    v.q = *(U128_0053D2C0 *)(moby + 0x10);
    v.f[3] = 2.0f;
    if (func_L39_005BE900(&v, 0, 64.0f) > 0) {
        if (*(s16 *)(moby + 0xAA) != 0x2F6) {
            func_L01_00404A10(func_L03_00300DA0, moby);
        } else {
            func_L01_00404A10(func_L03_00300F50, moby);
        }
    }
}
/* localdecomp:end func_L39_0053D2C0 */
