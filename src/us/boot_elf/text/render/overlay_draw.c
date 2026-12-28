#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"
#include "structs/render_types.h"

/* NTSC-U version of `overlay_draw`: (boot_elf). */
/* localdecomp:start func_U_003E1688 */
#ifdef VERSION_ASIA
__asm__(".extern progress_box_confirm_text_frontbin_us, 4");
__asm__(".extern progress_box_cancel_text_frontbin_us, 4");
__asm__(".extern progress_box_message_frontbin_us, 4");
__asm__(".extern progress_box_icon_spacers_frontbin_us, 1");
__asm__(".extern overlay_prompt_color_from_frontbin_us, 4");
__asm__(".extern overlay_prompt_color_to_frontbin_us, 4");

extern OverlayDrawOverlayDialog D_U_00302D80_003E1688;
extern OverlayBoxLayout overlay_loading_box_layout_frontbin_us;
extern OverlayBoxLayout overlay_fade_box_layout_frontbin_us;
extern char D_U_001D9530[];
extern char D_U_001D9538[];
extern char overlay_card_message_format_frontbin_us[];
extern char overlay_countdown_format_frontbin_us[];
extern s32 frame_counter_us;
extern u16 screen_height_us;
extern s32 game_mode_pending_frontbin_us;
extern s32 save_card_step;
extern u8 save_card_is_load_us;
extern u8 front_end_active_us;
extern u8 D_U_001D5BDD;
extern f32 gui_y_scale_frontbin_us;
extern s32 gui_aspect_mode_frontbin_us;
extern char *progress_box_confirm_text_frontbin_us;
extern char *progress_box_cancel_text_frontbin_us;
extern char *progress_box_message_frontbin_us;
extern u8 progress_box_icon_spacers_frontbin_us;
extern s32 overlay_prompt_color_from_frontbin_us;
extern s32 overlay_prompt_color_to_frontbin_us;
extern u8 default_text_font_frontbin_us[];

extern void fill_screen_rgba(s32, s32, s32, s32);
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern char *text_get_alternate(s32);
extern s32 str_copy_n_us(void *, void *, s32);
extern s32 func_0011B868(void *);
extern void text_box_draw_us(OverlayBoxLayout *, unsigned long, void *, s32, unsigned long, f32, f32);
extern void gui_draw_framed_message(OverlayBoxLayout *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite(s32, s32, s32, s32, s32, s32);
extern s32 hud_texture_tex0(s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, s32);
extern s32 mem_set_us(void *, s32, s32);
extern void font_select(s32);
extern void front_end_idle_reset(void);
extern void libc_sprintf();
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 font_draw_centered(s32, s32, s32, void *, s32);
extern long fx_tex0(s32);
extern void text_box_draw_shadowed(OverlayBoxLayout *, s32, void *, s32, long, void *);
extern void font_set_window_forward(OverlayBoxLayout *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void dma_close_draw_section(void);
extern s32 overlay_message_flags;

void overlay_draw_boot_us(void) {
    char buf[0x200];
    OverlayBoxLayout s210;
    OverlayBoxLayout s230;
    OverlayBoxLayout s250;
    char buf2[0x100];
    s32 tmp;
    OverlayBoxLayout *ps;

    if (D_U_00302D80_003E1688.unk_7E == 0) {
        fill_screen_rgba(0, 0, 0, 0x30);
    }
    if (D_U_00302D80_003E1688.unk_7C != 0) {
        return;
    }
    begin_dma_section(0);
    packet_set_gs_register(0x42, 0x8000000044UL);
    packet_set_gs_register(0x47, 0x5360B);
    switch (D_U_00302D80_003E1688.state) {
    case 2: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 n, k, x, y;
        f32 w;
        char *str;
        f32 a, fx;
        s32 r;
        s210 = overlay_loading_box_layout_frontbin_us;
        str_copy_n_us(s, text_get_alternate(0xB75), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        s210.unk_12 |= 4;
        text_box_draw_us(&s210, 0x80000000UL, s, -1, 0x80000000UL, 1.0f, 1.0f);
        s210.unk_12 ^= 4;
        tmp = s210.unk_0E;
        n = func_0011B868(s);
        for (k = 4; k >= 0; k--) s[n + k] = 1;
        s[n + 5] = 0;
        if (D_U_00302D80_003E1688.unk_5C >= 0x79) {
            str = text_get_alternate(ASIA_OR(0x8DD, 0x8DE));
        } else {
            str = D_U_001D9530;
        }
        w = 272.0f;
        gui_draw_framed_message(&s210, 0x8066CCFF, s, 1, 1, -1, 1, str, 0, 0);
        x = s210.unk_00 + tmp;
        packet_set_gs_register(0x47, 0x3004B);
        y = x + 8;
        hud_draw_sprite(hud_get_texture(0x755D, 0), 0xE0, y, 0x40, 0x40, 0x80);
        a = (f32)(frame_counter_us % 0x37) * -DEG_TO_RAD(360.0f) / 55.0f;
        fx = (x + 0x28) << 4;
        r = hud_texture_tex0(hud_get_texture(0x755D, 1));
        draw_rotated_quad(4096.0f, fx, w, w, a, 0x40, 0x40, r);
        break;
    }
    case 4: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 id;
        char *str;
        if (D_U_00302D80_003E1688.unk_5C <= 0) break;
        str_copy_n_us(s, text_get_alternate(0x194), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        id = D_U_00302D80_003E1688.unk_44 ? 0 : ASIA_OR(0x8DD, 0x8DE);
        mem_set_us(&s230, 0, 0x1C);
        s230.unk_02 = screen_height_us;
        s230.unk_04 = 0x4C;
        s230.unk_06 = 0x1B4;
        s230.unk_08 = 0x100;
        s230.unk_0A = 0x68;
        s230.unk_10 = 0x10;
        s230.unk_12 = 1;
        s210 = s230;
        str = id ? text_get_alternate(id) : 0;
        font_select(1);
        gui_draw_framed_message(&s210, 0x8066CCFF, p, 1, 1, -1, 0, str, 0, 0);
        break;
    }
    case 5: {
        char *t;
        s32 id;
        char *str;
        if (D_U_00302D80_003E1688.unk_5C <= 0) break;
        t = text_get_alternate(D_U_00302D80_003E1688.unk_80 ? 0x1B3 : 0x1B2);
        id = D_U_00302D80_003E1688.unk_44 ? 0 : ASIA_OR(0x8DD, 0x8DE);
        mem_set_us(&s250, 0, 0x1C);
        s250.unk_02 = screen_height_us;
        s250.unk_04 = 0x4C;
        s250.unk_06 = 0x1B4;
        s250.unk_08 = 0x100;
        s250.unk_0A = 0x68;
        s250.unk_10 = 0x10;
        s250.unk_12 = 1;
        s210 = s250;
        str = id ? text_get_alternate(id) : 0;
        font_select(1);
        gui_draw_framed_message(&s210, 0x8066CCFF, t, 1, 1, -1, 0, str, 0, 0);
        break;
    }
    case 1: {
        s32 ok, id2, id3, a;
        char *text;
        char *t2;
        char *t3;
        if (game_mode_pending_frontbin_us != -2) break;
        ok = 1;
        if (D_U_00302D80_003E1688.unk_5C <= 0) break;
        id2 = 0;
        id3 = 0;
        text = D_U_001D9538;
        front_end_idle_reset();
        switch (save_card_step) {
        case 8:
            a = 0x1A3;
            id2 = 0x8E3;
            id3 = 0x8DF;
            text = text_get_alternate(a);
            break;
        case 14:
            if (save_card_is_load_us) {
                a = 0x195;
                id2 = 0x197;
                text = text_get_alternate(a);
                break;
            }
        case 15:
            a = 0x19F;
            id2 = 0x8E3;
            id3 = 0x8DF;
            text = text_get_alternate(a);
            break;
        case ASIA_OR(31, 33):
            a = 0x1A8;
            id2 = 0x8E3;
            id3 = 0x8DF;
            text = text_get_alternate(a);
            break;
        case 12: case 13:
            text = text_get_alternate(0x1AF);
            break;
        case 9: case 10:
            text = text_get_alternate(0x1AD);
            break;
        case 16: case 17:
            text = text_get_alternate(0x1AE);
            break;
        case 25:
#ifndef VERSION_ASIA
        case 29:
#endif
            text = text_get_alternate(0x1AB);
            break;
        case 23: case 30:
            text = text_get_alternate(0x1AC);
            break;
        case 19:
            id2 = ASIA_OR(0x8DD, 0x8DE);
            text = text_get_alternate(0x1B0);
            break;
        case 20:
            id2 = ASIA_OR(0x8DD, 0x8DE);
            text = text_get_alternate(0x1B2);
            break;
        case 3:
            if (overlay_message_flags & 0x400) {
                text = text_get_alternate(0x1B3);
            } else {
                text = text_get_alternate(0x194);
            }
            id2 = D_U_00302D80_003E1688.unk_44 ? 0 : ASIA_OR(0x8DD, 0x8DE);
            break;
        case 21:
            if (save_card_is_load_us) {
                id2 = 0x197;
                text = text_get_alternate(0x195);
                break;
            }
            if (front_end_active_us) {
                char *fmt = overlay_card_message_format_frontbin_us;
                text = text_get_alternate(0x198);
                id2 = ASIA_OR(0x8E3, 0x8E2);
                id3 = 0x8DF;
                libc_sprintf(buf, fmt, text, 1, 1, text_get_alternate(0x19A));
                text = buf;
                break;
            } else {
                char *fmt = overlay_card_message_format_frontbin_us;
                text = text_get_alternate(0x198);
                id2 = ASIA_OR(0x8E3, 0x8E2);
                libc_sprintf(buf, fmt, text, 1, 1, text_get_alternate(0x19A));
                text = buf;
                break;
            }
        case 24:
            if (overlay_message_flags & 0x400) {
                text = text_get_alternate(0x1B3);
            } else {
                text = text_get_alternate(0x1B2);
            }
            id2 = 0x8DD;
            break;
        case 22:
            id2 = ASIA_OR(0x8DD, 0x8DE);
            text = text_get_alternate(0x1B1);
            break;
        case 27: {
            char *fmt = overlay_card_message_format_frontbin_us;
            text = text_get_alternate(0x1A1);
            id2 = ASIA_OR(0x8E3, 0x8E2);
            id3 = 0x8DF;
            libc_sprintf(buf, fmt, text, 1, 1, text_get_alternate(0x11E8));
            text = buf;
            break;
        }
        case 26:
            id2 = ASIA_OR(0x8E3, 0x8E2);
            id3 = 0x8DF;
            text = text_get_alternate(0x1A5);
            break;
        case 4: case 5: case 6:
            if (front_end_active_us && !save_card_is_load_us) {
                id2 = ASIA_OR(0x8E3, 0x8E2);
                id3 = 0x8DF;
                text = text_get_alternate(0x19B);
                break;
            }
            if (D_U_001D5BDD) {
                id2 = ASIA_OR(0x8E3, 0x8E2);
                text = text_get_alternate(0x19B);
                break;
            }
            if (save_card_is_load_us) {
                id2 = 0x197;
                text = text_get_alternate(0x195);
                break;
            }
            id2 = 0x197;
            text = text_get_alternate(0x19D);
            break;
        case 7:
            id2 = 0x197;
            text = text_get_alternate(0x195);
            break;
        default:
            ok = 0;
            break;
        }
        if (!ok) break;
        mem_set_us(&s230, 0, 0x1C);
        s230.unk_02 = screen_height_us;
        s230.unk_04 = 0x4C;
        s230.unk_06 = 0x1B4;
        s230.unk_08 = 0x100;
        s230.unk_0A = 0x68;
        s230.unk_10 = 0x10;
        s230.unk_12 = 1;
        s210 = s230;
        t2 = id2 ? text_get_alternate(id2) : 0;
        t3 = id3 ? text_get_alternate(id3) : 0;
        font_select(1);
        gui_draw_framed_message(&s210, 0x8066CCFF, text, 1, 1, -1, 0, t2, t3, 1);
        break;
    }
    case 3: {
        f32 t;
        s32 c1, id, col;
        t = 1.0f - (f32)D_U_00302D80_003E1688.unk_44 / 30.0f;
        s210 = overlay_fade_box_layout_frontbin_us;
        draw_rounded_box(0x64, 0x12C, 0x60, 0x1A0, (s32)(t * 80.0f), 0x40404);
        c1 = colour_lerp(overlay_prompt_color_from_frontbin_us, overlay_prompt_color_to_frontbin_us, t);
        id = colour_lerp(0x20FFFF, 0x8020FFFF, t);
        switch (D_U_00302D80_003E1688.state2) {
        case 0:
        case 1:
            col = id;
            font_draw_centered(0xCA, 0x118, col, text_get_alternate(ASIA_OR(0x8E3, 0x8E2)), -1);
            font_draw_centered(0x135, 0x118, col, text_get_alternate(0x8DF), -1);
            id = 0x24C;
            break;
        case 2:
            col = id;
            font_draw_centered(0xCA, 0x118, col, text_get_alternate(ASIA_OR(0x8E3, 0x8E2)), -1);
            font_draw_centered(0x135, 0x118, col, text_get_alternate(0x8DF), -1);
            id = 0x24D;
            break;
        case 3:
            col = id;
            font_draw_centered(0x100, 0x118, col, text_get_alternate(ASIA_OR(0x8DD, 0x8DE)), -1);
            id = 0x24E;
            break;
        default:
            id = 0;
            break;
        }
        ps = &s210;
        if (id == 0) break;
        col = c1;
        c1 = (s32)text_get_alternate(id);
        text_box_draw_shadowed(ps, col, (void *)c1, -1, fx_tex0(1), default_text_font_frontbin_us);
        break;
    }
    case 9: {
        s32 v;
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_y_scale_frontbin_us * 100.0f + 0.5f + (gui_aspect_mode_frontbin_us == 1 ? z0 : z1)); }
        tmp = (s32)&s210;
        font_set_window_forward((OverlayBoxLayout *)tmp, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, BY_VERSION(0x10, 0x10, 0x15), 3);
        if ((a = progress_box_confirm_text_frontbin_us) == 0) a = text_get_alternate(ASIA_OR(0x8E3, 0x8E2));
        if ((b = progress_box_cancel_text_frontbin_us) == 0) b = text_get_alternate(0x8DF);
        if ((c = progress_box_message_frontbin_us) == 0) c = text_get_alternate(0x17C);
        font_select(1);
        gui_draw_framed_message((OverlayBoxLayout *)tmp, ASIA_OR(0x8066CCFF, 0x80F0F0F0), c, 1, 1, -1, 0, a, b, progress_box_icon_spacers_frontbin_us);
        break;
    }
    case 10: {
        s32 v;
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_y_scale_frontbin_us * 100.0f + 0.5f + (gui_aspect_mode_frontbin_us == 1 ? z0 : z1)); }
        ps = &s210;
        font_set_window_forward(ps, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, BY_VERSION(0x10, 0x10, 0x15), 3);
        if ((a = progress_box_confirm_text_frontbin_us) == 0) a = text_get_alternate(ASIA_OR(0x8E3, 0x8E2));
        if ((c = progress_box_message_frontbin_us) == 0) c = text_get_alternate(0x17C);
        font_select(1);
        gui_draw_framed_message(ps, ASIA_OR(0x8066CCFF, 0x80F0F0F0), c, 1, 1, -1, 0, a, 0, progress_box_icon_spacers_frontbin_us);
        break;
    }
    case 11: {
        s32 v;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_y_scale_frontbin_us * 100.0f + 0.5f + (gui_aspect_mode_frontbin_us == 1 ? z0 : z1)); }
        font_set_window_forward(&s210, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, BY_VERSION(0x10, 0x10, 0x15), 3);
        switch (D_U_00302D80_003E1688.state2) {
        case 0:
            break;
        case 1: {
            char *t1, *t2;
            t1 = text_get_alternate(ASIA_OR(0x8DD, 0x8DE));
            t2 = text_get_alternate(0x8C1);
            libc_sprintf(buf2, text_get_alternate(0x50A), 0xF);
            font_select(1);
            gui_draw_framed_message(&s210, 0x8066CCFF, buf2, 1, 1, -1, 0, t1, t2, 0);
            break;
        }
        case 2:
            break;
        case 3: {
            char *t1, *t2, *t3;
            char *fmt = overlay_countdown_format_frontbin_us;
            tmp = (s32)buf2;
            D_U_00302D80_003E1688.unk_60 = D_U_00302D80_003E1688.unk_5C / 60 + 1;
            t1 = text_get_alternate(0x511);
            t2 = text_get_alternate(0x512);
            t3 = text_get_alternate(0x513);
            libc_sprintf((char *)tmp, fmt, t1, t2, D_U_00302D80_003E1688.unk_60, t3);
            t1 = text_get_alternate(0x8E3);
            t2 = text_get_alternate(0x8DF);
            font_select(1);
            gui_draw_framed_message(&s210, 0x8066CCFF, (char *)tmp, 1, 1, -1, 0, t1, t2, 0);
            break;
        }
        }
        break;
    }
    case 6: case 7: case 8:
        break;
    }
    dma_close_draw_section();
}
#else

__asm__(".extern D_U_001D94DC, 4");
__asm__(".extern D_U_001D94E0, 4");
__asm__(".extern D_U_001D94E4, 4");
__asm__(".extern D_U_001D94E8, 1");
__asm__(".extern D_U_001D94FC, 4");
__asm__(".extern D_U_001D9500, 4");

extern OverlayDrawOverlayDialog D_U_00306D80_003E1688;
extern OverlayBoxLayout overlay_loading_box_layout_us;
extern OverlayBoxLayout overlay_fade_box_layout_us;
extern char D_U_001D9530[];
extern char D_U_001D9538[];
extern char overlay_card_message_format_us[];
extern char overlay_countdown_format_us[];
extern s32 frame_counter_total_us;
extern u16 screen_height_us;
extern s32 game_mode_pending_us;
extern s32 save_card_step;
extern u8 save_card_is_load_us;
extern u8 front_end_active_us;
extern u8 D_U_001D5BDD;
extern f32 gui_y_scale_us;
extern s32 gui_aspect_mode_us;
extern char *progress_box_confirm_text_us;
extern char *progress_box_cancel_text_us;
extern char *progress_box_message_us;
extern u8 progress_box_icon_spacers_us;
extern s32 overlay_prompt_color_from_us;
extern s32 overlay_prompt_color_to_us;
extern u8 default_text_font_us[];

extern void fill_screen_rgba(s32, s32, s32, s32);
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern char *text_get_alternate(s32);
extern s32 str_copy_n_us(void *, void *, s32);
extern s32 libc_strlen(void *);
extern void text_box_draw_boot_us(OverlayBoxLayout *, unsigned long, void *, s32, unsigned long, f32, f32);
extern void gui_draw_framed_message(OverlayBoxLayout *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite(s32, s32, s32, s32, s32, s32);
extern s32 hud_texture_tex0(s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, s32);
extern s32 mem_set_us(void *, s32, s32);
extern void font_select(s32);
extern void front_end_idle_reset(void);
extern void libc_sprintf();
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 font_draw_centered(s32, s32, s32, void *, s32);
extern long fx_tex0(s32);
extern void text_box_draw_shadowed(OverlayBoxLayout *, s32, void *, s32, long, void *);
extern void font_set_window_forward(OverlayBoxLayout *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void dma_close_draw_section(void);

/* Draws the game-mode overlay for the current overlay state: message boxes with their button
   prompts, the yes/no prompt, the percentage progress boxes and the video mode messages. Draws
   nothing while the blank-frame counter runs. */
void overlay_draw_boot_us(void) {
    char buf[0x200];
    OverlayBoxLayout s210;
    OverlayBoxLayout s230;
    OverlayBoxLayout s250;
    char buf2[0x100];
    s32 tmp;
    OverlayBoxLayout *ps;

    if (D_U_00306D80_003E1688.unk_7E == 0) {
        fill_screen_rgba(0, 0, 0, 0x30);
    }
    if (D_U_00306D80_003E1688.unk_7C != 0) {
        return;
    }
    begin_dma_section(0);
    packet_set_gs_register(0x42, 0x8000000044UL);
    packet_set_gs_register(0x47, 0x5360B);
    switch (D_U_00306D80_003E1688.state) {
    case 2: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 n, k, x, y;
        f32 w;
        char *str;
        f32 a, fx;
        s32 r;
        s210 = overlay_loading_box_layout_us;
        str_copy_n_us(s, text_get_alternate(0xB75), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        s210.unk_12 |= 4;
        text_box_draw_boot_us(&s210, 0x80000000UL, s, -1, 0x80000000UL, 1.0f, 1.0f);
        s210.unk_12 ^= 4;
        tmp = s210.unk_0E;
        n = libc_strlen(s);
        for (k = 4; k >= 0; k--) s[n + k] = 1;
        s[n + 5] = 0;
        if (D_U_00306D80_003E1688.unk_5C >= 0x79) {
            str = text_get_alternate(0x8DE);
        } else {
            str = D_U_001D9530;
        }
        w = 272.0f;
        gui_draw_framed_message(&s210, 0x8066CCFF, s, 1, 1, -1, 1, str, 0, 0);
        x = s210.unk_00 + tmp;
        packet_set_gs_register(0x47, 0x3004B);
        y = x + 8;
        hud_draw_sprite(hud_get_texture(0x755D, 0), 0xE0, y, 0x40, 0x40, 0x80);
        a = (f32)(frame_counter_total_us % 0x37) * -DEG_TO_RAD(360.0f) / 55.0f;
        fx = (x + 0x28) << 4;
        r = hud_texture_tex0(hud_get_texture(0x755D, 1));
        draw_rotated_quad(4096.0f, fx, w, w, a, 0x40, 0x40, r);
        break;
    }
    case 4: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 id;
        char *str;
        if (D_U_00306D80_003E1688.unk_5C <= 0) break;
        str_copy_n_us(s, text_get_alternate(0x194), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        id = D_U_00306D80_003E1688.unk_44 ? 0 : 0x8DE;
        mem_set_us(&s230, 0, 0x1C);
        s230.unk_02 = screen_height_us;
        s230.unk_04 = 0x4C;
        s230.unk_06 = 0x1B4;
        s230.unk_08 = 0x100;
        s230.unk_0A = 0x68;
        s230.unk_10 = 0x10;
        s230.unk_12 = 1;
        s210 = s230;
        str = id ? text_get_alternate(id) : 0;
        font_select(1);
        gui_draw_framed_message(&s210, 0x8066CCFF, p, 1, 1, -1, 0, str, 0, 0);
        break;
    }
    case 5: {
        char *t;
        s32 id;
        char *str;
        if (D_U_00306D80_003E1688.unk_5C <= 0) break;
        t = text_get_alternate(D_U_00306D80_003E1688.unk_80 ? 0x1B3 : 0x1B2);
        id = D_U_00306D80_003E1688.unk_44 ? 0 : 0x8DE;
        mem_set_us(&s250, 0, 0x1C);
        s250.unk_02 = screen_height_us;
        s250.unk_04 = 0x4C;
        s250.unk_06 = 0x1B4;
        s250.unk_08 = 0x100;
        s250.unk_0A = 0x68;
        s250.unk_10 = 0x10;
        s250.unk_12 = 1;
        s210 = s250;
        str = id ? text_get_alternate(id) : 0;
        font_select(1);
        gui_draw_framed_message(&s210, 0x8066CCFF, t, 1, 1, -1, 0, str, 0, 0);
        break;
    }
    case 1: {
        s32 ok, id2, id3, a;
        char *text;
        char *t2;
        char *t3;
        if (game_mode_pending_us != -2) break;
        ok = 1;
        if (D_U_00306D80_003E1688.unk_5C <= 0) break;
        id2 = 0;
        id3 = 0;
        text = D_U_001D9538;
        front_end_idle_reset();
        switch (save_card_step) {
        case 8:
            a = 0x1A3;
            id2 = 0x8E3;
            id3 = 0x8DF;
            text = text_get_alternate(a);
            break;
        case 14:
            if (save_card_is_load_us) {
                a = 0x195;
                id2 = 0x197;
                text = text_get_alternate(a);
                break;
            }
        case 15:
            a = 0x19F;
            id2 = 0x8E3;
            id3 = 0x8DF;
            text = text_get_alternate(a);
            break;
        case 33:
            a = 0x1A8;
            id2 = 0x8E3;
            id3 = 0x8DF;
            text = text_get_alternate(a);
            break;
        case 12: case 13: case 31: case 32:
            text = text_get_alternate(0x1AF);
            break;
        case 9: case 10:
            text = text_get_alternate(0x1AD);
            break;
        case 16: case 17:
            text = text_get_alternate(0x1AE);
            break;
        case 25:
#ifndef VERSION_ASIA
        case 29:
#endif
            text = text_get_alternate(0x1AB);
            break;
        case 23: case 30:
            text = text_get_alternate(0x1AC);
            break;
        case 19:
            id2 = 0x8DE;
            text = text_get_alternate(0x1B0);
            break;
        case 20:
            id2 = 0x8DE;
            text = text_get_alternate(0x1B2);
            break;
        case 3:
            text = text_get_alternate(0x194);
            id2 = D_U_00306D80_003E1688.unk_44 ? 0 : 0x8DE;
            break;
        case 21:
            if (save_card_is_load_us) {
                id2 = 0x197;
                text = text_get_alternate(0x195);
                break;
            }
            if (front_end_active_us) {
                char *fmt = overlay_card_message_format_us;
                text = text_get_alternate(0x198);
                id2 = 0x8E2;
                id3 = 0x8DF;
                libc_sprintf(buf, fmt, text, 1, 1, text_get_alternate(0x19A));
                text = buf;
                break;
            } else {
                char *fmt = overlay_card_message_format_us;
                text = text_get_alternate(0x198);
                id2 = 0x8E2;
                libc_sprintf(buf, fmt, text, 1, 1, text_get_alternate(0x19A));
                text = buf;
                break;
            }
        case 24:
            id2 = 0x8DE;
            text = text_get_alternate(0x1B3);
            break;
        case 22:
            id2 = 0x8DE;
            text = text_get_alternate(0x1B1);
            break;
        case 27: {
            char *fmt = overlay_card_message_format_us;
            text = text_get_alternate(0x1A1);
            id2 = 0x8E2;
            id3 = 0x8DF;
            libc_sprintf(buf, fmt, text, 1, 1, text_get_alternate(0x11E8));
            text = buf;
            break;
        }
        case 26:
            id2 = 0x8E2;
            id3 = 0x8DF;
            text = text_get_alternate(0x1A5);
            break;
        case 4: case 5: case 6:
            if (front_end_active_us && !save_card_is_load_us) {
                id2 = 0x8E2;
                id3 = 0x8DF;
                text = text_get_alternate(0x19B);
                break;
            }
            if (D_U_001D5BDD) {
                id2 = 0x8E2;
                text = text_get_alternate(0x19B);
                break;
            }
            if (save_card_is_load_us) {
                id2 = 0x197;
                text = text_get_alternate(0x195);
                break;
            }
            id2 = 0x197;
            text = text_get_alternate(0x19D);
            break;
        case 7:
            id2 = 0x197;
            text = text_get_alternate(0x195);
            break;
        default:
            ok = 0;
            break;
        }
        if (!ok) break;
        mem_set_us(&s230, 0, 0x1C);
        s230.unk_02 = screen_height_us;
        s230.unk_04 = 0x4C;
        s230.unk_06 = 0x1B4;
        s230.unk_08 = 0x100;
        s230.unk_0A = 0x68;
        s230.unk_10 = 0x10;
        s230.unk_12 = 1;
        s210 = s230;
        t2 = id2 ? text_get_alternate(id2) : 0;
        t3 = id3 ? text_get_alternate(id3) : 0;
        font_select(1);
        gui_draw_framed_message(&s210, 0x8066CCFF, text, 1, 1, -1, 0, t2, t3, 1);
        break;
    }
    case 3: {
        f32 t;
        s32 c1, id, col;
        t = 1.0f - (f32)D_U_00306D80_003E1688.unk_44 / 30.0f;
        s210 = overlay_fade_box_layout_us;
        draw_rounded_box(0x64, 0x12C, 0x60, 0x1A0, (s32)(t * 80.0f), 0x40404);
        c1 = colour_lerp(overlay_prompt_color_from_us, overlay_prompt_color_to_us, t);
        id = colour_lerp(0x20FFFF, 0x8020FFFF, t);
        switch (D_U_00306D80_003E1688.state2) {
        case 0:
        case 1:
            col = id;
            font_draw_centered(0xCA, 0x118, col, text_get_alternate(0x8E2), -1);
            font_draw_centered(0x135, 0x118, col, text_get_alternate(0x8DF), -1);
            id = 0x24C;
            break;
        case 2:
            col = id;
            font_draw_centered(0xCA, 0x118, col, text_get_alternate(0x8E2), -1);
            font_draw_centered(0x135, 0x118, col, text_get_alternate(0x8DF), -1);
            id = 0x24D;
            break;
        case 3:
            col = id;
            font_draw_centered(0x100, 0x118, col, text_get_alternate(0x8DE), -1);
            id = 0x24E;
            break;
        default:
            id = 0;
            break;
        }
        ps = &s210;
        if (id == 0) break;
        col = c1;
        c1 = (s32)text_get_alternate(id);
        text_box_draw_shadowed(ps, col, (void *)c1, -1, fx_tex0(1), default_text_font_us);
        break;
    }
    case 9: {
        s32 v;
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_y_scale_us * 100.0f + 0.5f + (gui_aspect_mode_us == 1 ? z0 : z1)); }
        tmp = (s32)&s210;
        font_set_window_forward((OverlayBoxLayout *)tmp, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, BY_VERSION(0x10, 0x10, 0x15), 3);
        if ((a = progress_box_confirm_text_us) == 0) a = text_get_alternate(0x8E2);
        if ((b = progress_box_cancel_text_us) == 0) b = text_get_alternate(0x8DF);
        if ((c = progress_box_message_us) == 0) c = text_get_alternate(0x17C);
        font_select(1);
        gui_draw_framed_message((OverlayBoxLayout *)tmp, 0x80F0F0F0, c, 1, 1, -1, 0, a, b, progress_box_icon_spacers_us);
        break;
    }
    case 10: {
        s32 v;
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_y_scale_us * 100.0f + 0.5f + (gui_aspect_mode_us == 1 ? z0 : z1)); }
        ps = &s210;
        font_set_window_forward(ps, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, BY_VERSION(0x10, 0x10, 0x15), 3);
        if ((a = progress_box_confirm_text_us) == 0) a = text_get_alternate(0x8E2);
        if ((c = progress_box_message_us) == 0) c = text_get_alternate(0x17C);
        font_select(1);
        gui_draw_framed_message(ps, 0x80F0F0F0, c, 1, 1, -1, 0, a, 0, progress_box_icon_spacers_us);
        break;
    }
    case 11: {
        s32 v;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_y_scale_us * 100.0f + 0.5f + (gui_aspect_mode_us == 1 ? z0 : z1)); }
        font_set_window_forward(&s210, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, BY_VERSION(0x10, 0x10, 0x15), 3);
        switch (D_U_00306D80_003E1688.state2) {
        case 0:
            break;
        case 1: {
            char *t1, *t2;
            t1 = text_get_alternate(0x8DE);
            t2 = text_get_alternate(0x8C1);
            libc_sprintf(buf2, text_get_alternate(0x50A), 0xF);
            font_select(1);
            gui_draw_framed_message(&s210, 0x8066CCFF, buf2, 1, 1, -1, 0, t1, t2, 0);
            break;
        }
        case 2:
            break;
        case 3: {
            char *t1, *t2, *t3;
            char *fmt = overlay_countdown_format_us;
            tmp = (s32)buf2;
            D_U_00306D80_003E1688.unk_60 = D_U_00306D80_003E1688.unk_5C / 60 + 1;
            t1 = text_get_alternate(0x511);
            t2 = text_get_alternate(0x512);
            t3 = text_get_alternate(0x513);
            libc_sprintf((char *)tmp, fmt, t1, t2, D_U_00306D80_003E1688.unk_60, t3);
            t1 = text_get_alternate(0x8E3);
            t2 = text_get_alternate(0x8DF);
            font_select(1);
            gui_draw_framed_message(&s210, 0x8066CCFF, (char *)tmp, 1, 1, -1, 0, t1, t2, 0);
            break;
        }
        }
        break;
    }
    case 6: case 7: case 8:
        break;
    }
    dma_close_draw_section();
}
#endif
/* localdecomp:end func_U_003E1688 */
