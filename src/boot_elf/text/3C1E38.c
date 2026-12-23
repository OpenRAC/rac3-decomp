#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern long func_00389978(s32);
extern void func_00391330(s32, s32, unsigned long, u8 *, s32, f32);
/* --- end of declarations from other files --- */

/* declarations of 3C1848.c's earlier functions */
extern void func_00389620();
extern void func_00389750();

/* localdecomp:start func_003C1E38 */
typedef struct {
    char n0[0x10];
    char n1[0x10];
    char n2[0x10];
    f32 f30;
    s32 f34, f38, f3C, f40, f44, f48, f4C;
    f32 f50;
} S_003C1E38;
extern S_003C1E38 D_002D2060_003C1E38;
__asm__(".extern D_001D9048, 4");
__asm__(".extern D_001D904C, 4");
__asm__(".extern D_001D9050, 4");
__asm__(".extern D_001D9054, 4");
__asm__(".extern D_001D9058, 4");
__asm__(".extern D_001D905C, 4");
__asm__(".extern D_001D9060, 4");
__asm__(".extern D_001D9064, 4");
__asm__(".extern D_001D9068, 4");
__asm__(".extern D_001D906C, 4");
__asm__(".extern D_001D9070, 4");
__asm__(".extern D_001D9074, 4");
__asm__(".extern D_001D9078, 4");
__asm__(".extern D_001D907C, 4");
__asm__(".extern D_001D9080, 4");
extern f32 D_001D9048, D_001D904C, D_001D9050, D_001D9054, D_001D9058, D_001D905C;
extern f32 D_001D9060, D_001D9064, D_001D9068, D_001D906C, D_001D9070, D_001D9074;
extern s32 D_001D9078;
extern f32 D_001D907C, D_001D9080;
__asm__(".extern D_001D4BC0_003C1E38, 16");
__asm__(".extern D_001D4BC4_003C1E38, 16");
extern s32 D_001D4BC0_003C1E38;
extern s32 D_001D4BC4_003C1E38;
extern char D_001D9098[], D_001D90A0[], D_001D90A8[];
extern void func_0038B8B0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void func_0038B500(s32, s32, s32, s32, s32, s32, s32, s32, f32, long, long);
extern void func_0038B310(s32, s32, s32, s32, long);
extern void func_0011B2E8();
extern s32 func_0011B868(char *);
extern s32 func_00391128(char *, s32, f32);
extern f32 func_003C4440(f32, f32, f32);

/* from the NTSC-U decomp's func_003BC568 (OpenRAC), moved to PAL */
/* Draws the panel at D_002D2060. Without a tally it is an animated emblem of fading, rotating
   images; otherwise it is a dimmed screen with the elapsed time and two labelled values that
   count across while the phase is 2. */
void func_003C1E38(void) {
    if (D_002D2060_003C1E38.f40 == 0) {
        s32 h = D_001D4BC4_003C1E38;
        s32 w = D_001D4BC0_003C1E38;
        s32 center_x = w / 2;
        s32 center_y = h / 2;
        s32 b = D_001D904C * (f32)h;
        s32 a = D_001D9048 * (f32)h;
        f32 t1, t2, x;
        func_00389620(1);
        func_0038B8B0(0, 0, w, h, 0, 0, 0x100, 0x100, ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0x808080, func_00389978(0x20));
        x = D_002D2060_003C1E38.f30 + D_002D2060_003C1E38.f30;
        if (1.0f < x) t1 = 1.0f; else t1 = x;
        x = (D_002D2060_003C1E38.f30 - 0.5f) * 2.0f;
        if (x < 0.0f) t2 = 0.0f; else t2 = x;
        func_0038B500(center_x - a / 2, center_y - a / 2, a, a, 0, 0, 0x100, 0x100, D_002D2060_003C1E38.f50, ((s32)(t2 * 128.0f) << 24) | 0x808080, func_00389978(0x22));
        func_0038B500(center_x - b / 2, center_y - b / 2, b, b, 0, 0, 0x100, 0x100, D_001D9050, ((s32)(t1 * 128.0f) << 24) | 0x808080, func_00389978(0x21));
        func_00389750();
    } else {
        char value0_text[0x10];
        char value1_text[0x10];
        char time_text[0x10];
        f32 sc11;
        f32 sc;
        s32 center_y;
        s32 icon;
        f32 funit;
        s32 left;
        s32 right;
        f32 fw;
        f32 fbw;
        s32 lh;
        s32 center_x;
        f32 sc14;
        f32 fh;
        s32 lh2;
        s32 unit;
        s32 lineh;
        s32 bw;
        f32 scale;
        s32 hh, hw;
        s32 h2, w2;
        fh = D_001D4BC4_003C1E38;
        unit = D_001D9060 * fh;
        funit = unit;
        fw = D_001D4BC0_003C1E38;
        center_y = fh * 0.5f;
        bw = D_001D9074 * funit;
        center_x = fw * 0.5f;
        fbw = bw;
        icon = D_001D9064 * fbw;
        sc = D_001D9080 * funit;
        left = center_x - (s32)((0.5f - D_001D9068) * fbw);
        right = center_x + (s32)((0.5f - D_001D906C) * fbw);
        lh = (f32)((s32)((0.5f - D_001D9070) * funit) + 1) * 0.25f;
        sc14 = sc * 1.4f;
        sc11 = sc * 1.1f;
        lineh = D_001D907C * funit;
        lh2 = lh >> 1;
        func_00389620(1);
        hh = D_001D4BC4_003C1E38;
        hw = D_001D4BC0_003C1E38;
        h2 = hh >> 1;
        w2 = hw >> 1;
        func_0038B310(0, hh, 0, hw, (s32)0x80000000);
        func_0038B310(h2, h2 + (s32)((0.5f - D_001D9054) * funit), w2 - (s32)((0.5f - D_001D9058) * fbw), w2 + (s32)((0.5f - D_001D905C) * fbw), ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0x400000);
        func_0038B8B0(w2 - (bw >> 1), h2 - (unit >> 1), bw, unit >> 1, 0, 0, 0x100, 0x100, ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0x808080, func_00389978(D_002D2060_003C1E38.f44 - 7));
        func_0038B8B0(w2 - (bw >> 1), h2, bw, unit >> 1, 0, 0, 0x100, 0x100, ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0x808080, func_00389978(0x16));
        /* The time is in ticks at 50 per second, shown as minutes and seconds. */
        func_0011B2E8(time_text, D_001D9098, D_002D2060_003C1E38.f3C / 3000, D_002D2060_003C1E38.f3C / 50 % 60);
        if (D_002D2060_003C1E38.f48 < 2) {
            func_0011B2E8(value1_text, D_001D90A0);
            scale = sc11;
            func_0011B2E8(value0_text, D_001D90A8, D_002D2060_003C1E38.f34);
        } else if (D_002D2060_003C1E38.f48 >= 3) {
            func_0011B2E8(value1_text, D_001D90A8, D_002D2060_003C1E38.f38);
            scale = sc11;
            func_0011B2E8(value0_text, D_001D90A0);
        } else {
            s32 q = D_002D2060_003C1E38.f4C / 3;
            s32 v = 0;
            if (D_002D2060_003C1E38.f34 > 0) v = (f32)D_002D2060_003C1E38.f38 * (f32)(D_002D2060_003C1E38.f34 - q) / (f32)D_002D2060_003C1E38.f34;
            func_0011B2E8(value1_text, D_001D90A8, v);
            func_0011B2E8(value0_text, D_001D90A8, q);
            scale = func_003C4440(sc11, sc14, (f32)(D_002D2060_003C1E38.f4C % 3) / 3.0f);
        }
        {
            s32 r2 = right - icon;
            func_00391330(left + (func_00391128(D_002D2060_003C1E38.n2, func_0011B868(D_002D2060_003C1E38.n2), sc) >> 1), center_y + lh2, ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0xFFFFFF, D_002D2060_003C1E38.n2, func_0011B868(D_002D2060_003C1E38.n2), sc);
            func_00391330(r2 - (func_00391128(time_text, func_0011B868(time_text), sc) >> 1), center_y + lh2, ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0xFFFFFF, time_text, func_0011B868(time_text), sc);
            func_00391330(left + (func_00391128(D_002D2060_003C1E38.n0, func_0011B868(D_002D2060_003C1E38.n0), sc) >> 1), center_y + lh + lh2, ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0xFFFFFF, D_002D2060_003C1E38.n0, func_0011B868(D_002D2060_003C1E38.n0), sc);
            func_0038B8B0(right - (icon >> 1), center_y + lh + lh2, icon, icon, 0, 0, 0x40, 0x40, ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0x808080, func_00389978(0x1D));
            func_00391330(r2 - (func_00391128(value0_text, func_0011B868(value0_text), sc) >> 1), center_y + lh + lh2, ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0xFFFFFF, value0_text, func_0011B868(value0_text), sc);
            func_0038B8B0(left, center_y + lh * 2 + lh2, right - left, lineh, 0, 0, 1, 1, ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0xFFFFFF, func_00389978(0x16));
            func_00391330(left + (func_00391128(D_002D2060_003C1E38.n1, func_0011B868(D_002D2060_003C1E38.n1), sc) >> 1), center_y + (lh * 2 + lh), ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0xFFFFFF, D_002D2060_003C1E38.n1, func_0011B868(D_002D2060_003C1E38.n1), sc);
            func_0038B8B0(right - (icon >> 1), center_y + (lh * 2 + lh), icon, icon, 0, 0, 0x20, 0x20, ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0x808080, func_00389978(0x1F));
            func_00391330(right - D_001D9078 - icon - (func_00391128(value1_text, func_0011B868(value1_text), scale) >> 1), center_y + (lh * 2 + lh), ((s32)(D_002D2060_003C1E38.f30 * 128.0f) << 24) | 0xFFFFFF, value1_text, func_0011B868(value1_text), scale);
        }
        func_00389750();
    }
}
/* localdecomp:end func_003C1E38 */
TEXT_PADDING(2);
