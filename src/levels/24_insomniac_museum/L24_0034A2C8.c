#include "common.h"

typedef struct { char b[28]; } B28;

/* localdecomp:start func_L24_0034A2C8 */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    f32 delay;
    s32 life;
    s32 red;
    s32 green;
    s32 blue;
    s32 x20;
    s32 x24;
    s32 x28;
    f32 x2C;
    f32 x30;
    f32 x34;
    s32 x38;
    u8 *menu;
    s32 texture_set;
    s32 texture_index;
    s32 cuboid;
    s16 delay_min;
    s16 delay_max;
    s32 trigger_moby;
    f32 start_z;
} S_0034A2C8;

extern s32 D_001D545C;
extern u8 *D_001D52FC;
extern u8 D_001A4C60[];
extern void *D_001A4F3C[];
__asm__(".extern D_L24_001DF51C, 4");
extern u8 *D_L24_001DF51C;
extern u8 *D_L24_0021EFD8[];
extern char D_L24_001DD1D0[];
extern char D_L24_001DD1D8[];
extern char D_L24_001DD1E8[];
extern char D_L24_001DD1F8[];
extern char D_L24_001DD208[];
extern char D_L24_001DD218[];
extern char D_L24_001DD220[];
extern char D_L24_001DD228[];
extern char D_L24_001DD230[];
extern char D_L24_001DD240[];
extern char D_L24_001DD250[];
extern char D_L24_001DD260[];
extern char D_L24_001DD270[];
extern char D_L24_001DD280[];
extern char D_L24_001DD288[];
extern char D_L24_001DD298[];
extern char D_L24_001DD2A8[];
extern char D_L24_001DD2B8[];
extern s32 func_00382498(s32, s32);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452658(s32, s32);
extern s32 func_L01_004561B8(void *);
extern u8 *func_L03_00348B88(void *);
extern void func_L03_00348C18(void *, void *, void *, s32, s32, s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Update of a tweakable flame exhibit. State 1 waits for the hero to stand on its trigger moby
   or in its cuboid and press triangle, state 2 shows a tweak menu for the flame's values; in
   every state it emits a flame particle after a random delay. */
void func_L24_0034A2C8(u8 *moby) {
    S_0034A2C8 *pvars = *(S_0034A2C8 **)(moby + 0x68);
    u8 *flame;

    switch (moby[0x20]) {
    case 0:
        if (pvars->delay_max < 0) {
            pvars->delay_max = 0;
        }
        if (pvars->delay_min > pvars->delay_max) {
            pvars->delay_min = pvars->delay_max;
        } else if (pvars->delay_min < 0) {
            pvars->delay_min = 0;
        }
        pvars->delay = func_00382498(pvars->delay_min, pvars->delay_max);
        moby[0x30] = 0x40;
        *(s16 *)(moby + 0x32) = 0x40;
        pvars->start_z = *(f32 *)(moby + 0x18);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if ((pvars->trigger_moby != -1 && D_001A4F3C[0] != 0 && D_001A4F3C[0] == D_L24_001DF51C + (pvars->trigger_moby << 8))
            || (pvars->cuboid != -1 && func_00382380(D_001A4C60, pvars->cuboid, 0) != 0)) {
            func_L01_00452560(0, 1, 0x1235, 1, 0, 0, 0);
            if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                func_L01_00452658(0, 1);
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            pvars->menu = func_L03_00348B88(moby);
            if (D_001D545C == 0x18) {
                func_L03_00348C18(pvars->menu, moby + 0x18, D_L24_001DD1D0, 1, pvars->start_z, pvars->start_z + 5.0f);
                func_L03_00348C18(pvars->menu, &pvars->x0, D_L24_001DD1D8, 1, -1, 1);
                func_L03_00348C18(pvars->menu, &pvars->x4, D_L24_001DD1E8, 1, -1, 1);
                func_L03_00348C18(pvars->menu, &pvars->x8, D_L24_001DD1F8, 1, -1, 1);
                func_L03_00348C18(pvars->menu, &pvars->life, D_L24_001DD208, 0, 0, 30);
                func_L03_00348C18(pvars->menu, &pvars->red, D_L24_001DD218, 0, 0, 255);
                func_L03_00348C18(pvars->menu, &pvars->green, D_L24_001DD220, 0, 0, 255);
                func_L03_00348C18(pvars->menu, &pvars->blue, D_L24_001DD228, 0, 0, 255);
                func_L03_00348C18(pvars->menu, &pvars->x20, D_L24_001DD230, 0, -100, 100);
                func_L03_00348C18(pvars->menu, &pvars->x24, D_L24_001DD240, 0, 0, 127);
                func_L03_00348C18(pvars->menu, &pvars->x28, D_L24_001DD250, 0, 0, 127);
                func_L03_00348C18(pvars->menu, &pvars->x2C, D_L24_001DD260, 1, 0, 1000);
                func_L03_00348C18(pvars->menu, &pvars->x30, D_L24_001DD270, 1, 0, 1000);
                func_L03_00348C18(pvars->menu, &pvars->x34, D_L24_001DD280, 1, -1, 1);
                func_L03_00348C18(pvars->menu, &pvars->texture_set, D_L24_001DD288, 0, 0, 103);
                func_L03_00348C18(pvars->menu, &pvars->texture_index, D_L24_001DD298, 0, 0, 20);
                func_L03_00348C18(pvars->menu, &pvars->delay_min, D_L24_001DD2A8, 3, 2, 60);
                func_L03_00348C18(pvars->menu, &pvars->delay_max, D_L24_001DD2B8, 3, 2, 60);
            } else {
                func_L03_00348C18(pvars->menu, &pvars->x0, D_L24_001DD1D8, 1, -1000, 1000);
                func_L03_00348C18(pvars->menu, &pvars->x4, D_L24_001DD1E8, 1, -1000, 1000);
                func_L03_00348C18(pvars->menu, &pvars->x8, D_L24_001DD1F8, 1, -1000, 1000);
                func_L03_00348C18(pvars->menu, &pvars->life, D_L24_001DD208, 0, 0, 50);
                func_L03_00348C18(pvars->menu, &pvars->red, D_L24_001DD218, 0, 0, 255);
                func_L03_00348C18(pvars->menu, &pvars->green, D_L24_001DD220, 0, 0, 255);
                func_L03_00348C18(pvars->menu, &pvars->blue, D_L24_001DD228, 0, 0, 255);
                func_L03_00348C18(pvars->menu, &pvars->x20, D_L24_001DD230, 0, -1000, 1000);
                func_L03_00348C18(pvars->menu, &pvars->x24, D_L24_001DD240, 0, 0, 127);
                func_L03_00348C18(pvars->menu, &pvars->x28, D_L24_001DD250, 0, 0, 127);
                func_L03_00348C18(pvars->menu, &pvars->x2C, D_L24_001DD260, 1, 0, 1000);
                func_L03_00348C18(pvars->menu, &pvars->x30, D_L24_001DD270, 1, 0, 1000);
                func_L03_00348C18(pvars->menu, &pvars->x34, D_L24_001DD280, 1, -1000, 1000);
                func_L03_00348C18(pvars->menu, &pvars->texture_set, D_L24_001DD288, 0, 0, 103);
                func_L03_00348C18(pvars->menu, &pvars->texture_index, D_L24_001DD298, 0, 0, 20);
                func_L03_00348C18(pvars->menu, &pvars->delay_min, D_L24_001DD2A8, 3, 0, 1000);
                func_L03_00348C18(pvars->menu, &pvars->delay_max, D_L24_001DD2B8, 3, 0, 1000);
            }
        }
        if (pvars->menu == 0 || *(s16 *)(pvars->menu + 0xAA) != 0x118A || pvars->menu[0x20] == 0xFE || pvars->menu[0x20] == 0xFD) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }

    if (pvars->delay-- == 0.0f) {
        if (pvars->delay_min > pvars->delay_max) {
            pvars->delay_min = pvars->delay_max;
        } else if (pvars->delay_min < 0) {
            pvars->delay_min = 0;
        }
        pvars->delay = func_00382498(pvars->delay_min, pvars->delay_max);
        flame = func_L01_0046FB40(moby + 0x10, pvars, (pvars->life * 5 + 2) / 6,
                              (pvars->blue << 16) | (pvars->green << 8) | pvars->red,
                              pvars->x20, pvars->x24, pvars->x28,
                              pvars->x2C * 210000.0f, pvars->x30 * 210000.0f, pvars->x34, pvars->x38);
        if (flame != 0) {
            flame[9] = 0xFF;
            flame[2] = D_L24_0021EFD8[pvars->texture_set][pvars->texture_index];
        }
    }
}
/* localdecomp:end func_L24_0034A2C8 */

/* localdecomp:start func_L24_0034AA48 */
typedef union { u32 w; u8 c[4]; } C4_0034AA48;
__asm__(".extern D_L24_001DD2D0, 4");
extern C4_0034AA48 D_L24_001DD2D0[] __attribute__((section(".sdata")));
__asm__(".extern D_L24_001DD34C, 4");
__asm__(".extern D_L24_001DD350, 4");
extern f32 D_L24_001DD34C __attribute__((section(".sdata")));
extern f32 D_L24_001DD350 __attribute__((section(".sdata")));
extern s32 D_L24_002B1000[];
extern s32 D_L24_002B0FA0[];
extern void *D_001A4F3C[];
extern u8 D_001A4BE0[];
extern u8 *D_001D52FC;
extern s32 D_001DF0C0;
extern f32 func_003C3D30(void *, s32, s32, f32);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038D308(void *, void *);
extern void func_0013D3D0(s32);
extern s32 func_00382468(s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00404A10(void *, void *);
extern void func_L24_0034AF10(u8 *obj);
extern void func_L24_0034AE40(u8 *obj);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L03_0043F5D0(f32, s32, s32);
extern void func_003C7C38(void *);

/* Packs four channel values into a color word with red in the low byte. */
static __inline__ u32 rgba_0034AA48(s32 red, s32 green, s32 blue, s32 alpha) {
    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

/* Update of a bobbing, glowing museum info point for one of 23 entries (a random one if the
   index is out of range). While the hero stands on its pad it shows the entry's title, and
   triangle opens the description; the description closes on triangle or after 600 frames. */
void func_L24_0034AA48(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    C4_0034AA48 *color;
    s32 period;
    s32 glow;
    s32 red, green, blue, alpha;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        if (*(s32 *)(pvars + 0x1C) != 0) {
            u8 *pad = func_003C24B0(0x19E0, 0x80);
            *(u8 **)(pvars + 0x10) = pad;
            if (pad != 0) {
                *(u16 *)(pad + 0x34) |= 0x10;
                func_L01_00456160(*(u8 **)(pvars + 0x10), moby);
                (*(u8 **)(pvars + 0x10))[0x21] = moby[0x21];
            }
        }
        *(f32 *)(moby + 0x18) += func_003824E0(0.0f, 0.5f) * 2.0f + 3.0f;
        *(f32 *)(moby + 0xF8) += (f32)func_00382498(0, 0x5A) * 0.017453292f;
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(f32 *)(pvars + 0xC) = *(f32 *)(moby + 0x18);
        if (*(u32 *)pvars >= 0x17) {
            func_0013D3D0(*(volatile s32 *)0x10000800);
            *(s32 *)pvars = func_00382468(0x17);
            *(s32 *)(pvars + 0x1C) = 0;
        }
        *(s16 *)(moby + 0x7C) = 1 << D_L24_002B1000[*(s32 *)pvars];
        *(C4_0034AA48 *)(pvars + 0x14) = D_L24_001DD2D0[D_L24_002B1000[*(s32 *)pvars]];
        color = &D_L24_001DD2D0[D_L24_002B1000[*(s32 *)pvars]];
        alpha = color->w >> 24;
        alpha >>= 1;
        red = color->w & 0xFF;
        green = color->c[1];
        blue = color->c[2];
        *(s32 *)(pvars + 0x18) = rgba_0034AA48(red >> 1, green >> 1, blue >> 1, alpha);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (*(s32 *)(pvars + 0x1C) != 0 && *(void **)(pvars + 0x10) != 0) {
            if (D_001A4F3C[0] != 0 && D_001A4F3C[0] == *(void **)(pvars + 0x10)) {
                if (D_L24_002B0FA0[*(s32 *)pvars] != 0) {
                    func_L01_00452560(0, 0xD, 0x16FF, 1, 0, 0, 0);
                    if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                        func_L01_004450F0(moby, 2, -1);
                    }
                }
                func_L01_00404A10(func_L24_0034AF10, moby);
            }
        }
        break;
    case 2:
        D_001A4BE0[0x25ED] = 1;
        *(s16 *)(D_001A4BE0 + 0x1E0) = 5;
        func_L01_00404A10(func_L24_0034AE40, moby);
        if ((*(s32 *)(D_001D52FC + 0x1A4) & 0x10) || *(u16 *)(moby + 0x96) >= 600) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    func_L01_0044EAE0(moby, pvars + 4, pvars + 8, D_L24_001DD34C, D_L24_001DD350 * 0.017453292f * 0.020000001f, *(f32 *)(pvars + 0xC));
    *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.017453292f);
    *(u16 *)(moby + 0x96) = 0;
    if (moby[0x31] != 0) {
        period = 100;
        glow = func_L03_0043F5D0((f32)(D_001DF0C0 % period) * 6.2831855f / (f32)period - 3.1415927f,
                              *(s32 *)(pvars + 0x14), *(s32 *)(pvars + 0x18));
        *(s32 *)(moby + 0x78) = glow;
        if (*(u8 **)(pvars + 0x10) != 0) {
            *(s32 *)(*(u8 **)(pvars + 0x10) + 0x78) = glow;
            func_003C7C38(*(u8 **)(pvars + 0x10));
        }
    }
    *(u16 *)(moby + 0x96) += 1;
}
/* localdecomp:end func_L24_0034AA48 */

/* localdecomp:start func_L24_0034AE40 */
extern B28 D_L24_001DD358;
extern s32 D_L24_002B0FA0[];
extern s32 func_00381FF0(s32 a);
extern void func_003AF408(void *buf, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern void func_003A9440(s32, unsigned long);
extern void func_0038E138(void);

/* Draw callback of the museum info point: draws the description text of its entry. */
void func_L24_0034AE40(u8 *moby) {
    s32 *entry = *(s32 **)(moby + 0x68);
    B28 box = D_L24_001DD358;
    s32 text = func_00381FF0(D_L24_002B0FA0[*entry]);
    func_003AF408(&box, 0x80F0F0F0, text, 1, 0, -1, 0, 0, 0, 0);
    func_003A9440(0x47, 0x5360B);
    func_0038E138();
}
/* localdecomp:end func_L24_0034AE40 */

/* localdecomp:start func_L24_0034AF10 */
extern B28 D_L24_001DD378;
extern s32 D_L24_002B1000[];
__asm__(".extern D_001DD310_sda, 8");
extern s32 D_001DD310_sda[2];
extern s32 func_00381FF0(s32 a);
extern void func_003AF408(void *buf, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern void func_003A9440(s32, unsigned long);
extern void func_0038E138(void);

/* Draw callback of the museum info point: draws the title that belongs to its entry's category. */
void func_L24_0034AF10(u8 *moby) {
    s32 *title_ids = D_001DD310_sda;
    s32 category = D_L24_002B1000[**(s32 **)(moby + 0x68)];
    B28 box = D_L24_001DD378;
    s32 text = func_00381FF0(title_ids[category]);
    func_003AF408(&box, 0x80F0F0F0, text, 1, 0, -1, 0, 0, 0, 0);
    func_003A9440(0x47, 0x5360B);
    func_0038E138();
}
/* localdecomp:end func_L24_0034AF10 */

/* localdecomp:start func_L24_0034AFF0 */
/* PAL port of the NTSC-U match src/us/levels/func_L24_0034A1B8.c: PAL's frame counts are 5/6 and its rates 6/5 of NTSC-U's */
extern s32 func_L24_0034B930(u8 *obj);
extern void func_L24_0034C088(u8 *), func_L24_0034C208(u8 *), func_L24_0034C348(u8 *), func_L24_0034CCA0(void *), func_L24_0034BBD8(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
void func_L01_00315900(s32, s32, s32);
extern s32 func_00382498(s32, s32), func_00382468(s32);
extern void func_003C4138(void *, f32, f32);
extern void func_L01_0045A748(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_0045BD10(void *, f32);
extern f32 func_L01_004395E0(void *);
extern s32 D_001DD39C_sda, D_001DD3A0_sda;
__asm__(".extern D_001DD39C_sda, 4");
__asm__(".extern D_001DD3A0_sda, 4");
typedef struct { u8 pad[0x80]; f32 x, y; } G_0034AFF0;
extern u8 D_001A4C60[];
/* Update of a walking fighter with two chain arms: runs its animation and state machine (turning
   to face the hero, rising and dropping, reaching out with the arms) and then moves, damages and
   draws the arms. The float at pvars+0x584 is how far the arms are extended. */
void func_L24_0034AFF0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (func_L24_0034B930(moby)) return;
    if (!*(s32 *)(pvars + 0x588)) {
        func_L24_0034C088(moby);
        func_L24_0034C208(moby);
        func_L24_0034C348(moby);
        return;
    }
    switch (moby[0x95]) {
    case 0:
        if (*(s16 *)(pvars + 0x234) == 1) {
            *(f32 *)(pvars + 0x584) = 0.5f;
            if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 4);
            func_L01_004450F0(moby, 3, 2);
        } else if (*(s32 *)(pvars + 0x4b8)) {
            func_L01_004450F0(moby, 2, 1);
            *(s32 *)(pvars + 0x4b8) = 0;
            if (*(s32 *)(pvars + 0x4b0) < 250) *(s32 *)(pvars + 0x4b0) = (func_00382498(480, 600) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (*(s16 *)(pvars + 0x234) == 1) func_L01_004450F0(moby, 5, 2);
        else if (!*(s32 *)(pvars + 0x4b0)) func_L01_004450F0(moby, 1, 0);
        break;
    case 2:
        break;
    case 3:
        func_003C4138(pvars + 0x584, 0.6f, 0.040000003f);
        if (moby[0x60] & 2) {
            func_L24_0034BBD8(moby);
            func_L01_00315900((s32)moby, 0, 0);
            return;
        }
        break;
    }
    switch (moby[0x20]) {
    case 1: break;
    case 2: break;
    case 3:
        if (moby[0x60] & 2) {
            if (moby[0x43] != 2) func_003C3A10(moby, 2, 0, 4);
            func_L01_004450F0(moby, 5, -1);
            D_001DD39C_sda = 0;
        }
        break;
    case 4:
        func_003C4138(pvars + 0x584, 0.6f, 0.040000003f);
        func_L01_0045A748(moby, D_001A4C60);
        func_L01_004450F0(moby, 5, -1);
        if (moby[0x43] != 2) func_003C3A10(moby, 2, 0, 5);
        if (!func_00382468(4)) {
            if (moby[0x43] != 15) func_003C3A10(moby, 15, 0, 5);
        }
        break;
    case 5:
        func_L01_0045BD10(moby, func_0038D160((*(G_0034AFF0 *)&D_001A4BE0).x - *(f32 *)(moby + 0x10), (*(G_0034AFF0 *)&D_001A4BE0).y - *(f32 *)(moby + 0x14)));
        func_003C4138(pvars + 0x584, 1.6f, 0.035000004f);
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 6, -1);
            if (moby[0x43] != 7) func_003C3A10(moby, 7, 0, 8);
            if (D_001DD39C_sda) {
                if (moby[0x43] != 6) func_003C3A10(moby, 6, 0, 8);
                func_L01_004450F0(moby, 7, -1);
                if (D_001DD39C_sda == 2 && func_00382468(10)) {
                    if (moby[0x43] != func_00382468(2) + 4) func_003C3A10(moby, func_00382468(2) + 4, 0, 8);
                }
            }
        }
        break;
    case 7:
        if (func_L01_004395E0(moby) < 125.0f && (moby[0x42] == 6 || moby[0x43] == 6)) {
            func_003C4138(pvars + 0x584, 0.0f, 0.080000006f);
        } else if (moby[0x42] == 6) {
            func_003C4138(pvars + 0x584, 0.6f, 0.080000006f);
        } else {
            func_003C4138(pvars + 0x584, 0.6f, 0.8000001f);
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 4);
            func_L01_004450F0(moby, 3, 2);
        }
        break;
    case 6:
        func_003C4138(pvars + 0x584, 0.5f, 0.16000001f);
        if (moby[0x60] & 2) {
            if (moby[0x42] == 7) {
                func_L01_004450F0(moby, 8, -1);
                if (moby[0x43] != 11) func_003C3A10(moby, 11, 0, 8);
            } else if (D_001DD39C_sda == 2) {
                if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 4);
                func_L01_004450F0(moby, 3, 2);
            } else {
                func_L01_004450F0(moby, 4, -1);
                if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 8);
            }
        }
        break;
    case 8:
        func_003C4138(pvars + 0x584, 0.6f, 0.040000003f);
        if (moby[0x60] & 2) {
            if (moby[0x43] != 8) func_003C3A10(moby, 8, 0, 8);
            func_L01_004450F0(moby, 9, -1);
            D_001DD39C_sda = 1;
        }
        break;
    case 9:
        func_L01_0045BD10(moby, func_0038D160((*(G_0034AFF0 *)&D_001A4BE0).x - *(f32 *)(moby + 0x10), (*(G_0034AFF0 *)&D_001A4BE0).y - *(f32 *)(moby + 0x14)));
        if (*(f32 *)(pvars + 0x58c) + 3.0f < *(f32 *)(moby + 0x18)) {
            if (moby[0x43] != 10) func_003C3A10(moby, 10, 0, 8);
            func_L01_004450F0(moby, 12, -1);
            if (D_001DD3A0_sda) {
                if (moby[0x43] != 9) func_003C3A10(moby, 9, 0, 8);
            }
        } else *(f32 *)(moby + 0x18) += 0.20000002f;
        break;
    case 12:
        func_L01_0045BD10(moby, func_0038D160((*(G_0034AFF0 *)&D_001A4BE0).x - *(f32 *)(moby + 0x10), (*(G_0034AFF0 *)&D_001A4BE0).y - *(f32 *)(moby + 0x14)));
        if (func_L01_004395E0(moby) < 19.0f) {
            func_003C4138(pvars + 0x584, 0.7f, 0.060000002f);
        } else {
            func_003C4138(pvars + 0x584, 2.0f, 0.36f);
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 11, -1);
            if (moby[0x43] != 13) func_003C3A10(moby, 13, 0, 8);
            if (D_001DD3A0_sda) {
                if (moby[0x43] != 14) func_003C3A10(moby, 14, 0, 8);
            }
        }
        break;
    case 11:
        func_L01_0045BD10(moby, func_0038D160((*(G_0034AFF0 *)&D_001A4BE0).x - *(f32 *)(moby + 0x10), (*(G_0034AFF0 *)&D_001A4BE0).y - *(f32 *)(moby + 0x14)));
        func_003C4138(pvars + 0x584, 0.6f, 0.120000005f);
        if (moby[0x60] & 2) {
            if (moby[0x43] != 8) func_003C3A10(moby, 8, 0, 4);
            func_L01_004450F0(moby, 9, -1);
            if (D_001DD3A0_sda) {
                func_L01_004450F0(moby, 10, -1);
            }
            D_001DD3A0_sda = 1;
        }
        break;
    case 10:
        func_003C4138(pvars + 0x584, 0.5f, 0.040000003f);
        func_L01_0045BD10(moby, func_0038D160((*(G_0034AFF0 *)&D_001A4BE0).x - *(f32 *)(moby + 0x10), (*(G_0034AFF0 *)&D_001A4BE0).y - *(f32 *)(moby + 0x14)));
        if (*(f32 *)(moby + 0x18) <= *(f32 *)(pvars + 0x58c)) {
            if (moby[0x43] != 12) func_003C3A10(moby, 12, 0, 8);
            func_L01_004450F0(moby, 13, -1);
        } else *(f32 *)(moby + 0x18) -= 0.120000005f;
        break;
    case 13:
        if (moby[0x60] & 2) {
            if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 8);
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    }
    func_L24_0034C088(moby);
    func_L24_0034C208(moby);
    func_L24_0034C348(moby);
    func_L24_0034CCA0(moby);
}
/* localdecomp:end func_L24_0034AFF0 */

/* localdecomp:start func_L24_0034B930 */
extern s32 func_L24_0034BA30(void *arg);
extern void func_L01_0044ABD0(void *, void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern f32 func_L01_004474E8(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L24_0043C3B0(u8 *, s32, s32, s32, f32, f32);

/* Per-frame damage handling of the chain-arm walker, initializing it first in state 0: takes
   hits off its health and switches it to state 0xE when that runs out. Returns 1 only if
   initialization says to skip the rest of the update. */
s32 func_L24_0034B930(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 hit;
    s32 cooled_down;
    f32 damage;

    if (moby[0x20] == 0) {
        if (func_L24_0034BA30(moby) != 0) {
            return 1;
        }
    }
    func_L01_0044ABD0(moby, pvars + 0x160);
    hit = func_L01_00447490(moby, 0x10000, 0);
    cooled_down = func_0038CB00(pvars + 0x36);
    damage = func_L01_004474E8(moby, cooled_down != 0 ? hit : 0);
    moby[0xA8] = 0xFF;
    *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) - damage;
    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
        if (moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, 0x11);
        }
        func_L01_004450F0(moby, 0xE, 3);
    }
    func_L24_0043C3B0(moby, *(s32 *)(pvars + 0x4A0), 0, 0, 30.0f, 10.0f);
    return 0;
}
/* localdecomp:end func_L24_0034B930 */

/* localdecomp:start func_L24_0034BA30 */
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L24_0034BC48(void *arg);
extern void func_L24_0034BF38(u8 *obj);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
__asm__(".extern D_L24_001DD39C, 4");
__asm__(".extern D_L24_001DD3A0, 4");
extern s32 D_L24_001DD39C;
extern s32 D_L24_001DD3A0;

/* Sets up the chain-arm walker: health 100, walking limits, scale, the two arms and its first
   state. Returns 0. */
s32 func_L24_0034BA30(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 start_z;

    *(s32 *)(pvars + 0x580) = 0;
    D_L24_001DD39C = 0;
    start_z = *(f32 *)(moby + 0x18);
    D_L24_001DD3A0 = 0;
    *(f32 *)(pvars + 0x58C) = start_z;
    if (*(s16 *)(moby + 0xB2) == 0x34) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    pvars[0x1A8] = 3;
    *(f32 *)(pvars + 0x190) = 0.5f;
    pvars[0x170] = 0xE;
    pvars[0x176] = 3;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 100;
        *(f32 *)(pvars + 0x30) = 100.0f;
    }
    *(f32 *)(pvars + 0x40) = 2.0f;
    *(f32 *)(pvars + 0x80) = 0.9599311f;
    *(f32 *)(pvars + 0xA0) = 1.4835298f;
    *(f32 *)(pvars + 0x9C) = 0.002f;
    *(f32 *)(pvars + 0xA4) = 1.5f;
    *(f32 *)(pvars + 0x74) = 4.5f;
    *(f32 *)(pvars + 0x70) = 6.0f;
    func_L01_0045BD78(moby, 0.0048f, 0.120000005f, 0.0069813174f, 0.47472957f);
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.75f;
    *(s32 *)(pvars + 0x584) = 0;
    func_L24_0034BC48(moby);
    func_L24_0034BF38(moby);
    func_L01_004450F0(moby, 1, 0);
    if (moby[0x43] != 0) {
        func_003C3A10(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L24_0034BA30 */

/* localdecomp:start func_L24_0034BBD8 */
void func_L01_004443E8(s32, s32, s32);
void func_L01_00315900(s32, s32, s32);

/* Kills the chain-arm walker and adds all ten arm link mobys to the death list. */
void func_L24_0034BBD8(void *moby) {
    s32 *link;
    s32 *pvars;
    s32 remaining;

    pvars = *(s32 **)((u8 *)moby + 0x68);
    func_L01_004443E8((s32)moby, 0, 3);
    link = (s32 *)((u8 *)pvars + 0x560);
    remaining = 4;
    do {
        func_L01_00315900(link[-8], 0, 0);
        remaining--;
        func_L01_00315900(link[0], 0, 0);
        link++;
    } while (remaining >= 0);
}
/* localdecomp:end func_L24_0034BBD8 */

/* localdecomp:start func_L24_0034BC48 */
#include "vu0.h"
extern void func_0038CB78(void *, s32, s32);
extern void func_L01_0043A430(void *, s32, void *);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, void *);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern void func_L01_0044FD88(void *, void *, s32, s32);
extern void func_003C2F58(void *, s32, void *);

/* Builds the two arms: shrinks two of the walker's joints (hooks at pvars+0x500 and +0x4C0)
   almost to nothing and hangs a chain of five link mobys (classes 0x1838 to 0x183C) in their
   place. */
void func_L24_0034BC48(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 right_tip[4];
    f32 left_tip[4];
    u8 **left_links;
    u8 **right_links;
    s32 i;
    s32 j;

    func_0038CB78(pvars + 0x500, 0, 0x40);
    func_0038CB78(pvars + 0x4C0, 0, 0x40);
    func_L01_0043A430(moby, 1, pvars + 0x500);
    func_L01_0043A430(moby, 0, pvars + 0x4C0);
    *(f32 *)(pvars + 0x528) = 0.0001f;
    *(f32 *)(pvars + 0x524) = 0.0001f;
    *(f32 *)(pvars + 0x520) = 0.0001f;
    *(f32 *)(pvars + 0x4E8) = 0.0001f;
    *(f32 *)(pvars + 0x4E4) = 0.0001f;
    *(f32 *)(pvars + 0x4E0) = 0.0001f;
    pvars[0x502] = 1;
    pvars[0x4C2] = 1;
    *(u8 **)(pvars + 0x540) = func_003C24B0(0x1838, 0x80);
    func_L01_00456160(*(u8 **)(pvars + 0x540), moby);
    *(u16 *)(*(u8 **)(pvars + 0x540) + 0x34) |= 0x8000;
    *(f32 *)(*(u8 **)(pvars + 0x540) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x540) + 0x24) + 0x24) * 0.75f;
    func_L01_0043B9E8(*(u8 **)(pvars + 0x540), 0x40, 0x10, 0x80);
    func_L01_0044FD88(moby, *(u8 **)(pvars + 0x540), 1, 0);
    left_links = (u8 **)(pvars + 0x540);
    for (i = 1; i < 5; i++) {
        left_links[i] = func_003C24B0(i + 0x1838, 0x80);
        func_L01_00456160(left_links[i], moby);
        *(u16 *)(left_links[i] + 0x34) |= 0x200;
        func_L01_0043B9E8(left_links[i], 0x40, 0x10, 0x80);
        *(f32 *)(left_links[i] + 0x2C) = *(f32 *)(*(u8 **)(left_links[i] + 0x24) + 0x24) * 0.75f;
        func_L01_0044FD88(left_links[i - 1], left_links[i], 0, 0);
    }
    *(u8 **)(pvars + 0x560) = func_003C24B0(0x1838, 0x80);
    func_L01_00456160(*(u8 **)(pvars + 0x560), moby);
    *(f32 *)(*(u8 **)(pvars + 0x560) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x560) + 0x24) + 0x24) * 0.75f;
    func_L01_0043B9E8(*(u8 **)(pvars + 0x560), 0x40, 0x10, 0x80);
    func_L01_0044FD88(moby, *(u8 **)(pvars + 0x560), 0, 0);
    right_links = (u8 **)(pvars + 0x560);
    for (j = 1; j < 5; j++) {
        right_links[j] = func_003C24B0(j + 0x1838, 0x80);
        func_L01_00456160(right_links[j], moby);
        *(u16 *)(right_links[j] + 0x34) |= 0x200;
        func_L01_0043B9E8(right_links[j], 0x40, 0x10, 0x80);
        *(f32 *)(right_links[j] + 0x2C) = *(f32 *)(*(u8 **)(right_links[j] + 0x24) + 0x24) * 0.75f;
        func_L01_0044FD88(right_links[j - 1], right_links[j], 0, 0);
    }
    func_003C2F58(*(u8 **)(pvars + 0x540), 0, left_tip);
    func_003C2F58(*(u8 **)(pvars + 0x560), 0, right_tip);
    *(vu0_q *)(pvars + 0x2C0) = *(vu0_q *)left_tip;
    *(vu0_q *)(pvars + 0x3F0) = *(vu0_q *)right_tip;
}
/* localdecomp:end func_L24_0034BC48 */

/* localdecomp:start func_L24_0034BF38 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern void func_003C2EC0(char *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L24_0034C618(s32, s32, s32, void *, s32);

/* Computes the starting rest point of each of the first four links of both arms from its joint
   direction and the arm length, and aims the next link at it. */
void func_L24_0034BF38(u8 *moby) {
    u8 work[0x60];
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *points;
    s32 *links;
    s32 remaining;
    s32 remaining_right;
    u8 *right_points;
    s32 *right_links;

    points = pvars + 0x250;
    links = (s32 *)(pvars + 0x540);
    remaining = 3;
    do {
        func_003C2EC0((char *)links[0], 0, work + 0x10);
        remaining--;
        func_0038CF68(work, work + 0x10, *(f32 *)(pvars + 0x584));
        vec_add_ab(points, work, work + 0x40);
        *(u128_t *)(points + 0x90) = *(u128_t *)points;
        *(u128_t *)(work + 0x50) = *(u128_t *)points;
        points += 0x10;
        func_L24_0034C618(links[0], links[1], 0, work + 0x50, 0);
        links++;
    } while (remaining >= 0);
    right_points = pvars + 0x380;
    right_links = (s32 *)(pvars + 0x560);
    remaining_right = 3;
    do {
        func_003C2EC0((char *)right_links[0], 0, work + 0x10);
        remaining_right--;
        func_0038CF68(work, work + 0x10, *(f32 *)(pvars + 0x584));
        vec_add_ab(right_points, work, work + 0x40);
        *(u128_t *)(right_points + 0x90) = *(u128_t *)right_points;
        *(u128_t *)(work + 0x50) = *(u128_t *)right_points;
        right_points += 0x10;
        func_L24_0034C618(right_links[0], right_links[1], 0, work + 0x50, 0);
        right_links++;
    } while (remaining_right >= 0);
}
/* localdecomp:end func_L24_0034BF38 */

/* localdecomp:start func_L24_0034C088 */
#include "vu0.h"
extern void func_003C2EC0(char *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);

/* Recomputes the target point of each arm segment from its link's joint and the arm length,
   keeping it at least 0.25 above the ground under the current point. */
void func_L24_0034C088(u8 *moby) {
    u8 work[0x50];
    u8 *pvars = *(u8 **)(moby + 0x68);
    char **left_links;
    char **right_links;
    s32 i;
    s32 j;
    f32 floor_z;

    left_links = (char **)(pvars + 0x540);
    for (i = 0; i < 4; i++) {
        func_003C2EC0(left_links[i], 0, work + 0x10);
        func_0038CF68(work, work + 0x10, *(f32 *)(pvars + 0x584));
        vec_add_ab(pvars + 0x2E0 + i * 16, work, work + 0x40);
        floor_z = func_003C3D30(pvars + 0x250 + i * 16, 2, 0, 0.5f) + 0.25f;
        if (*(f32 *)(pvars + 0x2E8 + i * 16) < floor_z) {
            *(f32 *)(pvars + 0x2E8 + i * 16) = floor_z;
        }
    }
    right_links = (char **)(pvars + 0x560);
    for (j = 0; j < 4; j++) {
        func_003C2EC0(right_links[j], 0, work + 0x10);
        func_0038CF68(work, work + 0x10, *(f32 *)(pvars + 0x584));
        vec_add_ab(pvars + 0x410 + j * 16, work, work + 0x40);
        floor_z = func_003C3D30(pvars + 0x380 + j * 16, 2, 0, 0.5f) + 0.25f;
        if (*(f32 *)(pvars + 0x418 + j * 16) < floor_z) {
            *(f32 *)(pvars + 0x418 + j * 16) = floor_z;
        }
    }
}
/* localdecomp:end func_L24_0034C088 */

/* localdecomp:start func_L24_0034C208 */
extern s32 D_001DF0C0;
__asm__(".extern D_L24_001DD398, 4");
extern f32 D_L24_001DD398 __attribute__((section(".sdata")));
__asm__(".extern D_L24_001DD3A4, 4");
extern f32 D_L24_001DD3A4 __attribute__((section(".sdata")));
extern void func_003C4098(void *, void *, void *, f32);

/* Moves the arm points toward their target points, faster the shorter the arm; below the
   threshold length they snap to the targets. Does nothing in the first five frames of the level. */
void func_L24_0034C208(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *point;
    s32 remaining;
    f32 target[4];
    f32 current[4];

    if (D_001DF0C0 >= 5) {
        point = pvars;
        point += 0x250;
        remaining = 3;
        do {
            if (*(f32 *)(pvars + 0x584) >= D_L24_001DD398) {
                *(u128_t *)target = *(u128_t *)(point + 0x90);
                *(u128_t *)current = *(u128_t *)point;
                func_003C4098(point, target, current, D_L24_001DD3A4 / *(f32 *)(pvars + 0x584) * 0.020000001f);
            } else {
                *(u128_t *)point = *(u128_t *)(point + 0x90);
            }
            point += 0x10;
            remaining--;
        } while (remaining >= 0);
        point = pvars;
        point += 0x380;
        remaining = 3;
        do {
            if (*(f32 *)(pvars + 0x584) >= D_L24_001DD398) {
                *(u128_t *)target = *(u128_t *)(point + 0x90);
                *(u128_t *)current = *(u128_t *)point;
                func_003C4098(point, target, current, D_L24_001DD3A4 / *(f32 *)(pvars + 0x584) * 0.020000001f);
            } else {
                *(u128_t *)point = *(u128_t *)(point + 0x90);
            }
            point += 0x10;
            remaining--;
        } while (remaining >= 0);
    }
}
/* localdecomp:end func_L24_0034C208 */

/* localdecomp:start func_L24_0034C348 */
extern void func_L01_0044FD88(void *, void *, s32, s32);
extern void func_L24_0034C618(s32, s32, s32, void *, s32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_00446780(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_L03_00433C70(void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void func_L01_00404808(void (*)(u8 *), void *);
extern void func_L24_0034C7A8(u8 *);
__asm__(".extern D_L24_001DD398, 4");
extern f32 D_L24_001DD398 __attribute__((section(".sdata")));

/* Places the links of both arms, along the eased points when the arm is extended and on their
   joints otherwise, then damages whatever each segment touches and queues the beam draw. */
void func_L24_0034C348(u8 *moby) {
    u8 from[16];
    u8 to[16];
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 j;
    s32 k;
    void **left_links;
    void **right_links;

    func_L01_0044FD88(moby, *(void **)(pvars + 0x540), 1, 0);
    for (i = 1; i < 5; i++) {
        if (*(f32 *)(pvars + 0x584) >= D_L24_001DD398) {
            void **q = (void **)(pvars + 0x540);
            *(u128_t *)from = *(u128_t *)(pvars + 0x250 + (i - 1) * 16);
            func_L24_0034C618((s32)q[i - 1], (s32)q[i], 0, from, 0);
        } else {
            void **q = (void **)(pvars + 0x540);
            func_L01_0044FD88(q[i - 1], q[i], 0, 0);
        }
    }
    func_L01_0044FD88(moby, *(void **)(pvars + 0x560), 0, 0);
    for (j = 1; j < 5; j++) {
        if (*(f32 *)(pvars + 0x584) >= D_L24_001DD398) {
            void **q = (void **)(pvars + 0x560);
            *(u128_t *)from = *(u128_t *)(pvars + 0x380 + (j - 1) * 16);
            func_L24_0034C618((s32)q[j - 1], (s32)q[j], 0, from, 0);
        } else {
            void **q = (void **)(pvars + 0x560);
            func_L01_0044FD88(q[j - 1], q[j], 0, 0);
        }
    }
    left_links = (void **)(pvars + 0x540);
    right_links = (void **)(pvars + 0x560);
    for (k = 1; k < 5; k++) {
        func_L01_00446780(moby, pvars + 0x250 + (k - 1) * 16, 0.45f, 0x8000001, 20.0f, 3.0f, 0, 1, 0);
        func_L01_00446780(moby, pvars + 0x380 + (k - 1) * 16, 0.45f, 0x8000001, 20.0f, 3.0f, 0, 1, 0);
        func_003C2F58(left_links[k - 1], 0, from);
        func_003C2F58(left_links[k], 1, to);
        func_L03_00433C70(moby, from, to, 0x8000001, 20.0f, 3.0f, 0, 1, 0);
        func_003C2F58(right_links[k - 1], 0, from);
        func_003C2F58(right_links[k], 1, to);
        func_L03_00433C70(moby, from, to, 0x8000001, 20.0f, 3.0f, 0, 1, 0);
    }
    func_L01_00404808(func_L24_0034C7A8, moby);
}
/* localdecomp:end func_L24_0034C348 */
