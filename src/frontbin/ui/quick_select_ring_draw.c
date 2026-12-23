#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/quick_select_ring_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u8 pad[0x58]; s32 w; s32 h; union { s32 flags; u8 c; } u; } S_38EDE8;
extern s32 quick_select_page;
extern u8 item_weapon_rows[];
extern s32 hud_apply_anchor(S_38EDE8 *p, s32 *x, s32 *y);

typedef struct {
    u8 pad0[0x64];
    s32 f64;
    u8 pad68[4];
    s32 f6C;
    u8 st[4];
    s32 f74;
    s32 f78;
    s32 f7C;
} O_38F3F8;
typedef struct {
    u8 pad0[0x148];
    f32 f148;
    f32 f14C;
    u8 pad150[0x1C0 - 0x150];
    s32 f1C0;
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
    u8 pad1D0[8];
    s32 f1D8;
} PAD_38F3F8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} E_38F3F8;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x84 - 0x14];
    u16 f84;
    u8 pad86[4];
    u16 f8A;
    u8 pad8C[0xF0 - 0x8C];
} QuickSelectWeaponRow;
typedef struct { u8 pad[0xB6]; u8 b; } B6_38F3F8;
typedef struct { u8 pad0[0x1228]; s32 f1228; u8 pad122C[0x25F8 - 0x122C]; s32 f25F8; } W_38F3F8;
typedef struct { u8 pad0[0xF0]; u16 fF0; u8 padF2[2]; u32 fF4; s32 fF8; } X_38F3F8;
extern s32 D_0031D050[];
extern u8 game_settings[];
extern s32 D_001D5C98;
extern s32 quick_select_second_ring_timer;
extern u8 quick_select_released;
extern f32 quick_select_stick_offset;
extern s32 quick_select_page;
extern PAD_38F3F8 *pad_player;
extern u8 quick_select_input_delay[];
extern s32 front_ring_slot_count_0038F3F8;
extern s32 ring_slot_tables_0038F3F8;
extern volatile s32 quick_select_default_left;
extern volatile s32 quick_select_default_right;
extern volatile s32 quick_select_default_up;
extern volatile s32 quick_select_default_down;
extern u8 item_weapon_rows_short[];
extern QuickSelectWeaponRow weapon_table_0038F3F8[];
extern s16 front_disc_read_state[];
extern u8 hero[];
extern u8 usage_records[];
extern s32 item_ammo_short[];
extern u32 play_time_ticks;
extern s32 front_ring_closed_timer;
extern s32 ring_closed_selection;
extern s32 ring_closed_frame;
extern s32 frame_counter;
extern s32 quick_select_pause_active(void);
extern void quick_select_pause_start_countdown_front(void);
extern void quick_select_pause_close(void);
extern void weapon_panel_reset_wheel_front(void *, s32);
extern s32 pad_button_for(s32, s32);
extern s32 level_sound_play(s32, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_wrap_front(f32);
extern void disc_read_cancel(void);
extern s32 gadget_is_ready(s32);
extern void gadget_prefetch(s32);
extern s32 func_00381CA8(s32);
extern s32 func_00381D70(s32);
extern s32 remove_hud_item(s32);
#define ROW_38F3F8 ((E_38F3F8 *)((s32 *)D_001D9EF0_0038F3F8)[D_001D5CAC])
/* localdecomp:start func_00394620 */
typedef struct {
    u8 pad0[0x50];
    s32 x;
    s32 y;
    s32 f58;
    u8 pad5C[0x70 - 0x5C];
    u8 st[2];
    u8 pad72[2];
    s32 sel;
} QuickSelectRing;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 id;
} QuickSelectSlot;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x44 - 2];
    s16 msg;
    u8 pad46[0x68 - 0x46];
    s32 f68;
    u8 pad6C[0x84 - 0x6C];
    u16 f84;
    u8 pad86[0xF0 - 0x86];
} __attribute__((aligned(16))) T_00394620;
extern s32 front_ring_slot_count[];
extern s32 front_ring_slot_count_00394620;
extern QuickSelectSlot **ring_slot_tables_00394620;
extern s32 quick_select_page;
extern s32 gui_memory_map;
extern s32 font_current_index;
extern s32 D_0031D050[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern s32 item_xp[];
extern T_00394620 weapon_table_00394620[];
extern char quick_select_ammo_format[];
extern s32 quick_select_xp_bar_left;
extern s32 quick_select_xp_bar_top;
extern s32 quick_select_xp_bar_right;
extern s32 quick_select_xp_bar_bottom;
extern s32 quick_select_name_max_width;
extern f32 quick_select_name_min_scale;
extern s32 quick_select_name_y_offset;
__asm__(".extern D_001D5CAC, 4");
__asm__(".extern D_001D5C78, 4");
__asm__(".extern D_001D55E8, 4");
__asm__(".extern D_001D5D68, 4");
__asm__(".extern D_001D5D78, 4");
__asm__(".extern D_001D5D7C, 4");
__asm__(".extern D_001D5D80, 4");
extern void weapon_panel_set_highlight(u8 *, s32, f32);
extern s32 quick_select_request_is_done_front(void);
extern s32 libc_sprintf(void *, char *, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 font_draw_centered(s32, s32, unsigned long, void *, s32);
extern s32 func_00381D80_00394620(s32, s32);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern s32 text_get(s32);
extern s32 libc_strlen(u8 *);
extern void font_select(s32);
extern void text_fit_scale_forward(u8 *, s32, s32, f32);
extern void font_color_codes_off(void);
extern void font_color_codes_on(void);
extern void font_draw_centered_fitted(s32, s32, unsigned long, u8 *, s32, s32, f32);

/* Draws the quick-select ring's details for the selected weapon: ammo, XP bar, name (split over
   two lines at a hyphen or space) and level text, and drives the ring's highlight and alpha.
   Returns the widget's width. */
s32 quick_select_ring_draw(QuickSelectRing *ring) {
    s32 color;
    char buf[0x50];
    u8 *fade;
    T_00394620 weapon_row;
    s32 x;
    s32 y;
    f32 open_fraction;
    f32 name_fraction;
    f32 text_fade;
    s32 ring_alpha;
    s32 i;
    s32 sel;
    s32 id;
    s32 saved_font;
    s32 n;
    s32 xp_needed;
    s32 has_level;
    f32 xp_needed_f;
    f32 xp;
    f32 xp_fraction;
    s32 level_start_xp;
    u32 shadow_color;
    u8 *name;
    u8 *second_line;
    s32 j;
    s32 name_length;
    s32 split_at;
    s32 name_y;
    s32 level_text;

    fade = ring->st;
    open_fraction = fade[0] * 0.125f;
    if (open_fraction > 1.0f) {
        open_fraction = 1.0f;
    } else if (open_fraction < 0.0f) {
        open_fraction = 0.0f;
    }
    name_fraction = fade[1] * 0.125f;
    if (name_fraction > 1.0f) {
        name_fraction = 1.0f;
    } else if (name_fraction < 0.0f) {
        name_fraction = 0.0f;
    }
    x = ring->x;
    y = ring->y;
    ring_alpha = open_fraction * 128.0f;
    hud_apply_anchor((S_38EDE8 *)ring, &x, &y);
    for (i = 0; i < front_ring_slot_count_00394620; i++) {
        if (ring->sel == i && ring_slot_tables_00394620[quick_select_page][i].f0 != 0 && gui_memory_map != 0) {
            f32 f = i;
            if (f > 7.0f) {
                f -= 8.0f;
            }
            {
                u8 *h = (u8 *)(gui_memory_map + 0x1FCA8);
                weapon_panel_set_highlight(h + 0x18A0, 1, f);
            }
        }
        if (ring_slot_tables_00394620[quick_select_page][i].f0 != 0 && gui_memory_map != 0) {
            *(s32 *)(gui_memory_map + 0x24DD4) = quick_select_request_is_done_front() ? (s32)(ring_alpha * 0.5f) : 0;
        }
    }
    sel = ring->sel;
    if (sel >= 0 && ring_slot_tables_00394620[quick_select_page][sel].f0 != 0 && D_0031D050[0] == 0) {
        id = ring_slot_tables_00394620[0][sel].id;
        text_fade = open_fraction * name_fraction;
        if (weapon_table_00394620[item_weapon_rows[id]].b0 != 0) {
            if (weapon_table_00394620[item_weapon_rows[id]].f84 != 0) {
                n = item_ammo[id];
                libc_sprintf(buf, quick_select_ammo_format, n);
                {
                    s32 c;
                    u32 al;
                    if (n != 0) {
                        c = colour_lerp(0x8066CCFF, 0x8066CCFF, text_fade);
                    } else {
                        c = colour_lerp(0x004040FF, 0x804040FF, text_fade);
                    }
                    al = c & 0xFF000000;
                    if (al > 0x80000000) {
                        al = 0x80000000;
                    }
                    font_draw_centered(x + 0x6B, y + 0x79, al, buf, -1);
                    font_draw_centered(x + 0x69, y + 0x77, c, buf, -1);
                }
            }
            n = weapon_table_00394620[item_weapon_rows[id]].b1;
            xp_needed = weapon_table_00394620[item_weapon_rows[id]].f68;
            has_level = n != 0;
            if (xp_needed != 0 || has_level) {
                xp_needed_f = xp_needed;
                xp = item_xp[id] >> 5;
                xp_fraction = 0.0f;
                if (xp_needed > 0) {
                    if (xp_needed_f != 0.0f) {
                        level_start_xp = 0;
                        if (n != 0) {
                            func_00381D80_00394620(id, n - 1);
                            level_start_xp = weapon_table_00394620[item_weapon_rows[id]].f68;
                            func_00381D80_00394620(id, n);
                        }
                        xp_fraction = (xp - level_start_xp) / (xp_needed_f - level_start_xp);
                    }
                } else {
                    xp_fraction = 1.0f;
                }
                {
                    s32 bar_top = quick_select_xp_bar_top + 0x86;
                    s32 bar_bottom = quick_select_xp_bar_bottom + 0x86;
                    s32 bar_left = quick_select_xp_bar_left + 0x69;
                    s32 bar_right = quick_select_xp_bar_right + 0x69;
                    fx_screen_rect(y + bar_top, y + bar_bottom, x + bar_left, x + bar_right + (s32)(xp_fraction * 92.0f), 0x706EC8FF);
                }
            }
        }
        split_at = 0;
        color = colour_lerp(0x8066CCFF, 0x8066CCFF, text_fade);
        weapon_row = weapon_table_00394620[item_weapon_rows[ring_slot_tables_00394620[quick_select_page][sel].id]];
        name = (u8 *)text_get(weapon_row.msg);
        name_length = libc_strlen(name);
        if (name != 0 && name_length != 0) {
            second_line = name;
            for (j = 0; j < name_length; j++) {
                second_line++;
                if (*second_line == '-') {
                    second_line++;
                    split_at = j + 2;
                    break;
                }
            }
            if (split_at == 0) {
                second_line = name;
                for (j = 0; j < name_length; j++) {
                    second_line++;
                    if (*second_line == ' ') {
                        second_line++;
                        split_at = j + 1;
                        break;
                    }
                }
            }
            shadow_color = color & 0xFF000000;
            if (shadow_color > 0x80000000) {
                shadow_color = 0x80000000;
            }
            name_y = y + 0x50;
            if (split_at != 0) {
                name_y = y + 0x40;
            }
            saved_font = font_current_index;
            font_select(1);
            level_text = -1;
            if (weapon_row.b0 != 0) {
                switch (weapon_row.b1) {
                case 0: level_text = 0x18B8; break;
                case 1: level_text = 0x18B9; break;
                case 2: level_text = 0x18BA; break;
                case 3: level_text = 0x18BB; break;
                case 4: level_text = 0x18BC; break;
                case 5: level_text = 0x18BD; break;
                case 6: level_text = 0x18BE; break;
                case 7: level_text = 0x18BF; break;
                }
            }
            if (level_text != -1) {
                font_select(0);
                font_draw_centered(x + 0x6B, quick_select_name_y_offset + name_y - 0xE, shadow_color, (void *)text_get(level_text), -1);
                {
                    s32 o = quick_select_name_y_offset - 0x10;
                    font_draw_centered(x + 0x69, name_y + o, color, (void *)text_get(level_text), -1);
                }
                font_select(1);
            }
            if (split_at != 0) {
                text_fit_scale_forward(name, split_at, 0x50, 0.8f);
                font_color_codes_off();
                font_draw_centered_fitted(x + 0x6B, name_y + quick_select_name_y_offset + 2, shadow_color, name, split_at, quick_select_name_max_width, quick_select_name_min_scale);
                font_color_codes_on();
                font_draw_centered_fitted(x + 0x69, name_y + quick_select_name_y_offset, color, name, split_at, quick_select_name_max_width, quick_select_name_min_scale);
                name_y += 0x10;
                text_fit_scale_forward(second_line, -1, 0x50, 0.8f);
                font_color_codes_off();
                font_draw_centered_fitted(x + 0x6B, name_y + quick_select_name_y_offset + 2, shadow_color, second_line, -1, quick_select_name_max_width, quick_select_name_min_scale);
                font_color_codes_on();
                font_draw_centered_fitted(x + 0x69, name_y + quick_select_name_y_offset, color, second_line, -1, quick_select_name_max_width, quick_select_name_min_scale);
            } else {
                font_color_codes_off();
                font_draw_centered_fitted(x + 0x6B, name_y + quick_select_name_y_offset + 2, shadow_color, name, -1, quick_select_name_max_width, quick_select_name_min_scale);
                font_color_codes_on();
                font_draw_centered_fitted(x + 0x69, name_y + quick_select_name_y_offset, color, name, -1, quick_select_name_max_width, quick_select_name_min_scale);
            }
            font_select(saved_font);
        }
    }
    return ring->f58;
}
/* localdecomp:end func_00394620 */
