#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D1768();
/* --- end of declarations from other files --- */

/* declarations of 3D1050.c's earlier functions (tools/port_from_us.py) */
extern void func_003D0DC0(s32, s32, s32);
extern s32 func_003DEDB0(s32, s32, s32);
extern s32 func_003E15F0(s32, s32, s32);
extern u8 D_002FF700[];
typedef int u128_3CB958 __attribute__((mode(TI)));
extern u8 D_001DA6B0[8];
extern f32 D_001DA6C0;
extern f32 D_001DA6C4;
extern volatile f32 D_001DA6C8;
extern u8 D_001DA6D0[];
extern void func_0038D1C8(void *, void *);
extern void func_0038D200(f32 *, void *, f32);
extern void func_0038D270(void *, void *, void *);
extern void func_0038D348(s32, s32, f32);
void func_003D1DD8(s16 *);
void func_003D1F20(s16 *);

/* localdecomp:start func_003D13E8 */
typedef struct { u8 pad0[0x150]; s16 x; s16 y; } S_3CBAC0;
extern S_3CBAC0 D_001CFEC0;
extern u32 *D_001DA050_003D13E8;
extern void func_003A97F8(s32, unsigned long);
/* Appends GS data that draws a row of 32-pixel-wide sprites over the whole screen with ALPHA
   0x64 and TEST 0x35001. Probably prepares the frame buffer before the shadow pass. */
void func_003D13E8(void) {
    S_3CBAC0 *screen = &D_001CFEC0;
    s32 width = screen->x;
    s32 height = screen->y;
    s32 strip_count = width / 32;
    s32 i;
    unsigned long *gif;
    s32 index;
    func_003A97F8(0x42, 0x64);
    D_001DA050_003D13E8[0] = (strip_count + 5) | 0x10000000;
    D_001DA050_003D13E8[1] = 0;
    D_001DA050_003D13E8[2] = 0;
    D_001DA050_003D13E8[3] = (strip_count + 5) | 0x50000000;
    D_001DA050_003D13E8 += 4;
    gif = (unsigned long *)D_001DA050_003D13E8;
    gif[0] = 0x1000000000000001UL;
    gif[1] = 0xE;
    gif[2] = 0x35001;
    gif[3] = 0x47;
    gif[4] = 0x2400000000008001UL;
    gif[5] = 0x10;
    gif[6] = 0x146;
    gif[7] = 0x80808080;
    gif[8] = (strip_count | 0x8000) | 0x2400000000000000UL;
    gif[9] = 0x44;
    i = 0;
    if (i < strip_count) {
        index = 10;
        do {
            gif[index++] = (0x8000 - width * 8 + i * 0x200) | ((unsigned long)(0x8000 - height * 8) << 16);
            gif[index++] = (0x8200 - width * 8 + i * 0x200) | ((unsigned long)(height * 8 + 0x7FF0) << 16);
            i++;
        } while (i < strip_count);
    }
    D_001DA050_003D13E8 += strip_count * 4 + 20;
}
/* localdecomp:end func_003D13E8 */

/* localdecomp:start func_003D1598 */
typedef struct { u8 pad0[0x150]; s16 x; s16 y; } S_3CBC70;
extern S_3CBC70 D_001CFEC0_003D1598;
extern u32 *D_001DA050_003D1598;
/* Appends GS data that draws full-screen 32-pixel-wide sprites in the given color, followed by a
   DMA tag that flushes the VIF. */
void func_003D1598(s32 rgba) {
    S_3CBC70 *screen = &D_001CFEC0_003D1598;
    s32 width = screen->x;
    s32 height = screen->y;
    s32 strip_count = width / 32;
    s32 i;
    unsigned long *gif;
    s32 index;
    D_001DA050_003D1598[0] = (strip_count + 5) | 0x10000000;
    D_001DA050_003D1598[1] = 0;
    D_001DA050_003D1598[2] = 0;
    D_001DA050_003D1598[3] = (strip_count + 5) | 0x50000000;
    D_001DA050_003D1598 += 4;
    gif = (unsigned long *)D_001DA050_003D1598;
    gif[0] = 0x1000000000000001UL;
    gif[1] = 0xE;
    gif[2] = 0x35801;
    gif[3] = 0x47;
    gif[4] = 0x2400000000000001UL;
    gif[5] = 0x10;
    gif[6] = 0x146;
    gif[7] = rgba;
    gif[8] = (strip_count | 0x8000) | 0x2400000000000000UL;
    gif[9] = 0x44;
    i = 0;
    if (i < strip_count) {
        index = 10;
        do {
            gif[index++] = (0x8000 - width * 8 + i * 0x200) | ((unsigned long)(0x8000 - height * 8) << 16);
            gif[index++] = (0x8200 - width * 8 + i * 0x200) | ((unsigned long)(height * 8 + 0x7FF0) << 16);
            i++;
        } while (i < strip_count);
    }
    D_001DA050_003D1598 += strip_count * 4 + 20;
    D_001DA050_003D1598[0] = 0x10000000;
    D_001DA050_003D1598[1] = 0;
    D_001DA050_003D1598[2] = 0x13000000;
    D_001DA050_003D1598[3] = 0;
    D_001DA050_003D1598 += 4;
}
/* localdecomp:end func_003D1598 */

typedef struct { s32 x0; void *x4; s32 x8; s32 xC; } Q_003CBE40;
typedef struct {
    s32 x0;
    s32 x4;
    f32 x8;
    f32 xC;
    f32 x10;
    f32 x14;
    f32 x18;
    u8 pad1C[4];
    u8 x20[0x10];
} R_003CBE40;
typedef struct { u8 pad[0x150]; s16 x150; s16 x152; } V_003CBE40;
extern Q_003CBE40 *D_001DA050[1];
extern s32 D_001DA6F0;
extern s32 D_001D9340;
extern volatile s32 D_001D9344;
extern f32 D_001DA6E0;
extern f32 D_001DA6E4;
extern u8 D_001D5477;
extern u8 D_1420B0[];
extern u8 D_003801F0[];
extern V_003CBE40 D_1CFEC0;
extern s32 D_1A1ED0[];
extern void func_003D1280(void *, f32);
extern void func_003D21E0(f32 *, f32 *);
extern void func_003D2738(s32, s32);
extern void func_003A97F8(s32, unsigned long);
/* localdecomp:start func_003D1768 */
/* from frontbin's func_003D13B0 (its twin, already C) */
__asm__(".extern D_001D9340, 4");
extern s16 *func_003D1390(s16 *);
extern s32 func_003D2468(s32, s32);
extern void func_003D2278(s32, s32);
extern void func_003D28D8(s32, s32);
extern void func_003D2B78(s32);

/* Draws the shadows in a list ending with a zero count. Each record gives a light direction, a
   plane and offsets and a number of caster shapes; every shape is built, clipped between the two
   planes and emitted into the stencil-like counting passes, after which the result is composited
   over the screen. */
void func_003D1768(R_003CBE40 *cursor) {
    R_003CBE40 *record;
    Q_003CBE40 *dma_start;
    s32 front_pass, back_pass, shape_index, clip_result, quad_count;
    f32 near_plane[4];
    f32 far_plane[4];

    func_003D13E8();
    record = cursor;
    D_001DA050[0]->x0 = 0x30000007;
    D_001DA050[0]->x4 = D_1420B0;
    D_001DA050[0]->x8 = 0x13000000;
    D_001DA050[0]->xC = 0x50000007;
    (++D_001DA050[0])->x0 = 0x30000003;
    D_001DA050[0]->x4 = D_003801F0;
    D_001DA050[0]->x8 = 0x13000000;
    D_001DA050[0]->xC = 0x50000003;
    dma_start = D_001DA050[0] + 1;
    D_001DA6E0 = (D_1CFEC0.x150 >> 1) - 0x800;
    D_001DA6E4 = (D_1CFEC0.x152 >> 1) - 0x800;
    D_001DA050[0] = D_001DA050[0] + 2;
    if (D_001D5477) {
        back_pass = 1;
        front_pass = 2;
    } else {
        back_pass = 2;
        front_pass = 1;
    }
    while (record->x0 != 0) {
        cursor++;
        func_003D1280(record->x20, 1000.0f);
        far_plane[0] = near_plane[0] = record->x10;
        far_plane[1] = near_plane[1] = record->x14;
        far_plane[2] = near_plane[2] = record->x18;
        near_plane[3] = -record->x8 - record->xC;
        far_plane[3] = -record->x8 + record->xC;
        for (shape_index = 0; shape_index < record->x0; shape_index++) {
            cursor = (R_003CBE40 *)func_003D1390((s16 *)cursor);
            func_003D21E0(near_plane, far_plane);
            if (record->x4 != 0) {
                clip_result = func_003D2468(0x70000000, D_001DA6F0);
            } else {
                func_003D2278(0x70000000, D_001DA6F0);
                clip_result = 0;
            }
            if (clip_result != 0) {
                func_003D28D8(front_pass, D_001D9344);
                func_003D28D8(back_pass, D_001D9340);
                if (clip_result & 0x20) {
                    func_003D2B78(D_001D9340);
                }
            } else {
                func_003D2738(front_pass, D_001D9344);
                func_003D2738(back_pass, D_001D9340);
            }
        }
        record = cursor;
    }
    quad_count = D_001DA050[0] - dma_start - 1;
    if (quad_count > 0) {
        dma_start->x0 = quad_count | 0x10000000;
        dma_start->x4 = 0;
        dma_start->x8 = 0;
        dma_start->xC = quad_count | 0x50000000;
    } else {
        D_001DA050[0]--;
    }
    func_003A97F8(0x4C, 0x80000 | (D_1A1ED0[1] >> 13));
    func_003A97F8(0x42, (0x8000L << 22) | 0x64);
    func_003D1598(0);
    func_003A97F8(0x47, 0x5360B);
    func_003A97F8(0x42, (0x8000L << 24) | 0x44);
}
/* localdecomp:end func_003D1768 */
