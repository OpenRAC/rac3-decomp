/* NTSC-U counterpart of func_L01_003071C8 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00306F68 */
#include "vu0.h"

typedef int s128_003071C8 __attribute__((mode(TI)));
typedef struct {
    f32 x0[3];
    f32 xC[3];
    f32 x18[3];
    f32 x24[3];
    f32 x30[3];
    f32 x3C[3];
    u8 pad48[0x50 - 0x48];
    s128_003071C8 x50;
    s128_003071C8 x60;
    u8 pad70[0x80 - 0x70];
} Spark_003071C8;
typedef struct {
    u8 pad0[0x50];
    f32 x50;
    u8 pad54[0xF0 - 0x54];
} Entry_003071C8;
typedef struct {
    f32 x0;
    s32 x4;
    s32 x8;
    f32 xC;
    f32 x10;
    u8 pad14[0x20 - 0x14];
    u8 x20[0x10];
    f32 x30;
    u8 pad34[0x3C - 0x34];
    f32 x3C;
} Vars_003071C8;

typedef struct {
    u8 pad0[0x6F0];
    u8 x6F0[0x10];
    u8 pad700[0xBD8 - 0x700];
    s32 xBD8;
    u8 padBDC[0x1210 - 0xBDC];
    s32 x1210;
    u8 pad1214[0x1220 - 0x1214];
    s32 x1220;
    u8 pad1224[0x1430 - 0x1224];
    s32 x1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 x16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 x16D4;
    s32 x16D8;
    u8 pad16DC[0x25C4 - 0x16DC];
    s32 x25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 x2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 x28BC;
} Hero_003071C8;

extern Hero_003071C8 D_001A4BE0;
__asm__(".extern D_001A4BE0, 16");
extern u8 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern u8 D_001425D0 __attribute__((section(".data")));
typedef struct {
    s32 x0;
    u8 pad4[0x1C - 0x4];
    f32 x1C;
} Aim_003071C8;
extern Aim_003071C8 D_L01_001E1780_00306F68 __attribute__((section(".sdata")));
extern Spark_003071C8 D_L01_0026FBB0[];
extern Entry_003071C8 D_L01_002C5640[];
extern u8 D_L01_001E2A60[];
__asm__(".extern D_L01_001DC628, 4");
extern s32 D_L01_001DC628;
__asm__(".extern D_L01_001DC62C, 4");
extern f32 D_L01_001DC62C;
__asm__(".extern D_L01_001DC630_00306F68, 4");
extern f32 D_L01_001DC630_00306F68;
__asm__(".extern D_L01_001DC634, 4");
extern f32 D_L01_001DC634;
__asm__(".extern D_L01_001DC638, 4");
extern f32 D_L01_001DC638;
__asm__(".extern D_L01_001DC63C, 4");
extern f32 D_L01_001DC63C;
__asm__(".extern D_L01_001DC640, 4");
extern s32 D_L01_001DC640;
__asm__(".extern D_L01_001DC644, 4");
extern u8 *D_L01_001DC644;
__asm__(".extern D_L01_001DC648, 4");
extern s32 D_L01_001DC648;

extern s32 func_00388398(void *timer);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00437350(void *, s32, void *);
extern s32 func_L01_00453FC0(void *, s32, void *);
extern char *func_L01_00454190(s32, s32);
extern f32 func_L01_00440918(f32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_L01_004FC518_00306F68(s32, s32);
extern u32 func_L01_004C7588(f32, f32);
extern void func_L01_003F4D78(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_L01_0040BB20(void *);
extern s32 func_L01_00309E90(void);
extern s32 func_L01_0050D8F8(s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BDA38(void *, s32, void *);
extern void func_L01_00454298(s32, vu0_v4 *, vu0_v4 *, f32);
extern u8 *func_L01_003098F8(u8 *gun, s32 level, s128_003071C8 *pos, s128_003071C8 *velocity);
extern void func_L01_004026A0(void *, void *);
extern void func_L01_003075F8(void);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);

void func_L01_00306F68(u8 *obj)
{
    extern void func_00388830(f32 *,f32 *,f32);
    Vars_003071C8 *vars;
    s32 ready;
    s32 i;
    s32 state;
    u8 *shot;
    vu0_v4 vel;
    vu0_v4 pos;
    s128_003071C8 buf;
    f32 speed;

    ready = 1;
    vars = *(Vars_003071C8 **)(obj + 0x68);
    if (D_001A4BE0.x25C4 == 0x1D) {
        if (func_00388398(&D_001A4BE0.x28BC) == 0) {
            ready = 0;
        }
    } else {
        D_001A4BE0.x28BC = 0x28;
    }
    if (D_001A4BE0.x1430 != 0) {
        D_001A4BE0.xBD8 = D_001A4BE0.x1430;
    }
    switch (obj[0x20]) {
    case 0:
        vars->x0 = 0.366666675f;
        obj[0x20] = 1;
        D_L01_001E1780_00306F68.x1C = -1.0f;
        D_L01_001DC640 = 0;
        D_L01_001DC628 = 0;
        if (obj[0x43] != 0 || (obj[0x60] & 2)) {
            func_003BE4F0(obj, 1, 0, 0);
        }
        vars->xC = 0.0f;
        vars->x10 = 0.0f;
        func_L01_00437350(obj, 0, vars->x20);
        vars->x4 = func_L01_00453FC0(obj, 0, &buf);
        vars->x8 = (s32)func_L01_00454190(*(s16 *)(obj + 0xAA), vars->x4);
        for (i = 0; i < 4; i++) {
            D_L01_0026FBB0[i].x0[0] = 0.0f;
            D_L01_0026FBB0[i].x0[1] = 0.0f;
            D_L01_0026FBB0[i].x0[2] = 0.0f;
            D_L01_0026FBB0[i].xC[0] = func_L01_00440918(0.05f, 0.3f);
            D_L01_0026FBB0[i].xC[1] = func_L01_00440918(0.05f, 0.3f);
            D_L01_0026FBB0[i].xC[2] = func_L01_00440918(0.05f, 0.3f);
            D_L01_0026FBB0[i].x18[0] = func_0037E250(0.25f, 0.75f);
            D_L01_0026FBB0[i].x18[1] = func_0037E250(0.25f, 0.75f);
            D_L01_0026FBB0[i].x18[2] = func_0037E250(0.25f, 0.75f);
            D_L01_0026FBB0[i].x24[0] = 0.0f;
            D_L01_0026FBB0[i].x24[1] = 0.0f;
            D_L01_0026FBB0[i].x24[2] = 0.0f;
            D_L01_0026FBB0[i].x30[0] = func_L01_00440918(0.05f, 0.3f);
            D_L01_0026FBB0[i].x30[1] = func_L01_00440918(0.05f, 0.3f);
            D_L01_0026FBB0[i].x30[2] = func_L01_00440918(0.05f, 0.3f);
            D_L01_0026FBB0[i].x3C[0] = func_0037E250(0.25f, 0.75f);
            D_L01_0026FBB0[i].x3C[1] = func_0037E250(0.25f, 0.75f);
            D_L01_0026FBB0[i].x3C[2] = func_0037E250(0.25f, 0.75f);
            qzero(&D_L01_0026FBB0[i].x50);
            qzero(&D_L01_0026FBB0[i].x60);
        }
        break;
    case 1:
        D_L01_001E1780_00306F68.x1C = -1.0f;
        if (D_L01_001DC628 == 0) {
            vars->xC = 0.0f;
            D_L01_001DC628 = 1;
        }
        if (D_001A4BE0.x25C4 == 1) {
            func_L01_004FC518_00306F68(0x1D, 1);
        }
        if (D_001A4BE0.x25C4 == 0x1D || D_001A4BE0.x16B0 != 0) {
            func_L01_003F4D78(0, obj, func_L01_004C7588(1.0f, 150.0f), 0, 0x21, -1, 4,
                              0.800000012f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            D_001A4BE0.x16D4 = 0;
            D_001A4BE0.x16D8 = 0;
        }
        if (func_L01_0040BB20(vars) != 0 && ready != 0 && D_001A4BE0.x25ED == 0
            && (*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0.x1210) != 0 && func_L01_00309E90() == 0
            && D_001A4BE0.x1220 >= 0x17) {
            if (func_L01_0050D8F8(-1, 1) != 0) {
                D_L01_001E1780_00306F68.x0 = 1;
                func_0039FE80(2, 0, obj);
                switch (D_L01_001DC640) {
                case 0:
                    D_L01_001DC640 = 1;
                    vars->xC = D_L01_001DC634;
                    vars->x0 = 1.0f / (&D_L01_002C5640[D_001425D0])->x50;
                    break;
                case 2:
                    D_L01_001DC640 = 1;
                    vars->x0 = 1.0f / (&D_L01_002C5640[D_001425D0])->x50;
                    break;
                }
            } else if ((*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0.x1210) != 0 || D_L01_001E1780_00306F68.x0 == 1) {
                func_0039FE80(6, 0, obj);
                D_L01_001E1780_00306F68.x0 = 0;
            }
        }
        state = D_L01_001DC640;
        switch (state) {
        case 0:
            if (vars->xC < D_L01_001DC634) {
                vars->xC = vars->xC + D_L01_001DC638;
                if (D_L01_001DC634 < vars->xC) {
                    vars->xC = D_L01_001DC634;
                }
            }
            break;
        case 1:
            vars->xC = vars->xC + D_L01_001DC62C;
            if (D_L01_001DC63C < vars->xC) {
                func_003BDA38(obj, 0, &pos);
                speed = 0.333333343f;
                if (D_001A4BE0.x2874 == state) {
                    func_00388830((f32 *)&vel, (f32 *)(obj + 0xD0), -speed);
                } else if (D_001A4BE0.x16B0 == state) {
                    func_00388830((f32 *)&vel, (f32 *)D_L01_001E2A60, speed);
                } else {
                    func_00388830((f32 *)&vel, (f32 *)D_001A4BE0.x6F0, speed);
                }
                if (D_001A4BE0.xBD8 != 0) {
                    func_L01_00454298(D_001A4BE0.xBD8, &pos, &vel, speed);
                }
                shot = func_L01_003098F8(obj, vars->x4, (s128_003071C8 *)&pos, (s128_003071C8 *)&vel);
                D_L01_001DC644 = shot;
                if (shot != 0) {
                    *(u8 **)(shot + 0xB8) = obj;
                }
                D_L01_001DC648 = 0x32;
                D_L01_001DC640 = 2;
            }
            break;
        case 2:
            vars->xC = vars->xC - D_L01_001DC630_00306F68;
            if (vars->xC <= D_L01_001DC634) {
                vars->xC = D_L01_001DC634;
                D_L01_001DC640 = 0;
            }
            break;
        }
        if (obj[0x31] != 0) {
            func_L01_004026A0(func_L01_003075F8, obj);
        }
        vars->x10 = func_00389380(vars->x10, vars->xC * 0.314159274f);
        vars->x30 = func_00388978(vars->x10 * 0.5f);
        vars->x3C = func_00388960(vars->x10 * 0.5f);
        break;
    }
}
/* localdecomp:end func_L01_00306F68 */
