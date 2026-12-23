#include "common.h"

/* localdecomp:start func_L24_003A6BA8 */
typedef int u128_003A6BA8 __attribute__((mode(TI)));

__asm__(".extern D_001DE300, 4");
extern s32 D_001DE300;
extern u8 D_001CD0C0[];
extern s32 D_L24_001DF0C0;
extern s32 D_L24_002CF5B0[];
extern s32 D_L24_001DD574;

extern void func_L24_003A8998(u8 *);
extern void func_L24_003A75F0(u8 *, u8 *);
extern s32 func_L24_003A8898(u8 *);
extern void func_L24_003A7CE8(u8 *, u8 *);
extern void func_L24_003A7558(s32 *, s32 *);
extern void func_L24_003A85F0(void);
extern void func_L24_003A8668(u8 *);
extern void func_L24_003A8118(void);
extern void func_L24_003A7FD8(u8 *, u8 *);
extern void func_L24_003A76B8(u8 *, u8 *, s32, s32);
extern void func_L24_003A7750(u8 *, u8 *);
extern void func_L24_003A7AA8(u8 *, u8 *);
extern void func_L24_003A79F0(u8 *, u8 *);
extern void func_L24_003A88E8(u8 *);
extern void func_L24_003A7870(u8 *, u8 *, s32);
extern void func_L01_003D4C00(void);
extern void func_L01_00412708(void);
extern void func_L01_0047C990(s32 a0, s32 idx, u8 flag, f32 f);
extern void func_003C2880(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_0038CB78(void *, s32, s32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern s32 func_L01_00454370(void *, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_0044E1B8(void *, f32);
extern f32 func_L01_004395E0(void *);

/* Per-frame update of a museum character that the player of another controller can drive: finds
   a connected pad, walks and spins it, and turns button presses into its attacks and animations,
   with a health bar. When pvars+0x950 is 1 it runs as a static display instead. */
void func_L24_003A6BA8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 dpad_x;
    s32 dpad_y;
    s32 normal_aim;
    s32 hit_flags;
    s32 i;
    u32 pressed;

    if (*(s32 *)(pvars + 0x950) == 1) {
        func_L24_003A8998(moby);
        return;
    }
    if (D_L24_001DF0C0 < 10) {
        func_L24_003A75F0(moby, pvars);
    }
    if (D_L24_002CF5B0[0] != 5) {
        return;
    }
    func_L01_0047C990(0, 1, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
    if (D_L24_001DD574 > 80) {
        D_L24_001DD574 = 0;
    }
    if (D_L24_001DD574 != 0) {
        D_L24_001DD574 = D_L24_001DD574 + 1;
        ((void (*)(u8 *))func_L01_003D4C00)(moby);
        *(u128_003A6BA8 *)(moby + 0x10) = *(u128_003A6BA8 *)(pvars + 0x910);
        func_L01_004450F0(moby, 0, 1);
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 3);
        }
        *(f32 *)(pvars + 0x30) = *(s16 *)(pvars + 0x34);
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        *(s16 *)(pvars + 0x198) = 0;
        return;
    }
    dpad_x = 0;
    normal_aim = 1;
    dpad_y = 0;
    if (func_L24_003A8898(moby)) {
        func_003C2880(moby);
        return;
    }
    func_L24_003A7CE8(moby, pvars);
    if (*(f32 *)(moby + 0x10) < 273.0f) {
        *(f32 *)(moby + 0x10) = 273.0f;
    }
    if (284.0f < *(f32 *)(moby + 0x10)) {
        *(f32 *)(moby + 0x10) = 284.0f;
    }
    switch (moby[0x95]) {
    case 0:
        *(u128_003A6BA8 *)(pvars + 0x910) = *(u128_003A6BA8 *)(moby + 0x10);
        for (i = 1; i < 8; i++) {
            if (D_001CD0C0[i * 0x5C0 + 0x558] != 0) {
                D_001DE300 = i;
                break;
            }
        }
        if (D_001DE300 == 0) {
            return;
        }
        func_L01_004450F0(moby, 0, 1);
        func_0038CB78(pvars + 0x990, 0, 0x80);
        break;
    case 1:
        func_L24_003A7558(&dpad_x, &dpad_y);
        if (dpad_x > 0) {
            *(f32 *)(pvars + 0x948) = 0.0f;
        } else {
            *(f32 *)(pvars + 0x948) = 3.1415927f;
        }
        func_L01_00448890(moby + 0xF8, *(f32 *)(pvars + 0x948), pvars + 0x944, 0.31415927f, 0.31415927f, 0.34906587f, 0);
        break;
    case 4:
        if (dpad_x > 0) {
            *(f32 *)(pvars + 0x948) = 1.5707964f;
        } else {
            *(f32 *)(pvars + 0x948) = 4.712389f;
        }
        func_L01_00448890(moby + 0xF8, *(f32 *)(pvars + 0x948), pvars + 0x944, 0.31415927f, 0.31415927f, 0.34906587f, 0);
        break;
    case 3:
        if (dpad_x > 0) {
            *(f32 *)(pvars + 0x948) = 0.0f;
        } else {
            *(f32 *)(pvars + 0x948) = 3.1415927f;
        }
        func_L01_00448890(moby + 0xF8, *(f32 *)(pvars + 0x948), pvars + 0x944, 0.31415927f, 0.31415927f, 0.34906587f, 0);
        break;
    case 5:
        hit_flags = func_L01_00454370(moby, pvars + 0x160);
        if (hit_flags & 1) {
            D_L24_001DD574++;
            ((void (*)(u8 *))func_L01_003D4C00)(moby);
            *(u128_003A6BA8 *)(moby + 0x10) = *(u128_003A6BA8 *)(pvars + 0x910);
            func_L01_004450F0(moby, 0, 1);
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 3);
            }
            *(f32 *)(pvars + 0x30) = *(s16 *)(pvars + 0x34);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(s16 *)(pvars + 0x198) = 0;
            return;
        }
        if (hit_flags & 2) {
            func_L01_004450F0(moby, 0, 1);
        }
        break;
    }

    switch (moby[0x20]) {
    case 11:
        *(u16 *)(moby + 0x96) += 7;
        func_L01_00404808(func_L24_003A85F0, moby);
        if ((f32)*(u16 *)(moby + 0x96) >= 180.0f) {
            func_L24_003A8668(moby);
            if ((f32)*(u16 *)(moby + 0x96) >= 220.0f) {
                func_L01_004450F0(moby, 12, -1);
            }
        }
        break;
    case 10:
        {
            u8 *p = D_001CD0C0 + D_001DE300 * 0x5C0;
            if (*(u32 *)(p + 0x1A4) & 0x20) {
                func_L01_004450F0(moby, 11, -1);
                break;
            }
        }
    case 0:
    case 12:
        if (dpad_y == 1) {
            *(u16 *)(moby + 0x96) += 5;
            if (*(u16 *)(moby + 0x96) >= 360) {
                *(u16 *)(moby + 0x96) = 0;
            }
            normal_aim = 0;
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 5);
            }
            if (moby[0x20] == 10) {
                func_L01_00404808(func_L01_00412708, moby);
            } else if (moby[0x20] != 12) {
                func_L01_004450F0(moby, 10, -1);
            }
        } else {
            if (moby[0x20] != 0) {
                func_L01_004450F0(moby, 0, -1);
                *(u16 *)(moby + 0x96) = 0;
            }
            if (dpad_x != 0) {
                if (moby[0x43] != 5) {
                    func_003C3A10(moby, 5, 0, 5);
                }
                *(f32 *)(moby + 0x10) += (f32)dpad_x * 0.080000006f;
            } else if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 5);
            }
        }
        {
            u8 *p = D_001CD0C0 + D_001DE300 * 0x5C0;
            pressed = *(u32 *)(p + 0x1A4);
        }
        if (pressed & 0x40) {
            *(s32 *)(pvars + 0x930) = dpad_x;
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 2);
            }
            func_L01_004450F0(moby, 9, 3);
        } else if (pressed & 0x80) {
            *(s32 *)(pvars + 0x930) = dpad_x;
            if (moby[0x43] != 4) {
                func_003C3A10(moby, 4, 0, 2);
            }
            func_L01_004450F0(moby, 5, 3);
            *(f32 *)(pvars + 0x98C) = 0.75f;
        } else if (pressed & 0x20) {
            *(s32 *)(pvars + 0x930) = dpad_x;
            if (moby[0x43] != 7) {
                func_003C3A10(moby, 7, 0, 2);
            }
            func_L01_004450F0(moby, 3, 3);
        } else if (pressed & 0x10) {
            *(s32 *)(pvars + 0x930) = dpad_x;
            if (moby[0x43] != 8) {
                func_003C3A10(moby, 8, 0, 0);
            }
            func_L01_004450F0(moby, 6, 4);
        }
        break;
    case 6:
        func_003C2F58(moby, 0, pvars + 0x970);
        if (moby[0x60] & 2) {
            *(s16 *)(pvars + 0x94E) = 0;
            *(s32 *)(pvars + 0x95C) = 1;
            *(s16 *)(pvars + 0x94C) = 0;
            if (moby[0x43] != 9) {
                func_003C3A10(moby, 9, 0, 0);
            }
            func_L01_004450F0(moby, 7, -1);
        }
        break;
    case 7:
        func_L24_003A7558(&dpad_x, &dpad_y);
        if ((*(s16 *)(pvars + 0x94E) == 0 && dpad_x < 0) || (*(s16 *)(pvars + 0x94E) == 1 && dpad_y < 0) ||
            (*(s16 *)(pvars + 0x94E) == 2 && dpad_x > 0) || (*(s16 *)(pvars + 0x94E) == 3 && dpad_y > 0)) {
            if (++*(s16 *)(pvars + 0x94E) == 4) {
                *(s16 *)(pvars + 0x94E) = 0;
            }
            if (*(s16 *)(pvars + 0x94E) & 1) {
                (*(s32 *)(pvars + 0x95C))++;
            }
            *(s16 *)(pvars + 0x94C) = 10;
        }
        func_L01_00404808(func_L24_003A8118, moby);
        func_L24_003A7FD8(moby, pvars);
        if (moby[0x60] & 2) {
            if (moby[0x43] != 10) {
                func_003C3A10(moby, 10, 0, 0);
            }
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 9:
        if (func_L01_0044E1B8(moby, 43.0f)) {
            if (*(s32 *)(pvars + 0x980) < 4) {
                (*(s32 *)(pvars + 0x980))++;
            }
            *(s32 *)(pvars + 0x984) = 0;
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 0, 1);
        }
        break;
    case 5: {
        f32 d;
        func_L24_003A7558(&dpad_x, &dpad_y);
        func_L24_003A76B8(moby, pvars, dpad_x, dpad_y);
        d = func_L01_004395E0(moby);
        if (d >= 20.0f && d <= 60.0f) {
            if (*(u16 *)(moby + 0x96) == 0) {
                func_L24_003A7750(moby, pvars);
                *(u16 *)(moby + 0x96) = 30;
            }
            (*(u16 *)(moby + 0x96))--;
        }
    }
    case 8:
        if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 0, 1);
        }
        break;
    case 3: {
        f32 d = func_L01_004395E0(moby);
        if (d == 17.0f || d == 40.0f) {
            func_L24_003A7AA8(moby, pvars);
        }
        if (*(s32 *)(pvars + 0x980) != 0) {
            if (func_L01_0044E1B8(moby, 17.0f)) {
                func_L24_003A79F0(moby, pvars);
            } else if (func_L01_0044E1B8(moby, 38.0f)) {
                func_L24_003A79F0(moby, pvars);
            }
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 0, 1);
        }
        break;
    }
    }
    func_L24_003A88E8(moby);
    func_L24_003A7870(moby, pvars, normal_aim);
}
/* localdecomp:end func_L24_003A6BA8 */
