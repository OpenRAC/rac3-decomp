#include "common.h"

typedef struct S_00680198 {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} S_00680198;

/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 func_L01_00516AA0(s32, s32, s32);
s32 func_003E8630(s32, s32);
s32 func_L39_0067F1B0(void);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* localdecomp:start func_L39_00681018 */
/*
 * Class method of the image widget class (vtable D_L39_0047B990: two sprite elements at +0x64
 * and +0x68 that take turns, a colour at +0x80, the image index at +0x7C): creates the two
 * sprite elements if they do not exist. Each takes the next id of the current slot, is made at
 * the widget's position and scale (func_003E9138; the first coloured 0x80808080), gets sprite 0
 * and is attached to the slot's container D_L39_0024736C. With flag +0x6C clear, flag 0x8000 is
 * set on both. If the image index is below 0x4A it loads the image (func_L39_00681158).
 */
s32 func_L39_0067F1B0(void);
s32 func_003E8630(s32, s32);
s32 func_003E9138(s32, u32, s32, f32, f32, f32, f32);
s32 func_L01_00517190(s32, s32);
s32 func_L01_00516AA0(s32, s32, s32);
void func_L39_00681158(void *);
extern s32 D_L39_0024736C __attribute__((section(".data")));

void func_L39_00681018(void *widget) {
    u8 *self = widget;
    s32 element;

    if (*(s32 *)(self + 0x64) == -1) {
        element = func_L39_0067F1B0();
        *(s32 *)(self + 0x64) = element;
        func_003E9138(element, 0x80808080, 0, *(f32 *)(self + 0x50), *(f32 *)(self + 0x54), *(f32 *)(self + 0x58), *(f32 *)(self + 0x5C));
        func_L01_00517190(*(s32 *)(self + 0x64), 0);
        func_003E8630(D_L39_0024736C, *(s32 *)(self + 0x64));
        element = func_L39_0067F1B0();
        *(s32 *)(self + 0x68) = element;
        func_003E9138(element, 0, 0, *(f32 *)(self + 0x50), *(f32 *)(self + 0x54), *(f32 *)(self + 0x58), *(f32 *)(self + 0x5C));
        func_L01_00517190(*(s32 *)(self + 0x68), 0);
        func_003E8630(D_L39_0024736C, *(s32 *)(self + 0x68));
        *(s32 *)(self + 0x74) = 0;
        *(u8 *)(self + 0x78) = 0;
        if (*(s32 *)(self + 0x64) >= 0) {
            func_L01_00516AA0(*(s32 *)(self + 0x64), 0x8000, *(u8 *)(self + 0x6C) ^ 1);
        }
        if (*(s32 *)(self + 0x68) >= 0) {
            func_L01_00516AA0(*(s32 *)(self + 0x68), 0x8000, *(u8 *)(self + 0x6C) ^ 1);
        }
        if (*(u32 *)(self + 0x7C) < 0x4A) {
            func_L39_00681158(self);
        }
    }
}
/* localdecomp:end func_L39_00681018 */
