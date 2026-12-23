#include "common.h"

/* declared by functions of L01_0047F220.c, which this file was cut from */
extern s32 func_L01_0047EBE0(void);
extern void func_L01_00517748(s32);
extern s32 func_L01_00492870(void);

/* a row of the options list D_L01_002EA230: func_L01_00480170 builds it, func_L01_00480800 updates it
   (was S_00480800 { pad0[4]; type; pad8[4]; enabled; on; padE[6]; w14 } in func_L01_00480800) */
typedef struct {
    s32 text_id;        /* label text id */
    s32 type;           /* index into the option values D_001D5468 */
    s32 cost;           /* argument of check, printed as the value */
    u8 enabled;         /* set when check accepts the row */
    u8 on;              /* the option's value */
    u8 padE[2];
    s32 (*check)(s32);
    s32 sprite;
} S_00480800;

/* localdecomp:start func_L01_00480170 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 a24[4];
    f32 a34[4];
    f32 a44[4];
} S_00233A00; /* layout record of the options list (as the S_0049C338 / S_004A1F78 locals) */
extern S_00233A00 D_L01_00233A00;
extern S_00480800 D_L01_002EA230[];
typedef struct { u8 pad0[0x694]; s32 f694; u8 pad698[0x10E0 - 0x698]; u8 f10E0[1]; } S_160C40_00480170;
extern S_160C40_00480170 D_00160C40;
extern u8 D_001D5468[] __attribute__((section(".sdata")));
extern u8 D_001D5480[] __attribute__((section(".sdata")));
extern s32 D_L01_001E06A8;
extern s32 D_L01_001D8318;
extern f32 D_L01_001D831C;
extern f32 D_L01_001D8320;
extern f32 D_L01_001D8324;
extern f32 D_L01_001D8328;
extern f32 D_L01_001D832C;
extern f32 D_L01_001D8330;
extern f32 D_L01_001D8334;
extern f32 D_L01_001D8338;
extern f32 D_L01_001D833C;
extern f32 D_L01_001D8340;
extern f32 D_L01_001D8344;
extern f32 D_L01_001D8348;
extern f32 D_L01_001D834C;
__asm__(".extern D_L01_001E06A8, 4");
__asm__(".extern D_L01_001D8318, 4");
__asm__(".extern D_L01_001D831C, 4");
__asm__(".extern D_L01_001D8320, 4");
__asm__(".extern D_L01_001D8324, 4");
__asm__(".extern D_L01_001D8328, 4");
__asm__(".extern D_L01_001D832C, 4");
__asm__(".extern D_L01_001D8330, 4");
__asm__(".extern D_L01_001D8334, 4");
__asm__(".extern D_L01_001D8338, 4");
__asm__(".extern D_L01_001D833C, 4");
__asm__(".extern D_L01_001D8340, 4");
__asm__(".extern D_L01_001D8344, 4");
__asm__(".extern D_L01_001D8348, 4");
__asm__(".extern D_L01_001D834C, 4");
extern char D_L01_001D8350[];
extern char D_L01_001D8358[];
extern char D_L01_001D8360[];
extern void func_003B9298(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_L01_00518D40(s32);
extern s32 func_003E8348(s32, s32);
extern s32 func_003E9138(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_00381FF0(s32);
extern void *func_003BB3A8(s32);
extern void *func_003B42F8(s32);
extern s32 func_003B4528(void *, s32, s32, s32, s32);
extern s32 func_003E8710(s32, s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_0011A264(void *, s32, s32);
extern void func_L01_0047DE68(void);
extern s32 func_L01_0047DAE0(void);
extern s32 func_003BB118(s32);
extern s32 func_003B9BD0(s32);
extern s32 func_003B9C68(s32, void *);
extern void func_003BABB0(s32, f32, f32, f32, f32, f32, s32);
extern void func_003BABD0(s32, f32, f32, f32, f32);
extern s32 func_003B9E30(s32, s32, s32);
extern void func_L01_00498948(s32, s32, s32);
extern s32 func_0011B2E8(char *, ...);
extern void func_003BA358(s32, s32, s32, s32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8A08(s32, s32, s32);

/* The options screen's setup; func_L01_00480800 below is its update (both use D_L01_002EA230 and
 * D_001D5468). The file starts at 0x00480170 (8-aligned at all 34 places): retail's float constants here
 * are Ps2EeAs li.s (@ps2as), and the other functions of L01_0047FDC0.c do not match under @ps2as.
 * - col0/col1 are set right after the memset, as `width` is in func_L01_0049C338 (L01_0049C338.c):
 *   sched1 then loads 0.11/0.89 before 0.45/0.053 and still stores 0x1C/0x20 first, as retail does.
 * - row = &D_L01_002EA230[i] serves the call and D_L01_002EA230[i] the rest, the same mix as e in
 *   func_L01_00480800: retail loads check twice through two addresses, and loop.c then reduces retail's
 *   givs (the row giv for the call and the fields, D+8+24i only for the true arm's arg).
 * - D_001D5468 is one name for the lookup and the final copy: gcse makes its address (one la, from
 *   section(".sdata"), docs/build/globals.md) one pseudo for both, global-alloc gives it no register and
 *   reload puts the la before each use, as retail. D_001D5480 is .sdata for the copy's adjacent lui/addiu. */
void func_L01_00480170(void) {
    f32 col0, col1;
    u32 i;
    s32 enabled_value;
    s32 cell_state;
    s32 n;
    S_00480800 *row;

    func_003B9298(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 0xD0008,
                  func_00381FF0(0x1C1), 0xD0006, 0xFF, 0xD0007, 0x177, 8.5f);
    func_L01_00518D40(0x520000);
    func_003E8348(0x11, 0x520000);
    func_003E9138(0x520003, 0x80808080, D_L01_001D831C, D_L01_001D8320, D_L01_001D8324, D_L01_001D8328, 1);
    func_003E8FE8(0x520004, func_00381FF0(0x1C1), 0x8066CCFF, D_L01_001D8344, D_L01_001D8348, 1.0f, 1.0f);
    func_003E8FE8(0x520005, func_00381FF0(0x1BF), 0x8066CCFF, D_L01_001D834C, D_L01_001D8348, 1.0f, 1.0f);
    D_L01_001D8318 = (s32)func_003BB3A8(0);
    func_003B4528(func_003B42F8(0), D_L01_001D8318, 0, D_00160C40.f694, (s32)D_00160C40.f10E0);
    func_003E8710(0x520003, (s32)func_003B42F8(0));
    func_003E8630(0x520000, 0x520003);
    func_003E8630(0x520000, 0x520004);
    func_003E8630(0x520000, 0x520005);
    if (D_L01_001E06A8 == 0) {
        func_0011A264(&D_L01_00233A00, 0, sizeof(D_L01_00233A00));
        col0 = 0.11f;
        col1 = 0.89f;
        D_L01_00233A00.f8 = 0x14;
        D_L01_00233A00.fC = 7;
        D_L01_00233A00.f10 = 7;
        D_L01_00233A00.f14 = 2;
        D_L01_00233A00.f18 = 1.0f;
        D_L01_00233A00.f1C = 0.45f;
        D_L01_00233A00.f20 = 0.053f;
        D_L01_00233A00.a24[0] = col0;
        D_L01_00233A00.a24[1] = col1;
        D_L01_00233A00.a34[0] = 0.35f;
        D_L01_00233A00.a34[1] = 0.35f;
        D_L01_00233A00.a44[0] = 0.75f;
        D_L01_00233A00.a44[1] = 0.75f;
        D_L01_001E06A8 = 1;
    }
    func_L01_0047DE68();
    D_L01_00233A00.f0 = func_L01_0047DAE0();
    D_L01_00233A00.f4 = func_003BB118(0);
    func_003B9C68(func_003B9BD0(0), &D_L01_00233A00);
    func_003BABB0(func_003B9BD0(0), 0.5f, 0.79f, 0.045f, 0.38f, 0.35f, 1);
    func_003BABD0(func_003B9BD0(0), 0.5f, 0.58f, 0.81f, 0.56f);
    for (i = 0; i < 7; i++) {
        row = &D_L01_002EA230[i];
        if (D_L01_002EA230[i].check != 0 && row->check(D_L01_002EA230[i].cost) != 0) {
            func_0011B2E8((char *)func_003B9E30(func_003B9BD0(0), 0, i), D_L01_001D8350, func_00381FF0(D_L01_002EA230[i].text_id));
            if (D_L01_002EA230[i].type == 0x11) {
                func_0011B2E8((char *)func_003B9E30(func_003B9BD0(0), 1, i), (char *)func_00381FF0(0x16FB));
            } else {
                func_0011B2E8((char *)func_003B9E30(func_003B9BD0(0), 1, i), D_L01_001D8358, D_L01_002EA230[i].cost);
            }
            D_L01_002EA230[i].enabled = 1;
            enabled_value = D_001D5468[D_L01_002EA230[i].type] != 0;
            cell_state = enabled_value ? 3 : 0;
            D_L01_002EA230[i].on = enabled_value;
            func_L01_00498948(func_003B9BD0(0), i, cell_state);
        } else {
            func_0011B2E8((char *)func_003B9E30(func_003B9BD0(0), 0, i), D_L01_001D8350, func_00381FF0(0x16CE));
            if (D_L01_002EA230[i].type == 0x11) {
                func_0011B2E8((char *)func_003B9E30(func_003B9BD0(0), 1, i), (char *)func_00381FF0(0x16CE));
            } else {
                func_0011B2E8((char *)func_003B9E30(func_003B9BD0(0), 1, i), D_L01_001D8360, D_L01_002EA230[i].cost, func_00381FF0(0x1BF));
            }
            D_L01_002EA230[i].enabled = 0;
            D_L01_002EA230[i].on = 0;
            func_L01_00498948(func_003B9BD0(0), i, 1);
        }
    }
    func_003BA358(func_003B9BD0(0), 0, 1, 3);
    func_003BA358(func_003B9BD0(0), 1, 3, 3);
    func_003E9270(0x520001, 0x332299DE, D_L01_001D8334, D_L01_001D8338, D_L01_001D833C, D_L01_001D8340, 0.0035f, 0.006f);
    func_003E9270(0x520002, 0x332299DE, D_L01_001D831C, D_L01_001D832C, D_L01_001D8324, D_L01_001D8330, 0.0035f, 0.006f);
    func_003E8A08(0x520000, 0x520001, 0x520002);
    {
        u8 *d = D_001D5480;
        u8 *p = D_001D5468;
        for (n = 18; n != -1; n--) {
            *d++ = *p++;
        }
    }
}
/* localdecomp:end func_L01_00480170 */

/* localdecomp:start func_L01_00480800 */

extern s32 func_003B9BD0(s32);
extern void func_003BA4F8(s32, s32);
extern s32 func_003B9C58(s32);
extern s32 func_L01_00517190(s32, s32);
extern void func_003A5348(s32, s32, s32);
extern void func_L01_00498948(s32, s32, s32);
extern s32 func_L01_00492870(void);
extern void func_L01_00517748(s32);
extern void func_L01_00516090_00480800(void *);
extern s32 func_L01_0047DAB0(void);
extern void func_L01_0047DAC8(void);
extern s32 func_L01_0047EBE0(void);
extern u8 *D_001D52FC;
extern S_00480800 D_L01_002EA230[];
extern u8 D_001D5468[] __attribute__((section(".sdata")));
extern u8 D_001D5470[] __attribute__((section(".sdata")));
extern u8 D_001D5471[] __attribute__((section(".sdata")));
extern u8 D_L01_001D672C;
__asm__(".extern D_L01_001D672C, 16");

/* Update callback of the options list screen: scrolls the list, shows the selected row's
   picture, toggles an unlocked option on Cross and goes back on Triangle. */
void func_L01_00480800(void *screen) {
    s32 selected;
    S_00480800 *e;
    s32 new_value;

    func_003BA4F8(func_003B9BD0(0), *(s32 *)(D_001D52FC + 0x1C4));
    selected = func_003B9C58(func_003B9BD0(0));
    if (D_L01_002EA230[selected].enabled) {
        func_L01_00517190(0x520003, D_L01_002EA230[selected].sprite);
    } else {
        func_L01_00517190(0x520003, 1);
    }
    if (*(s32 *)(D_001D52FC + 0x1C4) & 0x40) {
        selected = func_003B9C58(func_003B9BD0(0));
        e = &D_L01_002EA230[selected];
        if (e->enabled) {
            new_value = e->on ^ 1;
            e->on = new_value;
            D_001D5468[D_L01_002EA230[selected].type] = new_value;
            if (D_L01_002EA230[selected].type == 10) {
                D_001D5470[0] = new_value;
            }
            if (D_L01_002EA230[selected].type == 11) {
                D_001D5471[0] = e->on;
            }
            func_003A5348(4, 0, 0);
            func_L01_00498948(func_003B9BD0(0), selected, e->on ? 3 : 0);
        }
    } else if (*(s32 *)(D_001D52FC + 0x1C4) & 0x10) {
        func_L01_00517748(func_L01_00492870());
        func_L01_00516090_00480800(screen);
        func_003A5348(4, 0, 0);
    }
    if (func_L01_0047DAB0()) {
        func_L01_0047DAC8();
        func_L01_00516090_00480800(screen);
        if (D_L01_001D672C == 0) {
            func_L01_00517748(func_L01_0047EBE0());
        }
    }
}
/* localdecomp:end func_L01_00480800 */
