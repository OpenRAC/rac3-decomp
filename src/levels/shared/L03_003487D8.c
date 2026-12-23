#include "common.h"

/* localdecomp:start func_L03_003487D8 */
extern s32 D_L03_001DF6B8;
extern u16 D_001A4DC0[];
extern u8 D_L03_001E13C8[];
extern s32 *D_L03_00281DA0[];
extern s32 D_L03_00281FA0[][2];
extern u8 *D_001D52FC;
extern void func_003C2880(u8 *);
extern void func_L01_00448248(s32 *, s32, s32);
extern void func_L01_00404808(void (*)(void), u8 *);
extern void func_L03_00348C90();

/* Updates the museum's tweak menu: up and down move the selection and scroll, left and right
   change the selected value within its limits (faster with a shoulder button held), and Triangle
   or Square closes it. The pvars hold the selected row, the row count and the first row shown. */
void func_L03_003487D8(u8 *moby) {
    s32 *menu = *(s32 **)(moby + 0x68);
    s32 step = 0;
    D_L03_001DF6B8 = 1;
    D_001A4DC0[0] = 5;
    if (*(unsigned long *)(D_001D52FC + 0x1A0) & 0x9000000000UL) {
        func_003C2880(moby);
        return;
    }
    if (*(s32 *)(D_001D52FC + 0x1A4) & 0x4000) {
        func_L01_00448248(menu, menu[1] - 1, 1);
        if (menu[2] < menu[0] - 15) menu[2]++;
    } else if (*(s32 *)(D_001D52FC + 0x1A4) & 0x1000) {
        func_L01_00448248(menu, 0, 1);
        if (menu[0] < menu[2]) menu[2]--;
    } else if (*(s32 *)(D_001D52FC + 0x1A0) & 0x2000) {
        step = (*(s32 *)(D_001D52FC + 0x1A0) & 15) ? 5 : 1;
    } else if (*(s32 *)(D_001D52FC + 0x1A0) & 0x8000) {
        step = (*(s32 *)(D_001D52FC + 0x1A0) & 15) ? -5 : -1;
    }
    /* A change is accepted at most once every 5 frames. */
    if (step && *(u16 *)(moby + 0x96) >= 5) {
        *(u16 *)(moby + 0x96) = 0;
        switch (D_L03_001E13C8[menu[0]]) {
        case 0: {
            s32 new_value = *D_L03_00281DA0[menu[0]];
            new_value += step;
            if (new_value > D_L03_00281FA0[menu[0]][1]) new_value = D_L03_00281FA0[menu[0]][1];
            else if (new_value < D_L03_00281FA0[menu[0]][0]) new_value = D_L03_00281FA0[menu[0]][0];
            *D_L03_00281DA0[menu[0]] = new_value;
            break;
        }
        case 1: {
            f32 new_value = *(f32 *)D_L03_00281DA0[menu[0]] + step * 0.01f;
            if (new_value > D_L03_00281FA0[menu[0]][1]) new_value = D_L03_00281FA0[menu[0]][1];
            else if (new_value < D_L03_00281FA0[menu[0]][0]) new_value = D_L03_00281FA0[menu[0]][0];
            *(f32 *)D_L03_00281DA0[menu[0]] = new_value;
            break;
        }
        case 2: {
            u8 new_value = *(u8 *)D_L03_00281DA0[menu[0]];
            new_value += step;
            if (new_value > D_L03_00281FA0[menu[0]][1]) new_value = D_L03_00281FA0[menu[0]][1];
            else if (new_value < D_L03_00281FA0[menu[0]][0]) new_value = D_L03_00281FA0[menu[0]][0];
            *(u8 *)D_L03_00281DA0[menu[0]] = new_value;
            break;
        }
        case 3: {
            s16 new_value = *(s16 *)D_L03_00281DA0[menu[0]];
            new_value += step;
            if (new_value > D_L03_00281FA0[menu[0]][1]) new_value = D_L03_00281FA0[menu[0]][1];
            else if (new_value < D_L03_00281FA0[menu[0]][0]) new_value = D_L03_00281FA0[menu[0]][0];
            *(s16 *)D_L03_00281DA0[menu[0]] = new_value;
            break;
        }
        }
    }
    func_L01_00404808(func_L03_00348C90, moby);
    (*(u16 *)(moby + 0x96))++;
}
/* localdecomp:end func_L03_003487D8 */

/* localdecomp:start func_L03_00348B88 */
typedef int u128_348B88 __attribute__((mode(TI)));
extern s32 D_L03_00281EA0[];
extern u8 D_L03_001E13C8_00348B88;
__asm__(".extern D_L03_001E13C8_00348B88, 64");
extern u8 *func_003C24B0(s32, s32);
/* Spawns the tweak menu moby at the owner's position and empties its 64 entries. Returns it, or
   0 if no moby is free. */
u8 *func_L03_00348B88(u8 *owner) {
    u8 *menu = func_003C24B0(0x118A, 0x80);
    s32 i;
    if (menu != 0) {
        *(u128_348B88 *)(menu + 0x10) = *(u128_348B88 *)(owner + 0x10);
        *(u8 **)(menu + 0xB8) = owner;
        menu[0x30] = 0xFF;
        for (i = 0; i < 64; i++) {
            D_L03_00281DA0[i] = 0;
            D_L03_00281EA0[i] = 0;
            (&D_L03_001E13C8_00348B88)[i] = 0;
        }
    }
    return menu;
}
/* localdecomp:end func_L03_00348B88 */

/* localdecomp:start func_L03_00348C18 */
extern u8 D_L03_001E13C8_00348C18[] __attribute__((section(".sdata")));
/* from rac2-decomp's func_L30_00413528 */
void func_L03_00348C18(void *menu, void *value, void *label, s32 type, s32 min_value, s32 max_value) {
    s32 *pvars = *(s32 **)((u8 *)menu + 0x68);
    s32 i;
    for (i = 0; i < 64; i++) {
        if (D_L03_00281DA0[i] == 0) {
            D_L03_00281DA0[i] = value;
            D_L03_00281EA0[i] = (s32)label;
            D_L03_001E13C8_00348C18[i] = type;
            D_L03_00281FA0[i][0] = min_value;
            D_L03_00281FA0[i][1] = max_value;
            pvars[1]++;
            return;
        }
    }
}
/* localdecomp:end func_L03_00348C18 */

/* localdecomp:start func_L03_00348C90 */
extern void func_003A9440(s32, long);
extern s32 func_00381FF0(s32);
extern void func_L01_00421738(s32, s32, s32, s32, s32, s32);
extern void func_L03_00400000(s32, s32, unsigned long, s32, s32);
extern void func_11B2E8(char *, char *, ...);
extern long func_129A18(f32);

__asm__(".extern D_L03_001DD568, 4");
__asm__(".extern D_L03_001DD578, 4");
__asm__(".extern D_L03_001DD57C, 4");
__asm__(".extern D_L03_001DD580, 4");
__asm__(".extern D_L03_001DD584, 4");
__asm__(".extern D_L03_001DD594, 4");
extern s32 D_L03_001DD568;
extern s32 D_L03_001DD56C;
extern s32 D_L03_001DD570;
extern s32 D_L03_001DD578;
extern s32 D_L03_001DD57C;
extern s32 D_L03_001DD580;
extern s32 D_L03_001DD584;
extern s32 D_L03_001DD58C;
extern s32 D_L03_001DD594;
extern char D_L03_001DD598[];
extern char D_L03_001DD5A0[];
extern char D_L03_001DD5A8[];
extern char D_L03_001DD5B0[];
extern s32 *D_L03_00281DA0[];
extern s32 D_L03_00281EA0[];
extern u8 D_L03_001E13C8[];

/* Draw callback for the tweak menu: the background, the title, and up to 16 rows from the scroll
   position, each with its label, a marker on the selected row and the current value. */
void func_L03_00348C90(char *moby) {
    char text[256];
    s32 i = 0, rows_drawn = 0;
    s32 *menu = *(s32 **)(moby + 0x68);
    func_003A9440(0x42, 0x8000000044LL);
    func_L01_00421738(D_L03_001DD568, D_L03_001DD56C, D_L03_001DD570, D_L03_001DD56C + D_L03_001DD578 * (menu[1] < 17 ? menu[1] : 16), D_L03_001DD594, 0);
    func_L03_00400000(2, 8, D_L03_001DD58C, func_00381FF0(0x1EBE), -1);
    for (; i < 64 - menu[2] && rows_drawn < menu[1] && rows_drawn < 16; i++) {
        if (!D_L03_00281DA0[i + menu[2]]) continue;
        rows_drawn++;
        if (D_L03_00281EA0[i]) {
            func_11B2E8(text, D_L03_001DD598, D_L03_00281EA0[i + menu[2]]);
            func_L03_00400000(D_L03_001DD580, D_L03_001DD584 + i * D_L03_001DD578, D_L03_001DD58C, (s32)text, -1);
        }
        if (menu[0] == i + menu[2]) {
            func_11B2E8(text, D_L03_001DD5A0);
            func_L03_00400000(D_L03_001DD580 - 16, D_L03_001DD584 + i * D_L03_001DD578, 0x80008000UL, (s32)text, -1);
        }
        switch (D_L03_001E13C8[i + menu[2]]) {
        case 0:
            func_11B2E8(text, D_L03_001DD5A8, *D_L03_00281DA0[i + menu[2]]);
            func_L03_00400000(D_L03_001DD57C, D_L03_001DD584 + i * D_L03_001DD578, 0x80008080UL, (s32)text, -1);
            break;
        case 1:
            func_11B2E8(text, D_L03_001DD5B0, func_129A18(*(f32 *)D_L03_00281DA0[i + menu[2]]));
            func_L03_00400000(D_L03_001DD57C, D_L03_001DD584 + i * D_L03_001DD578, 0x80008080UL, (s32)text, -1);
            break;
        case 2:
            func_11B2E8(text, D_L03_001DD5A8, *(u8 *)D_L03_00281DA0[i + menu[2]]);
            func_L03_00400000(D_L03_001DD57C, D_L03_001DD584 + i * D_L03_001DD578, 0x80008080UL, (s32)text, -1);
            break;
        case 3:
            func_11B2E8(text, D_L03_001DD5A8, *(s16 *)D_L03_00281DA0[i + menu[2]]);
            func_L03_00400000(D_L03_001DD57C, D_L03_001DD584 + i * D_L03_001DD578, 0x80008080UL, (s32)text, -1);
            break;
        case 4:
            break;
        }
    }
}
/* localdecomp:end func_L03_00348C90 */
