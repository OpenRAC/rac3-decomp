#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
extern s32 *D_001D55C4[];
extern u8 D_001D5B42;

typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 fl; s16 h14, h16, h18, h1A; } O_0038B1E8;
typedef struct { s16 key; s8 val; u8 end; } K_0038B1E8;
extern s32 D_001D5B94;
extern u8 D_001D5B41, D_001D5B42, D_001D5B40;
extern s32 D_001D5B68;
extern s32 D_001D5B48[2];
extern s32 D_001D9C80;
extern u16 D_001D9C88[4], D_001D9CA0[4], D_001D9CB8[4], D_001D9CD0[4];
extern s32 D_001D55C4_0038FD40;
extern s32 D_001D55C8_0038FD40;
extern s32 D_001D4BC0_0038FD40, D_001D4BC4_0038FD40;
extern void func_003A98B8(s32, s32, s32, s32);
extern s32 func_0038E928_0038FD40(u8 *, s32, f32);
extern void func_0038EBC8_0038FD40(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 h12; s16 h14, h16; } B_38BB50;
typedef struct { u32 w0, w1; } G_38BB50;
extern s32 D_001D5B94;
extern u8 D_001D5B41;
extern s32 D_001D5B48[2];
extern s32 D_001D5B5C[];
extern s32 D_001D4BC0[];
extern s32 D_001D4BC4[];
extern void func_003A98B8(s32, s32, s32, s32);
extern s32 func_0038E928_00390768(u8 *, s32, f32);
extern void func_0038EBC8_00390768(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* localdecomp:start func_00390768 */
extern s32 D_001D5B94_00390768 __attribute__((section(".data")));
__asm__(".extern D_001D5B41, 1");
__asm__(".extern D_001D5B48, 8");
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
/* Draws a list of strings, word-wrapped, inside a text box, with the selected one in
   selected_color. Writes the position of the selected entry to selected_x and selected_y
   (probably for a cursor). */
void func_00390768(B_38BB50 *box, long color, u8 **strings, s32 count, s16 selected, long selected_color, s32 *selected_x, s32 *selected_y, f32 scale) {
    s16 line_starts[80];
    s16 line_ends[80];
    s16 line_colors[80];
    u8 *line_text[80];
    s32 code, next_code;
    s32 chars_left;
    s32 first;
    s32 line_count;
    s32 item;
    f32 quarter_scale, wrap_width;

    if (D_001D5B94_00390768 != 1 && !(box->h12 & 0x10)) {
        func_003A98B8(box->h4, box->h6 - 1, box->h0, box->h2 - 1);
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
    item = 0;
    do {
        line_count = 0;
        for (; item < count; item++) {
            u8 *s = strings[item];
            s32 pos = 0;
            while (s[pos] != 0 && line_count < 0x4F) {
                s32 k = line_count;
                s32 last_break;
                f32 line_width;
                line_text[k] = s;
                line_starts[k] = pos;
                {
                    s16 *cp = line_colors + k;
                    if (selected < 0) *cp = 0;
                    else if (selected != item) *cp = 0;
                    else *cp = 5;
                }
                line_width = 0.0f;
                last_break = pos;
                while (line_width < wrap_width) {
                    u8 c = s[pos];
                    if (c == 0x20 || c < 0x10 || c == 0x2F) last_break = pos;
                    if (s[pos] < 2) break;
                    pos += func_0038E488(s, pos, &code);
                    if (((G_38BB50 *)D_001D55C4[0])[code].w1 & 0x1F800000) {
                        f32 f = (f32)(s32)(((((G_38BB50 *)D_001D55C4[0])[code].w0 >> 25) + 2) & 0xFC) * quarter_scale;
                        if (first) first = 0;
                        else line_width -= f;
                        line_width += (f32)((((G_38BB50 *)D_001D55C4[0])[code].w1 >> 23) & 0x3F) * scale;
                        func_0038E488(s, pos + 1, &next_code);
                        if (next_code >= 0x10) {
                            line_width += (f32)(((((G_38BB50 *)D_001D55C4[0])[code].w1 >> 29) + 2) & 0xFC) * 0.25f * scale;
                        }
                    }
                    pos++;
                }
                line_ends[k] = last_break;
                if (line_ends[k] == line_starts[k]) line_ends[k] = pos;
                pos = line_ends[k];
                if (s[pos] == 0x20 || s[pos] < 0x10) line_ends[k]--;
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
                s32 len = line_ends[i] - line_starts[i] + 1;
                s32 text_width;
                if (chars_left > 0 && chars_left < len) len = chars_left;
                text_width = func_0038E928_00390768(line_text[i] + line_starts[i], len, 1.0f);
                if (box->hC < text_width) box->hC = text_width;
                if (!(box->h12 & 4)) {
                    u16 fl;
                    D_001D5B48[0] = color;
                    D_001D5B5C[0] = selected_color;
                    fl = box->h12;
                    if (fl & 8) {
                        f32 x, yy;
                        if (fl & 1) {
                            x = (f32)(box->h8 - (text_width >> 1)) + (f32)box->h14 * 0.0625f;
                        } else {
                            x = (f32)box->h8 + (f32)box->h14 * 0.0625f;
                        }
                        yy = (f32)y + (f32)box->h16 * 0.0625f;
                        if (line_colors[i] == 5) {
                            *selected_x = box->h8;
                            *selected_y = (s32)yy + (s32)((f32)box->h10 * 0.5f - 0.5f);
                        }
                        func_0038EBC8_00390768(x, yy, D_001D5B48[line_colors[i]], line_text[i] + line_starts[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                    } else {
                        if (fl & 1) {
                            func_0038EBC8_00390768((f32)(box->h8 - (text_width >> 1)), (f32)y, D_001D5B48[line_colors[i]], line_text[i] + line_starts[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        } else {
                            func_0038EBC8_00390768((f32)box->h8, (f32)y, D_001D5B48[line_colors[i]], line_text[i] + line_starts[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        }
                        if (line_colors[i] == 5) {
                            *selected_x = box->h8;
                            *selected_y = y + (s32)((f32)box->h10 * 0.5f - 0.5f);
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
    if (D_001D5B94_00390768 != 1 && !(box->h12 & 0x10)) {
        func_003A98B8(0, D_001D4BC0[0] - 1, 0, D_001D4BC4[0] - 1);
    }
}
/* localdecomp:end func_00390768 */
