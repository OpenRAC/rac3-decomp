#include "common.h"

/* localdecomp:start func_L39_005EB698 */
extern s32 func_L01_00517688(void);
extern s32 func_L01_00516558(s32, f32 *, f32 *);
extern s32 func_L01_00517448_005EB698(s32, s32 *, s32 *);
extern s32 func_003E7AC8(s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern void func_L01_00517538(s32, f32, f32);
extern s32 func_L01_00516C78_005EB698(s32, s32, s32);
extern void func_0038E150(s32);
extern s32 func_0038E548(f32, s32, s32);
typedef struct { s32 f0; s32 f4; s32 f8; } S_005EB698;
extern S_005EB698 D_L39_0049A498[];
extern s32 D_L39_002B6988[][3];
extern f32 D_L39_00245C38;
extern s32 D_001D85F8_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D85F8_sda, 4");

/* Lays out the frame behind button label number p: sizes it to the label's text and alignment,
   placing the panel, its inner panel and a drop shadow. Labels 2 and 3 share one frame. */
void func_L39_005EB698(s32 label) {
    f32 w = 0.0f;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 h = 0.0f;
    s32 align_x, align_y;
    s32 element_id = D_001D85F8_sda[label];
    s32 context = func_L01_00517688();
    f32 a, b, c, d, e, m;
    f32 t;
    f32 u;
    f32 box_width;
    a = 0.008f;
    b = 0.002404f;
    e = 0.001953f;
    m = 0.01f;
    c = 0.015624f;
    d = 0.038464f;
    if ((u32)(label - 2) < 2) {
        f32 positions[4];
        positions[0] = 0.0f; positions[1] = 0.0f; positions[2] = 0.0f; positions[3] = 0.0f;
        func_L01_00516558(0x540012, &positions[0], &positions[1]);
        func_L01_00516558(0x540016, &positions[2], &positions[3]);
        align_x = 3;
        align_y = 3;
        func_0038E150(1);
        u = (f32)func_0038E548(1.0f, D_L39_002B6988[2][D_L39_0049A498[context].f0], -1) / D_L39_00245C38;
        t = (f32)func_0038E548(1.0f, D_L39_002B6988[3][D_L39_0049A498[context].f0], -1) / D_L39_00245C38;
        w = (t < u) ? u : t;
        element_id = 0x540012;
        d = 0.086544f;
        x = (positions[0] + positions[2]) * 0.5f;
        y = (positions[1] + positions[3]) * 0.5f - b;
        func_003E7AC8(0x540016, 0);
    } else {
        func_L01_00516558(element_id, &x, &y);
        func_L01_00517448_005EB698(element_id, &align_x, &align_y);
        func_0038E150(1);
        w = (f32)func_0038E548(1.0f, D_L39_002B6988[label][D_L39_0049A498[context].f0], -1) / D_L39_00245C38;
    }
    h = d + m;
    y = y - b;
    box_width = (c + a) + w;
    switch (align_x) {
    case 1:
        x += (box_width - a - c) * 0.5f;
        break;
    case 2:
        x -= (box_width - a - c) * 0.5f;
        break;
    }
    switch (align_y) {
    case 1:
        y += h * 0.5f;
        break;
    case 2:
        y -= h * 0.5f;
        break;
    }
    func_003E7AC8(element_id, 0);
    func_L01_00516470(element_id + 1, x, y);
    func_L01_00517538(element_id + 1, box_width, h);
    func_L01_00516470(element_id + 2, x, y);
    func_L01_00517538(element_id + 2, box_width - 0.008f, h - 0.01f);
    func_L01_00516470(element_id + 3, x + e * 4.0f, y + b * 4.0f);
    func_L01_00517538(element_id + 3, box_width, h);
    func_L01_00516C78_005EB698(element_id + 1, 3, 3);
    func_L01_00516C78_005EB698(element_id + 2, 3, 3);
    func_L01_00516C78_005EB698(element_id + 3, 3, 3);
}
/* localdecomp:end func_L39_005EB698 */

/* localdecomp:start func_L39_005EBAF0 */
extern s32 func_L01_00517688(void);
extern s32 *func_003B9BD0(s32);
extern s32 func_003B9C58(s32 *);
extern void func_L39_005F3548(s32, s32, s32);
/* an alias: func_L39_005EBDA0 below declares func_L39_0061BF38 with its own return type */
extern u8 *func_L39_0061BF38_005EBAF0(s32 i);
typedef struct { u8 pad[0x74]; s32 speed[4][4]; } S_005EBAF0_A;
typedef struct { s32 t[4][8]; } S_005EBAF0_B;
extern s32 D_L39_0024C890[] __attribute__((section(".sdata")));
extern S_005EBAF0_A D_001A5810;
extern S_005EBAF0_B D_001A5990;

/* When the slider row is selected, lowers or raises the current camera mode's speed by 2 within
   0 to 100 on Left or Right, and copies it to the player slot's speed. */
void func_L39_005EBAF0(s32 buttons) {
    s32 context = 0;
    s32 player = 0;
    switch (func_L01_00517688()) {
    case 0: context = 0; break;
    case 1: context = 1; break;
    case 2: context = 2; break;
    case 3: context = 3; break;
    default: break;
    }
    player = func_L01_00517688();
    if (func_003B9C58(func_003B9BD0(context)) == 3) {
        if (buttons & 0x8000) {
            s32 speed = D_001A5810.speed[D_L39_0024C890[player]][player] - 2;
            if (speed < 0) speed = 0;
            D_001A5810.speed[D_L39_0024C890[player]][player] = speed;
            func_L39_005F3548(3, 0, 0);
        } else if (buttons & 0x2000) {
            s32 speed = D_001A5810.speed[D_L39_0024C890[player]][player] + 2;
            D_001A5810.speed[D_L39_0024C890[player]][player] = (speed > 100) ? 100 : speed;
            func_L39_005F3548(3, 0, 0);
        }
        D_001A5990.t[D_L39_0024C890[player]][*(s32 *)(func_L39_0061BF38_005EBAF0(player) + 0x2544)] = D_001A5810.speed[D_L39_0024C890[player]][player];
    }
}
/* localdecomp:end func_L39_005EBAF0 */

/* localdecomp:start func_L39_005EBCB8 */
extern s32 D_L39_0024C890[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00243CA4, 4");
__asm__(".extern D_L39_00243CA8, 4");
__asm__(".extern D_L39_00243CAC, 4");
extern f32 D_L39_00243CA4;
extern f32 D_L39_00243CA8;
extern f32 D_L39_00243CAC;
extern s32 func_L01_00517688(void);
extern s32 func_L01_00516558(s32, f32 *, f32 *);
extern s32 func_L01_00516470(s32, f32, f32);

/* Moves the speed slider's knob (element 0x54003D) to match the current camera mode's speed. */
void func_L39_005EBCB8(void) {
    f32 position[2];
    s32 context;
    f32 fraction;
    f32 left_x;
    f32 k1;
    f32 k2;
    f32 z;
    context = func_L01_00517688();
    k1 = 0.012f;
    k2 = 0.007f;
    z = 0.0f;
    position[0] = z;
    position[1] = z;
    fraction = (f32)D_001A5810.speed[D_L39_0024C890[context]][context] / 100.0f;
    func_L01_00516558(0x54003D, &position[0], &position[1]);
    left_x = D_L39_00243CA4 + D_L39_00243CAC;
    position[0] = left_x + k2 + (D_L39_00243CA8 - left_x - k1) * fraction;
    func_L01_00516470(0x54003D, position[0], position[1]);
}
/* localdecomp:end func_L39_005EBCB8 */
