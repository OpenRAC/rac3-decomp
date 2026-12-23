#include "common.h"

typedef struct O_49A988 O_49A988;
typedef struct { u8 p0[0xC]; void (*fn)(O_49A988 *); } VT_49A988;
struct O_49A988 { s32 w0; VT_49A988 *vt; };
typedef struct {
    s32 w0;
    u8 b4;
    u8 pad5[3];
    void (*fn)(void);
    s32 wC;
} S_48F880e;
typedef struct {
    u8 pad0[0x1C4];
    s32 w1C4;
} S_48F880;
typedef struct O_490778 O_490778;
typedef struct {
    u8 pad0[12];
    void (*fn)(O_490778 *);
} V_490778;
struct O_490778 {
    u8 pad0[4];
    V_490778 *vt;
};

/* declared by functions of L01_00492C80.c, which this file was cut from */
extern void func_L01_00517918(s32);
extern void func_003A2750(s32);
extern void func_003A5348(s32 a0, s32 a1, s32 a2);
extern s32 func_003B9BD0(s32);
extern s32 func_003B9C58(s32);
extern void func_003A5348(s32, s32, s32);
extern s32 func_L01_00494018(void);

/* localdecomp:start func_L01_00493BC8 */
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; s32 w10; } E_00493BC8;
typedef struct { s32 w0; s32 w4; } T_00493BC8;
extern S_48F880 *D_001D52FC_00493BC8[] __attribute__((section(".sdata")));
extern char D_L01_001E0AC0_00493BC8[] __attribute__((section(".sdata")));
extern char D_L01_001D8F00_00493BC8[];
extern u8 D_L01_001D672C_00493BC8[] __attribute__((section(".sdata")));
extern E_00493BC8 D_L01_002EB638_00493BC8[];
extern T_00493BC8 D_L01_002E9DC0_00493BC8[];
extern s32 func_003B9BD0(s32);
extern s32 func_003B9C58(s32);
extern void func_003BA4F8(s32, s32);
extern s32 func_L01_00492870_00493BC8(void);
extern void func_L01_00517748_00493BC8(s32);
extern void func_L01_00516090_00493BC8(s32);
extern void func_003A5348(s32, s32, s32);
extern char *func_00381FF0(s32);
extern s32 func_L01_00494088_00493BC8(void);
extern s32 func_0011B2E8(char *, char *, ...);
extern s32 func_L01_00516D60_00493BC8(s32, s32);
extern s32 func_L01_00516FD8_00493BC8(s32, char *);
extern s32 func_L01_00517190_00493BC8(s32, s32);
extern s32 func_L01_00494070_00493BC8(s32 i);
extern char *func_003B9E30(s32, s32, s32);
extern void func_L01_00498948_00493BC8(s32, s32, s32);
extern s32 func_L01_0047DAB0_00493BC8(void);
extern void func_L01_0047DAC8_00493BC8(void);
extern s32 func_L01_0047EBE0_00493BC8(void);

/* Per-frame update of the skill points screen. Runs the list of 30 skill points and, for the
   selected one, shows the earned total, probably its planet name, its description and picture (a
   placeholder if not yet earned), and refreshes each row's label and state; triangle leaves the
   screen. */
void func_L01_00493BC8(s32 screen) {
    s32 selected;
    s32 place;
    s32 place_text;
    u32 i;

    func_003BA4F8(func_003B9BD0(0), D_001D52FC_00493BC8[0]->w1C4);
    if (D_001D52FC_00493BC8[0]->w1C4 & 0x10) {
        func_L01_00517748_00493BC8(func_L01_00492870_00493BC8());
        func_L01_00516090_00493BC8(screen);
        func_003A5348(4, 0, 0);
    }
    func_0011B2E8(D_L01_001E0AC0_00493BC8, func_00381FF0(0x253), func_L01_00494088_00493BC8(), 0x1E);
    selected = func_003B9C58(func_003B9BD0(0));
    place = D_L01_002EB638_00493BC8[selected].w0;
    /* Some places take the second text of the table instead of the first. */
    if (place < 30) {
        s32 picked_text;
        s32 place_index = place;
        if (place == 1 || place == 2 || place == 4 || place == 8 || place == 27 || place == 28 || place == 9 || place == 29 ||
            place == 5 || place == 13 || place == 23 || place == 10 || place == 18 || place == 14) {
            picked_text = place_index > 0 ? D_L01_002E9DC0_00493BC8[place_index % 60].w4 : D_L01_002E9DC0_00493BC8[1].w4;
        } else {
            picked_text = place > 0 ? D_L01_002E9DC0_00493BC8[place % 60].w0 : D_L01_002E9DC0_00493BC8[1].w0;
        }
        place_text = picked_text;
    } else {
        place_text = place > 0 ? D_L01_002E9DC0_00493BC8[place % 60].w4 : D_L01_002E9DC0_00493BC8[1].w4;
    }
    func_L01_00516D60_00493BC8(0x530005, 0);
    if (place_text >= 0) {
        func_L01_00516D60_00493BC8(0x530005, 1);
        func_L01_00516FD8_00493BC8(0x530005, func_00381FF0(place_text));
    }
    if (func_L01_00494070_00493BC8(D_L01_002EB638_00493BC8[selected].wC)) {
        func_L01_00516FD8_00493BC8(0x530007, func_00381FF0(D_L01_002EB638_00493BC8[selected].w8));
        func_L01_00517190_00493BC8(0x530003, D_L01_002EB638_00493BC8[selected].w10);
    } else {
        func_L01_00516FD8_00493BC8(0x530007, func_00381FF0(0x16CE));
        func_L01_00517190_00493BC8(0x530003, 0x1F);
    }
    for (i = 0; i < 30; i++) {
        func_0011B2E8(func_003B9E30(func_003B9BD0(0), 0, i), D_L01_001D8F00_00493BC8,
                      func_00381FF0(D_L01_002EB638_00493BC8[i].w4));
        if (func_L01_00494070_00493BC8(D_L01_002EB638_00493BC8[i].wC)) {
            func_L01_00498948_00493BC8(func_003B9BD0(0), i, 0);
        } else {
            func_L01_00498948_00493BC8(func_003B9BD0(0), i, 1);
        }
    }
    if (func_L01_0047DAB0_00493BC8()) {
        func_L01_0047DAC8_00493BC8();
        func_L01_00516090_00493BC8(screen);
        if (D_L01_001D672C_00493BC8[0] == 0) {
            func_L01_00517748_00493BC8(func_L01_0047EBE0_00493BC8());
        }
    }
}
/* localdecomp:end func_L01_00493BC8 */

/* localdecomp:start func_L01_00493F70 */
extern void *func_003B42F8(s32);

extern void func_L01_00517918(s32);
extern s32 func_003B9BD0(s32);
extern void func_003B9E90(s32);
extern void func_003A2750(s32);
extern void func_003BB468(s32);
extern s32 D_L01_001D8E90;

/* Stop callback of the skill points screen: releases GUI slots 16, 17 and 20, the list widget
   and the image loader, waits for the disc and returns the pooled image buffer. */
void func_L01_00493F70(void) {
    O_490778 *loader;
    func_L01_00517918(16);
    func_L01_00517918(17);
    func_L01_00517918(20);
    func_003B9E90(func_003B9BD0(0));
    loader = ((O_490778 * (*)(s32))func_003B42F8)(0);
    loader->vt->fn(loader);
    func_003A2750(1);
    func_003BB468(D_L01_001D8E90);
}
/* localdecomp:end func_L01_00493F70 */

/* localdecomp:start func_L01_00493FD8 */
extern void func_L01_0047E4B8_00493FD8();

/* Pre-draw callback of the skill points screen; the routine it calls is empty. */
void func_L01_00493FD8(void) {
    func_L01_0047E4B8_00493FD8();
}
/* localdecomp:end func_L01_00493FD8 */

/* localdecomp:start func_L01_00493FF8 */
extern void func_L01_0047E520_00493FF8();

/* Post-draw callback of the skill points screen: runs the pause menu's shared post-draw
   (func_L01_0047E520). */
void func_L01_00493FF8(void) {
    func_L01_0047E520_00493FF8();
}
/* localdecomp:end func_L01_00493FF8 */

/* localdecomp:start func_L01_00494018 */
extern s32 func_L01_00494018(void);

extern s32 func_003E6FA0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_L01_001E0AB8;
extern s32 D_L01_001E0AA0[2];
extern void func_L01_00493680();
extern void func_L01_00493F70();
extern void func_L01_00493BC8();
extern void func_L01_00493FD8_00494018(void);
extern void func_L01_00493FF8_00494018();
/* Returns the skill points screen record, setting it up with its five callbacks on first use. */
s32 func_L01_00494018(void) {
    if (D_L01_001E0AB8 == 0) {
        func_003E6FA0(D_L01_001E0AA0, (s32)func_L01_00493680, (s32)func_L01_00493F70, (s32)func_L01_00493BC8, (s32)func_L01_00493FD8_00494018, (s32)func_L01_00493FF8_00494018);
        D_L01_001E0AB8 = 1;
    }
    return (s32)D_L01_001E0AA0;
}
/* localdecomp:end func_L01_00494018 */

/* localdecomp:start func_L01_00494070 */
extern u8 D_001D54B0[];

/* Returns 1 if skill point i has been earned, else 0. */
s32 func_L01_00494070(s32 index) {
    return D_001D54B0[index] != 0;
}
/* localdecomp:end func_L01_00494070 */
