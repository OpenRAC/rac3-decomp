#include "common.h"

/* localdecomp:start func_L39_005E5678 */
typedef struct { s32 f0; void (*f4)(s32); s32 f8; } T_005E5678;
extern s32 D_001D8378_sda;
__asm__(".extern D_001D8378_sda, 4");
extern T_005E5678 D_001D83A8_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D83A8_sda, 4");
extern T_005E5678 D_L39_00243ABC[] __attribute__((section(".sdata")));
extern s32 func_L01_00517688(void);
extern void func_L39_0061C0E0(s32, s32);
extern void func_L39_005D6468(s32, s32);
extern void func_L39_005F3548(s32, s32, s32);
extern void func_L01_00353C80(void *);
extern s32 func_L01_004914D0(s32);
extern void func_L01_00517748(s32);

/* Handles buttons on the options screen: left, right and cross go to the selected row's handler,
   start or select closes the menu and triangle returns to the pause options menu. */
void func_L39_005E5678(void *screen, u32 buttons) {
    if (buttons & 0xA040) {
        s32 row = D_001D8378_sda;
        if ((D_L39_00243ABC + row)->f0 != 0) {
            (D_001D83A8_sda + row)->f4(buttons);
        }
    } else if (buttons & 0x900) {
        func_L39_0061C0E0(func_L01_00517688(), 0);
        func_L39_005D6468(func_L01_00517688(), 0);
        func_L39_005F3548(4, 0, 0);
        func_L01_00353C80(screen);
    } else if (buttons & 0x10) {
        func_L39_005F3548(4, 0, 0);
        func_L01_00517748(func_L01_004914D0(func_L01_00517688()));
        func_L01_00353C80(screen);
    }
}
/* localdecomp:end func_L39_005E5678 */

/* localdecomp:start func_L39_005E5768 */
typedef struct S_005E5768 {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 pad7;
    s32 f8;
    u8 padC[0xAD - 0xC];
    u8 fAD;
} S_005E5768;


extern s32 D_001A5810[];
extern s32 D_002413A0;
extern s32 D_001D8374_sda;
__asm__(".extern D_001D8374_sda, 4");
__asm__(".extern D_001D83A8_sda, 8");
extern char D_L39_00243B10[];
extern char D_L39_00243B18[];
extern char D_L39_00243B20[];
extern char D_L39_00243B28[];
extern s32 func_L01_00517688(void);
extern void *func_003B9BD0(s32);
extern char *func_L39_005E7FF8(void *, s32, s32);
extern char *func_00381FF0(s32);
extern int func_00120048(char *, char *, ...);

/* Writes the label and current value of every option row into the current player's list widget. */
void func_L39_005E5768(void) {
    s32 list_index = 0;
    s32 i = 0;
    char *value_text;
    char *format;
    char *format2;

    s32 context;
    context = func_L01_00517688();
    switch (context) {
    case 0:
        list_index = 0;
        break;
    case 1:
        list_index = 1;
        break;
    case 2:
        list_index = 2;
        break;
    case 3:
        list_index = 3;
        break;
    }
    for (i = 0; i < D_001D8374_sda; i++) {
        switch (D_001D83A8_sda[i].f0) {
        case 0x146: {
            char *a;
            char *b;
            a = func_L39_005E7FF8(func_003B9BD0(list_index), 0, i);
            func_00120048(a, D_L39_00243B10, func_00381FF0(0x146));
            format = D_L39_00243B18;
            b = func_L39_005E7FF8(func_003B9BD0(list_index), 1, i);
            if (((S_005E5768 *)D_001A5810)->f8 != 0) {
                value_text = func_00381FF0(0x237);
            } else {
                value_text = func_00381FF0(0x236);
            }
            func_00120048(b, format, value_text);
            break;
        }
        case 0x148: {
            char *a;
            char *b;
            a = func_L39_005E7FF8(func_003B9BD0(list_index), 0, i);
            func_00120048(a, D_L39_00243B10, func_00381FF0(0x148));
            format = D_L39_00243B18;
            b = func_L39_005E7FF8(func_003B9BD0(list_index), 1, i);
            if (((S_005E5768 *)D_001A5810)->f6 != 0) {
                value_text = func_00381FF0(0x175);
            } else {
                value_text = func_00381FF0(0x176);
            }
            func_00120048(b, format, value_text);
            break;
        }
        case 0x234: {
            char *a;
            a = func_L39_005E7FF8(func_003B9BD0(list_index), 0, i);
            func_00120048(a, D_L39_00243B10, func_00381FF0(0x234));
            func_00120048(func_L39_005E7FF8(func_003B9BD0(list_index), 1, i), D_L39_00243B20);
            break;
        }
        case 0x233: {
            char *a;
            a = func_L39_005E7FF8(func_003B9BD0(list_index), 0, i);
            func_00120048(a, D_L39_00243B10, func_00381FF0(0x233));
            func_00120048(func_L39_005E7FF8(func_003B9BD0(list_index), 1, i), D_L39_00243B20);
            break;
        }
        case 0x508: {
            char *a;
            char *b;
            a = func_L39_005E7FF8(func_003B9BD0(list_index), 0, i);
            func_00120048(a, D_L39_00243B10, func_00381FF0(0x508));
            format = D_L39_00243B18;
            b = func_L39_005E7FF8(func_003B9BD0(list_index), 1, i);
            if (((S_005E5768 *)D_001A5810)->fAD != 0) {
                value_text = func_00381FF0(0x175);
            } else {
                value_text = func_00381FF0(0x176);
            }
            func_00120048(b, format, value_text);
            break;
        }
        case 0x509: {
            char *a;
            char *b;
            a = func_L39_005E7FF8(func_003B9BD0(list_index), 0, i);
            func_00120048(a, D_L39_00243B10, func_00381FF0(0x509));
            format = D_L39_00243B18;
            b = func_L39_005E7FF8(func_003B9BD0(list_index), 1, i);
            if (D_002413A0 != 0) {
                value_text = func_00381FF0(0x175);
            } else {
                value_text = func_00381FF0(0x176);
            }
            func_00120048(b, format, value_text);
            break;
        }
        case 0x18E: {
            char *a;
            char *b;
            a = func_L39_005E7FF8(func_003B9BD0(list_index), 0, i);
            func_00120048(a, D_L39_00243B28, func_00381FF0(0x142), func_00381FF0(0x18E));
            format2 = D_L39_00243B18;
            b = func_L39_005E7FF8(func_003B9BD0(list_index), 1, i);
            if (((S_005E5768 *)D_001A5810)->f5 != 0) {
                value_text = func_00381FF0(0x175);
            } else {
                value_text = func_00381FF0(0x176);
            }
            func_00120048(b, format2, value_text);
            break;
        }
        case 0x18D: {
            char *a;
            char *b;
            a = func_L39_005E7FF8(func_003B9BD0(list_index), 0, i);
            func_00120048(a, D_L39_00243B28, func_00381FF0(0x142), func_00381FF0(0x18D));
            format2 = D_L39_00243B18;
            b = func_L39_005E7FF8(func_003B9BD0(list_index), 1, i);
            if (((S_005E5768 *)D_001A5810)->f4 != 0) {
                value_text = func_00381FF0(0x175);
            } else {
                value_text = func_00381FF0(0x176);
            }
            func_00120048(b, format2, value_text);
            break;
        }
        }
    }
}
/* localdecomp:end func_L39_005E5768 */

/* localdecomp:start func_L39_005E5CD8 */
extern s32 D_001A5810[];
extern f32 D_001D8394_sda;
extern f32 D_001D8398_sda;
extern f32 D_001D839C_sda;
__asm__(".extern D_001D8394_sda, 4");
__asm__(".extern D_001D8398_sda, 4");
__asm__(".extern D_001D839C_sda, 4");
extern void func_L01_00516558(s32, f32 *, f32 *);
extern void func_L01_00516470(s32, f32, f32);

/* Moves the two slider knobs along their bars to match two player settings that run from 0 to
   1024, probably the sound volumes. */
void func_L39_005E5CD8(void) {
    f32 knob2_y, knob2_x, knob1_y, knob1_x;
    f32 setting2, setting1, left, width;
    f32 e = 0.008f;
    f32 z = 0.0f;

    setting1 = (f32)D_001A5810[3] * (1.0f / 1024.0f);
    setting2 = (f32)D_001A5810[4] * (1.0f / 1024.0f);
    knob1_x = z;
    knob1_y = z;
    knob2_x = z;
    knob2_y = z;
    func_L01_00516558(0x1E0009, &knob1_x, &knob1_y);
    func_L01_00516558(0x1E000C, &knob2_x, &knob2_y);
    left = D_001D8394_sda + D_001D839C_sda;
    width = D_001D8398_sda - left - e;
    left = left + e;
    knob1_x = left + width * setting1;
    knob2_x = left + width * setting2;
    func_L01_00516470(0x1E0009, knob1_x, knob1_y);
    func_L01_00516470(0x1E000C, knob2_x, knob2_y);
}
/* localdecomp:end func_L39_005E5CD8 */
