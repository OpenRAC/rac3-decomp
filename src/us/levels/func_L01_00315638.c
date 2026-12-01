/* NTSC-U counterpart of func_L01_00315A60 (src/levels/shared/L01_00314158.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00315638 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_315A60;
typedef int s128_315A60 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x4C];
    f32 f4C;
    u8 pad50[0xF0 - 0x50];
} Tbl_315A60;
typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[0x4C - 2];
    f32 f4C;
    u8 pad50[0xF0 - 0x50];
} Ent_315A60;
typedef struct {
    f32 f0;
    s32 w4, w8, wC;
    f32 f10;
    f32 f14;
    u8 pad18[0x20 - 0x18];
    u8 pad20[0x14];
    f32 f34;
    u8 pad38[4];
    f32 f3C;
} Vars_315A60;
typedef struct {
    u8 pad0[0x6F0];
    u8 a6F0[0xBD8 - 0x6F0];
    s32 wBD8;
    u8 padBDC[0x1210 - 0xBDC];
    s32 w1210;
    u8 pad1214[0x1220 - 0x1214];
    s32 w1220;
    u8 pad1224[0x1430 - 0x1224];
    s32 w1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 w16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 w16D4;
    s32 w16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *p25C0;
    s32 w25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 b25ED;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 h2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 w28BC;
} Hero_315A60;
typedef struct {
    u8 pad0[0x1A0];
    s32 w1A0;
    s32 w1A4;
} Ctl_315A60;
typedef struct {
    f32 angle0[3], speed0[3], scale0[3];
    f32 angle1[3], speed1[3], scale1[3];
    f32 padding[2];
    s128_315A60 output0, output1;
    u8 tail[16];
} Osc_315A60;
extern u8 D_001425D0[];
extern u8 D_00142A60[];
extern Ent_315A60 D_L01_002C5640[];
extern Hero_315A60 D_001A4BE0;
extern Ctl_315A60 *D_001D52FC;
typedef struct { s32 mode; u8 pad[0x18]; f32 time; } BeamCtl_315A60;
extern BeamCtl_315A60 D_L01_001E17D0_00315638 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E17D0_00315638, 32");
extern vu0_v4 D_L01_001E2A40_00315638;
extern V_315A60 D_L01_001E2A60;
extern u8 *D_L01_001EEB00[];
extern Osc_315A60 D_L01_002723C0[4];
extern s32 D_L01_001DC7D8;
__asm__(".extern D_L01_001DC7D8, 4");
extern f32 D_L01_001DC7DC_00315638;
__asm__(".extern D_L01_001DC7DC_00315638, 4");
extern f32 D_L01_001DC7E0;
__asm__(".extern D_L01_001DC7E0, 4");
extern f32 D_L01_001DC7E4;
__asm__(".extern D_L01_001DC7E4, 4");
extern f32 D_L01_001DC7E8;
__asm__(".extern D_L01_001DC7E8, 4");
extern f32 D_L01_001DC7EC;
__asm__(".extern D_L01_001DC7EC, 4");
extern s32 D_L01_001DC7F0;
__asm__(".extern D_L01_001DC7F0, 4");
extern void *D_L01_001DC7F4;
__asm__(".extern D_L01_001DC7F4, 4");
extern s32 D_L01_001DC7F8_00315638;
__asm__(".extern D_L01_001DC7F8_00315638, 4");
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00437350(void *, s32, void *);
extern s32 func_L01_00453FC0(void *, s32, void *);
extern s32 func_L01_00454190(s32, s32);
extern f32 func_L01_00440918(f32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_L01_0030D3E0(void);
extern void func_L01_004FC518_00315638(s32, s32);
extern s32 func_00388398(void *);
extern s32 func_L01_004C7588(f32, f32);
extern void func_L01_003F4D78(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003BDA38(void *, s32, void *);
extern void func_L01_00454298(u8 *, void *, void *, f32);
extern u8 *func_L01_0044DAA0(void *, s32, f32, f32, f32, f32, f32);
extern s32 func_L01_0050DA08(s32);
extern f32 func_003887C8(void *, void *);
extern f32 *func_0037E0B8(u8 *);
extern void func_003BFC18(void *, void *, s32);
extern void func_003886E8(f32 *, f32 *, f32);
extern void func_00388830(f32 *, f32 *, f32);
extern s32 func_L01_0040BB20(void *);
extern s32 func_L01_0030D3D0(void);
extern s32 func_L01_0050D8F8(s32, s32);
extern void func_0039FE80(s32, s32, void *);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern void func_L01_0044E010(void *, void *, s32);
extern void *func_L01_0030D168(void *, s32, void *, void *);
extern void func_L01_004026A0(void (*)(u8 *), u8 *);
extern void func_L01_00315FA8(u8 *);
extern f32 func_003893C8(f32, f32);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);


/* rac3's charged beam weapon update: rac2's PAL charged_l00_beam_weapon_update_pal
 * (rac2 src/pal/levels/shared/L00_003A44FC-eye.c) with rac3's hero target pick, the target
 * marker and the moby scan for the beam's aim. */
void func_L01_00315638(u8 *obj) {
    V_315A60 velocity, origin, aim, tmp, pos;
    u8 query[16];
    Ent_315A60 *weapon;
    f32 speed;
    Vars_315A60 *state;
    u8 *target;

    weapon = &D_L01_002C5640[D_001425D0[0]];
    speed = weapon->f4C * 0.0166666675f;
    state = *(Vars_315A60 **)(obj + 0x68);
    if (weapon->b1 >= 2) {
        D_00142A60[0x10] |= 0x20;
    }
    switch (obj[0x20]) {
    case 0: {
        s32 i, handle;
        if (obj[0x43] != 0 || (obj[0x60] & 2) != 0) {
            func_003BE4F0(obj, 1, 0, 0);
        }
        func_L01_00437350(obj, 0, (u8 *)state + 0x20);
        state->wC = -1;
        state->f0 = 0.36666667f;
        state->f10 = 0;
        state->f14 = 0;
        obj[0x20] = 1;
        D_L01_001E17D0_00315638.time = -1.0f;
        D_L01_001DC7F0 = 0;
        D_L01_001DC7D8 = 0;
        handle = func_L01_00453FC0(obj, 0, query);
        state->w4 = handle;
        state->w8 = func_L01_00454190(*(s16 *)(obj + 0xAA), handle);
        for (i = 0; i < 4; i++) {
            Osc_315A60 *entry = &D_L01_002723C0[i];
            entry->angle0[0] = 0.0f; entry->angle0[1] = 0.0f; entry->angle0[2] = 0.0f;
            entry->speed0[0] = func_L01_00440918(0.05f, 0.3f);
            entry->speed0[1] = func_L01_00440918(0.05f, 0.3f);
            entry->speed0[2] = func_L01_00440918(0.05f, 0.3f);
            entry->scale0[0] = func_0037E250(0.25f, 0.75f);
            entry->scale0[1] = func_0037E250(0.25f, 0.75f);
            entry->scale0[2] = func_0037E250(0.25f, 0.75f);
            entry->angle1[0] = 0.0f; entry->angle1[1] = 0.0f; entry->angle1[2] = 0.0f;
            entry->speed1[0] = func_L01_00440918(0.05f, 0.3f);
            entry->speed1[1] = func_L01_00440918(0.05f, 0.3f);
            entry->speed1[2] = func_L01_00440918(0.05f, 0.3f);
            entry->scale1[0] = func_0037E250(0.25f, 0.75f);
            entry->scale1[1] = func_0037E250(0.25f, 0.75f);
            entry->scale1[2] = func_0037E250(0.25f, 0.75f);
            qzero(&D_L01_002723C0[i].output0);
            qzero(&D_L01_002723C0[i].output1);
        }
        func_L01_0030D3E0();
        return;
    }
    case 1: {
        s32 ready;
        D_L01_001E17D0_00315638.time = -1.0f;
        if (D_001A4BE0.w1430 != 0) {
            D_001A4BE0.wBD8 = D_001A4BE0.w1430;
        }
        if (D_L01_001DC7D8 == 0) {
            D_L01_001DC7D8 = 1;
        }
        if (D_001A4BE0.w25C4 == 1) {
            func_L01_004FC518_00315638(0x1D, 1);
        }
        ready = 1;
        if (D_001A4BE0.w25C4 == 0x1D || D_001A4BE0.w16B0 != 0) {
            if (func_00388398(&D_001A4BE0.w28BC) == 0) {
                ready = 0;
            }
            func_L01_003F4D78(0, obj, func_L01_004C7588(1.0f, 150.0f), 0, 0x21, -1, 4,
                              0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            D_001A4BE0.w16D4 = 0;
            D_001A4BE0.w16D8 = 0;
            D_001A4BE0.w28BC = 0x28;
        }
        func_003BDA38(obj, 0, &origin);
        if (D_001A4BE0.wBD8 != 0) {
            func_L01_00454298((u8 *)D_001A4BE0.wBD8, &origin, &velocity, speed);
            target = (u8 *)D_001A4BE0.wBD8;
        } else {
            target = func_L01_0044DAA0(D_001A4BE0.a6F0, 0, 0.17453292f, 0.17453292f, 20.0f, 0.7853982f, 0.7853982f);
        }
        if (state->f0 == 0.0f && target != 0 && func_L01_0050DA08(-1) != 0) {
            f32 *sub;
            u8 *at = target + 0x10;
            f32 d;
            aim = *(V_315A60 *)at;
            sub = func_0037E0B8(target);
            if (sub != 0) {
                func_003BFC18(at, &tmp, 1);
                func_003886E8(&tmp.x, &tmp.x, sub[4]);
                vec_add_ab(&aim, &tmp, at);
            }
            d = func_003887C8(&D_L01_001E2A40_00315638, &aim);
            func_L01_003F4D78(0, obj, (s32)0xFF0FFF0F, &aim, 0x26, -1, 4,
                              fabs_asm(0.9f - d / 150.0f * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (func_L01_0040BB20(state) != 0 && D_001A4BE0.b25ED == 0 && (D_001D52FC->w1A0 & D_001A4BE0.w1210) != 0
            && ready != 0 && func_L01_0030D3D0() == 0 && D_001A4BE0.w1220 > 22) {
            if (func_L01_0050D8F8(-1, 1) != 0) {
                D_L01_001E17D0_00315638.mode = 1;
                func_0039FE80(2, 0, obj);
                switch (D_L01_001DC7F0) {
                case 0:
                    D_L01_001DC7F0 = 1;
                    state->f10 = D_L01_001DC7E4;
                    state->f0 = 0.5f;
                    break;
                case 2:
                    D_L01_001DC7F0 = 1;
                    state->f0 = 0.5f;
                    break;
                }
            } else if ((D_001D52FC->w1A4 & D_001A4BE0.w1210) != 0 || D_L01_001E17D0_00315638.mode == 1) {
                func_0039FE80(7, 0, obj);
                D_L01_001E17D0_00315638.mode = 0;
            }
        }
        switch (D_L01_001DC7F0) {
        case 0: {
            f32 charge = state->f10;
            f32 minimum = D_L01_001DC7E4;
            if (charge < minimum) {
                f32 next = charge + D_L01_001DC7E8;
                state->f10 = next;
                if (next > minimum) {
                    state->f10 = minimum;
                }
            }
            break;
        }
        case 1: {
            f32 charge = state->f10 + D_L01_001DC7DC_00315638;
            f32 limit = D_L01_001DC7EC;
            state->f10 = charge;
            if (charge > limit) {
                s32 i, n;
                func_003BDA38(obj, 0, &aim);
                if (D_001A4BE0.h2874 == 1) {
                    func_00388830(&velocity.x, (f32 *)(obj + 0xD0), -speed);
                } else if (D_001A4BE0.w16B0 == 1) {
                    func_00388830(&velocity.x, &D_L01_001E2A60.x, speed);
                } else {
                    func_00388830(&velocity.x, (f32 *)D_001A4BE0.a6F0, speed);
                }
                n = func_003CF790(&aim, 0, obj, 0, 1.0f);
                for (i = 0; i < n; i++) {
                    u8 *m = D_L01_001EEB00[i];
                    f32 *sub = func_0037E0B8(m);
                    if (m == D_001A4BE0.p25C0) {
                        continue;
                    }
                    if ((*(u16 *)(m + 0x34) & 0x1000) == 0) {
                        continue;
                    }
                    if (*(s16 *)(m + 0xAA) == 0xC87 || *(s16 *)(m + 0xAA) == 0xECC) {
                        continue;
                    }
                    pos = *(V_315A60 *)(m + 0x10);
                    if (sub != 0) {
                        func_L01_0044E010(m, &tmp, 1);
                        func_003886E8(&tmp.x, &tmp.x, sub[4]);
                        vec_add_ab(&pos, &tmp, &pos);
                    }
                    vec_sub_ab(&velocity, &pos, &aim);
                    func_00388830(&velocity.x, &velocity.x, speed);
                    break;
                }
                if (target != 0) {
                    f32 *sub;
                    u8 *at = target + 0x10;
                    tmp = *(V_315A60 *)at;
                    sub = func_0037E0B8(target);
                    if (sub != 0) {
                        func_003BFC18(at, &pos, 1);
                        func_003886E8(&pos.x, &pos.x, sub[4]);
                        vec_add_ba(&tmp, &pos, at);
                    }
                    vec_sub_ab(&velocity, &tmp, &aim);
                    func_00388830(&velocity.x, &velocity.x, speed);
                }
                D_L01_001DC7F4 = func_L01_0030D168(obj, state->w4, &aim, &velocity);
                if (D_L01_001DC7F4 != 0) {
                    *(u8 **)((u8 *)D_L01_001DC7F4 + 0xB8) = obj;
                }
                D_L01_001DC7F8_00315638 = 0x32;
                D_L01_001DC7F0 = 2;
            }
            break;
        }
        case 2: {
            f32 charge = state->f10 - D_L01_001DC7E0;
            f32 minimum = D_L01_001DC7E4;
            state->f10 = charge;
            if (charge <= minimum) {
                state->f10 = minimum;
                D_L01_001DC7F0 = 0;
            }
        }
        }
        if (obj[0x31] != 0) {
            func_L01_004026A0(func_L01_00315FA8, obj);
        }
        state->f14 = func_003893C8(state->f14, state->f10 * 0.314159274f);
        state->f34 = func_00388978(state->f14 * 0.5f);
        state->f3C = func_00388960(state->f14 * 0.5f);
    }
    }
}
/* localdecomp:end func_L01_00315638 */
