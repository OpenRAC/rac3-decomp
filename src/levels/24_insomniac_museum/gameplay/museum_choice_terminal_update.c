#include "common.h"

typedef struct {
    u8 f[28];
} V7;

/* localdecomp:start func_L24_003CB5A8 */
extern u8 D_001A4C60[];
extern s16 D_001A4DC0[];
extern u8 *D_001D52FC;
extern u8 D_L24_001DEAD0[];
__asm__(".extern D_L24_001E1B30, 8");
__asm__(".extern D_L24_001E1B70, 8");
extern u8 D_L24_001E1B30[8];
extern u8 D_L24_001E1B70[8];
extern f32 func_0038CF38(void *, void *);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern u8 *func_L24_003CB900(u8 *);
extern void func_L24_003CB990(u8 *, void *, s32, s32);
extern s32 func_00381FF0(s32);
extern s32 func_11B2E8();
extern void func_L03_0034B348(s32);

/* A terminal: near it, triangle opens a two-item choice menu; once the menu closes, choice 0 or
   1 calls func_L03_0034B348 with 0x1E or 0x24. */
void func_L24_003CB5A8(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 destination;
    switch (moby[0x20]) {
    case 0:
        pvars[1] = -1;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_0038CF38(moby + 0x10, D_001A4C60) <= 2.5f) {
            func_L01_00452560(0, 0xD, 0x169F, 1, 0, 0, 0);
            if (*(u32 *)(D_001D52FC + 0x1A4) & 0x10) {
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        D_001A4DC0[0] = 5;
        if (func_L01_004561B8(moby) != 0) {
            pvars[1] = -1;
            pvars[0] = (s32)func_L24_003CB900(moby);
            func_11B2E8(D_L24_001E1B30, D_L24_001DEAD0, func_00381FF0(0x16A1));
            func_11B2E8(D_L24_001E1B70, D_L24_001DEAD0, func_00381FF0(0x16A3));
            func_L24_003CB990((u8 *)pvars[0], &pvars[1], (s32)D_L24_001E1B30, 4);
            func_L24_003CB990((u8 *)pvars[0], &pvars[1], (s32)D_L24_001E1B70, 4);
        }
        func_L01_00452560(0, 1, 0, 1, 0, 0, 0);
        if (pvars[0] != 0 && *(s16 *)(pvars[0] + 0xAA) == 0x1F13 && *(u8 *)(pvars[0] + 0x20) != 0xFE && *(u8 *)(pvars[0] + 0x20) != 0xFD) {
            break;
        }
        if (pvars[1] == 0) {
            destination = 0x1E;
        } else if (pvars[1] == 1) {
            destination = 0x24;
        } else {
            goto other;
        }
        func_L03_0034B348(destination);
        func_L01_004450F0(moby, 1, -1);
        break;
    other:
        func_L01_004450F0(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L24_003CB5A8 */

/* localdecomp:start func_L24_003CB7C0 */
typedef struct {
    s32 cursor;
    s32 count;
    s32 scroll;
} S_3CB7C0;
extern s16 D_001A4DC0[];
extern s32 D_L24_001DF2B8;
extern u8 *D_001D52FC;
extern void *D_L24_002A2D50[];
extern void func_003C2880(void *);
extern void func_L01_00448248(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L24_003CBA10(char *);

/* Update of the pop-up menu: up and down move the cursor and scroll the list, cross stores the
   chosen row's index in that row's variable and closes, triangle or square stores -1 and closes.
   Queues the menu for drawing. */
void func_L24_003CB7C0(u8 *moby) {
    S_3CB7C0 *menu = *(S_3CB7C0 **)(moby + 0x68);
    u32 pressed;
    D_L24_001DF2B8 = 1;
    D_001A4DC0[0] = 5;
    if (*(unsigned long *)(D_001D52FC + 0x1A0) & 0x9000000000UL) {
        *(s32 *)D_L24_002A2D50[menu->cursor] = -1;
        func_003C2880(moby);
        return;
    }
    pressed = *(u32 *)(D_001D52FC + 0x1A4);
    if (pressed & 0x4000) {
        func_L01_00448248(menu, menu->count - 1, 1);
        if (menu->scroll < menu->cursor - 0xF) {
            menu->scroll++;
        }
    } else if ((pressed & 0x1000) == 0) {
        if ((pressed & 0x40) != 0) {
            *(s32 *)D_L24_002A2D50[menu->cursor] = menu->cursor;
            func_003C2880(moby);
            return;
        }
    } else {
        func_L01_00448248(menu, 0, 1);
        if (menu->cursor < menu->scroll) {
            menu->scroll--;
        }
    }
    func_L01_00404808(func_L24_003CBA10, moby);
}
/* localdecomp:end func_L24_003CB7C0 */

/* localdecomp:start func_L24_003CB900 */
typedef int u128_t __attribute__((mode(TI)));
extern void *D_L24_002A2D50[];
extern s32 D_L24_002A2E50[];
extern u8 D_L24_001E1BB0[8];
extern u8 *func_003C24B0(s32, s32);

/* Spawns the pop-up menu moby (class 0x1F13) at the caller, empties the 64-row item table and
   returns the menu, or 0. */
u8 *func_L24_003CB900(u8 *owner) {
    u8 *menu = func_003C24B0(0x1F13, 0x80);
    s32 i;
    u128_t pos;
    if (menu != 0) {
        pos = *(u128_t *)(owner + 0x10);
        *(u8 **)(menu + 0xB8) = owner;
        *(u128_t *)(menu + 0x10) = pos;
        menu[0x30] = 0xFF;
        for (i = 0; i < 0x40; i++) {
            D_L24_002A2D50[i] = 0;
            D_L24_002A2E50[i] = 0;
            D_L24_001E1BB0[i] = 0;
        }
    }
    return menu;
}
/* localdecomp:end func_L24_003CB900 */

/* localdecomp:start func_L24_003CB990 */
extern void *D_L24_002A2D50[];
extern s32 D_L24_002A2E50[];
extern u8 D_L24_001E1BB0[8];

/* Adds a row to the pop-up menu in the first free slot: the variable it edits, its label and its
   value type. */
void func_L24_003CB990(u8 *menu_moby, void *value, s32 label, s32 type) {
    s32 *menu = *(s32 **)(menu_moby + 0x68);
    s32 i;
    for (i = 0; i < 0x40; i++) {
        if (D_L24_002A2D50[i] == 0) {
            D_L24_002A2D50[i] = value;
            D_L24_002A2E50[i] = label;
            D_L24_001E1BB0[i] = type;
            menu[1]++;
            break;
        }
    }
}
/* localdecomp:end func_L24_003CB990 */

/* localdecomp:start func_L24_003CBA10 */
extern void func_003A9440(s32, unsigned long);
extern void func_L01_00421738(s32, s32, s32, s32, s32, s32);
extern s32 func_00381FF0(s32);
extern void func_L03_00400000(s32, s32, long, s32, s32);
extern s32 func_11B2E8();
extern s32 func_129A18(f32);

__asm__(".extern D_L24_001DEAD8, 4");
__asm__(".extern D_L24_001DEAE8, 4");
__asm__(".extern D_L24_001DEAEC, 4");
__asm__(".extern D_L24_001DEAF0, 4");
__asm__(".extern D_L24_001DEAF4, 4");
__asm__(".extern D_L24_001DEB04, 4");
extern s32 D_L24_001DEAD8;
extern s32 D_L24_001DEAE8;
extern s32 D_L24_001DEAEC;
extern s32 D_L24_001DEAF0;
extern s32 D_L24_001DEAF4;
extern s32 D_L24_001DEB04;
extern s32 D_L24_001DEADC;
extern s32 D_L24_001DEAE0;
extern s32 D_L24_001DEAFC;
extern char D_L24_001DEB08[];
extern char D_L24_001DEB10[];
extern char D_L24_001DEB18[];
extern char D_L24_001DEB20[];
extern char D_L24_001DEB28[];
extern u8 D_L24_001E1BB0[];
extern void *D_L24_002A2D50[];
extern s32 D_L24_002A2E50[];

/* Draw callback for the pop-up menu: the background box, title, up to 16 visible rows with their
   labels and current values (formatted by row type), and the cursor mark. */
void func_L24_003CBA10(char *moby) {
    char line[256];
    int *menu;
    int i, shown;
    menu = *(int **)(moby + 0x68);
    shown = 0;
    func_003A9440(0x42, 0x8000000044UL);
    func_L01_00421738(D_L24_001DEAD8, D_L24_001DEADC, D_L24_001DEAE0, D_L24_001DEADC + D_L24_001DEAE8 * (menu[1] < 17 ? menu[1] : 16), D_L24_001DEB04, 0);
    func_L03_00400000(D_L24_001DEAEC, 8, D_L24_001DEAFC, func_00381FF0(0x10AA), -1);
    for (i = 0; i < 0x40 - menu[2] && shown < menu[1] && shown < 16; i++) {
        if (D_L24_002A2D50[i + menu[2]]) {
            shown++;
            if (D_L24_002A2E50[i]) {
                func_11B2E8(line, D_L24_001DEB08, D_L24_002A2E50[i + menu[2]]);
                func_L03_00400000(D_L24_001DEAF0, D_L24_001DEAF4 + i * D_L24_001DEAE8, D_L24_001DEAFC, (s32)line, -1);
            }
            if (menu[0] == i + menu[2]) {
                func_11B2E8(line, D_L24_001DEB10);
                func_L03_00400000(D_L24_001DEAF0 - 16, D_L24_001DEAF4 + i * D_L24_001DEAE8, 0x80008000UL, (s32)line, -1);
            }
            switch (D_L24_001E1BB0[i + menu[2]]) {
            case 0:
                func_11B2E8(line, D_L24_001DEB18, *(int *)D_L24_002A2D50[i + menu[2]]);
                func_L03_00400000(D_L24_001DEAEC, D_L24_001DEAF4 + i * D_L24_001DEAE8, 0x80008080UL, (s32)line, -1);
                break;
            case 1:
                func_11B2E8(line, D_L24_001DEB20, func_129A18(*(f32 *)D_L24_002A2D50[i + menu[2]]));
                func_L03_00400000(D_L24_001DEAEC, D_L24_001DEAF4 + i * D_L24_001DEAE8, 0x80008080UL, (s32)line, -1);
                break;
            case 2:
                func_11B2E8(line, D_L24_001DEB18, *(u8 *)D_L24_002A2D50[i + menu[2]]);
                func_L03_00400000(D_L24_001DEAEC, D_L24_001DEAF4 + i * D_L24_001DEAE8, 0x80008080UL, (s32)line, -1);
                break;
            case 3:
                func_11B2E8(line, D_L24_001DEB18, *(s16 *)D_L24_002A2D50[i + menu[2]]);
                func_L03_00400000(D_L24_001DEAEC, D_L24_001DEAF4 + i * D_L24_001DEAE8, 0x80008080UL, (s32)line, -1);
                break;
            case 5: {
                u32 *p = (u32 *)D_L24_002A2D50[i + menu[2]];
                func_11B2E8(line, D_L24_001DEB28, *p >> 16, ((u8 *)p)[1], *p & 0xFF);
                func_L03_00400000(D_L24_001DEAEC, D_L24_001DEAF4 + i * D_L24_001DEAE8, 0x80008080UL, (s32)line, -1);
                break;
            }
            case 4:
            default:
                break;
            }
        } else if (D_L24_002A2E50[i]) {
            shown++;
            func_11B2E8(line, D_L24_001DEB08, D_L24_002A2E50[i + menu[2]]);
            func_L03_00400000(D_L24_001DEAF0, D_L24_001DEAF4 + i * D_L24_001DEAE8, D_L24_001DEAFC, (s32)line, -1);
        }
    }
}
/* localdecomp:end func_L24_003CBA10 */

/* localdecomp:start func_L24_003CBDC8 */
extern s32 func_L01_00456250(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);
extern f32 func_0038CF00(void *, void *);
extern f32 D_1A4C60[];

/* Removes itself at once if already triggered at start; later, when triggered, adds its first
   pvar word to the word at 0x142660 (the bolt count) and removes itself. */
void func_L24_003CBDC8(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 *g;

    if (moby[0x20] == 0) {
        if (func_L01_00456250(moby) > 0) {
            func_003C2880(moby);
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
    } else {
        if (func_L01_00456250(moby) > 0) {
            func_0038CF00(moby + 0x10, D_1A4C60);
            g = (s32 *)0x140000;
            g[0x998] = g[0x998] + *pvars;
            func_003C2880(moby);
        }
    }
}
/* localdecomp:end func_L24_003CBDC8 */

/* localdecomp:start func_L24_003CBE68 */
typedef struct {
    s32 variant;
    f32 bob_phase;
    f32 bob_offset;
    f32 base_z;
    u8 *child;
    s32 colour;
    s32 half_colour;
    s32 f1C;
} V_003CBE68;

extern f32 func_003C3D30(void *, s32, s32, f32);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038D308(void *, void *);
extern void func_13D3D0(u32);
extern s32 func_00382468(s32);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L03_0043F5D0(s32, s32, f32);
extern void func_003C7C38(void *);
extern void func_L24_003CC248(u8 *);
extern u8 D_001A4BE0[];
extern u8 *D_001A4F3C __attribute__((section(".data")));
extern s32 D_L24_001DEB38[2];
__asm__(".extern D_L24_001DEB38, 8");
extern s32 D_001DEB40_sda[2];
__asm__(".extern D_001DEB40_sda, 8");
extern s32 D_L24_001DEB48[2];
__asm__(".extern D_L24_001DEB48, 8");
extern f32 D_L24_001DEB4C;
__asm__(".extern D_L24_001DEB4C, 4");
extern f32 D_L24_001DEB50;
__asm__(".extern D_L24_001DEB50, 4");
extern s32 D_L24_001DF0C0;

/* Update of a floating, bobbing display item: picks its model variant and color at start; while
   the hero stands on its child moby it offers a prompt, and triangle shows that variant's text
   panel until triangle is pressed again. */
void func_L24_003CBE68(u8 *moby) {
    V_003CBE68 *pvars = *(V_003CBE68 **)(moby + 0x68);
    s32 *colour_ptr;
    s32 n;
    s32 half_r;
    s32 half_g;
    s32 half_b;
    s32 half_a;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        if (pvars->f1C != 0) {
            u8 *o = func_003C24B0(0x19E0, 0x80);
            pvars->child = o;
            if (o != 0) {
                *(u16 *)(o + 0x34) |= 0x10;
                func_L01_00456160(pvars->child, moby);
                pvars->child[0x21] = moby[0x21];
            }
        }
        *(f32 *)(moby + 0x18) += func_003824E0(0.0f, 0.5f) * 2.0f + 3.0f;
        *(f32 *)(moby + 0xF8) += func_00382498(0, 90) * 0.017453292f;
        func_0038D308(moby + 0xC0, moby + 0xF0);
        pvars->base_z = *(f32 *)(moby + 0x18);
        if (pvars->variant != 0) {
            func_13D3D0(*(volatile u32 *)0x10000800); /* T0_COUNT */
            pvars->variant = func_00382468(1);
            pvars->f1C = 0;
        }
        *(u16 *)(moby + 0x7C) = 1 << D_L24_001DEB48[pvars->variant];
        pvars->colour = D_L24_001DEB38[D_L24_001DEB48[pvars->variant]];
        colour_ptr = &D_L24_001DEB38[D_L24_001DEB48[pvars->variant]];
        {
            s32 g = ((u8 *)colour_ptr)[1];
            u32 w = *colour_ptr;
            s32 b = ((u8 *)colour_ptr)[2];
            half_g = g >> 1;
            half_b = b >> 1;
            half_a = w >> 25;
            half_r = (s32)(w & 0xFF) >> 1;
            pvars->half_colour = (half_a << 24) | (half_b << 16) | (half_g << 8) | half_r;
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (pvars->f1C != 0 && pvars->child != 0 && D_001A4F3C != 0 && D_001A4F3C == pvars->child &&
            D_001DEB40_sda[pvars->variant] != 0) {
            func_L01_00452560(0, 0xD, 0x16FF, 1, 0, 0, 0);
            if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        D_001A4BE0[0x25ED] = 1;
        *(s16 *)(D_001A4BE0 + 0x1E0) = 5;
        func_L01_00404A10(func_L24_003CC248, moby);
        if ((*(s32 *)(D_001D52FC + 0x1A4) & 0x10) || *(u16 *)(moby + 0x96) >= 600) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    func_L01_0044EAE0(moby, &pvars->bob_phase, &pvars->bob_offset, D_L24_001DEB4C, D_L24_001DEB50 * 0.017453292f * 0.020000001f, pvars->base_z);
    *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.017453292f);
    *(u16 *)(moby + 0x96) = 0;
    if (moby[0x31] != 0) {
        n = 100;
        *(s32 *)(moby + 0x78) = func_L03_0043F5D0(pvars->colour, pvars->half_colour, (f32)(D_L24_001DF0C0 % n) * 6.2831855f / (f32)n - 3.1415927f);
        if (pvars->child != 0) {
            *(s32 *)(pvars->child + 0x78) = *(s32 *)(moby + 0x78);
            func_003C7C38(pvars->child);
        }
    }
    (*(u16 *)(moby + 0x96))++;
}
/* localdecomp:end func_L24_003CBE68 */

/* localdecomp:start func_L24_003CC248 */
extern u8 D_L24_001DEB58[];
extern s32 D_001DEB40_sda[2];
__asm__(".extern D_001DEB40_sda, 8");
extern s32 func_00381FF0(s32);
extern void func_003AF408(void *, u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003A9440(s32, unsigned long);
extern void func_0038E138(void);

/* Draw callback: draws the display item's text for its variant in a text box. */
void func_L24_003CC248(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V7 box;
    s32 text;
    box = *(V7 *)D_L24_001DEB58;
    text = func_00381FF0(D_001DEB40_sda[*(s32 *)pvars]);
    func_003AF408(&box, 0x80F0F0F0, text, 1, 0, -1, 0, 0, 0, 0);
    func_003A9440(0x47, 0x5360B);
    func_0038E138();
}
/* localdecomp:end func_L24_003CC248 */
