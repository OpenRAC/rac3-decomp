#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/results_screen_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern long fx_tex0(s32);
extern void font_draw_centered_scaled(s32, s32, unsigned long, u8 *, s32, f32);
/* --- end of declarations from other files --- */

/* declarations of 3C1848.c's earlier functions */
extern void begin_dma_section();
extern void dma_close_draw_section();

/* localdecomp:start func_003C1E38 */
typedef struct {
    char n0[0x10];
    char n1[0x10];
    char n2[0x10];
    f32 f30;
    s32 f34, f38, f3C, f40, f44, f48, f4C;
    f32 f50;
} ResultsScreenPanel;
extern ResultsScreenPanel results_screen_state;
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
extern f32 results_emblem_back_size, results_emblem_front_size, results_emblem_front_angle, results_box_bottom_inset, results_box_left_inset, results_box_right_inset;
extern f32 results_panel_height_ratio, results_icon_size_ratio, results_text_left_inset, results_text_right_inset, results_text_bottom_inset, results_panel_aspect;
extern s32 results_value_icon_gap;
extern f32 results_divider_height_ratio, results_text_scale_ratio;
__asm__(".extern D_001D4BC0_003C1E38, 16");
__asm__(".extern D_001D4BC4_003C1E38, 16");
extern s32 screen_width;
extern s32 screen_height;
extern char results_time_format[], results_blank_value_format[], results_value_format[];
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void fx_screen_rect_textured_rotated(s32, s32, s32, s32, s32, s32, s32, s32, f32, long, long);
extern void fx_screen_rect(s32, s32, s32, s32, long);
extern void libc_sprintf();
extern s32 libc_strlen(char *);
extern s32 text_width_forward_2(char *, s32, f32);
extern f32 lerp(f32, f32, f32);

/* from the NTSC-U decomp's func_003BC568 (OpenRAC), moved to PAL */
/* Draws the panel at `results_screen_state`. Without a tally it is an animated emblem of fading, rotating
   images; otherwise it is a dimmed screen with the elapsed time and two labelled values that
   count across while the phase is 2. */
void results_screen_draw(void) {
    if (results_screen_state.f40 == 0) {
        s32 h = screen_height;
        s32 w = screen_width;
        s32 center_x = w / 2;
        s32 center_y = h / 2;
        s32 b = results_emblem_front_size * (f32)h;
        s32 a = results_emblem_back_size * (f32)h;
        f32 t1, t2, x;
        begin_dma_section(1);
        fx_screen_rect_textured(0, 0, w, h, 0, 0, 0x100, 0x100, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0x808080, fx_tex0(0x20));
        x = results_screen_state.f30 + results_screen_state.f30;
        if (1.0f < x) t1 = 1.0f; else t1 = x;
        x = (results_screen_state.f30 - 0.5f) * 2.0f;
        if (x < 0.0f) t2 = 0.0f; else t2 = x;
        fx_screen_rect_textured_rotated(center_x - a / 2, center_y - a / 2, a, a, 0, 0, 0x100, 0x100, results_screen_state.f50, ((s32)(t2 * 128.0f) << 24) | 0x808080, fx_tex0(0x22));
        fx_screen_rect_textured_rotated(center_x - b / 2, center_y - b / 2, b, b, 0, 0, 0x100, 0x100, results_emblem_front_angle, ((s32)(t1 * 128.0f) << 24) | 0x808080, fx_tex0(0x21));
        dma_close_draw_section();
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
        fh = screen_height;
        unit = results_panel_height_ratio * fh;
        funit = unit;
        fw = screen_width;
        center_y = fh * 0.5f;
        bw = results_panel_aspect * funit;
        center_x = fw * 0.5f;
        fbw = bw;
        icon = results_icon_size_ratio * fbw;
        sc = results_text_scale_ratio * funit;
        left = center_x - (s32)((0.5f - results_text_left_inset) * fbw);
        right = center_x + (s32)((0.5f - results_text_right_inset) * fbw);
        lh = (f32)((s32)((0.5f - results_text_bottom_inset) * funit) + 1) * 0.25f;
        sc14 = sc * 1.4f;
        sc11 = sc * 1.1f;
        lineh = results_divider_height_ratio * funit;
        lh2 = lh >> 1;
        begin_dma_section(1);
        hh = screen_height;
        hw = screen_width;
        h2 = hh >> 1;
        w2 = hw >> 1;
        fx_screen_rect(0, hh, 0, hw, (s32)0x80000000);
        fx_screen_rect(h2, h2 + (s32)((0.5f - results_box_bottom_inset) * funit), w2 - (s32)((0.5f - results_box_left_inset) * fbw), w2 + (s32)((0.5f - results_box_right_inset) * fbw), ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0x400000);
        fx_screen_rect_textured(w2 - (bw >> 1), h2 - (unit >> 1), bw, unit >> 1, 0, 0, 0x100, 0x100, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0x808080, fx_tex0(results_screen_state.f44 - 7));
        fx_screen_rect_textured(w2 - (bw >> 1), h2, bw, unit >> 1, 0, 0, 0x100, 0x100, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0x808080, fx_tex0(0x16));
        /* The time is in ticks at 50 per second, shown as minutes and seconds. */
        libc_sprintf(time_text, results_time_format, results_screen_state.f3C / 3000, results_screen_state.f3C / 50 % 60);
        if (results_screen_state.f48 < 2) {
            libc_sprintf(value1_text, results_blank_value_format);
            scale = sc11;
            libc_sprintf(value0_text, results_value_format, results_screen_state.f34);
        } else if (results_screen_state.f48 >= 3) {
            libc_sprintf(value1_text, results_value_format, results_screen_state.f38);
            scale = sc11;
            libc_sprintf(value0_text, results_blank_value_format);
        } else {
            s32 q = results_screen_state.f4C / 3;
            s32 v = 0;
            if (results_screen_state.f34 > 0) v = (f32)results_screen_state.f38 * (f32)(results_screen_state.f34 - q) / (f32)results_screen_state.f34;
            libc_sprintf(value1_text, results_value_format, v);
            libc_sprintf(value0_text, results_value_format, q);
            scale = lerp(sc11, sc14, (f32)(results_screen_state.f4C % 3) / 3.0f);
        }
        {
            s32 r2 = right - icon;
            font_draw_centered_scaled(left + (text_width_forward_2(results_screen_state.n2, libc_strlen(results_screen_state.n2), sc) >> 1), center_y + lh2, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, results_screen_state.n2, libc_strlen(results_screen_state.n2), sc);
            font_draw_centered_scaled(r2 - (text_width_forward_2(time_text, libc_strlen(time_text), sc) >> 1), center_y + lh2, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, time_text, libc_strlen(time_text), sc);
            font_draw_centered_scaled(left + (text_width_forward_2(results_screen_state.n0, libc_strlen(results_screen_state.n0), sc) >> 1), center_y + lh + lh2, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, results_screen_state.n0, libc_strlen(results_screen_state.n0), sc);
            fx_screen_rect_textured(right - (icon >> 1), center_y + lh + lh2, icon, icon, 0, 0, 0x40, 0x40, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0x808080, fx_tex0(0x1D));
            font_draw_centered_scaled(r2 - (text_width_forward_2(value0_text, libc_strlen(value0_text), sc) >> 1), center_y + lh + lh2, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, value0_text, libc_strlen(value0_text), sc);
            fx_screen_rect_textured(left, center_y + lh * 2 + lh2, right - left, lineh, 0, 0, 1, 1, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, fx_tex0(0x16));
            font_draw_centered_scaled(left + (text_width_forward_2(results_screen_state.n1, libc_strlen(results_screen_state.n1), sc) >> 1), center_y + (lh * 2 + lh), ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, results_screen_state.n1, libc_strlen(results_screen_state.n1), sc);
            fx_screen_rect_textured(right - (icon >> 1), center_y + (lh * 2 + lh), icon, icon, 0, 0, 0x20, 0x20, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0x808080, fx_tex0(0x1F));
            font_draw_centered_scaled(right - results_value_icon_gap - icon - (text_width_forward_2(value1_text, libc_strlen(value1_text), scale) >> 1), center_y + (lh * 2 + lh), ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, value1_text, libc_strlen(value1_text), scale);
        }
        dma_close_draw_section();
    }
}
/* localdecomp:end func_003C1E38 */
TEXT_PADDING(2);
