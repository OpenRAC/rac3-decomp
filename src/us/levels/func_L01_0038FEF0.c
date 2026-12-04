/* NTSC-U counterpart of func_L01_003912E0 (src/levels/shared/L01_0038EB80.c). */
#include "common.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_0038FEF0 */
typedef struct {
    u8 pad0[0x1200]; u8 *moby;
    u8 pad1204[0x1228 - 0x1204]; s32 index;
    u8 pad122C[0x28C9 - 0x122C]; u8 active;
} Hero_003912E0;
typedef struct { u8 pad0[0x1A0]; u8 *table; } Table_003912E0;
extern u8 D_001A4BE0[];
extern s32 D_L01_001DE028;
__asm__(".extern D_L01_001DE028, 4");
extern u8 D_001425C0[];
typedef struct { u8 pad0; u8 kind; u8 pad2[0xEE]; } Row_003912E0;
extern u8 D_L01_002C5640[];
extern u8 *D_L01_00221118[];
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
void func_L01_0038FEF0(u8 *moby) {
    extern s32 func_00388398(void *);
    extern void func_003BD360(u8 *);
    extern f32 func_00388960(f32);
    extern void func_003BDA38(u8 *, s32, void *);
    extern void func_L01_00390508(u8 *);
    extern void func_L01_003902E0(u8 *);
    extern s32 func_0037E208(s32, s32);
    extern u8 *func_L01_0046DCB8(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern void func_L01_00421FE0(s32);
    extern void func_L01_00390650(u8 *);
    extern void func_L01_00390940(u8 *);
    extern void func_L01_00390B50(u8 *);
    extern void func_L01_004026A0(void (*)(u8 *), u8 *);
    f32 position[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    Hero_003912E0 *hero = (Hero_003912E0 *)D_001A4BE0;
    u8 *vars = *(u8 **)(moby + 0x68);
    *(u8 **)(vars + 0x18) = hero->moby;
    hero->active = 1;
    if (!*(u8 **)(vars + 0x18)) { hero->active = 0; return; }
    func_003BDA38(*(u8 **)(vars + 0x18), 0, moby + 0x10);
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 3;
        *(s32 *)(vars + 4) = 120;
        *(s32 *)(vars + 0x14) = 0;
        break;
    case 3: {
        s32 colour, i;
        s32 kind;
        u8 *particle;
        if ((*(s32 *)(vars + 4) & 7) == 0) func_L01_00390508(moby);
        func_00388398(vars + 4);
        func_L01_003902E0(moby);
        *(s128 *)position = *(s128 *)(hero->moby + 0x10);
        func_003BDA38(hero->moby, 0, point);
        kind = ((Row_003912E0 *)(D_001425C0[hero->index] * 0xF0 + (s32)D_L01_002C5640))->kind;
        if (kind == 1) colour = 0x0080FF20;
        else if (kind == 2) colour = 0x00FF1010;
        else if (kind == 3) colour = 0x00FF8020;
        else colour = 0x00601010;
        i = 1;
        do {
            s32 life = func_0037E208(10, 20);
            particle = func_L01_0046DCB8(point, D_L01_001D66B0, life, colour, func_0037E208(-1, -3), 0x30, 0, 0, 31500.001953125f, 157500.0f, -0.000277777785f);
            if (particle) {
                s32 index = func_0037E208(0, 3);
                particle[2] = ((Table_003912E0 *)D_L01_00221118)->table[index];
            }
            i--;
        } while (i >= 0);
        if (*(s32 *)(vars + 4) < 41) moby[0x20] = 4;
        break;
    }
    case 4:
        if (func_00388398(vars + 4) && *(s32 *)vars == 0) {
            if (*(u8 **)(vars + 8)) func_003BD360(*(u8 **)(vars + 8));
            if (*(u8 **)(vars + 12)) func_003BD360(*(u8 **)(vars + 12));
            if (*(s32 *)(vars + 16) != -1) func_L01_00421FE0(*(s32 *)(vars + 16));
            hero->active = 0;
            D_L01_001DE028 = 0;
            func_003BD360(moby);
            return;
        }
        break;
    }
    func_00388960((1.0f - (f32)*(s32 *)(vars + 4) / 120.0f) * 6.2831854820251465f - 3.1415927410125732f);
    func_L01_00390650(moby);
    func_L01_00390940(moby);
    func_L01_004026A0(func_L01_00390B50, moby);
}
/* localdecomp:end func_L01_0038FEF0 */
