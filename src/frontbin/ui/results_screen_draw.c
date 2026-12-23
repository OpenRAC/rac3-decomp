#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/results_screen_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3C0CA0.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void begin_dma_section();
extern void dma_close_draw_section();

/* localdecomp:start func_003C1A80 */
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
__asm__(".extern D_001D4BC4, 16");
__asm__(".extern D_001D4BC0, 16");
extern s32 front_screen_height;
extern s32 front_screen_width;
extern void begin_dma_section(s32);
extern void dma_close_draw_section(void);
extern void font_draw_centered_scaled(s32, s32, unsigned long, u8 *, s32, f32);
extern char results_time_format[], results_blank_value_format[], results_value_format[];
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void fx_screen_rect_textured_rotated(s32, s32, s32, s32, s32, s32, s32, s32, f32, long, long);
extern void fx_screen_rect(s32, s32, s32, s32, long);
extern void libc_sprintf();
extern s32 libc_strlen(char *);
extern s32 text_width_forward_2(char *, s32, f32);
extern f32 lerp(f32, f32, f32);

/* from rac3-decomp NTSC-U's func_003BC568 */
/* Draws the panel at `results_screen_state`. Without a tally it is an animated emblem of fading, rotating
   images; otherwise it is a dimmed screen with the elapsed time and two labelled values that
   count across while the phase is 2. */
void results_screen_draw(void) {
    if (results_screen_state.f40 == 0) {
        s32 screen_h = front_screen_height;
        s32 screen_w = front_screen_width;
        s32 center_x = screen_w / 2;
        s32 center_y = screen_h / 2;
        s32 still_size = results_emblem_front_size * (f32)screen_h;
        s32 spin_size = results_emblem_back_size * (f32)screen_h;
        f32 still_alpha, spin_alpha, x;
        begin_dma_section(1);
        fx_screen_rect_textured(0, 0, screen_w, screen_h, 0, 0, 0x100, 0x100, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0x808080, fx_tex0(0x20));
        x = results_screen_state.f30 + results_screen_state.f30;
        if (1.0f < x) still_alpha = 1.0f; else still_alpha = x;
        x = (results_screen_state.f30 - 0.5f) * 2.0f;
        if (x < 0.0f) spin_alpha = 0.0f; else spin_alpha = x;
        fx_screen_rect_textured_rotated(center_x - spin_size / 2, center_y - spin_size / 2, spin_size, spin_size, 0, 0, 0x100, 0x100, results_screen_state.f50, ((s32)(spin_alpha * 128.0f) << 24) | 0x808080, fx_tex0(0x22));
        fx_screen_rect_textured_rotated(center_x - still_size / 2, center_y - still_size / 2, still_size, still_size, 0, 0, 0x100, 0x100, results_emblem_front_angle, ((s32)(still_alpha * 128.0f) << 24) | 0x808080, fx_tex0(0x21));
        dma_close_draw_section();
    } else {
        char value0_text[0x10];
        char value1_text[0x10];
        char time_text[0x10];
        f32 sc11;
        f32 sc;
        s32 center_y;
        s32 icon_size;
        f32 funit;
        s32 panel_left;
        s32 panel_right;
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
        fh = front_screen_height;
        unit = results_panel_height_ratio * fh;
        funit = unit;
        fw = front_screen_width;
        center_y = fh * 0.5f;
        bw = results_panel_aspect * funit;
        center_x = fw * 0.5f;
        fbw = bw;
        icon_size = results_icon_size_ratio * fbw;
        sc = results_text_scale_ratio * funit;
        panel_left = center_x - (s32)((0.5f - results_text_left_inset) * fbw);
        panel_right = center_x + (s32)((0.5f - results_text_right_inset) * fbw);
        lh = (f32)((s32)((0.5f - results_text_bottom_inset) * funit) + 1) * 0.25f;
        sc14 = sc * 1.4f;
        sc11 = sc * 1.1f;
        lineh = results_divider_height_ratio * funit;
        lh2 = lh >> 1;
        begin_dma_section(1);
        hh = front_screen_height;
        hw = front_screen_width;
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
            s32 r2 = panel_right - icon_size;
            font_draw_centered_scaled(panel_left + (text_width_forward_2(results_screen_state.n2, libc_strlen(results_screen_state.n2), sc) >> 1), center_y + lh2, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, results_screen_state.n2, libc_strlen(results_screen_state.n2), sc);
            font_draw_centered_scaled(r2 - (text_width_forward_2(time_text, libc_strlen(time_text), sc) >> 1), center_y + lh2, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, time_text, libc_strlen(time_text), sc);
            font_draw_centered_scaled(panel_left + (text_width_forward_2(results_screen_state.n0, libc_strlen(results_screen_state.n0), sc) >> 1), center_y + lh + lh2, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, results_screen_state.n0, libc_strlen(results_screen_state.n0), sc);
            fx_screen_rect_textured(panel_right - (icon_size >> 1), center_y + lh + lh2, icon_size, icon_size, 0, 0, 0x40, 0x40, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0x808080, fx_tex0(0x1D));
            font_draw_centered_scaled(r2 - (text_width_forward_2(value0_text, libc_strlen(value0_text), sc) >> 1), center_y + lh + lh2, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, value0_text, libc_strlen(value0_text), sc);
            fx_screen_rect_textured(panel_left, center_y + lh * 2 + lh2, panel_right - panel_left, lineh, 0, 0, 1, 1, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, fx_tex0(0x16));
            font_draw_centered_scaled(panel_left + (text_width_forward_2(results_screen_state.n1, libc_strlen(results_screen_state.n1), sc) >> 1), center_y + (lh * 2 + lh), ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, results_screen_state.n1, libc_strlen(results_screen_state.n1), sc);
            fx_screen_rect_textured(panel_right - (icon_size >> 1), center_y + (lh * 2 + lh), icon_size, icon_size, 0, 0, 0x20, 0x20, ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0x808080, fx_tex0(0x1F));
            font_draw_centered_scaled(panel_right - results_value_icon_gap - icon_size - (text_width_forward_2(value1_text, libc_strlen(value1_text), scale) >> 1), center_y + (lh * 2 + lh), ((s32)(results_screen_state.f30 * 128.0f) << 24) | 0xFFFFFF, value1_text, libc_strlen(value1_text), scale);
        }
        dma_close_draw_section();
    }
}
/* localdecomp:end func_003C1A80 */
TEXT_PADDING(2);
