#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00381FF0(s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_00381FF0();
extern void func_003B57C8(void);
extern void func_003B54D8();
extern void func_003B5810(void);
extern void func_003B5830(void);
/* --- end of declarations from other files --- */

typedef struct { u8 p[0x1C0]; u32 f1C0; u32 f1C4; } P_3AFF20;
extern s32 D_001D89E4;
extern s32 D_001D89E8;
extern s32 D_001D89EC;
extern s32 D_001D89B0;
extern s32 D_001D89B4;
extern s32 D_001D89FC;
extern s32 D_001D5520_003B54D8;
extern s32 D_001D5520_g_003B54D8;
extern P_3AFF20 *D_001D52FC_003B54D8;
extern P_3AFF20 *D_001D52FC_g_003B54D8;
extern u8 D_0037F690[];
extern char D_001D89F0[];
extern s32 func_003B97B0(void);
extern s32 func_003B96D0(void);
extern s32 func_003B9700();
extern void func_003B96D8();
extern void func_003B6438(void);
extern void func_003B9890(void);
extern void func_00391408(s32, s32, s32);
extern void func_003BA4F8(void *, s32);
extern void func_11B2E8();
/* localdecomp:start func_003B54D8 */
extern s32 D_001D89E4;
extern s32 D_001D89E8;
extern s32 D_001D89EC;
extern s32 D_001D89B0;
extern s32 D_001D89B4;
extern s32 D_001D89FC;
extern s32 D_001D5520_003B54D8 __attribute__((section(".data")));
extern s32 D_001D5520_g_003B54D8;
extern P_3AFF20 *D_001D52FC_003B54D8 __attribute__((section(".data")));
extern P_3AFF20 *D_001D52FC_g_003B54D8;
extern u8 D_0037F690[];
extern char D_001D89F0[];
extern s32 func_003B97B0(void);
extern s32 func_003B96D0(void);
extern s32 func_003B9700();
extern void func_003B96D8();
extern void func_003B6438(void);
extern void func_003B9890(void);
extern void func_00391408(s32, s32, s32);
extern void func_003BA4F8(void *, s32);
extern void func_003B5CD8(void);
extern void func_003B5BC0(s32, s32);
extern void func_11B2E8();
extern s32 *func_003B9BD0(s32);
extern void func_003B6018(void);
/* Runs one frame of the options screen. D_001D89E4 selects what is happening: normal list input,
   the display mode confirmation with its countdown (the mode is switched back if not confirmed),
   or moving the picture with the directional buttons. */
void func_003B54D8(s32 screen) {
    switch (D_001D89E4) {
    case 1:
        if (func_003B97B0() != 0) break;
        switch (func_003B96D0()) {
        case 1: {
            u8 *message; char *format;
            s32 x, y, z;
            D_001D89EC = D_001D89B0;
            D_001D89E8 = D_001D89B4;
            message = D_0037F690;
            format = D_001D89F0;
            x = func_00381FF0(0x511);
            y = func_00381FF0(0x512);
            z = func_00381FF0(0x513);
            func_11B2E8(message, format, x, y, D_001D89EC, z);
            {
                s32 yes_text = func_00381FF0(0x8E3);
                func_003B9700(0, yes_text, func_00381FF0(0x8DF), message, 0);
            }
            func_003B96D8(0x20, 0x10);
            D_001D89E4 = 2;
            break;
        }
        case 2:
            D_001D89E4 = 0;
            break;
        }
        break;
    case 2:
        D_001D5520_g_003B54D8 = D_001D5520_003B54D8 == 0;
        func_003B6438();
        D_001D89E4 = 3;
        break;
    case 3: {
        u8 *message; char *format;
        s32 x, y, z;
        message = D_0037F690;
        format = D_001D89F0;
        x = func_00381FF0(0x511);
        y = func_00381FF0(0x512);
        z = func_00381FF0(0x513);
        func_11B2E8(message, format, x, y, D_001D89EC, z);
        if (func_003B97B0() == 0) {
            switch (func_003B96D0()) {
            case 1:
                D_001D89E4 = 0;
                break;
            case 2:
                D_001D89E4 = 4;
                break;
            }
        } else {
            if (--D_001D89E8 > 0) break;
            if (--D_001D89EC <= 0) {
                ((s32 (*)(void))func_003B9890)();
                D_001D89E4 = 4;
            }
            D_001D89E8 = D_001D89B4;
        }
        break;
    }
    case 4:
        D_001D5520_g_003B54D8 = D_001D5520_003B54D8 == 0;
        func_003B6438();
        D_001D89E4 = 0;
        break;
    case 5: {
        u32 held;
        if (func_003B97B0() == 0) {
            D_001D89E4 = 0;
            break;
        }
        held = D_001D52FC_g_003B54D8->f1C0;
        if (held & 0xF000) {
            s32 dx, dy;
            u32 q;
            if (++D_001D89FC < 3) break;
            D_001D89FC = 0;
            if (held & 0x8000) dx = -2;
            else dx = (held & 0x2000) ? 2 : 0;
            q = D_001D52FC_003B54D8->f1C0;
            if (q & 0x1000) dy = -1;
            else if (q & 0x4000) dy = 1;
            else dy = 0;
            func_00391408(dx, dy, 1);
        }
        break;
    }
    case 0: {
        s32 pressed = D_001D52FC_003B54D8->f1C4;
        func_003BA4F8(func_003B9BD0(0), pressed);
        func_003B5CD8();
        func_003B5BC0(screen, pressed);
        func_003B6018();
        break;
    }
    }
}
/* localdecomp:end func_003B54D8 */

/* localdecomp:start func_003B57C8 */
extern s32 func_003E85A8();
extern void func_003B5B90(void);
extern s32 func_003A2750(s32);
extern void func_003B9890(void);
/* Closes the options screen: releases its GUI slots and image loader and closes any dialog. */
void func_003B57C8(void) {
    func_003E85A8(0x10);
    func_003E85A8(0x11);
    func_003E85A8(0x14);
    func_003B5B90();
    func_003A2750(1);
    func_003B9890();
}
/* localdecomp:end func_003B57C8 */

/* localdecomp:start func_003B5810 */
/* Options screen callback that calls the empty func_00381D38. */
void func_003B5810(void) {
    func_00381D38();
}
/* localdecomp:end func_003B5810 */

/* localdecomp:start func_003B5830 */
extern s32 func_00381D40(void);
extern void func_003B98A0();
 
/* Options screen callback that calls func_00381D40 and func_003B98A0. */
void func_003B5830(void) {
    func_00381D40();
    func_003B98A0();
}
/* localdecomp:end func_003B5830 */
