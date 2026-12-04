/* NTSC-U counterpart of func_L19_00307548 (src/levels/19_thran_asteroid_belt/L19_00307548.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_00307270 */
typedef int Q_00307548 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00307548;
typedef struct {
    u8 pad000[0x140];
    V_00307548 pos;
    u8 pad150[4];
    f32 f154;
    f32 f158;
} Area_00307548;
typedef struct { Q_00307548 vec; } Wind_00307548;
typedef struct { f32 x; f32 y; } WindXY_00307548;
extern s32 D_001D545C;
extern s32 D_L19_001F2380[];
extern s32 D_L19_001D6C40; __asm__(".extern D_L19_001D6C40, 4");
extern f32 D_L19_001DC568; __asm__(".extern D_L19_001DC568, 4");
extern f32 D_L19_001DC56C; __asm__(".extern D_L19_001DC56C, 4");
extern f32 D_L19_001DC570; __asm__(".extern D_L19_001DC570, 4");
extern s32 D_L19_001DC580; __asm__(".extern D_L19_001DC580, 4");
extern f32 D_L19_001DC584; __asm__(".extern D_L19_001DC584, 4");
extern f32 D_L19_001DC57C; __asm__(".extern D_L19_001DC57C, 4");
extern f32 D_L19_001DC588; __asm__(".extern D_L19_001DC588, 4");
extern f32 D_L19_001DC58C; __asm__(".extern D_L19_001DC58C, 4");
extern f32 D_L19_001DC590; __asm__(".extern D_L19_001DC590, 4");
extern f32 D_L19_001DF9B0; __asm__(".extern D_L19_001DF9B0, 4");
extern s32 D_L19_001E0E14; __asm__(".extern D_L19_001E0E14, 4");
extern WindXY_00307548 D_L19_001E0E00; __asm__(".extern D_L19_001E0E00, 16");
extern f32 D_L19_001E0E10;
extern f32 D_L19_001DF24C;
extern f32 D_L19_001DF250;
extern Wind_00307548 D_L19_001DF9A0 __attribute__((section(".sdata")));
extern Area_00307548 D_L19_001E1F40;
extern void func_L19_003070B8(s32 mode);
extern f32 func_L19_00307200(V_00307548 *p);
extern f32 func_0037E250(f32, f32);
extern f32 func_003887A0(void *);

static inline s32 ScaleCount_00307548(s32 n, f32 x, f32 y)
{
    return (f32)n * (1.0f - (x > y ? x : y) * D_L19_001DC590);
}

void func_L19_00307270(u8 *self)
{
    extern s32 func_L01_00448E90(void *);
    extern s32 func_L01_0040BB20(void *);
    extern void func_L01_0044C900(void *, void *, f32, f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0037E0F0(void *, s32, s32);
    extern void func_L13_0043F1E8(void *, s32, f32, void *);
    extern void func_L13_0044A168(void *, s32, void *, f32);
    extern void func_L19_00441B00(void *);
    V_00307548 pos;
    V_00307548 diff;
    V_00307548 tmp;
    V_00307548 dist;
    V_00307548 vel;
    u8 *vars;
    s32 mode;
    s32 more;
    s32 count;
    s32 n;
    s32 kind;
    f32 rate, top, low, spread;
    f32 a, b, d, size, h, y, floor;

    if (func_L01_00448E90(self + 0x10) == 0) {
        return;
    }
    D_L19_001D6C40 = D_L19_001F2380[0];
    switch (D_001D545C) {
    case 0xC:
    case 0x13:
    case 0x200:
        mode = 1;
        break;
    default:
        mode = 0;
        break;
    }
    switch (mode) {
    case 1:
        rate = 0.2f;
        top = 5.0f;
        low = 0.5f;
        spread = 0.016666668f;
        more = 0;
        break;
    case 0:
    default:
        rate = 0.15f;
        more = 1;
        top = 18.0f;
        low = D_L19_001DC568;
        spread = 0.033333335f;
        break;
    }
    if (0.0f <= D_L19_001DC57C) {
        low = D_L19_001DC57C;
    }
    vars = *(u8 **)(self + 0x68);
    switch (self[0x20]) {
    case 0:
        self[0x20] = 2;
        self[0x30] = 0xFF;
        func_L19_003070B8(mode);
        break;
    case 2:
        if (func_L01_0040BB20(&D_L19_001E0E10) != 0) {
            func_L19_003070B8(mode);
        }
        a = D_L19_001DF250 - D_L19_001DC588;
        b = D_L19_001DF24C - D_L19_001DC58C;
        vec_sub_ba(&diff, &D_L19_001E1F40.pos, vars + 0x30);
        D_L19_001DF9A0.vec = *(Q_00307548 *)&diff;
        count = D_L19_001E0E14;
        if (a < 0.0f) {
            a = 0.0f;
        }
        if (b < 0.0f) {
            b = 0.0f;
        }
        a /= 1.0f - D_L19_001DC588;
        b /= 1.0f - D_L19_001DC58C;
        count = ScaleCount_00307548(count, a, b);
        size = (f32)count;
        tmp = *(V_00307548 *)((u8 *)&D_L19_001E1F40 + 0x140);
        func_L01_0044C900(&tmp, &tmp, 16.0f, D_L19_001E1F40.f158, D_L19_001E1F40.f154);
        tmp.z = D_L19_001E1F40.pos.z + D_L19_001DC56C;
        for (n = 0; n < count; n++) {
            pos = tmp;
            pos.x += func_00388960(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, D_L19_001DC570);
            pos.y += func_00388978(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, D_L19_001DC570);
            vec_sub_ab(&vel, &pos, &D_L19_001E1F40.pos);
            dist = vel;
            d = func_003887A0(&dist);
            if (d <= 8.0f) {
                vel.x = D_L19_001E0E00.x + func_0037E250(-spread, spread);
                vel.y = D_L19_001E0E00.y + func_0037E250(-spread, spread);
                vel.z = -(top * 0.016666668f);
                vel.w = 0.0f;
            } else {
                h = (d - 8.0f) * rate;
                h = top - h;
                if (h < low) {
                    h = low;
                }
                vel.x = D_L19_001E0E00.x + func_0037E250(-spread, spread);
                vel.y = D_L19_001E0E00.y + func_0037E250(-spread, spread);
                vel.z = -(h * 0.016666668f);
                vel.w = 0.0f;
            }
            if (func_0037E0F0(&pos, *(s32 *)(vars + 0x48), 0) != 0) {
                continue;
            }
            D_L19_001DF9B0 = D_L19_001E1F40.pos.z - D_L19_001DC584;
            y = func_L19_00307200(&pos);
            if (y < D_L19_001E1F40.pos.z + D_L19_001DC56C) {
                if (y < D_L19_001DF9B0) {
                    floor = D_L19_001DF9B0;
                } else {
                    floor = y;
                }
                kind = 0;
                if (8.0f < d) {
                    kind = D_L19_001DC580;
                }
                if (mode == 0) {
                    func_L13_0043F1E8(&pos, kind, floor, &vel);
                }
                if (mode == 1) {
                    func_L13_0044A168(&pos, kind, &vel, floor);
                }
            }
        }
        tmp = *(V_00307548 *)((u8 *)&D_L19_001E1F40 + 0x140);
        count = (s32)(size * 1.4f);
        tmp.z = D_L19_001E1F40.pos.z + D_L19_001DC56C;
        for (n = 0; n < count; n++) {
            dist.x = D_L19_001E0E00.x + func_0037E250(-spread, spread);
            dist.y = D_L19_001E0E00.y + func_0037E250(-spread, spread);
            dist.z = -(top * 0.016666668f);
            dist.w = 0.0f;
            pos = tmp;
            pos.x += func_00388960(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 8.0f);
            pos.y += func_00388978(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 8.0f);
            if (func_0037E0F0(&pos, *(s32 *)(vars + 0x48), 0) != 0) {
                continue;
            }
            D_L19_001DF9B0 = D_L19_001E1F40.pos.z - D_L19_001DC584;
            y = func_L19_00307200(&pos);
            if (y < D_L19_001E1F40.pos.z + D_L19_001DC56C) {
                if (y < D_L19_001DF9B0) {
                    floor = D_L19_001DF9B0;
                } else {
                    floor = y;
                }
                if (mode == 0) {
                    func_L13_0043F1E8(&pos, 0, floor, &dist);
                }
                if (mode == 1) {
                    func_L13_0044A168(&pos, 0, &dist, floor);
                }
            }
        }
        if (more) {
            tmp = *(V_00307548 *)((u8 *)&D_L19_001E1F40 + 0x140);
            func_L01_0044C900(&tmp, &tmp, 30.0f, D_L19_001E1F40.f158, D_L19_001E1F40.f154);
            tmp.z = D_L19_001E1F40.pos.z + D_L19_001DC56C;
            for (n = 0; n < count; n++) {
                pos = tmp;
                pos.x += func_00388960(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 30.0f);
                pos.y += func_00388978(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 30.0f);
                func_L19_00441B00(&pos);
            }
            tmp = *(V_00307548 *)((u8 *)&D_L19_001E1F40 + 0x140);
            func_L01_0044C900(&tmp, &tmp, 4.0f, D_L19_001E1F40.f158, D_L19_001E1F40.f154);
            tmp.z = D_L19_001E1F40.pos.z + D_L19_001DC56C;
            for (n = 0; n < count; n++) {
                pos = tmp;
                pos.x += func_00388960(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 8.0f);
                pos.y += func_00388978(func_0037E250(0.0f, 6.2831855f)) * func_0037E250(0.0f, 8.0f);
                func_L19_00441B00(&pos);
            }
        }
        break;
    }
    *(V_00307548 *)(vars + 0x30) = *(V_00307548 *)((u8 *)&D_L19_001E1F40 + 0x140);
}
/* localdecomp:end func_L19_00307270 */
