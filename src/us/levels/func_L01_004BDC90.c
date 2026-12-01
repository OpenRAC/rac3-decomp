/* NTSC-U counterpart of func_L01_004C1838 (src/levels/shared/L01_004C1838.c). */
#include "common.h"
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 dir;
    f32 alpha;
    s32 f20;
    f32 g;
    s32 state;
    u8 pad2C[4];
    f32 x;
    f32 y;
    s32 f38;
    s32 f3C;
} S_004C17E8;
extern S_004C17E8 D_L01_001E0FB8 __attribute__((section(".sdata")));
/* localdecomp:start func_L01_004BDC90 */
extern s32 D_L01_002447D0[];
extern u8 *D_001D52FC;
typedef struct {
    u8 pad0[0x90];
    s32 v90;
} S_004C1838;
extern S_004C1838 D_L01_00244740[];
__asm__(".extern D_001D52FC, 16");
extern s32 func_003B46F0(s32);
extern void func_L01_00495978(s32, s32);
extern void func_L01_00512D70(s32, s32);
extern void func_L01_00512480(s32, f32, f32);
extern void func_L01_00513548(s32, f32, f32);
extern void func_L01_00512FE8(s32, s32);
extern s32 func_0037DF98(s32);

s32 func_L01_004BDC90(void) {
    s8 vis; s32 visible; s32 result = 0, full;
    f32 width, height, alpha, pad, half, third, w2, h2;
    s32 sel;
    switch (D_L01_001E0FB8.state) {
    case 0:
        break;
    case 1:
        func_L01_00495978(func_003B46F0(0), 0);
        break;
    case 2:
        func_L01_00495978(func_003B46F0(0), 1);
        D_L01_001E0FB8.alpha += 0.116666675f;
        D_L01_002447D0[0] = 0;
        D_L01_001E0FB8.dir = 1;
        if (D_L01_001E0FB8.alpha > 1.0f) D_L01_001E0FB8.alpha = 1.0f;
        else if (D_L01_001E0FB8.alpha < 0.0f) D_L01_001E0FB8.alpha = 0.0f;
        if (D_L01_001E0FB8.alpha == 1.0f) D_L01_001E0FB8.state = 3;
        break;
    case 3:
        D_L01_002447D0[0] = 0;
        func_L01_00495978(func_003B46F0(0), 1);
        result = *(s32 *)(D_001D52FC + 0x1A4) & D_L01_001E0FB8.f38;
        if (result) D_L01_001E0FB8.state = 4;
        break;
    case 4:
        D_L01_00244740[0].v90 = 0;
        func_L01_00495978(func_003B46F0(0), 1);
        D_L01_001E0FB8.alpha -= 0.116666675f;
        D_L01_001E0FB8.dir = -1;
        if (D_L01_001E0FB8.alpha > 1.0f) D_L01_001E0FB8.alpha = 1.0f;
        else if (D_L01_001E0FB8.alpha < 0.0f) D_L01_001E0FB8.alpha = 0.0f;
        if (D_L01_001E0FB8.alpha == 0.0f) {
            D_L01_001E0FB8.state = 1;
            D_L01_00244740[0].v90 = 0x80;
        }
        break;
    }
    full = D_L01_001E0FB8.alpha >= 1.0f;
    visible = D_L01_001E0FB8.alpha > 0.0f;
    half = 0.5f;
    func_L01_00512D70(D_L01_001E0FB8.a, full);
    third = 0.3f;
    func_L01_00512D70(D_L01_001E0FB8.b, full & D_L01_001E0FB8.f3C);
    vis = visible;
    func_L01_00512D70(D_L01_001E0FB8.c, vis);
    func_L01_00512D70(D_L01_001E0FB8.d, vis);
    func_L01_00512D70(D_L01_001E0FB8.e, vis);
    func_L01_00512D70(D_L01_001E0FB8.f, vis);
    width = D_L01_001E0FB8.x;
    height = D_L01_001E0FB8.y;
    alpha = D_L01_001E0FB8.alpha;
    pad = D_L01_001E0FB8.g;
    sel = D_L01_001E0FB8.f3C;
    if (full) {
        func_L01_00512480(D_L01_001E0FB8.a, half, 0.29000002f - (f32)sel * 0.03f);
        func_L01_00513548(D_L01_001E0FB8.a, width, height);
        func_L01_00512FE8(D_L01_001E0FB8.a, func_0037DF98(D_L01_001E0FB8.f20));
        func_L01_00512480(D_L01_001E0FB8.b, half, height * half + third - 0.02f);
    }
    if (visible) {
        func_L01_00512480(D_L01_001E0FB8.c, half, third);
        w2 = (width + pad) * alpha;
        h2 = (height + pad) * alpha;
        func_L01_00513548(D_L01_001E0FB8.c, w2, h2);
        func_L01_00512480(D_L01_001E0FB8.d, half, third);
        func_L01_00513548(D_L01_001E0FB8.d, w2, h2);
        func_L01_00512480(D_L01_001E0FB8.e, half, third);
        func_L01_00513548(D_L01_001E0FB8.e, w2 + 0.015f, h2 + 0.015f);
    }
    return result;
}
/* localdecomp:end func_L01_004BDC90 */
