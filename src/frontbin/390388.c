#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00390388 */
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 fl; s16 h14, h16, h18, h1A; } O_0038B1E8;
typedef struct { s16 key; s8 val; u8 end; } K_0038B1E8;
extern s32 D_001D5B94;
extern u8 D_001D5B41, D_001D5B42, D_001D5B40;
extern s32 D_001D5B68;
extern s32 D_001D5B48[2];
extern s32 D_001D9C80;
extern u16 D_001D9C88[4], D_001D9CA0[4], D_001D9CB8[4], D_001D9CD0[4];
extern s32 D_001D55C4_0038B1E8;
extern s32 D_001D55C8_0038B1E8;
extern s32 D_001D4BC0_0038B1E8, D_001D4BC4_0038B1E8;
extern void func_003A9500(s32, s32, s32, s32);
extern s32 func_0038E548_0038B1E8(u8 *, s32, f32);
extern void func_0038E7E8_0038B1E8(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 h12; s16 h14, h16; } B_38BB50;
typedef struct { u32 w0, w1; } G_38BB50;
extern s32 D_001D5B94;
extern u8 D_001D5B41;
extern s32 D_001D5B48[2];
extern s32 D_001D5B5C[];
extern s32 D_001D4BC0[];
extern s32 D_001D4BC4[];
extern void func_003A9500(s32, s32, s32, s32);
extern s32 func_0038E548_00390388(u8 *, s32, f32);
extern void func_0038E7E8_00390388(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
extern s32 D_001D5B94;
extern u8 D_001D5B41;
__asm__(".extern D_001D5B41, 1");
extern s32 D_001D5B48[2];
__asm__(".extern D_001D5B48, 8");
extern s32 D_001D5B5C[];
extern s32 *D_001D55C4[];
extern s32 D_001D4BC0[];
extern s32 D_001D4BC4[];
extern void func_003A9500(s32, s32, s32, s32);
extern s32 func_0038E0A8(u8 *p, s32 off, s32 *out);
extern s32 func_0038E548_00390388(u8 *, s32, f32);
extern void func_0038E7E8_00390388(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* Word-wraps the string_count strings in strs one after another into the text box and draws the
   lines. String selected is drawn in selected_color and the rest in color; the position of a
   selected line is returned through out_x and out_y. */
void func_00390388(B_38BB50 *box, long color, u8 **strs, s32 string_count, s16 selected, long selected_color, s32 *out_x, s32 *out_y, f32 scale) {
    s16 line_start[80];
    s16 line_end[80];
    s16 line_color[80];
    u8 *line_str[80];
    s32 code, next_code;
    s32 chars_left;
    s32 first;
    s32 line_count;
    s32 j;
    f32 quarter_scale, wrap_width;

    if (D_001D5B94 != 1 && !(box->h12 & 0x10)) {
        func_003A9500(box->h4, box->h6 - 1, box->h0, box->h2 - 1);
    }
    first = 1;
    D_001D5B41 = 1;
    chars_left = -1;
    quarter_scale = scale * 0.25f;
    if (((u8)box->h12 ^ 1) & 1) {
        wrap_width = (f32)(box->h6 - box->h8);
    } else {
        s32 r = box->h6 - box->h8;
        s32 l = box->h8 - box->h4;
        if (r < l) l = r;
        wrap_width = (f32)l;
        wrap_width *= 2.0f;
    }
    j = 0;
    do {
        line_count = 0;
        for (; j < string_count; j++) {
            u8 *s = strs[j];
            s32 pos = 0;
            while (s[pos] != 0 && line_count < 0x4F) {
                s32 k = line_count;
                s32 brk;
                f32 w;
                line_str[k] = s;
                line_start[k] = pos;
                {
                    s16 *cp = line_color + k;
                    if (selected < 0 || selected != j) *cp = 0;
                    else *cp = 5;
                }
                w = 0.0f;
                brk = pos;
                while (w < wrap_width) {
                    u8 c = s[pos];
                    if (c == 0x20 || c < 0x10 || c == 0x2F) brk = pos;
                    if (s[pos] < 2) break;
                    pos += func_0038E0A8(s, pos, &code);
                    {
                        G_38BB50 *g = (G_38BB50 *)(code * 8 + (u32)D_001D55C4[0]);
                        if (g->w1 & 0x1F800000) {
                            f32 f = (f32)(s32)(((g->w0 >> 25) + 2) & 0xFC) * quarter_scale;
                            if (first) first = 0;
                            else w -= f;
                            w += (f32)((((G_38BB50 *)D_001D55C4[0])[code].w1 >> 23) & 0x3F) * scale;
                            func_0038E0A8(s, pos + 1, &next_code);
                            if (next_code >= 0x10) {
                                w += (f32)(((((G_38BB50 *)D_001D55C4[0])[code].w1 >> 29) + 2) & 0xFC) * 0.25f * scale;
                            }
                        }
                    }
                    pos++;
                }
                line_end[k] = brk;
                if ((s16)brk == line_start[k]) line_end[k] = pos;
                pos = line_end[k];
                if (s[pos] == 0x20 || s[pos] < 0x10) line_end[k]--;
                line_count++;
                if (s[pos] == 0) break;
                pos++;
                if (pos == chars_left) break;
            }
        }
    } while (0);
    {
        s32 y, i;
        {
            s32 t = line_count * box->h10;
            box->hC = 0;
            box->hE = t;
            y = box->hA;
            if (box->h12 & 2) y -= t >> 1;
        }
        for (i = 0; i < line_count; i++) {
            if (y + box->h10 >= box->h0 && box->h2 >= y) {
                s32 len = line_end[i] - line_start[i] + 1;
                s32 line_width;
                if (chars_left > 0 && chars_left < len) len = chars_left;
                line_width = func_0038E548_00390388(line_str[i] + line_start[i], len, 1.0f);
                if (box->hC < line_width) box->hC = line_width;
                if (!(box->h12 & 4)) {
                    u16 fl;
                    D_001D5B48[0] = color;
                    D_001D5B5C[0] = selected_color;
                    fl = box->h12;
                    if (fl & 8) {
                        f32 x, yy;
                        u16 hx;
                        if (fl & 1) {
                            x = (f32)(box->h8 - (line_width >> 1)) + (f32)box->h14 * 0.0625f;
                            hx = box->h8;
                        } else {
                            x = (f32)box->h8 + (f32)box->h14 * 0.0625f;
                            hx = box->h8;
                        }
                        yy = (f32)y + (f32)box->h16 * 0.0625f;
                        if (line_color[i] == 5) {
                            *out_x = (s16)hx;
                            *out_y = (s32)yy + (s32)((f32)box->h10 * 0.5f - 0.5f);
                        }
                        func_0038E7E8_00390388(x, yy, D_001D5B48[line_color[i]], line_str[i] + line_start[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                    } else {
                        if (fl & 1) {
                            func_0038E7E8_00390388((f32)(box->h8 - (line_width >> 1)), (f32)y, D_001D5B48[line_color[i]], line_str[i] + line_start[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        } else {
                            func_0038E7E8_00390388((f32)box->h8, (f32)y, D_001D5B48[line_color[i]], line_str[i] + line_start[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        }
                        if (line_color[i] == 5) {
                            *out_x = box->h8;
                            *out_y = y + (s32)((f32)box->h10 * 0.5f - 0.5f);
                        }
                    }
                }
                if (chars_left > 0) {
                    chars_left -= len;
                    if (chars_left <= 0) break;
                }
            }
            y += box->h10;
        }
    }
    D_001D5B41 = 0;
    if (D_001D5B94 != 1 && !(box->h12 & 0x10)) {
        func_003A9500(0, D_001D4BC0[0] - 1, 0, D_001D4BC4[0] - 1);
    }
}
/* localdecomp:end func_00390388 */
