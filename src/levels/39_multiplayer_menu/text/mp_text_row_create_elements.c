#include "common.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} S_00683550;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} T_00683550;

typedef struct Vt_00685D48 {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} Vt_00685D48;

typedef void (*Fn_00686768)(void *);
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *arr[1];
} S_00686768;

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 func_003E7F20(s32, s32);
s32 func_L01_00516C78(s32, s32, s32);
extern s32 func_L01_00516C78(s32, s32, s32);

/* localdecomp:start func_L39_00683FF8 */
/*
 * mp_text_row_create_elements: Class method of the text row widget class (vtable
 * D_L39_0047BE48: a name at +0x14 and a value string at +0x64, drawn by three text elements:
 * name +0xB4, name shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag
 * +0xCC): creates the three text elements if they do not exist yet. Each gets an id, is
 * attached to the slot container D_0024736C and gets alignment 1 and the font mode (1 when
 * +0xC4 is 1, else 2). The second one shows the text D_00247388.
 */
extern s32 func_L39_0067F1B0(void);
extern void func_003E5360(s32);
extern void func_003E8630(s32, s32);
extern s32 func_L01_00516C78(s32, s32, s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 func_003E7F20(s32, s32);
extern s32 D_0024736C __attribute__((section(".data")));
extern u8 D_00247388[];

void func_L39_00683FF8(u8 *self)
{
    s32 font_mode;

    if (*(s32 *)(self + 0xC4) == 1) {
        font_mode = 1;
    } else {
        font_mode = 2;
    }
    if (*(s32 *)(self + 0xB4) == -1) {
        *(s32 *)(self + 0xB4) = func_L39_0067F1B0();
        func_003E5360(*(s32 *)(self + 0xB4));
        func_003E8630(D_0024736C, *(s32 *)(self + 0xB4));
        func_L01_00516C78(*(s32 *)(self + 0xB4), 1, 3);
        func_003E7F20(*(s32 *)(self + 0xB4), font_mode);
    }
    if (*(s32 *)(self + 0xB8) == -1) {
        *(s32 *)(self + 0xB8) = func_L39_0067F1B0();
        func_003E5360(*(s32 *)(self + 0xB8));
        func_003E8630(D_0024736C, *(s32 *)(self + 0xB8));
        func_L01_00516FD8(*(s32 *)(self + 0xB8), (s32)D_00247388);
        func_L01_00516C78(*(s32 *)(self + 0xB8), 1, 3);
        func_003E7F20(*(s32 *)(self + 0xB8), font_mode);
    }
    if (*(s32 *)(self + 0xBC) == -1) {
        *(s32 *)(self + 0xBC) = func_L39_0067F1B0();
        func_003E5360(*(s32 *)(self + 0xBC));
        func_003E8630(D_0024736C, *(s32 *)(self + 0xBC));
        func_L01_00516C78(*(s32 *)(self + 0xBC), 1, 3);
        func_003E7F20(*(s32 *)(self + 0xBC), font_mode);
    }
}
/* localdecomp:end func_L39_00683FF8 */
