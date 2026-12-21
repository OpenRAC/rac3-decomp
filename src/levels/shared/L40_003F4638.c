#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L40_003F4638 */
typedef struct { f32 x, y, z; } V3_003F4638;
__asm__(".extern D_L40_00241120, 16");
extern s32 *D_L40_00241120;
extern s32 func_L40_0053F2D8(u8 *msg);
extern u8 *func_L40_0053F570(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void func_0038CB78(void *, s32, s32);
extern s32 func_L40_0053D8C8(s32 id, s32 a1, s32 a2, s32 a3);
extern void func_003C7C38(u8 *m);
extern void func_L40_003D3D80(u8 *m, s32 cls);
extern void func_L40_00413158(u8 *m, s32 cls);
extern void func_L40_003F47B0(u8 *m);
extern void func_L40_003F3C60();

/* shock_droid_net_create: the Shock Droid class's (0x1A1B) network create callback: attaches the moby, takes its position from the message (+0x1C), clears the pVar from +0x1F0, sets state 0 and mode 2 and registers the class callbacks.
 * @return the moby, or 0 */
u8 *func_L40_003F4638(s32 unused0, s32 unused1, u8 *create_msg) {
    s32 index = *(s32 *)(create_msg + 0x18);
    s32 *h = (s32 *)(create_msg + 8);
    u8 *moby;
    u8 *vars;
    s32 save;
    s32 *mode;

    moby = func_L40_0053F570(0x1A1B, h[1], *(s32 *)(create_msg + 4), func_L40_0053F2D8(create_msg), index);
    if (moby != 0) {
        {
            u8 *p = *(u8 **)(moby + 0x24);
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(p + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(p + 0x10);
        }
        *(V3_003F4638 *)(moby + 0x10) = *(V3_003F4638 *)(create_msg + 0x1C);
        *(u8 *)(moby + 0x30) = 0x7F;
        mode = D_L40_00241120;
        *(u16 *)(moby + 0x34) |= 0x20;
        *(u16 *)(moby + 0x32) = 0x7F;
        vars = *(u8 **)(moby + 0x68);
        if (*mode >= 2) {
            *(u8 *)(moby + 0x62) = 1;
        }
        {
            u8 *p = *(u8 **)(moby + 0x24);
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(p + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(p + 0x10);
        }
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(vars + 0x2A4) = 0;
        save = *(s32 *)(vars + 0x2AC);
        func_0038CB78(vars + 0x1F0, 0, 0x10C);
        *(s32 *)(vars + 0x2A0) = 2;
        func_L40_0053D8C8(0x1A1B, (s32)func_L40_003F47B0, (s32)func_L40_003F3C60, (s32)func_L40_003F4638);
        *(s32 *)(vars + 0x2AC) = save;
        *(u8 *)(vars + 0x3E) = 1;
        func_L40_003D3D80(moby, 0x1A1B);
        func_L40_00413158(moby, 0x1A1B);
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L40_003F4638 */

/* localdecomp:start func_L40_003F47B0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003F47B0;
typedef struct { u8 pad[0x88]; s32 arr[1]; } T_003F47B0;
typedef struct { u8 pad0[0xD0]; u8 bD0; u8 padD1[0xB]; void *pDC; } Slot_003F47B0;
extern struct { u8 pad[0x20C]; T_003F47B0 *p20C; } D_L40_00357260;
extern u8 D_001FE020[];
extern f32 D_L40_00246F0C;
__asm__(".extern D_L40_00246F0C, 4");
extern void func_L01_0044E820(void *, s32);
extern void func_L07_004522E8(void *, s32, void *, f32);
extern void func_L40_003F51A0(u8 *);
extern f32 func_L39_005B44C8(void);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_003C3D30(void *, s32, f32, s32);
extern s32 func_L40_0053DAE8(s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32  func_L01_00448728(void *, f32, f32, f32, f32, void *, s32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern void func_L39_005F3088(s32);
extern s32 func_L01_004561B8(void *);
extern f32 func_L01_004395E0(void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_L40_0042CE98(void *, void *, s32, void *, s32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void   func_L39_005B8978(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern void func_L40_003F52E0(void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_00404A10(void *, void *);
extern void func_L40_003F5880();
extern void func_L39_0066C470(void *);
extern void func_L40_0053F6E0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L39_005F2FF8(void *, s32);

/* shock_droid_net_update: the Shock Droid's guber update (the class's update callback): tints it by team, and states: 0 starts it (hover height from the ground, registers it as a target), 1 hover in place,
 * 7 walk to the spot at pVar +0x220, 2 go back home (+0x2D0), 3 return to its anchor (+0x1F0), 4 attack (faces the target, fires the bolt shot, func_L40_0042CE98, at animation time), 0x63 explode.
 * Calls shock_droid_update_prelude each frame, then shock_droid_hover_step, and draws a sprite (shock_droid_draw_sprite) while alive.
 * @param moby the droid */
void func_L40_003F47B0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 *guber = *(s32 **)(moby + 0x90);
    s32 uid = *guber;
    s32 t;
    s32 w;
    s32 w1;
    s32 c;
    f32 a7, a2, a3, a4;
    f32 d;
    f32 r;
    f32 k7, k2, k3, k4;
    u8 *home_pos;
    V_003F47B0 tmp;
    V_003F47B0 tmp2;
    u8 *p4;

    t = D_L40_00357260.p20C->arr[*(s32 *)(vars + 0x2AC)];
    guber[6] = t;
    if (t == 0) {
        func_L01_0044E820(moby, 0xFF4F0000);
    } else if (t == 1) {
        func_L01_0044E820(moby, 0xFF00004F);
    }
    func_L07_004522E8(moby, 2, vars + 0x260, 3.6f);
    if (vars[0x3E] == 2) {
        func_L39_0066C470((void *)uid);
        func_L40_0053F6E0(moby);
        func_L01_004450F0(moby, 0x25, -1);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L39_005F2FF8(moby, 1);
        return;
    }
    func_L40_003F51A0(moby);
    home_pos = vars + 0x2D0;
    tmp = *(V_003F47B0 *)(vars + 0x2D0);
    switch (moby[0x20]) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x1000;
        *(f32 *)(vars + 0x230) = 0.8f;
        *(f32 *)(vars + 0x234) = func_L39_005B44C8();
        qzero(vars + 0x2B0);
        *(f32 *)(vars + 0x23C) = 0.041887905f;
        *(f32 *)(vars + 0x30) = *(f32 *)(vars + 0x300);
        vars[0x58] = 15;
        vars[0x5A] = 9;
        *(f32 *)(vars + 0x238) = 0.5f;
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        moby[0x20] = 1;
        *(V_003F47B0 *)(vars + 0x1F0) = *(V_003F47B0 *)(moby + 0x10);
        r = func_003C3D30(moby + 0x10, 0, 0.5f, 0);
        if (*(f32 *)(moby + 0x18) - 10.0f < r) {
            *(f32 *)(vars + 0x1F8) = func_003C3D30(moby + 0x10, 0, 0.5f, 0);
            *(s16 *)(vars + 0x246) = 1;
        } else {
            *(f32 *)(vars + 0x1F8) = *(f32 *)(moby + 0x18);
            *(s16 *)(vars + 0x246) = 0;
        }
        *(V_003F47B0 *)(vars + 0x220) = *(V_003F47B0 *)(vars + 0x1F0);
        vars[0x39] = 0;
        func_L40_0053DAE8(uid, D_L40_00357260.p20C->arr[*(s32 *)(vars + 0x2AC)]);
        *(s32 *)(vars + 0x2CC) = -1;
        break;
    case 7:
        a7 = func_0038D160(*(f32 *)(vars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x224) - *(f32 *)(moby + 0x14));
        func_L01_00448728(moby + 0xF8, a7, 0.010053097f, 0.010053097f, 0.34906587f, vars + 0x240, 0);
        if (func_0038DBA0(*(f32 *)(moby + 0xF8), a7) < 0.7853982f) {
            k7 = 0.0048f;
            *(f32 *)(vars + 0x2B0) += func_0038D098(*(f32 *)(moby + 0xF8)) * k7;
            *(f32 *)(vars + 0x2B4) += func_0038D0B0(*(f32 *)(moby + 0xF8)) * k7;
        }
        if (func_0038CF38(moby + 0x10, vars + 0x220) < 0.5f) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 3);
            }
            moby[0x20] = 1;
        }
        goto slot;
    case 2:
        a2 = func_0038D160(tmp.x - *(f32 *)(moby + 0x10), tmp.y - *(f32 *)(moby + 0x14));
        func_L01_00448728(moby + 0xF8, a2, 0.010053097f, 0.010053097f, 0.34906587f, vars + 0x240, 0);
        if (func_0038DBA0(*(f32 *)(moby + 0xF8), a2) < 0.7853982f) {
            k2 = 0.008f;
            *(f32 *)(vars + 0x2B0) += func_0038D098(*(f32 *)(moby + 0xF8)) * k2;
            *(f32 *)(vars + 0x2B4) += func_0038D0B0(*(f32 *)(moby + 0xF8)) * k2;
        }
        if (func_0038CF38(moby + 0x10, home_pos) < D_L40_00246F0C) {
            func_L01_004450F0(moby, 4, -1);
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 3);
            }
        }
        goto slot;
    case 3:
        a3 = func_0038D160(*(f32 *)(vars + 0x1F0) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x1F4) - *(f32 *)(moby + 0x14));
        *(f32 *)(vars + 0x230) = 0.8f;
        *(f32 *)(vars + 0x238) = 0.5f;
        func_L01_00448728(moby + 0xF8, a3, 0.010053097f, 0.010053097f, 0.34906587f, vars + 0x240, 0);
        if (func_0038DBA0(*(f32 *)(moby + 0xF8), a3) < 0.7853982f) {
            k3 = 0.008f;
            *(f32 *)(vars + 0x2B0) += func_0038D098(*(f32 *)(moby + 0xF8)) * k3;
            *(f32 *)(vars + 0x2B4) += func_0038D0B0(*(f32 *)(moby + 0xF8)) * k3;
        }
        if (func_0038CF38(moby + 0x10, vars + 0x1F0) < 1.0f && fabs_asm(*(f32 *)(vars + 0x1F8) - *(f32 *)(moby + 0x18)) >= 3.9f) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 3);
            }
            moby[0x20] = 1;
        }
    case 1:
    slot:
        w1 = *(s32 *)(vars + 0x2CC);
        if (w1 == -1 || ((Slot_003F47B0 *)(D_001FE020 + (w1 << 7)))->pDC != moby || ((Slot_003F47B0 *)(D_001FE020 + (w1 << 7)))->bD0 == 0) {
            *(s32 *)(vars + 0x2CC) = func_L39_005F33E0(0, 4, moby);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(vars + 0x2C8) = 1;
        }
        p4 = moby + 0xF8;
        func_L01_00448728(p4, func_0038D160(tmp.x - *(f32 *)(moby + 0x10), tmp.y - *(f32 *)(moby + 0x14)), 0.010053097f, 0.010053097f, 0.34906587f, vars + 0x240, 0);
        d = func_L01_004395E0(moby);
        if (moby[0x42] == moby[0x43] && 9.0f <= d && d <= 14.0f) {
            if (*(s32 *)(vars + 0x2C8) != 0) {
                *(s32 *)(vars + 0x2C8) = 0;
                if (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(vars + 0x2D8)) < 5.0f) {
                    func_003C2F58(moby, 3, &tmp2);
                    func_L40_0042CE98(&tmp2, moby, 0, home_pos, 1, *(f32 *)(vars + 0x304));
                }
            }
            r = (d - 9.0f) / 5.0f;
            *(f32 *)(moby + 0x48) = 0.6f;
            *(f32 *)(vars + 0x20C) = r / 3.0f;
            *(f32 *)(vars + 0x21C) = (r + r) / 3.0f;
            k4 = 0.25f;
            a4 = func_L39_005B44C8();
            *(f32 *)(vars + 0x204) = func_0038D0B0(a4) * k4 * r;
            *(f32 *)(vars + 0x208) = func_0038D098(a4) * k4 * r;
            *(f32 *)(vars + 0x214) = func_0038D0B0(a4) * k4 * r;
            *(f32 *)(vars + 0x218) = func_0038D098(a4) * k4 * r;
        } else {
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        if (func_L01_0044E1B8(moby, 14.0f)) {
            *(f32 *)(vars + 0x230) = 0.8f;
            *(f32 *)(vars + 0x238) = 0.5f;
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 3);
            }
            moby[0x20] = 3;
        }
        break;
    case 6:
        break;
    case 0x63:
        tmp2 = *(V_003F47B0 *)(moby + 0x10);
        tmp2.z += 1.0f;
        func_L39_005F33E0(1, 0, moby);
        func_L39_005B8978(moby, vars + 0x2B0, &tmp2, 5, 2, 4, 2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
        w = *(s32 *)(vars + 0x2CC);
        if (w != -1 && ((Slot_003F47B0 *)(D_001FE020 + (w << 7)))->pDC == moby && ((Slot_003F47B0 *)(D_001FE020 + (w << 7)))->bD0 != 0) {
            func_L39_005F3088(w);
        }
        *(s32 *)(vars + 0x2CC) = -1;
        func_L01_004450F0(moby, 0x25, -1);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L39_005F2FF8(moby, 1);
        return;
    }
    func_L40_003F52E0(moby);
    if (moby[0x20] != 5 && (s8)moby[0x20] >= 0) {
        c = 0x7F20FF20;
        if (moby[0x20] == 4 || moby[0x20] == 6) {
            c = 0x7F2828A0;
        }
        *(s32 *)(moby + 0x78) = func_0038DBD8(*(s32 *)(moby + 0x78), c, 0.1f);
        func_003C2F58(moby, 3, vars + 0x250);
        func_L01_00404A10(func_L40_003F5880, moby);
    }
}
/* localdecomp:end func_L40_003F47B0 */

/* localdecomp:start func_L40_003F51A0 */
extern u8 D_L40_00249FC0[];
extern void func_L40_003F4080(u8 *, u8 *);
extern s32 func_L40_003F54B8(u8 *, u8 *, u8 *, s32, s32);
extern f32 func_L01_0040E548(u8 *, u8 *);
extern void func_L01_004472C0(u8 *);
/* shock_droid_update_prelude: the Shock Droid update's common first part: runs its network messages (shock_droid_net_messages), applies damage (unit_take_damage) and, when it is on a unit and the camera is within 16, probes the ground.
 * @param moby the droid */
void func_L40_003F51A0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 *unit = **(u8 ***)(moby + 144);
    func_L40_003F4080(unit, moby);
    func_L40_003F54B8(moby, vars + 304, unit, 0, 0);
    if (moby[49] != 0 && func_L01_0040E548(D_L40_00249FC0, moby + 16) < 256.0f) {
        func_L01_004472C0(moby);
        moby[111] = 15;
    }
}
/* localdecomp:end func_L40_003F51A0 */
