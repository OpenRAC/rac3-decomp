#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3ABF50.c's earlier functions (tools/port_from_us.py) */
extern void func_00121760();
extern void *func_003AA070();
extern char D_001D8230[];
extern char D_001D8270[];
extern char D_001D82A0[];
extern s32 D_001D5C84;
typedef struct { s32 k, v; } E_3A6830;
void func_00116F98(void *, s32, void *);
extern u8 D_001D82D8[];
extern u8 D_001D82F8[];
typedef struct { s32 f0; s32 f4; u32 f8; s32 fC; s32 f10; s32 f14; } S_003A6888;
void func_00116F98(void *, s32, void *);
extern u8 D_001D82D8[];
extern u8 D_001D8320[];
typedef struct { u8 *base; u32 size; s32 elem; u32 used; s32 count; void **free; } S_003A6910;
extern u8 *func_003AB5D0(u8 *);
typedef struct {
    s32 *p0; s32 *p4; s32 *p8; s32 *pC;
    u8 sub10[0x3C]; u8 sub4C[0x3C]; u8 b88; u8 pad89[0x188 - 0x89];
    s32 f188, f18C, f190; u8 pad194[4]; s32 f198; u8 pad19C[8];
    s32 f1A4, f1A8, f1AC; u8 pad1B0[4]; s32 f1B4; u8 f1B8[0x78];
} O_3A6A00;
extern s32 D_001D5C78;
extern u8 D_001D8370[], D_001D8380[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 func_003F2740(s32, s32);
extern void func_003AB608();
extern void func_003AB7E0(u8 *, u8 *, s32);
extern void func_003AB810(void *, f32);
extern void func_003AB2B8(void *, s32);
extern s32 func_003AB270(void *);
typedef struct {
    s16 h0, h2, h4, h6, h8, hA, hC, hE, h10;
    u16 h12;
    s16 h14, h16, h18, h1A;
} W_3A6C30;
extern char D_001D8388[], D_001D8398[], D_001D83A8[], D_001D83E0[], D_001D8418[], D_001D8420[], D_001D8430[];
extern s32 func_11B2E8();
extern void func_00391510();
extern void func_00391598();
extern void func_0038C790(s32, s32, s32, s32, s32, s32);
extern void func_003AC9F0(s32, s32, s32, f32, f32, f32, f32);
typedef struct { u8 p0[0xB0]; f32 fB0; } S_225980_3A7090;
extern S_225980_3A7090 D_00225900_003AC9F0;
extern s32 D_001D5C78;
extern s32 D_001D52F0;
extern s32 func_003AA068();
extern void func_003AA060(s32);
extern s32 func_003AB260();
extern void func_003877A0();
extern void func_003AA6D8_003AC9F0(s32, f32, f32, s32, f32, f32, f32);

LINKER_REMNANT("asm/boot_elf/remnants", func_003ACCE0);

/* localdecomp:start func_003ACCF8 */
/* Does nothing. */
s32 func_003ACCF8() {
}
/* localdecomp:end func_003ACCF8 */

typedef struct { s32 *p0; s32 *visibility; u8 *fill_color; s32 *text_color; u8 sub10[0x178]; s32 half_width, half_height, line_count; u8 p194[4]; s32 show_frames, f19C, f1A0, style; f32 f1A8; u8 p1AC[4]; f32 f1B0; s32 text_width; } O_A73A0;
extern f32 D_001D8434_003ACD00;
extern f32 D_001D8438_003ACD00;
extern void func_003AB810(void *, f32);
/* localdecomp:start func_003ACD00 */
__asm__(".extern D_001D8434_003ACD00, 4");
__asm__(".extern D_001D8438_003ACD00, 4");
extern void func_003AB810(void *, f32);
/* Per-frame update of a message box: fades its alpha in while frames remain and out otherwise,
   applies it to all its colors, and for styles 0 and 1 recomputes the box size and stretches the
   frame pieces to match. */
s32 func_003ACD00(void *box_ptr) {
    O_A73A0 *box = box_ptr;
    s32 frames_left = box->show_frames;
    s32 alpha = box->fill_color[3];
    u8 *bracket;
    u8 *top_piece;
    s32 alpha_bits;
    s32 style;
    if (frames_left > 0) {
        alpha = alpha + 9;
        alpha = (alpha >= 0x81) ? 0x80 : alpha;
        box->show_frames = frames_left - 1;
    } else {
        alpha = alpha - 9;
        alpha = (alpha <= -1) ? 0 : alpha;
    }
    if (alpha == 0) {
        *box->visibility = 0;
    } else {
        f32 k14 = 14.0f;
        f32 k23 = 23.5f;
        f32 g = 0.0f;
        f32 zero;
        alpha_bits = alpha << 24;
        bracket = (u8 *)box + 0x10;
        top_piece = (u8 *)box + 0x4C;
        { s32 *r = (s32 *)box->fill_color; *r = (*r & 0xFFFFFF) | alpha_bits; }
        { s32 *r = box->text_color; *r = (*r & 0xFFFFFF) | alpha_bits; }
        { s32 *r = (s32 *)func_003AB270(bracket); *r = (*r & 0xFFFFFF) | alpha_bits; }
        { s32 *r = (s32 *)func_003AB270(top_piece); *r = (*r & 0xFFFFFF) | alpha_bits; }
        style = box->style;
        switch (style) {
        case 0: {
            s32 x;
            f32 f;
            zero = g;
            x = (box->text_width >> 1) + 8;
            box->f19C = 8;
            box->f1A0 = 6;
            box->half_height = ((box->line_count * 0x10) >> 1) + 6;
            box->half_width = x;
            { f32 k; f32 t = ((f32)x - 40.0f) / 202.0f; k = 0.5675f; k *= t; func_003AB810(top_piece, k + 0.005f); }
            f = D_001D8434_003ACD00;
            if (zero < f) {
                func_003AB810(top_piece, f);
            }
            g = ((f32)box->half_height - k14) / 152.0f;
            func_003AB810(bracket, g * 0.85f + 0.03f);
            f = D_001D8438_003ACD00;
            if (zero <= f) {
                func_003AB810(bracket, f);
            }
            box->f1B0 = g * 306.0f + k23;
            break;
        }
        case 1: {
            s32 x;
            f32 f;
            zero = g;
            x = (box->text_width >> 1) + 8;
            box->f19C = 8;
            box->f1A0 = 6;
            box->half_height = ((box->line_count * 0x10) >> 1) + 6;
            box->half_width = x;
            { f32 k; f32 t = ((f32)x - 40.0f) / 202.0f; k = 0.5675f; k *= t; func_003AB810(top_piece, k + 0.005f); }
            f = D_001D8434_003ACD00;
            if (zero < f) {
                func_003AB810(top_piece, f);
            }
            g = ((f32)box->half_height - k14) / 152.0f;
            func_003AB810(bracket, g * 0.85f + 0.03f);
            f = D_001D8438_003ACD00;
            if (zero <= f) {
                func_003AB810(bracket, f);
            }
            box->f1B0 = g * 306.0f + k23;
            break;
        }
        case 2:
            break;
        }
    }
}
/* localdecomp:end func_003ACD00 */

/* localdecomp:start func_003ACF70 */
/* Does nothing (the update for message boxes of kind 2). */
s32 func_003ACF70() {
}
/* localdecomp:end func_003ACF70 */

/* localdecomp:start func_003ACF78 */
extern s32 func_003ACD00(void *);

/* Updates a visible message box according to its kind (+0x1A8). */
void func_003ACF78(void *box) {
    s32 kind;

    if (*(*(f32 **)((u8 *)(box) + 4)) != 0.0f) {
        kind = (*(s32 *)((u8 *)(box) + 0x1A8));
        switch (kind) {                          /* irregular */
        case 0:
            func_003ACD00(box);
            break;
        case 2:
            func_003ACF70(box);
            break;
        }
        func_003ACCF8(box);
    }
}
/* localdecomp:end func_003ACF78 */
