#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D13B0();
/* --- end of declarations from other files --- */

/* declarations of 3CB890.c's earlier functions (tools/port_from_us.py) */
extern void func_003D0A08(s32, s32, s32);
extern s32 func_003DE9F8(s32, s32, s32);
extern s32 func_003E1238(s32, s32, s32);
extern u8 D_002FF700[];
typedef int u128_3CB958 __attribute__((mode(TI)));
extern u8 D_001DA6B0[8];
extern f32 D_001DA6C0;
extern f32 D_001DA6C4;
extern volatile f32 D_001DA6C8;
extern u8 D_001DA6D0[];
extern void func_0038CDE8(void *, void *);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(s32, s32, f32);
void func_003D1A20(s16 *);
void func_003D1B68(s16 *);

/* localdecomp:start func_003D1030 */
typedef struct { u8 pad0[0x150]; s16 x; s16 y; } S_3CBAC0;
extern S_3CBAC0 D_001CFEC0;
extern u32 *D_001DA050_003D1030;
extern void func_003A9440(s32, unsigned long);
/* Appends a GIF packet of 32-pixel-wide vertical strips covering the whole screen, with the GS
   test and alpha set up for the shadow pass. */
void func_003D1030(void) {
    S_3CBAC0 *screen = &D_001CFEC0;
    s32 width = screen->x;
    s32 height = screen->y;
    s32 strip_count = width / 32;
    s32 i;
    unsigned long *gs;
    s32 out;
    func_003A9440(0x42, 0x64);
    D_001DA050_003D1030[0] = (strip_count + 5) | 0x10000000;
    D_001DA050_003D1030[1] = 0;
    D_001DA050_003D1030[2] = 0;
    D_001DA050_003D1030[3] = (strip_count + 5) | 0x50000000;
    D_001DA050_003D1030 += 4;
    gs = (unsigned long *)D_001DA050_003D1030;
    gs[0] = 0x1000000000000001UL;
    gs[1] = 0xE;
    gs[2] = 0x35001;
    gs[3] = 0x47;
    gs[4] = 0x2400000000008001UL;
    gs[5] = 0x10;
    gs[6] = 0x146;
    gs[7] = 0x80808080;
    gs[8] = (strip_count | 0x8000) | 0x2400000000000000UL;
    gs[9] = 0x44;
    i = 0;
    if (i < strip_count) {
        out = 10;
        do {
            gs[out++] = (0x8000 - width * 8 + i * 0x200) | ((unsigned long)(0x8000 - height * 8) << 16);
            gs[out++] = (0x8200 - width * 8 + i * 0x200) | ((unsigned long)(height * 8 + 0x7FF0) << 16);
            i++;
        } while (i < strip_count);
    }
    D_001DA050_003D1030 += strip_count * 4 + 20;
}
/* localdecomp:end func_003D1030 */

/* localdecomp:start func_003D11E0 */
typedef struct { u8 pad0[0x150]; s16 x; s16 y; } S_3CBC70;
extern S_3CBC70 D_001CFEC0_003D11E0;
extern u32 *D_001DA050_003D11E0;
/* Appends full-screen 32-pixel-wide strips in the color rgba, followed by a flush tag. */
void func_003D11E0(s32 rgba) {
    S_3CBC70 *screen = &D_001CFEC0_003D11E0;
    s32 width = screen->x;
    s32 height = screen->y;
    s32 strip_count = width / 32;
    s32 i;
    unsigned long *gs;
    s32 out;
    D_001DA050_003D11E0[0] = (strip_count + 5) | 0x10000000;
    D_001DA050_003D11E0[1] = 0;
    D_001DA050_003D11E0[2] = 0;
    D_001DA050_003D11E0[3] = (strip_count + 5) | 0x50000000;
    D_001DA050_003D11E0 += 4;
    gs = (unsigned long *)D_001DA050_003D11E0;
    gs[0] = 0x1000000000000001UL;
    gs[1] = 0xE;
    gs[2] = 0x35801;
    gs[3] = 0x47;
    gs[4] = 0x2400000000000001UL;
    gs[5] = 0x10;
    gs[6] = 0x146;
    gs[7] = rgba;
    gs[8] = (strip_count | 0x8000) | 0x2400000000000000UL;
    gs[9] = 0x44;
    i = 0;
    if (i < strip_count) {
        out = 10;
        do {
            gs[out++] = (0x8000 - width * 8 + i * 0x200) | ((unsigned long)(0x8000 - height * 8) << 16);
            gs[out++] = (0x8200 - width * 8 + i * 0x200) | ((unsigned long)(height * 8 + 0x7FF0) << 16);
            i++;
        } while (i < strip_count);
    }
    D_001DA050_003D11E0 += strip_count * 4 + 20;
    D_001DA050_003D11E0[0] = 0x10000000;
    D_001DA050_003D11E0[1] = 0;
    D_001DA050_003D11E0[2] = 0x13000000;
    D_001DA050_003D11E0[3] = 0;
    D_001DA050_003D11E0 += 4;
}
/* localdecomp:end func_003D11E0 */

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
extern void func_003D0EC8(void *, f32);
extern void func_003D1E28(f32 *, f32 *);
extern void func_003D2380(s32, s32);
extern void func_003A9440(s32, unsigned long);
/* localdecomp:start func_003D13B0 */
/* Small-data size metadata for the file's single-pass assembler. */
__asm__(".extern D_001D9340, 4");
extern s16 *func_003D0FD8(s16 *);
extern s32 func_003D20B0(s32, s32);
extern void func_003D1EC0(s32, s32);
extern void func_003D2520(s32, s32);
extern void func_003D27C0(s32);

/* Draws the shadows: for each caster group, builds its shapes, projects them between two planes
   and writes the resulting volumes in two passes, then darkens the screen through the mask left
   behind. */
void func_003D13B0(R_003CBE40 *next) {
    R_003CBE40 *caster;
    Q_003CBE40 *tag;
    s32 a, b, shape, clip_result, qwords;
    f32 top_plane[4];
    f32 bottom_plane[4];

    func_003D1030();
    caster = next;
    D_001DA050[0]->x0 = 0x30000007;
    D_001DA050[0]->x4 = D_1420B0;
    D_001DA050[0]->x8 = 0x13000000;
    D_001DA050[0]->xC = 0x50000007;
    (++D_001DA050[0])->x0 = 0x30000003;
    D_001DA050[0]->x4 = D_003801F0;
    D_001DA050[0]->x8 = 0x13000000;
    D_001DA050[0]->xC = 0x50000003;
    tag = D_001DA050[0] + 1;
    D_001DA6E0 = (D_1CFEC0.x150 >> 1) - 0x800;
    D_001DA6E4 = (D_1CFEC0.x152 >> 1) - 0x800;
    D_001DA050[0] = D_001DA050[0] + 2;
    if (D_001D5477) {
        b = 1;
        a = 2;
    } else {
        b = 2;
        a = 1;
    }
    while (caster->x0 != 0) {
        next++;
        func_003D0EC8(caster->x20, 1000.0f);
        bottom_plane[0] = top_plane[0] = caster->x10;
        bottom_plane[1] = top_plane[1] = caster->x14;
        bottom_plane[2] = top_plane[2] = caster->x18;
        top_plane[3] = -caster->x8 - caster->xC;
        bottom_plane[3] = -caster->x8 + caster->xC;
        for (shape = 0; shape < caster->x0; shape++) {
            next = (R_003CBE40 *)func_003D0FD8((s16 *)next);
            func_003D1E28(top_plane, bottom_plane);
            if (caster->x4 != 0) {
                clip_result = func_003D20B0(0x70000000, D_001DA6F0);
            } else {
                func_003D1EC0(0x70000000, D_001DA6F0);
                clip_result = 0;
            }
            if (clip_result != 0) {
                func_003D2520(a, D_001D9344);
                func_003D2520(b, D_001D9340);
                if (clip_result & 0x20) {
                    func_003D27C0(D_001D9340);
                }
            } else {
                func_003D2380(a, D_001D9344);
                func_003D2380(b, D_001D9340);
            }
        }
        caster = next;
    }
    qwords = D_001DA050[0] - tag - 1;
    if (qwords > 0) {
        tag->x0 = qwords | 0x10000000;
        tag->x4 = 0;
        tag->x8 = 0;
        tag->xC = qwords | 0x50000000;
    } else {
        D_001DA050[0]--;
    }
    func_003A9440(0x4C, 0x80000 | (D_1A1ED0[1] >> 13));
    func_003A9440(0x42, (0x8000L << 22) | 0x64);
    func_003D11E0(0);
    func_003A9440(0x47, 0x5360B);
    func_003A9440(0x42, (0x8000L << 24) | 0x44);
}
/* localdecomp:end func_003D13B0 */
