#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/render/overlay_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void quick_select_pause_start_countdown_front(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003E17D0 */
typedef struct {
    s16 f0;
    u16 f2;
    s16 f4, f6, f8, fA, fC, fE;
    s16 f10;
    u16 f12;
    s16 f14, f16, f18, f1A;
} OverlayBoxLayout;
typedef struct {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
    u8 pad48[0x58 - 0x48];
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[0x7C - 0x64];
    s16 f7C, f7E;
    s32 f80;
    u8 pad84[0x98 - 0x84];
} S_3DBEC8;

__asm__(".extern D_001D949C, 4");
__asm__(".extern D_001D94A0, 4");
__asm__(".extern D_001D94A4, 4");
__asm__(".extern D_001D94A8, 1");
__asm__(".extern D_001D94BC, 4");
__asm__(".extern D_001D94C0, 4");

extern S_3DBEC8 overlay_dialog_003E17D0;
extern OverlayBoxLayout overlay_loading_box_layout;
extern OverlayBoxLayout overlay_fade_box_layout;
extern char D_001D94F0[];
extern char D_001D94F8[];
extern char overlay_card_message_format[];
extern char overlay_countdown_format[];
extern s32 frame_counter_total;
extern u16 screen_height;
extern s32 game_mode_pending;
extern s32 save_card_step;
extern u8 save_card_is_load;
extern u8 front_end_active;
extern u8 D_001D5BDD;
extern f32 gui_y_scale;
extern s32 gui_aspect_mode;
extern char *progress_box_confirm_text;
extern char *progress_box_cancel_text;
extern char *progress_box_message;
extern u8 progress_box_icon_spacers;
extern s32 overlay_prompt_color_from;
extern s32 overlay_prompt_color_to;
extern u8 default_text_font[];

extern void fill_screen_rgba(s32, s32, s32, s32);
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern char *text_get_alternate(s32);
extern s32 func_11BB58(void *, void *, s32);
extern s32 libc_strlen(void *);
extern void text_box_draw(OverlayBoxLayout *, unsigned long, void *, s32, unsigned long, f32, f32);
extern void gui_draw_framed_message(OverlayBoxLayout *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite(s32, s32, s32, s32, s32, s32);
extern unsigned long hud_texture_tex0(s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern s32 func_0011A264(void *, s32, s32);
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

/* Draws the current overlay over the screen according to its state: message and confirmation
   boxes chosen by `save_card_step`, prompts, and boxes with a percentage from `gui_y_scale`. */
void overlay_draw(void) {
    char message[0x200];
    OverlayBoxLayout box;
    OverlayBoxLayout box_template;
    OverlayBoxLayout box_template_2;
    char message_2[0x100];
    s32 scratch;
    OverlayBoxLayout *ps;

    if (overlay_dialog_003E17D0.f7E == 0) {
        fill_screen_rgba(0, 0, 0, 0x30);
    }
    if (overlay_dialog_003E17D0.f7C != 0) {
        return;
    }
    begin_dma_section(0);
    packet_set_gs_register(0x42, 0x8000000044UL);
    packet_set_gs_register(0x47, 0x5360B);
    switch (overlay_dialog_003E17D0.f40) {
    case 2: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 n, k, x, y;
        f32 w;
        char *str;
        f32 a, fx;
        unsigned long r;
        box = overlay_loading_box_layout;
        func_11BB58(s, text_get_alternate(0xB75), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        box.f12 |= 4;
        text_box_draw(&box, 0x80000000UL, s, -1, 0x80000000UL, 1.0f, 1.0f);
        box.f12 ^= 4;
        scratch = box.fE;
        n = libc_strlen(s);
        for (k = 4; k >= 0; k--) s[n + k] = 1;
        s[n + 5] = 0;
        if (overlay_dialog_003E17D0.f5C >= 0x65) {
            str = text_get_alternate(0x8DE);
        } else {
            str = D_001D94F0;
        }
        w = 272.0f;
        gui_draw_framed_message(&box, 0x8066CCFF, s, 1, 1, -1, 1, str, 0, 0);
        x = box.f0 + scratch;
        packet_set_gs_register(0x47, 0x3004B);
        y = x + 8;
        hud_draw_sprite(hud_get_texture(0x755D, 0), 0xE0, y, 0x40, 0x40, 0x80);
        a = (f32)(frame_counter_total % 0x37) * -6.2831855f / 55.0f;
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
        if (overlay_dialog_003E17D0.f5C <= 0) break;
        func_11BB58(s, text_get_alternate(0x194), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        id = overlay_dialog_003E17D0.f44 ? 0 : 0x8DE;
        func_0011A264(&box_template, 0, 0x1C);
        box_template.f2 = screen_height;
        box_template.f4 = 0x4C;
        box_template.f6 = 0x1B4;
        box_template.f8 = 0x100;
        box_template.fA = 0x68;
        box_template.f10 = 0x10;
        box_template.f12 = 1;
        box = box_template;
        str = id ? text_get_alternate(id) : 0;
        font_select(1);
        gui_draw_framed_message(&box, 0x8066CCFF, p, 1, 1, -1, 0, str, 0, 0);
        break;
    }
    case 5: {
        char *t;
        s32 id;
        char *str;
        if (overlay_dialog_003E17D0.f5C <= 0) break;
        t = text_get_alternate(overlay_dialog_003E17D0.f80 ? 0x1B3 : 0x1B2);
        id = overlay_dialog_003E17D0.f44 ? 0 : 0x8DE;
        func_0011A264(&box_template_2, 0, 0x1C);
        box_template_2.f2 = screen_height;
        box_template_2.f4 = 0x4C;
        box_template_2.f6 = 0x1B4;
        box_template_2.f8 = 0x100;
        box_template_2.fA = 0x68;
        box_template_2.f10 = 0x10;
        box_template_2.f12 = 1;
        box = box_template_2;
        str = id ? text_get_alternate(id) : 0;
        font_select(1);
        gui_draw_framed_message(&box, 0x8066CCFF, t, 1, 1, -1, 0, str, 0, 0);
        break;
    }
    case 1: {
        s32 ok, id2, id3, a;
        char *text;
        char *t2;
        char *t3;
        if (game_mode_pending != -2) break;
        ok = 1;
        if (overlay_dialog_003E17D0.f5C <= 0) break;
        id2 = 0;
        id3 = 0;
        text = D_001D94F8;
        front_end_idle_reset();
        switch (save_card_step) {
        case 8:
            a = 0x1A3;
            id2 = 0x8E3;
            id3 = 0x8DF;
            text = text_get_alternate(a);
            break;
        case 14:
            if (save_card_is_load) {
                a = 0x196;
                id2 = 0x197;
                text = text_get_alternate(a);
                break;
            }
        case 15:
            a = 0x1A0;
            id2 = 0x8E3;
            id3 = 0x8DF;
            text = text_get_alternate(a);
            break;
        case 33:
            a = 0x1A9;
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
        case 25: case 29:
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
            id2 = overlay_dialog_003E17D0.f44 ? 0 : 0x8DE;
            break;
        case 21:
            if (save_card_is_load) {
                id2 = 0x197;
                text = text_get_alternate(0x196);
                break;
            }
            if (front_end_active) {
                char *fmt = overlay_card_message_format;
                text = text_get_alternate(0x199);
                id2 = 0x8E2;
                id3 = 0x8DF;
                libc_sprintf(message, fmt, text, 1, 1, text_get_alternate(0x19A));
                text = message;
                break;
            } else {
                char *fmt = overlay_card_message_format;
                text = text_get_alternate(0x199);
                id2 = 0x8E2;
                libc_sprintf(message, fmt, text, 1, 1, text_get_alternate(0x19A));
                text = message;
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
            char *fmt = overlay_card_message_format;
            text = text_get_alternate(0x1A2);
            id2 = 0x8E2;
            id3 = 0x8DF;
            libc_sprintf(message, fmt, text, 1, 1, text_get_alternate(0x11E8));
            text = message;
            break;
        }
        case 26:
            id2 = 0x8E2;
            id3 = 0x8DF;
            text = text_get_alternate(0x1A5);
            break;
        case 4: case 5: case 6:
            if (front_end_active && !save_card_is_load) {
                id2 = 0x8E2;
                id3 = 0x8DF;
                text = text_get_alternate(0x19C);
                break;
            }
            if (D_001D5BDD) {
                id2 = 0x8E2;
                text = text_get_alternate(0x19C);
                break;
            }
            if (save_card_is_load) {
                id2 = 0x197;
                text = text_get_alternate(0x196);
                break;
            }
            id2 = 0x197;
            text = text_get_alternate(0x19E);
            break;
        case 7:
            id2 = 0x197;
            text = text_get_alternate(0x196);
            break;
        default:
            ok = 0;
            break;
        }
        if (!ok) break;
        func_0011A264(&box_template, 0, 0x1C);
        box_template.f2 = screen_height;
        box_template.f4 = 0x4C;
        box_template.f6 = 0x1B4;
        box_template.f8 = 0x100;
        box_template.fA = 0x68;
        box_template.f10 = 0x10;
        box_template.f12 = 1;
        box = box_template;
        t2 = id2 ? text_get_alternate(id2) : 0;
        t3 = id3 ? text_get_alternate(id3) : 0;
        font_select(1);
        gui_draw_framed_message(&box, 0x8066CCFF, text, 1, 1, -1, 0, t2, t3, 1);
        break;
    }
    case 3: {
        f32 t;
        s32 c1, id, col;
        t = 1.0f - (f32)overlay_dialog_003E17D0.f44 / 25.0f;
        box = overlay_fade_box_layout;
        draw_rounded_box(0x64, 0x12C, 0x60, 0x1A0, (s32)(t * 80.0f), 0x40404);
        c1 = colour_lerp(overlay_prompt_color_from, overlay_prompt_color_to, t);
        id = colour_lerp(0x20FFFF, 0x8020FFFF, t);
        switch (overlay_dialog_003E17D0.f58) {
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
        ps = &box;
        if (id == 0) break;
        col = c1;
        c1 = (s32)text_get_alternate(id);
        text_box_draw_shadowed(ps, col, (void *)c1, -1, fx_tex0(1), default_text_font);
        break;
    }
    case 9: {
        s32 v;
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_y_scale * 100.0f + 0.5f + (gui_aspect_mode == 1 ? z0 : z1)); }
        scratch = (s32)&box;
        font_set_window_forward((OverlayBoxLayout *)scratch, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = progress_box_confirm_text) == 0) a = text_get_alternate(0x8E2);
        if ((b = progress_box_cancel_text) == 0) b = text_get_alternate(0x8DF);
        if ((c = progress_box_message) == 0) c = text_get_alternate(0x17C);
        font_select(1);
        gui_draw_framed_message((OverlayBoxLayout *)scratch, 0x80F0F0F0, c, 1, 1, -1, 0, a, b, progress_box_icon_spacers);
        break;
    }
    case 10: {
        s32 v;
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_y_scale * 100.0f + 0.5f + (gui_aspect_mode == 1 ? z0 : z1)); }
        ps = &box;
        font_set_window_forward(ps, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = progress_box_confirm_text) == 0) a = text_get_alternate(0x8E2);
        if ((c = progress_box_message) == 0) c = text_get_alternate(0x17C);
        font_select(1);
        gui_draw_framed_message(ps, 0x80F0F0F0, c, 1, 1, -1, 0, a, 0, progress_box_icon_spacers);
        break;
    }
    case 11: {
        s32 v;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_y_scale * 100.0f + 0.5f + (gui_aspect_mode == 1 ? z0 : z1)); }
        font_set_window_forward(&box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        switch (overlay_dialog_003E17D0.f58) {
        case 0:
            break;
        case 1: {
            char *t1, *t2;
            t1 = text_get_alternate(0x8DE);
            t2 = text_get_alternate(0x8C1);
            libc_sprintf(message_2, text_get_alternate(0x50A), 0xF);
            font_select(1);
            gui_draw_framed_message(&box, 0x8066CCFF, message_2, 1, 1, -1, 0, t1, t2, 0);
            break;
        }
        case 2:
            break;
        case 3: {
            char *t1, *t2, *t3;
            char *fmt = overlay_countdown_format;
            scratch = (s32)message_2;
            overlay_dialog_003E17D0.f60 = overlay_dialog_003E17D0.f5C / 50 + 1;
            t1 = text_get_alternate(0x511);
            t2 = text_get_alternate(0x512);
            t3 = text_get_alternate(0x513);
            libc_sprintf((char *)scratch, fmt, t1, t2, overlay_dialog_003E17D0.f60, t3);
            t1 = text_get_alternate(0x8E3);
            t2 = text_get_alternate(0x8DF);
            font_select(1);
            gui_draw_framed_message(&box, 0x8066CCFF, (char *)scratch, 1, 1, -1, 0, t1, t2, 0);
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
/* localdecomp:end func_003E17D0 */

/* localdecomp:start func_003E2610 */
#include "vu0.h"
/* `overlay_update` (frontbin): modal / dialog state machine. Prep draft: shape from rac2's func_00286738,
 * switch tables read from retail (jtbl_0031CB30/CB60/CBF0/CC10). */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E2258;
typedef struct {
    V4_003E2258 v0;
    V4_003E2258 v10;
    V4_003E2258 v20;
    V4_003E2258 v30;
    s32 f40;
    s32 f44;
    s32 f48, f4C, f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    f32 f6C;
    f32 f70;
    s32 f74, f78;
    s16 f7C, f7E;
    s32 f80;
    s16 f84, f86;
    s32 f88, f8C, f90, f94;
} OverlayDialog;
typedef struct {
    u8 pad0[0x100];
    s32 f100;
    u8 pad104[0x148 - 0x104];
    f32 f148;
    f32 f14C;
    u8 pad150[0x1A4 - 0x150];
    s32 f1A4;
    u8 pad1A8[0x1C0 - 0x1A8];
    s32 f1C0;
    s32 f1C4;
} OverlayPad;
typedef struct { u8 pad[0x64]; void (*f64)(void *); u8 pad68[0xAA - 0x68]; s16 fAA; u8 padAC[0x100 - 0xAC]; } OverlayMoby;
typedef struct { u8 pad[8]; s32 f8; s32 fC; s32 f10; } OverlayCardState;

/* globals the retail reaches with lui (or $gp in a delay slot) */
__asm__(".extern D_001D52FC_003E2258, 16");
__asm__(".extern D_001D4CE8_003E2258, 16");
__asm__(".extern D_001D4CEC_003E2258, 16");
__asm__(".extern D_001D545C_003E2258, 16");
__asm__(".extern D_001D5520_003E2258, 16");
__asm__(".extern D_001D5B90_003E2258, 16");
__asm__(".extern D_001D5BDC_003E2258, 16");
__asm__(".extern D_001D5BDD_003E2258, 16");
__asm__(".extern D_001D9FA0_003E2258, 16");
__asm__(".extern D_001DA1E8_003E2258, 16");
__asm__(".extern D_001D9D50_003E2258, 16");
__asm__(".extern D_001D9D54_003E2258, 16");
__asm__(".extern D_001D9E10_003E2258, 16");
__asm__(".extern D_001DA4A0_003E2258, 16");

extern OverlayPad *hero_pad;
extern s32 save_card_step_003E2258;
extern s32 save_screen_flags;
extern s32 level_current;
extern s32 video_wide_buffer;
extern s32 game_mode_pending_003E2258;
extern u8 front_end_active_003E2258;
extern u8 D_001D5BDD_003E2258;
extern u8 save_card_is_load_003E2258;
extern u8 D_001DA1E8_003E2258;
extern s32 visibility_fallback_mode;
extern s32 occlusion_update_mode;
extern f32 overlay_camera_focus_003E2258;
extern OverlayMoby *moby_dynamic_start;

/* $gp in retail */
__asm__(".extern D_001D9490, 4");
__asm__(".extern D_001D9494, 4");
__asm__(".extern D_001D9498, 4");
__asm__(".extern D_001D94B0, 4");
__asm__(".extern D_001D94C4, 4");
__asm__(".extern D_001D94C8, 4");
__asm__(".extern D_001DA49C_003E2258, 4");
extern s32 quick_select_frames_left;
extern s32 quick_select_min_frames;
extern s32 D_001D9498;
extern s32 quick_select_close_delay;
extern s32 D_001D94C4;
extern f32 D_001D94C8;
extern OverlayMoby *moby_table_start;

extern OverlayDialog overlay_dialog;
extern OverlayCardState memory_card_state;
extern u16 help_slots[];
extern s32 level_1_requested[];
extern u8 hero_body_kind[];
typedef struct { V4_003E2258 position; V4_003E2258 angles; f32 matrix[16]; } OverlayCamera;
extern OverlayCamera camera_eye_position_003E2258;


extern s32 front_sound_update(void);
extern s32 game_mode_push(s32, s32, s32, s32, s32);
extern void screen_change_set_delay(s32);
extern void game_mode_pop(s32, s32);
extern void level_sound_play(s32, s32, s32);
extern void challenge_mode_reset(s32);
extern void request_level_1(void);
extern void fade_to_black(s32);
extern s32 func_003BBA30(void);
extern void save_card_answer_yes(void);
extern void save_card_answer_no(void);
extern void save_card_clear_requests(void);
extern void game_reset_to_new(void);
extern f32 vec_length(void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_clamp_length(void *, f32);
extern void vec_scale(void *, void *, f32);
extern void camera_roll_by_input(f32 *);
extern void camera_turn_toward_focus(f32 *, s32);
extern void camera_orbit_offset(f32 *);
extern void video_mode_apply(void);
extern void vec3_cross(void *, void *, void *); /* stand-in for the inline vsub.xyz / vadd.xyz */
extern void matrix_transpose_rotation(void *, void *);
extern void matrix_to_angles(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void matrix_from_angles_xyz(void *, void *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void front_mat3_from_quat(void *, void *);
extern s32 func_00381C68(void);
extern void screen_dim_request(void);
extern s32 front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void gui_update(void);
extern void quick_select_request_reset_front(void);
extern void func_00398060(void);
extern void camera_manager_update(void);
extern void quick_select_camera_orbit(void);
extern void quick_select_ring_init(void);
extern void quick_select_ring_update(void);
extern void quick_select_ring_draw(void);
extern void clank_ring_init(void);
extern void clank_ring_update(void);
extern void clank_ring_draw(void);
extern void hud_health_show(s32);
extern void hud_bolts_show(s32);
extern void overlay_answer_clear(void);

/* Per-frame update of the overlay state machine: counts down its timers and, by state, handles
   button presses on dialogs, moves the camera for the look-around state, runs the quick-select
   pause and the display mode confirmation. */
void overlay_update(void) {
    f32 offset[4] __attribute__((aligned(16)));
    f32 goal[4] __attribute__((aligned(16)));
    f32 rotation[16];
    f32 distance;
    OverlayDialog *dialog, *dialog_2;

    front_sound_update();
    visibility_fallback_mode = overlay_dialog.f94;
    if (overlay_dialog.f44)
        --overlay_dialog.f44;
    if (overlay_dialog.f7C)
        --overlay_dialog.f7C;
    switch (overlay_dialog.f40) {
    case 2:
        ++overlay_dialog.f5C;
        if (overlay_dialog.f5C > 0x4B && overlay_dialog.f60)
            --overlay_dialog.f60;
        if (save_card_step_003E2258 == 3) {
            game_mode_push(4, 2, 1, 0, 0);
            break;
        }
        if (overlay_dialog.f5C >= 0x65 && (hero_pad->f1A4 & 0x40)) {
            if (!help_slots[0x120 / 2])
                help_slots[0x120 / 2] = 1;
            level_sound_play(4, 0, 0);
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 5:
        ++overlay_dialog.f5C;
        if (overlay_dialog.f5C > 0x19 && overlay_dialog.f60)
            --overlay_dialog.f60;
        if (!overlay_dialog.f60 && (hero_pad->f1A4 & 0x40)) {
            save_screen_flags &= ~0x40;
            level_1_requested[0] = 0;
            challenge_mode_reset(-1);
            request_level_1();
            break;
        }
        break;
    case 4:
        ++overlay_dialog.f5C;
        if (overlay_dialog.f5C > 0x19 && overlay_dialog.f60)
            --overlay_dialog.f60;
        if (!overlay_dialog.f60 && (hero_pad->f1A4 & 0x40)) {
            level_1_requested[0] = 0;
            challenge_mode_reset(-1);
            request_level_1();
            break;
        }
        break;
    case 3:
        switch (overlay_dialog.f58) {
        case 0:
            if (!overlay_dialog.f44)
                overlay_dialog.f58 = 1;
            break;
        case 1:
            if (hero_pad->f1A4 & 0x10) {
                game_mode_pop(0, 0);
                break;
            }
            if (hero_pad->f1A4 & 0x40) {
                fade_to_black(4);
                D_001DA1E8_003E2258 = 0;
                overlay_dialog.f58 = 2;
                overlay_dialog.f5C = 0x1F4;
            }
            break;
        case 2:
            if (!overlay_dialog.f5C || --overlay_dialog.f5C == 0) {
                D_001DA1E8_003E2258 = 1;
                overlay_dialog.f58 = 3;
                break;
            }
            if (hero_pad->f1A4 & 0x10) {
                fade_to_black(4);
                D_001DA1E8_003E2258 = 1;
                game_mode_pop(0, 0);
                break;
            } else if (hero_pad->f1A4 & 0x40) {
                D_001DA1E8_003E2258 = 0;
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 3:
            if (!(hero_pad->f1A4 & 0x40))
                break;
        default:
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 1:
        if (game_mode_pending_003E2258 != -2)
            break;
        ++overlay_dialog.f5C;
        if (overlay_dialog.f5C > 0x19 && overlay_dialog.f60)
            --overlay_dialog.f60;
        switch (save_card_step_003E2258) {
        case 3:
            if (overlay_dialog.f60 || !(hero_pad->f1A4 & 0x40))
                break;
            save_screen_flags &= ~1;
            overlay_dialog.f84 = 2;
            if (D_001D5BDD_003E2258) {
                screen_change_set_delay(5);
                game_mode_push(3, 2, 7, 0, 0);
                break;
            }
            game_mode_pop(0, 0);
            break;
        case 8:
            if (!overlay_dialog.f60 && (hero_pad->f1A4 & 0x20)) {
                save_screen_flags |= 8;
                overlay_dialog.f84 = 2;
                break;
            }
            if (overlay_dialog.f44 || !(hero_pad->f1A4 & 0x10))
                break;
            if (D_001D5BDD_003E2258) {
                overlay_dialog.f84 = 2;
                request_level_1();
                break;
            }
            save_screen_flags |= 0x20;
            if (!func_003BBA30())
                save_screen_flags &= ~2;
            save_screen_flags &= ~4;
            overlay_dialog.f84 = 1;
            if (!front_end_active_003E2258) {
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 15:
            if (!overlay_dialog.f60 && (hero_pad->f1A4 & 0x20)) {
                save_card_answer_yes();
                overlay_dialog.f84 = 2;
                break;
            }
            if (overlay_dialog.f44 || !(hero_pad->f1A4 & 0x10))
                break;
            if (D_001D5BDD_003E2258) {
                overlay_dialog.f84 = 2;
                request_level_1();
                break;
            }
            save_screen_flags |= 0x20;
            save_screen_flags &= ~2;
            save_screen_flags &= ~4;
            overlay_dialog.f84 = 1;
            if (!front_end_active_003E2258) {
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 33:
            if (hero_pad->f1A4 & 0x20) {
                save_card_answer_yes();
                break;
            }
            if (hero_pad->f1A4 & 0x10) {
                save_card_answer_no();
                save_card_clear_requests();
            }
            break;
        case 22:
            if (overlay_dialog.f60 || !(hero_pad->f1A4 & 0x40))
                break;
            save_screen_flags &= ~0x40;
            save_screen_flags &= ~0x400;
            save_screen_flags &= ~2;
            save_screen_flags &= ~4;
            overlay_dialog.f84 = 2;
            if (front_end_active_003E2258) {
                game_mode_pop(0, 0);
            } else {
                game_mode_pop(0, 0);
            }
            break;
        case 19:
        case 20:
        case 24:
            if (overlay_dialog.f68 > 0) {
                if (--overlay_dialog.f68 <= 0) {
                    if (memory_card_state.f8 == 2) {
                        if (!memory_card_state.f10) {
                            save_card_step_003E2258 = 0xB;
                        } else if (memory_card_state.f10 == -1) {
                            save_card_step_003E2258 = 0xB;
                            memory_card_state.f10 = 0;
                        } else if (memory_card_state.f10 == -2) {
                            save_card_step_003E2258 = 7;
                        } else {
                            save_card_step_003E2258 = 0xE;
                        }
                        game_mode_pop(0, 0);
                    } else {
                        overlay_dialog.f84 = 2;
                        request_level_1();
                    }
                    break;
                }
            } else {
                if (overlay_dialog.f60 || !(hero_pad->f1A4 & 0x40))
                    break;
                if (D_001D5BDD_003E2258) {
                    overlay_dialog.f68 = 0xC;
                } else {
                    save_screen_flags &= ~0x40;
                    save_screen_flags &= ~0x400;
                    save_screen_flags &= ~2;
                    save_screen_flags &= ~4;
                    overlay_dialog.f84 = 2;
                    game_mode_pop(0, 0);
                }
            }
            break;
        case 1:
        case 18:
            if (!(save_screen_flags & 6))
                game_mode_pop(0, 0);
            break;
        case 14:
            if (!save_card_is_load_003E2258)
                break;
        case 4:
        case 5:
        case 7:
            if (!overlay_dialog.f60 && (hero_pad->f1A4 & 0x10)) {
                overlay_dialog.f84 = 1;
                save_screen_flags &= ~2;
                save_screen_flags &= ~4;
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 21:
            if (front_end_active_003E2258 && !save_card_is_load_003E2258) {
                
                if (overlay_dialog.f60)
                    break;
                if (hero_pad->f1A4 & 0x40) {
                    game_reset_to_new();
                    overlay_dialog.f84 = 2;
                    save_screen_flags &= ~2;
                    save_screen_flags &= ~4;
                    save_screen_flags |= 0x20;
                    request_level_1();
                    break;
                }
                if (!(hero_pad->f1A4 & 0x10))
                    break;
                overlay_dialog.f84 = 1;
                save_screen_flags &= ~2;
                save_screen_flags &= ~4;
                game_mode_pop(0, 0);
                break;
            }
            if (D_001D5BDD_003E2258) {
                if (!overlay_dialog.f60 && (hero_pad->f1A4 & 0x40)) {
                    overlay_dialog.f84 = 2;
                    request_level_1();
                }
                break;
            }
            if (overlay_dialog.f60)
                break;
            if (!(hero_pad->f1A4 & 0x10))
                break;
            overlay_dialog.f84 = 1;
            save_screen_flags &= ~2;
            save_screen_flags &= ~4;
            game_mode_pop(0, 0);
            break;
        case 26:
        case 27:
            dialog = &overlay_dialog;
            if (dialog->f60)
                break;
            if (hero_pad->f1A4 & 0x40) {
                game_reset_to_new();
                dialog->f84 = 2;
                save_screen_flags &= ~2;
                save_screen_flags &= ~4;
                save_screen_flags |= 0x20;
                request_level_1();
                break;
            }
            if (hero_pad->f1A4 & 0x10) {
                dialog->f84 = 1;
                save_screen_flags |= 0x20;
                game_mode_pop(0, 0);
            }
            break;
        case 6:
            if (front_end_active_003E2258) {
                if (!save_card_is_load_003E2258) {
                    dialog_2 = &overlay_dialog;
                    if (dialog_2->f60)
                        break;
                    if (hero_pad->f1A4 & 0x40) {
                        game_reset_to_new();
                        dialog_2->f84 = 2;
                        save_screen_flags &= ~2;
                        save_screen_flags &= ~4;
                        request_level_1();
                    }
                    if (!dialog_2->f60 && (hero_pad->f1A4 & 0x10)) {
                        dialog_2->f84 = 1;
                        save_screen_flags |= 0x20;
                        save_screen_flags &= ~2;
                        save_screen_flags &= ~4;
                        game_mode_pop(0, 0);
                    }
                    break;
                }
            } else if (D_001D5BDD_003E2258) {
                if (!overlay_dialog.f60 && (hero_pad->f1A4 & 0x20)) {
                    overlay_dialog.f84 = 2;
                    request_level_1();
                }
                break;
            }
            if (!overlay_dialog.f60 && (hero_pad->f1A4 & 0x10)) {
                overlay_dialog.f84 = 1;
                save_screen_flags |= 0x20;
                save_screen_flags &= ~2;
                save_screen_flags &= ~4;
                game_mode_pop(0, 0);
            }
            break;
        case 11:
            if (!(save_screen_flags & 6))
                game_mode_pop(0, 0);
            break;
        }
        break;
    /* Camera state: move out to a set distance from the focus point, orbit it under stick
       control, then ease back to the saved camera. */
    case 6:
        switch (overlay_dialog.f58) {
        case 0:
            overlay_dialog.v0 = camera_eye_position_003E2258.position;
            overlay_dialog.v10 = camera_eye_position_003E2258.angles;
            overlay_dialog.f58 = 1;
            if (level_current == 0xB) {
                if (overlay_camera_focus_003E2258 == 200.0f)
                    D_001D94C4 = 0xAF;
                else
                    D_001D94C4 = 0x7D;
            }
            break;
        case 1:
            if (level_current != 0xB)
                visibility_fallback_mode = 3;
            /* VU0 in retail: vsub.xyz */
            vec_sub_ab(offset, &camera_eye_position_003E2258.position, &overlay_camera_focus_003E2258);
            distance = vec_length(offset);
            approach_eased(&distance, &overlay_dialog.f6C, (f32)D_001D94C4, 0.060000002f, 0.060000002f, 6.0000005f);
            vec_set_length(offset, offset, distance);
            /* VU0 in retail: vadd.xyz */
            vec_add_ab(&camera_eye_position_003E2258.position, offset, &overlay_camera_focus_003E2258);
            camera_turn_toward_focus(&overlay_dialog.f70, 0);
            if ((f32)D_001D94C4 <= distance)
                overlay_dialog.f58 = 2;
            break;
        case 2:
            if (level_current != 0xB)
                visibility_fallback_mode = 3;
            if (hero_pad->f148 != 0.0f || hero_pad->f14C != 0.0f) {
                *(vu0_q *)goal = 0;
                goal[1] = hero_pad->f148;
                goal[2] = hero_pad->f14C;
                *(vu0_q *)offset = *(vu0_q *)goal;
                vec_rotate_by_matrix(offset, offset, camera_eye_position_003E2258.matrix);
                vec_clamp_length(offset, 1.0f);
                vec_scale(offset, offset, (f32)-D_001D94C4 * (D_001D94C8 * 0.017453292f * 0.020000001f));
                camera_orbit_offset(offset);
            }
            camera_turn_toward_focus(&overlay_dialog.f70, 1);
            camera_roll_by_input((f32 *)((u8 *)hero_pad + 0x100));
            break;
        case 3: {
            f32 speed;
            if (level_current != 0xB)
                visibility_fallback_mode = 3;
            speed = (f32)D_001D94C4 * (D_001D94C8 * 0.017453292f * 0.020000001f);
            /* VU0 in retail: vsub.xyz */
            vec_sub_ab(goal, &overlay_dialog, &overlay_camera_focus_003E2258);
            vec_set_length(goal, goal, (f32)D_001D94C4);
            /* vadd.xyz, vsub.xyz */
            vec_add_ab(goal, goal, &overlay_camera_focus_003E2258);
            vec_sub_ab(offset, goal, &camera_eye_position_003E2258.position);
            matrix_transpose_rotation(rotation, camera_eye_position_003E2258.matrix);
            vec_rotate_by_matrix(offset, offset, rotation);
            offset[0] = 0.0f;
            if (offset[1] == 0.0f && offset[2] == 0.0f)
                offset[1] = 1.0f;
            vec_clamp_length(offset, speed);
            vec_rotate_by_matrix(offset, offset, camera_eye_position_003E2258.matrix);
            camera_orbit_offset(offset);
            camera_turn_toward_focus(&overlay_dialog.f70, 1);
            if (vec_length(offset) < speed - 0.01f) {
                occlusion_update_mode = 2;
                *(vu0_q *)&overlay_dialog.v20 = *(vu0_q *)&camera_eye_position_003E2258.position;
                matrix_to_angles(camera_eye_position_003E2258.matrix, &overlay_dialog.v30);
                overlay_dialog.f58 = 4;
            }
            break;
        }
        case 4:
            if (level_current != 0xB)
                visibility_fallback_mode = 3;
            approach_eased(&overlay_dialog.f6C, &overlay_dialog.f70, 1.0f, 0.00080000004f, 0.00080000004f, 0.030000001f);
            vec3_lerp(&camera_eye_position_003E2258, &overlay_dialog.v20, &overlay_dialog, overlay_dialog.f6C);
            matrix_from_angles_xyz(offset, &overlay_dialog.v30);
            matrix_from_angles_xyz(goal, &overlay_dialog.v10);
            quat_nlerp_shortest(rotation, offset, goal, overlay_dialog.f6C);
            front_mat3_from_quat(rotation, camera_eye_position_003E2258.matrix);
            if (overlay_dialog.f6C >= 1.0f)
                game_mode_pop(0, 0);
            break;
        }
        overlay_dialog.f7E = 1;
        if ((hero_pad->f1A4 & 0x500) && overlay_dialog.f58 == 2) {
            overlay_dialog.f6C = 0.0f;
            overlay_dialog.f58 = 3;
            overlay_dialog.f70 = 0.0f;
        }
        if ((unsigned)(level_current - 22) < 2) {
            OverlayMoby *object = moby_table_start;
            if (object < moby_dynamic_start) {
                do {
                    if (object->fAA == 0xD3D && object->f64)
                        object->f64(object);
                    ++object;
                } while (object < moby_dynamic_start);
            }
        }
        break;
    case 7:
        switch (overlay_dialog.f58) {
        case 0:
            overlay_dialog.f7E = 1;
            overlay_dialog.f58 = 1;
            if (hero_body_kind[0] != 1)
                func_00381C68();
            D_001D9498 = 0;
            quick_select_frames_left = quick_select_min_frames;
            screen_dim_request();
            quick_select_pause_start_countdown_front();
            break;
        case 1:
            if (hero_body_kind[0] != 1) {
                func_00381C68();
                front_hud_widget_set(0x23, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
            } else {
                front_hud_widget_set(0x23, 0, clank_ring_init, clank_ring_update, clank_ring_draw, 0, 0);
            }
            gui_update();
            quick_select_camera_orbit();
            hud_health_show(0x12C);
            hud_bolts_show(0x96);
            screen_dim_request();
            {
                int remaining = quick_select_frames_left;
                if (remaining > 0) {
                    quick_select_frames_left = remaining - 1;
                    remaining = quick_select_frames_left;
                }
                quick_select_frames_left = remaining;
            }
            --quick_select_close_delay;
            if (quick_select_close_delay < 0)
                quick_select_close_delay = 0;
            if (!quick_select_close_delay)
                ++overlay_dialog.f58;
            break;
        case 2:
            if (hero_body_kind[0] != 1) {
                func_00381C68();
                front_hud_widget_set(0x23, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
            } else {
                front_hud_widget_set(0x23, 0, clank_ring_init, clank_ring_update, clank_ring_draw, 0, 0);
            }
            gui_update();
            hud_health_show(0x12C);
            hud_bolts_show(0x96);
            screen_dim_request();
            {
                int remaining = quick_select_frames_left;
                if (remaining > 0) {
                    quick_select_frames_left = remaining - 1;
                    remaining = quick_select_frames_left;
                }
                quick_select_frames_left = remaining;
            }
            if (quick_select_frames_left <= 0) {
                quick_select_frames_left = 0;
                ++overlay_dialog.f58;
            }
            break;
        case 3:
            if (hero_body_kind[0] != 1)
                func_00381C68();
            quick_select_request_reset_front();
            func_00398060();
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 8:
        dialog = &overlay_dialog;
        if (dialog->f58 != 2) {
            if (dialog->f58 >= 3)
                break;
            if (dialog->f58 < 0)
                break;
            ++dialog->f58;
            break;
        }
        game_mode_push(3, 2, dialog->f54, 0, 0);
        screen_change_set_delay(3);
        goto advance;
    case 9:
        dialog = &overlay_dialog;
        switch (dialog->f58) {
        case 1:
            if (hero_pad->f1C4 & dialog->f8C) {
                dialog->f84 = 2;
                game_mode_pop(0, 0);
            } else if (hero_pad->f1C4 & dialog->f90) {
                dialog->f84 = 1;
                game_mode_pop(0, 0);
            }
            break;
        case 0:
            goto initialize;
        }
        break;
    case 10:
        dialog = &overlay_dialog;
        switch (dialog->f58) {
        case 0:
initialize:
            overlay_answer_clear();
advance:
            ++dialog->f58;
            break;
        case 1:
            if (hero_pad->f1C4 & dialog->f8C) {
                dialog->f84 = 2;
                level_sound_play(0x12, 0, 0);
                game_mode_pop(0, 0);
            }
            break;
        default:
            break;
        }
        break;
    case 11:
        switch (overlay_dialog.f58) {
        case 0:
            overlay_answer_clear();
            ++overlay_dialog.f58;
            if (video_wide_buffer) {
                video_wide_buffer = !video_wide_buffer;
                video_mode_apply();
                game_mode_pop(overlay_dialog.f54, 0);
                break;
            }
            break;
        case 1:
            if (hero_pad->f1C4 & 0x40) {
                overlay_dialog.f84 = 2;
                ++overlay_dialog.f58;
            } else if (hero_pad->f1C0 & 0x10) {
                overlay_dialog.f84 = 1;
                game_mode_pop(overlay_dialog.f54, 0);
                break;
            }
            break;
        case 2:
            overlay_dialog.f5C = 0x2EE;
            overlay_dialog.f60 = 0;
            ++overlay_dialog.f58;
            overlay_dialog.f84 = 0;
            video_wide_buffer = !video_wide_buffer;
            video_mode_apply();
            break;
        case 3:
            if (hero_pad->f1C4 & 0x20)
                overlay_dialog.f84 = 2;
            else if (hero_pad->f1C4 & 0x10)
                overlay_dialog.f84 = 1;
            --overlay_dialog.f5C;
            if (overlay_dialog.f5C <= 0)
                goto advanceConfirm;
            if (!overlay_dialog.f84)
                break;
            goto advanceConfirm;
        case 4:
            if (overlay_dialog.f84 < 0)
                goto advanceConfirm;
            if (overlay_dialog.f84 < 2) {
                video_wide_buffer = !video_wide_buffer;
                video_mode_apply();
            }
advanceConfirm:
            ++overlay_dialog.f58;
            break;
        case 5:
            game_mode_pop(overlay_dialog.f54, 0);
            break;
        }
        break;
    case 12:
        camera_manager_update();
        break;
    }
}
/* localdecomp:end func_003E2610 */

/* localdecomp:start func_003E3B68 */
#include "vu0.h"
typedef struct { char pad[48]; } CameraRotationRows;
typedef struct { char pad[16]; } __attribute__((aligned(16))) Block16_003E37B0;
extern f32 overlay_camera_focus;
__asm__(".extern D_001D9E10, 16");
extern f32 camera_eye_position_003E37B0[];
extern s32 D_001D9540;
__asm__(".extern D_001D9540, 4");
extern f32 overlay_camera_matrix[];
extern void vec_set_length(void *, void *, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void quaternion_from_axis_sine(void *, void *, f32);
extern void approach_eased_speed(void *, f32, f32, f32, f32);
extern void front_mat3_from_quat(void *, void *);

/* Turns the camera to face the focus point at `overlay_camera_focus`: takes half the angle between its view
   axis and the direction to the point and rotates by it, either at once or eased through speed. */
void camera_turn_toward_focus(f32 *speed, s32 immediate)
{
    CameraRotationRows rotation;
    CameraRotationRows b;
    CameraRotationRows basis;
    Block16_003E37B0 axis;
    Block16_003E37B0 to_focus;
    f32 half_angle;
    vec_sub_ba(&to_focus, camera_eye_position_003E37B0, &overlay_camera_focus);
    vec_set_length(&to_focus, &to_focus, 1.0f);
    mat3_from_euler_vu0(&basis, &D_001D9540);
    matrix_multiply(&b, camera_eye_position_003E37B0 + 8, &basis);
    vec3_cross(&axis, &b, &to_focus);
    half_angle = vec_length(&axis) * 0.5f;
    if (immediate != 0) {
        quaternion_from_axis_sine(&axis, &axis, -half_angle);
    } else {
        approach_eased_speed(speed, half_angle, 0.00083775812f, 0.00083775812f, 0.062831856f);
        quaternion_from_axis_sine(&axis, &axis, -*speed);
    }
    front_mat3_from_quat(&axis, &rotation);
    matrix_multiply(overlay_camera_matrix, &rotation, overlay_camera_matrix);
}
/* localdecomp:end func_003E3B68 */

typedef int Q_3DCD08 __attribute__((mode(TI)));
typedef struct { Q_3DCD08 a, b; } V2_3DCD08;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3DCD08;
typedef struct {
    V4_3DCD08 v0;
    V4_3DCD08 v10;
    V4_3DCD08 v20;
    V4_3DCD08 v30;
    s32 f40;
    s32 f44;
    s32 f48, f4C, f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    f32 f6C;
    s32 f70;
    s32 f74, f78;
    s16 f7C, f7E;
    s32 f80;
    s16 f84, f86;
    s32 f88, f8C, f90, f94;
} S_3DCD08;
typedef struct {
    u8 pad0[0x100];
    s32 f100;
    u8 pad104[0x148 - 0x104];
    f32 f148;
    f32 f14C;
    u8 pad150[0x1A4 - 0x150];
    s32 f1A4;
    u8 pad1A8[0x1C0 - 0x1A8];
    s32 f1C0;
    s32 f1C4;
} P_3DCD08;
/* US draft of `camera_roll_by_input` (rac3-uya-decomp `camera_turn_toward_focus`, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003E3CB0 */
extern void camera_roll_by_input(f32 *);
__asm__(".extern D_001D94CC, 4");
extern f32 overlay_camera_roll_rate;
extern f32 overlay_camera_matrix[];
extern void quaternion_from_axis_sine();
extern void front_mat3_from_quat();
extern void matrix_multiply();
/* Rolls the camera about its view axis by the input value times `overlay_camera_roll_rate` degrees times 0.02. */
void camera_roll_by_input(f32 *input) {
    f32 rotation_quat[4];
    f32 rotation[12];
    ((void (*)(f32 *, f32 *, f32))quaternion_from_axis_sine)(rotation_quat, overlay_camera_matrix, *input * (overlay_camera_roll_rate * 0.017453292f * 0.020000001f));
    front_mat3_from_quat(rotation_quat, rotation);
    matrix_multiply(overlay_camera_matrix, rotation, overlay_camera_matrix);
}
/* localdecomp:end func_003E3CB0 */

/* localdecomp:start func_003E3D38 */
#include "vu0.h"
extern f32 overlay_camera_focus;
extern f32 camera_eye_position_003E37B0[];
extern s32 D_001D94C4;
__asm__(".extern D_001D9E10, 16");
__asm__(".extern D_001D94C4, 4");
/* Moves the camera by offset while keeping it D_001D94C4 units from the focus point at
   `overlay_camera_focus`. */
void camera_orbit_offset(f32 *offset) {
    extern void vec_set_length(void *, void *, f32);
    vec_sub_ba(camera_eye_position_003E37B0, camera_eye_position_003E37B0, &overlay_camera_focus);
    vec_add_ba(camera_eye_position_003E37B0, camera_eye_position_003E37B0, offset);
    vec_set_length(camera_eye_position_003E37B0, camera_eye_position_003E37B0, (f32)D_001D94C4);
    vec_add_ab(camera_eye_position_003E37B0, camera_eye_position_003E37B0, &overlay_camera_focus);
}
/* localdecomp:end func_003E3D38 */

/* localdecomp:start func_003E3DA8 */
#include "vu0.h"
extern f32 camera_eye_position_003E37B0[];
extern f32 quick_select_orbit_axis[];
/* Points the camera at position: rebuilds the three axes of its matrix from the view direction
   and the up vector at `quick_select_orbit_axis`. */
void camera_look_at(f32 *position) {
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    vu0_v4 direction;
    vec_sub_ba(&direction, position, camera_eye_position_003E37B0);
    vec_set_length(camera_eye_position_003E37B0 + 8, &direction, 1.0f);
    vec3_cross(camera_eye_position_003E37B0 + 12, camera_eye_position_003E37B0 + 8, quick_select_orbit_axis);
    vec_set_length(camera_eye_position_003E37B0 + 12, camera_eye_position_003E37B0 + 12, 1.0f);
    vec3_cross(camera_eye_position_003E37B0 + 16, camera_eye_position_003E37B0 + 8, camera_eye_position_003E37B0 + 12);
    vec_set_length(camera_eye_position_003E37B0 + 16, camera_eye_position_003E37B0 + 16, -1.0f);
}
/* localdecomp:end func_003E3DA8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E3E60);

/* localdecomp:start func_003E3E68 */
#include "vu0.h"
typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
} QuickSelectOrbit;
extern QuickSelectOrbit quick_select_orbit;
extern f32 frame_load_ratio;
extern f32 frame_timer_load;
extern u8 cutscene_joint_scale_enabled[6]; /* 0x1D5471..0x1D5476; [3] is the byte at 0x1D5474 */
extern f32 hero_position[];
extern f32 angle_wrap_front(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 quick_select_pause_active(void);

/* Per-frame camera motion of the quick-select pause: when `quick_select_camera_orbit_on` is set, the camera eases
   its distance and orbits the pivot, speeding up to 0.031 radians a frame, while looking toward
   `hero_position` (the hero). */
void quick_select_camera_orbit(void) {
    vu0_v4 radius_vector;
    vu0_v4 b;
    vu0_v4 a;
    f32 rate;
    s32 i;
    QuickSelectOrbit *orbit;
    f32 radius_error;

    if (frame_load_ratio > 1.0f || frame_timer_load > 1.0f) {
        rate = 2.0f;
    } else {
        rate = 1.0f;
    }
    vec_sub_ab(&radius_vector, camera_eye_position_003E37B0, &quick_select_orbit.v10);
    vec_set_length(&radius_vector, &radius_vector, quick_select_orbit.f54);
    /* The ten circle points computed here are not used. */
    for (i = 0; i < 10; i++) {
        vec_rotate_axis(&a, &radius_vector, &quick_select_orbit.v30, angle_wrap_front(i * 6.2831855f / 10.0f));
        vec_add_ba(&a, &a, &quick_select_orbit.v10);
        vec_rotate_axis(&b, &radius_vector, &quick_select_orbit.v30, angle_wrap_front((i + 1) * 6.2831855f / 10.0f));
        vec_add_ab(&b, &b, &quick_select_orbit.v10);
    }
    if (quick_select_pause_active() != 0 && cutscene_joint_scale_enabled[3] != 0 && quick_select_orbit.f50 == 0) {
        if (quick_select_orbit.f48 < 0.031415928f) {
            quick_select_orbit.f48 = quick_select_orbit.f48 + rate * 0.00020943953f;
        } else {
            quick_select_orbit.f48 = 0.031415928f;
        }
        orbit = &quick_select_orbit;
        orbit->f4C = orbit->f48 / 0.031415928f;
        radius_error = orbit->f54 - orbit->f40;
        if (fabs_asm(radius_error) > 0.1f) {
            vec_sub_ba(camera_eye_position_003E37B0, camera_eye_position_003E37B0, &orbit->v10);
            orbit->f40 = orbit->f40 + orbit->f4C * 0.042000055f * radius_error;
            vec_set_length(camera_eye_position_003E37B0, camera_eye_position_003E37B0, orbit->f40);
            vec_add_ab(camera_eye_position_003E37B0, camera_eye_position_003E37B0, &orbit->v10);
        }
        vec_sub_ba(camera_eye_position_003E37B0, camera_eye_position_003E37B0, &orbit->v10);
        vec_rotate_axis(camera_eye_position_003E37B0, camera_eye_position_003E37B0, &orbit->v30, rate * orbit->f48 * orbit->f44);
        vec_add_ab(camera_eye_position_003E37B0, camera_eye_position_003E37B0, &orbit->v10);
        vec3_lerp(orbit, orbit, hero_position, orbit->f4C * 0.023999989f);
        camera_look_at((f32 *)orbit);
    }
}
/* localdecomp:end func_003E3E68 */
