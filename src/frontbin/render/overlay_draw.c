#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/overlay_draw.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/render_types.h"
#include "structs/moby.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void quick_select_pause_start_countdown_front(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003E1418 */

__asm__(".extern D_001D949C, 4");
__asm__(".extern D_001D94A0, 4");
__asm__(".extern D_001D94A4, 4");
__asm__(".extern D_001D94A8, 1");
__asm__(".extern D_001D94BC, 4");
__asm__(".extern D_001D94C0, 4");

extern struct OverlayState overlay_state_003E1418;
extern OverlayBoxLayout popup_wait_box_layout;
extern OverlayBoxLayout popup_confirm_box_layout;
extern char front_popup_blank_prompt[];
extern char front_popup_empty_text[];
extern char popup_two_line_format[];
extern char popup_countdown_format[];
extern s32 frame_counter;
extern u16 front_screen_height;
extern s32 game_mode_pending;
extern s32 overlay_message_id;
extern u8 save_card_is_load;
extern u8 front_end_active;
extern u8 D_001D5BDD;
extern f32 gui_aspect_scale_x;
extern s32 gui_widescreen_enabled;
extern char *popup_confirm_label;
extern char *popup_cancel_label;
extern char *popup_body_text;
extern u8 D_001D94A8;
extern s32 confirm_text_color_start;
extern s32 confirm_text_color_end;
extern u8 gui_default_font[];

extern void fill_screen_rgba(s32, s32, s32, s32);
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern char *text_get_alternate(s32);
extern s32 str_copy_n(void *, void *, s32);
extern s32 libc_strlen(void *);
extern void text_box_draw(OverlayBoxLayout *, unsigned long, void *, s32, unsigned long, f32, f32);
extern void gui_draw_framed_message(OverlayBoxLayout *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite(s32, s32, s32, s32, s32, s32);
extern unsigned long hud_texture_tex0(s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern s32 mem_set(void *, s32, s32);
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
void overlay_draw(void) {
    char text_buffer[0x200];
    OverlayBoxLayout box;
    OverlayBoxLayout message_box;
    OverlayBoxLayout choice_box;
    char progress_text[0x100];
    s32 tmp;
    OverlayBoxLayout *box_ptr;

    if (overlay_state_003E1418.unk_7E == 0) {
        fill_screen_rgba(0, 0, 0, 0x30);
    }
    if (overlay_state_003E1418.unk_7C != 0) {
        return;
    }
    begin_dma_section(0);
    packet_set_gs_register(0x42, 0x8000000044UL);
    packet_set_gs_register(0x47, 0x5360B);
    switch (overlay_state_003E1418.state) {
    case 2: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 n, k, x, y;
        f32 w;
        char *prompt;
        f32 a, fx;
        unsigned long r;
        box = popup_wait_box_layout;
        str_copy_n(s, text_get_alternate(0xB75), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        box.unk_12 |= 4;
        text_box_draw(&box, 0x80000000UL, s, -1, 0x80000000UL, 1.0f, 1.0f);
        box.unk_12 ^= 4;
        tmp = box.unk_0E;
        n = libc_strlen(s);
        for (k = 4; k >= 0; k--) s[n + k] = 1;
        s[n + 5] = 0;
        if (overlay_state_003E1418.unk_5C >= 0x65) {
            prompt = text_get_alternate(0x8DE);
        } else {
            prompt = front_popup_blank_prompt;
        }
        w = 272.0f;
        gui_draw_framed_message(&box, 0x8066CCFF, s, 1, 1, -1, 1, prompt, 0, 0);
        x = box.unk_00 + tmp;
        packet_set_gs_register(0x47, 0x3004B);
        y = x + 8;
        hud_draw_sprite(hud_get_texture(0x755D, 0), 0xE0, y, 0x40, 0x40, 0x80);
        a = (f32)(frame_counter % 0x37) * -6.2831855f / 55.0f;
        fx = (x + 0x28) << 4;
        r = hud_texture_tex0(hud_get_texture(0x755D, 1));
        draw_rotated_quad(4096.0f, fx, w, w, a, 0x40, 0x40, r);
        break;
    }
    case 4: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 id;
        char *prompt;
        if (overlay_state_003E1418.unk_5C <= 0) break;
        str_copy_n(s, text_get_alternate(0x194), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        id = overlay_state_003E1418.input_delay ? 0 : 0x8DE;
        mem_set(&message_box, 0, 0x1C);
        message_box.unk_02 = front_screen_height;
        message_box.unk_04 = 0x4C;
        message_box.unk_06 = 0x1B4;
        message_box.unk_08 = 0x100;
        message_box.unk_0A = 0x68;
        message_box.unk_10 = 0x10;
        message_box.unk_12 = 1;
        box = message_box;
        prompt = id ? text_get_alternate(id) : 0;
        font_select(1);
        gui_draw_framed_message(&box, 0x8066CCFF, p, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 5: {
        char *t;
        s32 id;
        char *prompt;
        if (overlay_state_003E1418.unk_5C <= 0) break;
        t = text_get_alternate(overlay_state_003E1418.unk_80 ? 0x1B3 : 0x1B2);
        id = overlay_state_003E1418.input_delay ? 0 : 0x8DE;
        mem_set(&choice_box, 0, 0x1C);
        choice_box.unk_02 = front_screen_height;
        choice_box.unk_04 = 0x4C;
        choice_box.unk_06 = 0x1B4;
        choice_box.unk_08 = 0x100;
        choice_box.unk_0A = 0x68;
        choice_box.unk_10 = 0x10;
        choice_box.unk_12 = 1;
        box = choice_box;
        prompt = id ? text_get_alternate(id) : 0;
        font_select(1);
        gui_draw_framed_message(&box, 0x8066CCFF, t, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 1: {
        s32 ok, prompt_id, second_prompt_id, a;
        char *text;
        char *first_prompt;
        char *second_prompt;
        if (game_mode_pending != -2) break;
        ok = 1;
        if (overlay_state_003E1418.unk_5C <= 0) break;
        prompt_id = 0;
        second_prompt_id = 0;
        text = front_popup_empty_text;
        front_end_idle_reset();
        switch (overlay_message_id) {
        case 8:
            a = 0x1A3;
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = text_get_alternate(a);
            break;
        case 14:
            if (save_card_is_load) {
                a = 0x196;
                prompt_id = 0x197;
                text = text_get_alternate(a);
                break;
            }
        case 15:
            a = 0x1A0;
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = text_get_alternate(a);
            break;
        case 33:
            a = 0x1A9;
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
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
            prompt_id = 0x8DE;
            text = text_get_alternate(0x1B0);
            break;
        case 20:
            prompt_id = 0x8DE;
            text = text_get_alternate(0x1B2);
            break;
        case 3:
            text = text_get_alternate(0x194);
            prompt_id = overlay_state_003E1418.input_delay ? 0 : 0x8DE;
            break;
        case 21:
            if (save_card_is_load) {
                prompt_id = 0x197;
                text = text_get_alternate(0x196);
                break;
            }
            if (front_end_active) {
                char *fmt = popup_two_line_format;
                text = text_get_alternate(0x199);
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                libc_sprintf(text_buffer, fmt, text, 1, 1, text_get_alternate(0x19A));
                text = text_buffer;
                break;
            } else {
                char *fmt = popup_two_line_format;
                text = text_get_alternate(0x199);
                prompt_id = 0x8E2;
                libc_sprintf(text_buffer, fmt, text, 1, 1, text_get_alternate(0x19A));
                text = text_buffer;
                break;
            }
        case 24:
            prompt_id = 0x8DE;
            text = text_get_alternate(0x1B3);
            break;
        case 22:
            prompt_id = 0x8DE;
            text = text_get_alternate(0x1B1);
            break;
        case 27: {
            char *fmt = popup_two_line_format;
            text = text_get_alternate(0x1A2);
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            libc_sprintf(text_buffer, fmt, text, 1, 1, text_get_alternate(0x11E8));
            text = text_buffer;
            break;
        }
        case 26:
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            text = text_get_alternate(0x1A5);
            break;
        case 4: case 5: case 6:
            if (front_end_active && !save_card_is_load) {
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                text = text_get_alternate(0x19C);
                break;
            }
            if (D_001D5BDD) {
                prompt_id = 0x8E2;
                text = text_get_alternate(0x19C);
                break;
            }
            if (save_card_is_load) {
                prompt_id = 0x197;
                text = text_get_alternate(0x196);
                break;
            }
            prompt_id = 0x197;
            text = text_get_alternate(0x19E);
            break;
        case 7:
            prompt_id = 0x197;
            text = text_get_alternate(0x196);
            break;
        default:
            ok = 0;
            break;
        }
        if (!ok) break;
        mem_set(&message_box, 0, 0x1C);
        message_box.unk_02 = front_screen_height;
        message_box.unk_04 = 0x4C;
        message_box.unk_06 = 0x1B4;
        message_box.unk_08 = 0x100;
        message_box.unk_0A = 0x68;
        message_box.unk_10 = 0x10;
        message_box.unk_12 = 1;
        box = message_box;
        first_prompt = prompt_id ? text_get_alternate(prompt_id) : 0;
        second_prompt = second_prompt_id ? text_get_alternate(second_prompt_id) : 0;
        font_select(1);
        gui_draw_framed_message(&box, 0x8066CCFF, text, 1, 1, -1, 0, first_prompt, second_prompt, 1);
        break;
    }
    case 3: {
        f32 t;
        s32 c1, id, col;
        t = 1.0f - (f32)overlay_state_003E1418.input_delay / 25.0f;
        box = popup_confirm_box_layout;
        draw_rounded_box(0x64, 0x12C, 0x60, 0x1A0, (s32)(t * 80.0f), 0x40404);
        c1 = colour_lerp(confirm_text_color_start, confirm_text_color_end, t);
        id = colour_lerp(0x20FFFF, 0x8020FFFF, t);
        switch (overlay_state_003E1418.step) {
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
        box_ptr = &box;
        if (id == 0) break;
        col = c1;
        c1 = (s32)text_get_alternate(id);
        text_box_draw_shadowed(box_ptr, col, (void *)c1, -1, fx_tex0(1), gui_default_font);
        break;
    }
    case 9: {
        s32 v;
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_aspect_scale_x * 100.0f + 0.5f + (gui_widescreen_enabled == 1 ? z0 : z1)); }
        tmp = (s32)&box;
        font_set_window_forward((OverlayBoxLayout *)tmp, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = popup_confirm_label) == 0) a = text_get_alternate(0x8E2);
        if ((b = popup_cancel_label) == 0) b = text_get_alternate(0x8DF);
        if ((c = popup_body_text) == 0) c = text_get_alternate(0x17C);
        font_select(1);
        gui_draw_framed_message((OverlayBoxLayout *)tmp, 0x80F0F0F0, c, 1, 1, -1, 0, a, b, D_001D94A8);
        break;
    }
    case 10: {
        s32 v;
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_aspect_scale_x * 100.0f + 0.5f + (gui_widescreen_enabled == 1 ? z0 : z1)); }
        box_ptr = &box;
        font_set_window_forward(box_ptr, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = popup_confirm_label) == 0) a = text_get_alternate(0x8E2);
        if ((c = popup_body_text) == 0) c = text_get_alternate(0x17C);
        font_select(1);
        gui_draw_framed_message(box_ptr, 0x80F0F0F0, c, 1, 1, -1, 0, a, 0, D_001D94A8);
        break;
    }
    case 11: {
        s32 v;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(gui_aspect_scale_x * 100.0f + 0.5f + (gui_widescreen_enabled == 1 ? z0 : z1)); }
        font_set_window_forward(&box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        switch (overlay_state_003E1418.step) {
        case 0:
            break;
        case 1: {
            char *t1, *first_prompt;
            t1 = text_get_alternate(0x8DE);
            first_prompt = text_get_alternate(0x8C1);
            libc_sprintf(progress_text, text_get_alternate(0x50A), 0xF);
            font_select(1);
            gui_draw_framed_message(&box, 0x8066CCFF, progress_text, 1, 1, -1, 0, t1, first_prompt, 0);
            break;
        }
        case 2:
            break;
        case 3: {
            char *t1, *first_prompt, *second_prompt;
            char *fmt = popup_countdown_format;
            tmp = (s32)progress_text;
            overlay_state_003E1418.unk_60 = overlay_state_003E1418.unk_5C / 50 + 1;
            t1 = text_get_alternate(0x511);
            first_prompt = text_get_alternate(0x512);
            second_prompt = text_get_alternate(0x513);
            libc_sprintf(tmp, fmt, t1, first_prompt, overlay_state_003E1418.unk_60, second_prompt);
            t1 = text_get_alternate(0x8E3);
            first_prompt = text_get_alternate(0x8DF);
            font_select(1);
            gui_draw_framed_message(&box, 0x8066CCFF, (char *)tmp, 1, 1, -1, 0, t1, first_prompt, 0);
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
/* localdecomp:end func_003E1418 */

/* localdecomp:start func_003E2258 */
#include "vu0.h"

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

extern struct PadPlayer *pad_player;
extern s32 overlay_message_id_003E2258;
extern s32 overlay_message_flags;
extern s32 level_current;
extern s32 display_wide_buffer_enabled;
extern s32 game_mode_pending_003E2258;
extern u8 front_end_active_003E2258;
extern u8 D_001D5BDD_003E2258;
extern u8 save_card_is_load_003E2258;
extern u8 D_001DA1E8_003E2258;
extern s32 visibility_fallback_mode;
extern s32 front_occlusion_mode;
extern f32 camera_focus_point_003E2258;
extern struct Moby *moby_array_end;

/* $gp in retail */
__asm__(".extern D_001D9490, 4");
__asm__(".extern D_001D9494, 4");
__asm__(".extern D_001D9498, 4");
__asm__(".extern D_001D94B0, 4");
__asm__(".extern D_001D94C4, 4");
__asm__(".extern D_001D94C8, 4");
__asm__(".extern D_001DA49C_003E2258, 4");
extern s32 quick_select_timer;
extern s32 quick_select_timer_frames;
extern s32 D_001D9498;
extern s32 quick_select_close_countdown;
extern s32 D_001D94C4;
extern f32 camera_orbit_turn_speed;
extern OverlayMoby *moby_array_begin;

extern struct OverlayState overlay_state;
extern struct MemoryCardState memory_card_state;
extern u16 help_slots[];
extern s32 level_1_requested[];
extern u8 hero_body_kind[];
typedef struct {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ vu0_v4 angles;
    /* 0x20 */ f32 matrix[16];
} CameraPose;
extern CameraPose front_published_camera_003E2258;


extern s32 front_sound_update(void);
extern s32 game_mode_push(s32, s32, s32, s32, s32);
extern void screen_change_set_delay(s32);
extern void game_mode_pop(s32, s32);
extern void level_sound_play(s32, s32, s32);
extern void challenge_mode_reset(s32);
extern void request_level_1(void);
extern void fade_to_black(s32);
extern s32 level_name_hook_zero(void);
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
extern s32 func_00381D58(void);
extern void screen_dim_request(void);
extern s32 front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void gui_update(void);
extern void quick_select_request_reset_front(void);
extern void rotated_quad_flag_clear(void);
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

/*
 * Modal / dialog state machine. Advances the game-mode overlay by one frame according to its
 * state: answers message boxes and prompts from the pad, records the choice, and drives the camera
 * moves of the quick-select pause.
 */
void overlay_update(void) {
    f32 delta[4] __attribute__((aligned(16)));
    f32 target[4] __attribute__((aligned(16)));
    f32 transform[16];
    f32 distance;
    struct OverlayState *dialog, *dlg3;

    front_sound_update();
    visibility_fallback_mode = overlay_state.unk_94;
    if (overlay_state.input_delay)
        --overlay_state.input_delay;
    if (overlay_state.unk_7C)
        --overlay_state.unk_7C;
    switch (overlay_state.state) {
    case 2:
        ++overlay_state.unk_5C;
        if (overlay_state.unk_5C > 0x4B && overlay_state.unk_60)
            --overlay_state.unk_60;
        if (overlay_message_id_003E2258 == 3) {
            game_mode_push(4, 2, 1, 0, 0);
            break;
        }
        if (overlay_state.unk_5C >= 0x65 && (pad_player->pressed2 & 0x40)) {
            if (!help_slots[0x120 / 2])
                help_slots[0x120 / 2] = 1;
            level_sound_play(4, 0, 0);
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 5:
        ++overlay_state.unk_5C;
        if (overlay_state.unk_5C > 0x19 && overlay_state.unk_60)
            --overlay_state.unk_60;
        if (!overlay_state.unk_60 && (pad_player->pressed2 & 0x40)) {
            overlay_message_flags &= ~0x40;
            level_1_requested[0] = 0;
            challenge_mode_reset(-1);
            request_level_1();
            break;
        }
        break;
    case 4:
        ++overlay_state.unk_5C;
        if (overlay_state.unk_5C > 0x19 && overlay_state.unk_60)
            --overlay_state.unk_60;
        if (!overlay_state.unk_60 && (pad_player->pressed2 & 0x40)) {
            level_1_requested[0] = 0;
            challenge_mode_reset(-1);
            request_level_1();
            break;
        }
        break;
    case 3:
        switch (overlay_state.step) {
        case 0:
            if (!overlay_state.input_delay)
                overlay_state.step = 1;
            break;
        case 1:
            if (pad_player->pressed2 & 0x10) {
                game_mode_pop(0, 0);
                break;
            }
            if (pad_player->pressed2 & 0x40) {
                fade_to_black(4);
                D_001DA1E8_003E2258 = 0;
                overlay_state.step = 2;
                overlay_state.unk_5C = 0x1F4;
            }
            break;
        case 2:
            if (!overlay_state.unk_5C || --overlay_state.unk_5C == 0) {
                D_001DA1E8_003E2258 = 1;
                overlay_state.step = 3;
                break;
            }
            if (pad_player->pressed2 & 0x10) {
                fade_to_black(4);
                D_001DA1E8_003E2258 = 1;
                game_mode_pop(0, 0);
                break;
            } else if (pad_player->pressed2 & 0x40) {
                D_001DA1E8_003E2258 = 0;
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 3:
            if (!(pad_player->pressed2 & 0x40))
                break;
        default:
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 1:
        if (game_mode_pending_003E2258 != -2)
            break;
        ++overlay_state.unk_5C;
        if (overlay_state.unk_5C > 0x19 && overlay_state.unk_60)
            --overlay_state.unk_60;
        switch (overlay_message_id_003E2258) {
        case 3:
            if (overlay_state.unk_60 || !(pad_player->pressed2 & 0x40))
                break;
            overlay_message_flags &= ~1;
            overlay_state.answer = 2;
            if (D_001D5BDD_003E2258) {
                screen_change_set_delay(5);
                game_mode_push(3, 2, 7, 0, 0);
                break;
            }
            game_mode_pop(0, 0);
            break;
        case 8:
            if (!overlay_state.unk_60 && (pad_player->pressed2 & 0x20)) {
                overlay_message_flags |= 8;
                overlay_state.answer = 2;
                break;
            }
            if (overlay_state.input_delay || !(pad_player->pressed2 & 0x10))
                break;
            if (D_001D5BDD_003E2258) {
                overlay_state.answer = 2;
                request_level_1();
                break;
            }
            overlay_message_flags |= 0x20;
            if (!level_name_hook_zero())
                overlay_message_flags &= ~2;
            overlay_message_flags &= ~4;
            overlay_state.answer = 1;
            if (!front_end_active_003E2258) {
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 15:
            if (!overlay_state.unk_60 && (pad_player->pressed2 & 0x20)) {
                save_card_answer_yes();
                overlay_state.answer = 2;
                break;
            }
            if (overlay_state.input_delay || !(pad_player->pressed2 & 0x10))
                break;
            if (D_001D5BDD_003E2258) {
                overlay_state.answer = 2;
                request_level_1();
                break;
            }
            overlay_message_flags |= 0x20;
            overlay_message_flags &= ~2;
            overlay_message_flags &= ~4;
            overlay_state.answer = 1;
            if (!front_end_active_003E2258) {
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 33:
            if (pad_player->pressed2 & 0x20) {
                save_card_answer_yes();
                break;
            }
            if (pad_player->pressed2 & 0x10) {
                save_card_answer_no();
                save_card_clear_requests();
            }
            break;
        case 22:
            if (overlay_state.unk_60 || !(pad_player->pressed2 & 0x40))
                break;
            overlay_message_flags &= ~0x40;
            overlay_message_flags &= ~0x400;
            overlay_message_flags &= ~2;
            overlay_message_flags &= ~4;
            overlay_state.answer = 2;
            /* BUG: both branches do the same. */
            if (front_end_active_003E2258) {
                game_mode_pop(0, 0);
            } else {
                game_mode_pop(0, 0);
            }
            break;
        case 19:
        case 20:
        case 24:
            if (overlay_state.unk_68 > 0) {
                if (--overlay_state.unk_68 <= 0) {
                    if (memory_card_state.type == 2) {
                        if (!memory_card_state.unk_10) {
                            overlay_message_id_003E2258 = 0xB;
                        } else if (memory_card_state.unk_10 == -1) {
                            overlay_message_id_003E2258 = 0xB;
                            memory_card_state.unk_10 = 0;
                        } else if (memory_card_state.unk_10 == -2) {
                            overlay_message_id_003E2258 = 7;
                        } else {
                            overlay_message_id_003E2258 = 0xE;
                        }
                        game_mode_pop(0, 0);
                    } else {
                        overlay_state.answer = 2;
                        request_level_1();
                    }
                    break;
                }
            } else {
                if (overlay_state.unk_60 || !(pad_player->pressed2 & 0x40))
                    break;
                if (D_001D5BDD_003E2258) {
                    overlay_state.unk_68 = 0xC;
                } else {
                    overlay_message_flags &= ~0x40;
                    overlay_message_flags &= ~0x400;
                    overlay_message_flags &= ~2;
                    overlay_message_flags &= ~4;
                    overlay_state.answer = 2;
                    game_mode_pop(0, 0);
                }
            }
            break;
        case 1:
        case 18:
            if (!(overlay_message_flags & 6))
                game_mode_pop(0, 0);
            break;
        case 14:
            if (!save_card_is_load_003E2258)
                break;
        case 4:
        case 5:
        case 7:
            if (!overlay_state.unk_60 && (pad_player->pressed2 & 0x10)) {
                overlay_state.answer = 1;
                overlay_message_flags &= ~2;
                overlay_message_flags &= ~4;
                game_mode_pop(0, 0);
                break;
            }
            break;
        case 21:
            if (front_end_active_003E2258 && !save_card_is_load_003E2258) {
                
                if (overlay_state.unk_60)
                    break;
                if (pad_player->pressed2 & 0x40) {
                    game_reset_to_new();
                    overlay_state.answer = 2;
                    overlay_message_flags &= ~2;
                    overlay_message_flags &= ~4;
                    overlay_message_flags |= 0x20;
                    request_level_1();
                    break;
                }
                if (!(pad_player->pressed2 & 0x10))
                    break;
                overlay_state.answer = 1;
                overlay_message_flags &= ~2;
                overlay_message_flags &= ~4;
                game_mode_pop(0, 0);
                break;
            }
            if (D_001D5BDD_003E2258) {
                if (!overlay_state.unk_60 && (pad_player->pressed2 & 0x40)) {
                    overlay_state.answer = 2;
                    request_level_1();
                }
                break;
            }
            if (overlay_state.unk_60)
                break;
            if (!(pad_player->pressed2 & 0x10))
                break;
            overlay_state.answer = 1;
            overlay_message_flags &= ~2;
            overlay_message_flags &= ~4;
            game_mode_pop(0, 0);
            break;
        case 26:
        case 27:
            dialog = &overlay_state;
            if (dialog->unk_60)
                break;
            if (pad_player->pressed2 & 0x40) {
                game_reset_to_new();
                dialog->answer = 2;
                overlay_message_flags &= ~2;
                overlay_message_flags &= ~4;
                overlay_message_flags |= 0x20;
                request_level_1();
                break;
            }
            if (pad_player->pressed2 & 0x10) {
                dialog->answer = 1;
                overlay_message_flags |= 0x20;
                game_mode_pop(0, 0);
            }
            break;
        case 6:
            if (front_end_active_003E2258) {
                if (!save_card_is_load_003E2258) {
                    dlg3 = &overlay_state;
                    if (dlg3->unk_60)
                        break;
                    if (pad_player->pressed2 & 0x40) {
                        game_reset_to_new();
                        dlg3->answer = 2;
                        overlay_message_flags &= ~2;
                        overlay_message_flags &= ~4;
                        request_level_1();
                    }
                    if (!dlg3->unk_60 && (pad_player->pressed2 & 0x10)) {
                        dlg3->answer = 1;
                        overlay_message_flags |= 0x20;
                        overlay_message_flags &= ~2;
                        overlay_message_flags &= ~4;
                        game_mode_pop(0, 0);
                    }
                    break;
                }
            } else if (D_001D5BDD_003E2258) {
                if (!overlay_state.unk_60 && (pad_player->pressed2 & 0x20)) {
                    overlay_state.answer = 2;
                    request_level_1();
                }
                break;
            }
            if (!overlay_state.unk_60 && (pad_player->pressed2 & 0x10)) {
                overlay_state.answer = 1;
                overlay_message_flags |= 0x20;
                overlay_message_flags &= ~2;
                overlay_message_flags &= ~4;
                game_mode_pop(0, 0);
            }
            break;
        case 11:
            if (!(overlay_message_flags & 6))
                game_mode_pop(0, 0);
            break;
        }
        break;
    case 6:
        switch (overlay_state.step) {
        case 0:
            overlay_state.position = front_published_camera_003E2258.position;
            overlay_state.angles = front_published_camera_003E2258.angles;
            overlay_state.step = 1;
            if (level_current == 0xB) {
                if (camera_focus_point_003E2258 == 200.0f)
                    D_001D94C4 = 0xAF;
                else
                    D_001D94C4 = 0x7D;
            }
            break;
        case 1:
            if (level_current != 0xB)
                visibility_fallback_mode = 3;
            /* VU0 in retail: vsub.xyz */
            vec_sub_ab(delta, &front_published_camera_003E2258.position, &camera_focus_point_003E2258);
            distance = vec_length(delta);
            approach_eased(&distance, &overlay_state.unk_6C, (f32)D_001D94C4, 0.060000002f, 0.060000002f, 6.0000005f);
            vec_set_length(delta, delta, distance);
            /* VU0 in retail: vadd.xyz */
            vec_add_ab(&front_published_camera_003E2258.position, delta, &camera_focus_point_003E2258);
            camera_turn_toward_focus(&overlay_state.vel_x, 0);
            if ((f32)D_001D94C4 <= distance)
                overlay_state.step = 2;
            break;
        case 2:
            if (level_current != 0xB)
                visibility_fallback_mode = 3;
            if (pad_player->x != 0.0f || pad_player->y != 0.0f) {
                *(vu0_q *)target = 0;
                target[1] = pad_player->x;
                target[2] = pad_player->y;
                *(vu0_q *)delta = *(vu0_q *)target;
                vec_rotate_by_matrix(delta, delta, front_published_camera_003E2258.matrix);
                vec_clamp_length(delta, 1.0f);
                vec_scale(delta, delta, (f32)-D_001D94C4 * (camera_orbit_turn_speed * 0.017453292f * 0.020000001f));
                camera_orbit_offset(delta);
            }
            camera_turn_toward_focus(&overlay_state.vel_x, 1);
            camera_roll_by_input((f32 *)(pad_player->unk_100));
            break;
        case 3: {
            f32 speed;
            if (level_current != 0xB)
                visibility_fallback_mode = 3;
            speed = (f32)D_001D94C4 * (camera_orbit_turn_speed * 0.017453292f * 0.020000001f);
            /* VU0 in retail: vsub.xyz */
            vec_sub_ab(target, &overlay_state, &camera_focus_point_003E2258);
            vec_set_length(target, target, (f32)D_001D94C4);
            /* vadd.xyz, vsub.xyz */
            vec_add_ab(target, target, &camera_focus_point_003E2258);
            vec_sub_ab(delta, target, &front_published_camera_003E2258.position);
            matrix_transpose_rotation(transform, front_published_camera_003E2258.matrix);
            vec_rotate_by_matrix(delta, delta, transform);
            delta[0] = 0.0f;
            if (delta[1] == 0.0f && delta[2] == 0.0f)
                delta[1] = 1.0f;
            vec_clamp_length(delta, speed);
            vec_rotate_by_matrix(delta, delta, front_published_camera_003E2258.matrix);
            camera_orbit_offset(delta);
            camera_turn_toward_focus(&overlay_state.vel_x, 1);
            if (vec_length(delta) < speed - 0.01f) {
                front_occlusion_mode = 2;
                *(vu0_q *)&overlay_state.unk_20 = *(vu0_q *)&front_published_camera_003E2258.position;
                matrix_to_angles(front_published_camera_003E2258.matrix, &overlay_state.angles2);
                overlay_state.step = 4;
            }
            break;
        }
        case 4:
            if (level_current != 0xB)
                visibility_fallback_mode = 3;
            approach_eased(&overlay_state.unk_6C, &overlay_state.vel_x, 1.0f, 0.00080000004f, 0.00080000004f, 0.030000001f);
            vec3_lerp(&front_published_camera_003E2258, &overlay_state.unk_20, &overlay_state, overlay_state.unk_6C);
            matrix_from_angles_xyz(delta, &overlay_state.angles2);
            matrix_from_angles_xyz(target, &overlay_state.angles);
            quat_nlerp_shortest(transform, delta, target, overlay_state.unk_6C);
            front_mat3_from_quat(transform, front_published_camera_003E2258.matrix);
            if (overlay_state.unk_6C >= 1.0f)
                game_mode_pop(0, 0);
            break;
        }
        overlay_state.unk_7E = 1;
        if ((pad_player->pressed2 & 0x500) && overlay_state.step == 2) {
            overlay_state.unk_6C = 0.0f;
            overlay_state.step = 3;
            overlay_state.vel_x = 0.0f;
        }
        if ((unsigned)(level_current - 22) < 2) {
            OverlayMoby *moby = moby_array_begin;
            if (moby < moby_array_end) {
                do {
                    if (moby->oclass == 0xD3D && moby->update)
                        moby->update(moby);
                    ++moby;
                } while (moby < moby_array_end);
            }
        }
        break;
    case 7:
        switch (overlay_state.step) {
        case 0:
            overlay_state.unk_7E = 1;
            overlay_state.step = 1;
            if (hero_body_kind[0] != 1)
                func_00381D58();
            D_001D9498 = 0;
            quick_select_timer = quick_select_timer_frames;
            screen_dim_request();
            quick_select_pause_start_countdown_front();
            break;
        case 1:
            if (hero_body_kind[0] != 1) {
                func_00381D58();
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
                int remaining = quick_select_timer;
                if (remaining > 0) {
                    quick_select_timer = remaining - 1;
                    remaining = quick_select_timer;
                }
                quick_select_timer = remaining;
            }
            --quick_select_close_countdown;
            if (quick_select_close_countdown < 0)
                quick_select_close_countdown = 0;
            if (!quick_select_close_countdown)
                ++overlay_state.step;
            break;
        case 2:
            if (hero_body_kind[0] != 1) {
                func_00381D58();
                front_hud_widget_set(0x23, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
            } else {
                front_hud_widget_set(0x23, 0, clank_ring_init, clank_ring_update, clank_ring_draw, 0, 0);
            }
            gui_update();
            hud_health_show(0x12C);
            hud_bolts_show(0x96);
            screen_dim_request();
            {
                int remaining = quick_select_timer;
                if (remaining > 0) {
                    quick_select_timer = remaining - 1;
                    remaining = quick_select_timer;
                }
                quick_select_timer = remaining;
            }
            if (quick_select_timer <= 0) {
                quick_select_timer = 0;
                ++overlay_state.step;
            }
            break;
        case 3:
            if (hero_body_kind[0] != 1)
                func_00381D58();
            quick_select_request_reset_front();
            rotated_quad_flag_clear();
            game_mode_pop(0, 0);
            break;
        }
        break;
    case 8:
        dialog = &overlay_state;
        if (dialog->step != 2) {
            if (dialog->step >= 3)
                break;
            if (dialog->step < 0)
                break;
            ++dialog->step;
            break;
        }
        game_mode_push(3, 2, dialog->mode, 0, 0);
        screen_change_set_delay(3);
        goto advance;
    case 9:
        dialog = &overlay_state;
        switch (dialog->step) {
        case 1:
            if (pad_player->held & dialog->unk_8C) {
                dialog->answer = 2;
                game_mode_pop(0, 0);
            } else if (pad_player->held & dialog->unk_90) {
                dialog->answer = 1;
                game_mode_pop(0, 0);
            }
            break;
        case 0:
            goto initialize;
        }
        break;
    case 10:
        dialog = &overlay_state;
        switch (dialog->step) {
        case 0:
initialize:
            overlay_answer_clear();
advance:
            ++dialog->step;
            break;
        case 1:
            if (pad_player->held & dialog->unk_8C) {
                dialog->answer = 2;
                level_sound_play(0x12, 0, 0);
                game_mode_pop(0, 0);
            }
            break;
        default:
            break;
        }
        break;
    case 11:
        switch (overlay_state.step) {
        case 0:
            overlay_answer_clear();
            ++overlay_state.step;
            if (display_wide_buffer_enabled) {
                display_wide_buffer_enabled = !display_wide_buffer_enabled;
                video_mode_apply();
                game_mode_pop(overlay_state.mode, 0);
                break;
            }
            break;
        case 1:
            if (pad_player->held & 0x40) {
                overlay_state.answer = 2;
                ++overlay_state.step;
            } else if (pad_player->pressed & 0x10) {
                overlay_state.answer = 1;
                game_mode_pop(overlay_state.mode, 0);
                break;
            }
            break;
        case 2:
            overlay_state.unk_5C = 0x2EE;
            overlay_state.unk_60 = 0;
            ++overlay_state.step;
            overlay_state.answer = 0;
            display_wide_buffer_enabled = !display_wide_buffer_enabled;
            video_mode_apply();
            break;
        case 3:
            if (pad_player->held & 0x20)
                overlay_state.answer = 2;
            else if (pad_player->held & 0x10)
                overlay_state.answer = 1;
            --overlay_state.unk_5C;
            if (overlay_state.unk_5C <= 0)
                goto advanceConfirm;
            if (!overlay_state.answer)
                break;
            goto advanceConfirm;
        case 4:
            if (overlay_state.answer < 0)
                goto advanceConfirm;
            if (overlay_state.answer < 2) {
                display_wide_buffer_enabled = !display_wide_buffer_enabled;
                video_mode_apply();
            }
advanceConfirm:
            ++overlay_state.step;
            break;
        case 5:
            game_mode_pop(overlay_state.mode, 0);
            break;
        }
        break;
    case 12:
        camera_manager_update();
        break;
    }
}
/* localdecomp:end func_003E2258 */

/* localdecomp:start func_003E37B0 */
#include "vu0.h"
extern f32 camera_focus_point;
__asm__(".extern D_001D9E10, 16");
extern f32 front_published_camera_003E37B0[];
extern s32 camera_tilt_base_angles;
__asm__(".extern D_001D9540, 4");
extern f32 camera_matrix[];
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void quaternion_from_axis_sine(void *, void *, f32);
extern void approach_eased_speed(void *, f32, f32, f32, f32);

/* Tilts the camera matrix at `camera_matrix` using the angle between the camera and the focus point
   `camera_focus_point`. With arg1 set it turns by the whole angle at once; otherwise it eases the angle
   kept in arg0 towards it. */
void camera_turn_toward_focus(f32 *angle, s32 snap)
{
    CameraBasis3x4 a;
    CameraBasis3x4 b;
    CameraBasis3x4 c;
    Block16 d;
    Block16 e;
    f32 target_angle;
    vec_sub_ba(&e, front_published_camera_003E37B0, &camera_focus_point);
    vec_set_length(&e, &e, 1.0f);
    mat3_from_euler_vu0(&c, &camera_tilt_base_angles);
    matrix_multiply(&b, front_published_camera_003E37B0 + 8, &c);
    vec3_cross(&d, &b, &e);
    target_angle = vec_length(&d) * 0.5f;
    if (snap != 0) {
        quaternion_from_axis_sine(&d, &d, -target_angle);
    } else {
        approach_eased_speed(angle, target_angle, 0.00083775812f, 0.00083775812f, 0.062831856f);
        quaternion_from_axis_sine(&d, &d, -*angle);
    }
    front_mat3_from_quat(&d, &a);
    matrix_multiply(camera_matrix, &a, camera_matrix);
}
/* localdecomp:end func_003E37B0 */

extern void quaternion_from_axis_sine();
extern void front_mat3_from_quat();
extern void matrix_multiply();
/* localdecomp:start func_003E38F8 */
/* Not carried: differs: did not build, or built to other bytes, in PAL. */


__asm__(".extern D_001D94CC_003E38F8, 4");
extern f32 camera_roll_speed;
extern f32 camera_matrix_003E38F8[];
extern void quaternion_from_axis_sine_003E38F8();
extern void front_mat3_from_quat_003E38F8();
extern void matrix_multiply_003E38F8();
/* Rotates the camera matrix at `camera_matrix` about its own first axis by the value in arg0 times
   `camera_roll_speed` degrees times 0.02. */
void camera_roll_by_input(f32 *stick) {
    f32 a[4];
    f32 b[12];
    ((void (*)(f32 *, f32 *, f32))quaternion_from_axis_sine_003E38F8)(a, camera_matrix_003E38F8, *stick * (camera_roll_speed * 0.017453292f * 0.020000001f));
    front_mat3_from_quat_003E38F8(a, b);
    matrix_multiply_003E38F8(camera_matrix_003E38F8, b, camera_matrix_003E38F8);
}
/* localdecomp:end func_003E38F8 */

/* localdecomp:start func_003E3980 */
#include "vu0.h"
__asm__(".extern D_001D94C4, 4");
/* Moves the camera by offset while keeping it D_001D94C4 units from the focus point `camera_focus_point`.
   Same code as boot_elf's `camera_orbit_offset`. */
void camera_orbit_offset(f32 *offset) {
    vec_sub_ba(front_published_camera_003E37B0, front_published_camera_003E37B0, &camera_focus_point);
    vec_add_ba(front_published_camera_003E37B0, front_published_camera_003E37B0, offset);
    vec_set_length(front_published_camera_003E37B0, front_published_camera_003E37B0, (f32)D_001D94C4);
    vec_add_ab(front_published_camera_003E37B0, front_published_camera_003E37B0, &camera_focus_point);
}
/* localdecomp:end func_003E3980 */

/* localdecomp:start func_003E39F0 */
#include "vu0.h"
extern f32 front_published_camera_003E39F0[];
extern f32 world_up_vector[];
/* Points the camera at a position: writes the forward, side and up rows of the camera matrix,
   using `world_up_vector` as the world up. */
void camera_look_at(f32 *target) {
    vu0_v4 delta;
    vec_sub_ba(&delta, target, front_published_camera_003E39F0);
    vec_set_length(front_published_camera_003E39F0 + 8, &delta, 1.0f);
    vec3_cross(front_published_camera_003E39F0 + 12, front_published_camera_003E39F0 + 8, world_up_vector);
    vec_set_length(front_published_camera_003E39F0 + 12, front_published_camera_003E39F0 + 12, 1.0f);
    vec3_cross(front_published_camera_003E39F0 + 16, front_published_camera_003E39F0 + 8, front_published_camera_003E39F0 + 12);
    vec_set_length(front_published_camera_003E39F0 + 16, front_published_camera_003E39F0 + 16, -1.0f);
}
/* localdecomp:end func_003E39F0 */

LINKER_REMNANT("asm/remnants", func_003E3AA8);

/* localdecomp:start func_003E3AB0 */
#include "vu0.h"
__asm__(".extern D_001D9D0C_003E3AB0, 16");
__asm__(".extern D_001D9D10_003E3AB0, 16");
extern f32 frame_time_fraction;
extern f32 front_frame_draw_time;
extern u8 cheat_big_clank[8];
__asm__(".extern D_001D5470, 16");
extern QuickSelectCameraOrbitQuickSelectOrbit quick_select_orbit_state;
extern f32 hero_position[];
extern f32 angle_wrap_front(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 quick_select_pause_active(void);

/* Orbits the camera around the hero during the quick-select pause: speeds the turn up each frame
   to a limit, eases the distance back, and points the camera at him. */
void quick_select_camera_orbit(void) {
    vu0_v4 axis;
    vu0_v4 next_point;
    vu0_v4 point;
    f32 scale;
    s32 i;
    QuickSelectCameraOrbitQuickSelectOrbit *orbit;

    if (1.0f < frame_time_fraction || 1.0f < front_frame_draw_time)
        scale = 2.0f;
    else
        scale = 1.0f;
    vec_sub_ab(&axis, &front_published_camera_003E2258, &quick_select_orbit_state.unk_10);
    vec_set_length(&axis, &axis, quick_select_orbit_state.unk_54);
    /* The ten points computed here are not used afterwards. */
    for (i = 0; i < 10; i++) {
        vec_rotate_axis(&point, &axis, &quick_select_orbit_state.unk_30, angle_wrap_front((f32)i * 6.2831855f / 10.0f));
        vec_add_ba(&point, &point, &quick_select_orbit_state.unk_10);
        vec_rotate_axis(&next_point, &axis, &quick_select_orbit_state.unk_30, angle_wrap_front((f32)(i + 1) * 6.2831855f / 10.0f));
        vec_add_ab(&next_point, &next_point, &quick_select_orbit_state.unk_10);
    }
    if (!quick_select_pause_active() || !cheat_big_clank[4] || quick_select_orbit_state.unk_50)
        return;
    if (quick_select_orbit_state.unk_48 < 0.03141592815518379f)
        quick_select_orbit_state.unk_48 += scale * 0.00020943953131791204f;
    else
        quick_select_orbit_state.unk_48 = 0.03141592815518379f;
    orbit = &quick_select_orbit_state;
    orbit->unk_4C = orbit->unk_48 / 0.03141592815518379f;
    {
        f32 d = orbit->unk_54 - orbit->unk_40;
        if (fabs_asm(d) > 0.1f) {
            vec_sub_ba(&front_published_camera_003E2258, &front_published_camera_003E2258, &orbit->unk_10);
            orbit->unk_40 = orbit->unk_40 + orbit->unk_4C * 0.04200005531311035f * d;
            vec_set_length(&front_published_camera_003E2258, &front_published_camera_003E2258, orbit->unk_40);
            vec_add_ab(&front_published_camera_003E2258, &front_published_camera_003E2258, &orbit->unk_10);
        }
    }
    vec_sub_ba(&front_published_camera_003E2258, &front_published_camera_003E2258, &orbit->unk_10);
    vec_rotate_axis(&front_published_camera_003E2258, &front_published_camera_003E2258, &orbit->unk_30, scale * orbit->unk_48 * orbit->unk_44);
    vec_add_ba(&front_published_camera_003E2258, &front_published_camera_003E2258, &orbit->unk_10);
    vec3_lerp(orbit, orbit, hero_position, orbit->unk_4C * 0.02399998903274536f);
    camera_look_at((f32 *)orbit);
}
/* localdecomp:end func_003E3AB0 */
