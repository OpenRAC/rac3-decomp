#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of `results_screen_draw`: (boot_elf). */
extern long fx_tex0(s32);
extern void font_draw_centered_scaled(s32, s32, unsigned long, u8 *, s32, f32);
extern void begin_dma_section();
extern void dma_close_draw_section();

/* localdecomp:start func_U_003C1D28 */
typedef struct {
    char unk_00[0x10];
    char n1[0x10];
    char n2[0x10];
    f32 unk_30;
    s32 unk_34, unk_38, unk_3C, unk_40, unk_44, unk_48, unk_4C;
    f32 angle;
} ResultsScreenPanel;
extern ResultsScreenPanel D_U_002D20E0_003C1D28;
__asm__(".extern D_U_001D9078, 4");
__asm__(".extern D_U_001D907C, 4");
__asm__(".extern D_U_001D9080, 4");
__asm__(".extern D_U_001D9084, 4");
__asm__(".extern D_U_001D9088, 4");
__asm__(".extern D_U_001D908C, 4");
__asm__(".extern D_U_001D9090, 4");
__asm__(".extern D_U_001D9094, 4");
__asm__(".extern D_U_001D9098, 4");
__asm__(".extern D_U_001D909C, 4");
__asm__(".extern D_U_001D90A0, 4");
__asm__(".extern D_U_001D90A4, 4");
__asm__(".extern D_U_001D90A8, 4");
__asm__(".extern D_U_001D90AC, 4");
__asm__(".extern D_U_001D90B0, 4");
extern f32 results_emblem_back_size_us, results_emblem_front_size_us, results_emblem_front_angle_us, results_box_bottom_inset_us, results_box_left_inset_us, results_box_right_inset_us;
extern f32 results_panel_height_ratio_us, results_icon_size_ratio_us, results_text_left_inset_us, results_text_right_inset_us, results_text_bottom_inset_us, results_panel_aspect_us;
extern s32 results_value_icon_gap_us;
extern f32 results_divider_height_ratio_us, results_text_scale_ratio_us;
__asm__(".extern D_001D4BC0_003C1D28, 16");
__asm__(".extern D_001D4BC4_003C1D28, 16");
extern s32 D_001D4BC0_003C1D28;
extern s32 D_001D4BC4_003C1D28;
extern char results_time_format_us[], results_blank_value_format_us[], results_value_format_us[];
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void fx_screen_rect_textured_rotated(s32, s32, s32, s32, s32, s32, s32, s32, f32, long, long);
extern void fx_screen_rect(s32, s32, s32, s32, long);
extern void libc_sprintf();
extern s32 libc_strlen(char *);
extern s32 text_width_forward_2(char *, s32, f32);
extern f32 lerp(f32, f32, f32);

/* from the NTSC-U decomp's func_003BC568 (OpenRAC), moved to PAL */
void results_screen_draw_us(void) {
    if (D_U_002D20E0_003C1D28.unk_40 == 0) {
        s32 h = D_001D4BC4_003C1D28;
        s32 w = D_001D4BC0_003C1D28;
        s32 cx = w / 2;
        s32 cy = h / 2;
        s32 b = results_emblem_front_size_us * (f32)h;
        s32 a = results_emblem_back_size_us * (f32)h;
        f32 t1, t2, x;
        begin_dma_section(1);
        fx_screen_rect_textured(0, 0, w, h, 0, 0, 0x100, 0x100, ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0x808080, fx_tex0(0x20));
#ifdef VERSION_KR
        {
            f32 front = D_U_002D20E0_003C1D28.unk_30 + D_U_002D20E0_003C1D28.unk_30;
            f32 back;
            t1 = (front <= 1.0f) == 0 ? 1.0f : front;
            back = (D_U_002D20E0_003C1D28.unk_30 - 0.5f) * 2.0f;
            t2 = (0.0f <= back) == 0 ? 0.0f : back;
        }
#else
        x = D_U_002D20E0_003C1D28.unk_30 + D_U_002D20E0_003C1D28.unk_30;
        if (1.0f < x) t1 = 1.0f; else t1 = x;
        x = (D_U_002D20E0_003C1D28.unk_30 - 0.5f) * 2.0f;
        if (x < 0.0f) t2 = 0.0f; else t2 = x;
#endif
        fx_screen_rect_textured_rotated(cx - a / 2, cy - a / 2, a, a, 0, 0, 0x100, 0x100, D_U_002D20E0_003C1D28.angle, ((s32)(t2 * 128.0f) << 24) | 0x808080, fx_tex0(0x22));
        fx_screen_rect_textured_rotated(cx - b / 2, cy - b / 2, b, b, 0, 0, 0x100, 0x100, results_emblem_front_angle_us, ((s32)(t1 * 128.0f) << 24) | 0x808080, fx_tex0(0x21));
        dma_close_draw_section();
    } else {
        char s10[0x10];
        char s20[0x10];
        char s30[0x10];
        f32 sc11;
        f32 sc;
        s32 cy;
        s32 icon;
        f32 funit;
        s32 left;
        s32 right;
        f32 fw;
        f32 fbw;
        s32 lh;
        s32 cx;
        f32 sc14;
        f32 fh;
        s32 lh2;
        s32 unit;
        s32 lineh;
        s32 bw;
        f32 scale;
        s32 hh, hw;
        s32 h2, w2;
        fh = D_001D4BC4_003C1D28;
        unit = results_panel_height_ratio_us * fh;
        funit = unit;
        fw = D_001D4BC0_003C1D28;
        cy = fh * 0.5f;
        bw = results_panel_aspect_us * funit;
        cx = fw * 0.5f;
        fbw = bw;
        icon = results_icon_size_ratio_us * fbw;
        sc = results_text_scale_ratio_us * funit;
        left = cx - (s32)((0.5f - results_text_left_inset_us) * fbw);
        right = cx + (s32)((0.5f - results_text_right_inset_us) * fbw);
        lh = (f32)((s32)((0.5f - results_text_bottom_inset_us) * funit) + 1) * 0.25f;
        sc14 = sc * 1.4f;
        sc11 = sc * 1.1f;
        lineh = results_divider_height_ratio_us * funit;
        lh2 = lh >> 1;
        begin_dma_section(1);
        hh = D_001D4BC4_003C1D28;
        hw = D_001D4BC0_003C1D28;
        h2 = hh >> 1;
        w2 = hw >> 1;
        fx_screen_rect(0, hh, 0, hw, (s32)0x80000000);
        fx_screen_rect(h2, h2 + (s32)((0.5f - results_box_bottom_inset_us) * funit), w2 - (s32)((0.5f - results_box_left_inset_us) * fbw), w2 + (s32)((0.5f - results_box_right_inset_us) * fbw), ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0x400000);
        fx_screen_rect_textured(w2 - (bw >> 1), h2 - (unit >> 1), bw, unit >> 1, 0, 0, 0x100, 0x100, ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0x808080, fx_tex0(D_U_002D20E0_003C1D28.unk_44 - 7));
        fx_screen_rect_textured(w2 - (bw >> 1), h2, bw, unit >> 1, 0, 0, 0x100, 0x100, ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0x808080, fx_tex0(0x16));
        libc_sprintf(s30, results_time_format_us, D_U_002D20E0_003C1D28.unk_3C / 3600, D_U_002D20E0_003C1D28.unk_3C / 60 % 60);
        if (D_U_002D20E0_003C1D28.unk_48 < 2) {
            libc_sprintf(s20, results_blank_value_format_us);
            scale = sc11;
            libc_sprintf(s10, results_value_format_us, D_U_002D20E0_003C1D28.unk_34);
        } else if (D_U_002D20E0_003C1D28.unk_48 >= 3) {
            libc_sprintf(s20, results_value_format_us, D_U_002D20E0_003C1D28.unk_38);
            scale = sc11;
            libc_sprintf(s10, results_blank_value_format_us);
        } else {
            s32 q = D_U_002D20E0_003C1D28.unk_4C / 4;
            s32 v = 0;
            if (D_U_002D20E0_003C1D28.unk_34 > 0) v = (f32)D_U_002D20E0_003C1D28.unk_38 * (f32)(D_U_002D20E0_003C1D28.unk_34 - q) / (f32)D_U_002D20E0_003C1D28.unk_34;
            libc_sprintf(s20, results_value_format_us, v);
            libc_sprintf(s10, results_value_format_us, q);
            scale = lerp(sc11, sc14, (f32)(D_U_002D20E0_003C1D28.unk_4C % 4) * 0.25f);
        }
        {
            s32 r2 = right - icon;
            font_draw_centered_scaled(left + (text_width_forward_2(D_U_002D20E0_003C1D28.n2, libc_strlen(D_U_002D20E0_003C1D28.n2), sc) >> 1), cy + lh2, ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0xFFFFFF, D_U_002D20E0_003C1D28.n2, libc_strlen(D_U_002D20E0_003C1D28.n2), sc);
            font_draw_centered_scaled(r2 - (text_width_forward_2(s30, libc_strlen(s30), sc) >> 1), cy + lh2, ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0xFFFFFF, s30, libc_strlen(s30), sc);
            font_draw_centered_scaled(left + (text_width_forward_2(D_U_002D20E0_003C1D28.unk_00, libc_strlen(D_U_002D20E0_003C1D28.unk_00), sc) >> 1), cy + lh + lh2, ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0xFFFFFF, D_U_002D20E0_003C1D28.unk_00, libc_strlen(D_U_002D20E0_003C1D28.unk_00), sc);
            fx_screen_rect_textured(right - (icon >> 1), cy + lh + lh2, icon, icon, 0, 0, 0x40, 0x40, ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0x808080, fx_tex0(0x1D));
            font_draw_centered_scaled(r2 - (text_width_forward_2(s10, libc_strlen(s10), sc) >> 1), cy + lh + lh2, ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0xFFFFFF, s10, libc_strlen(s10), sc);
            fx_screen_rect_textured(left, cy + lh * 2 + lh2, right - left, lineh, 0, 0, 1, 1, ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0xFFFFFF, fx_tex0(0x16));
            font_draw_centered_scaled(left + (text_width_forward_2(D_U_002D20E0_003C1D28.n1, libc_strlen(D_U_002D20E0_003C1D28.n1), sc) >> 1), cy + (lh * 2 + lh), ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0xFFFFFF, D_U_002D20E0_003C1D28.n1, libc_strlen(D_U_002D20E0_003C1D28.n1), sc);
            fx_screen_rect_textured(right - (icon >> 1), cy + (lh * 2 + lh), icon, icon, 0, 0, 0x20, 0x20, ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0x808080, fx_tex0(0x1F));
            font_draw_centered_scaled(right - results_value_icon_gap_us - icon - (text_width_forward_2(s20, libc_strlen(s20), scale) >> 1), cy + (lh * 2 + lh), ((s32)(D_U_002D20E0_003C1D28.unk_30 * 128.0f) << 24) | 0xFFFFFF, s20, libc_strlen(s20), scale);
        }
        dma_close_draw_section();
    }
}
/* localdecomp:end func_U_003C1D28 */
TEXT_PADDING(2);
