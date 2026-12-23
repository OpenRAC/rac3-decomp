#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_scene_highlight_set.h"

typedef struct { int a, b, c; } T;

/* declared by functions of L39_0067A788.c, which this file was cut from */
extern void ucs2_to_charset(u8 *, u8 *);

/* localdecomp:start func_L39_0067D410 */
/*
 * mp_scene_highlight_set: Places the three bar elements 0x450023 (the main bar at x, y with
 * size w by h) and 0x450024 / 0x450025 (its upper and lower caps at y minus and plus dy, half
 * size, the lower one flipped) of the GUI scene built by `mp_text_list_scene_setup`, shows them, gives
 * them blend, flags 3, 3 and the tint 0x332299DE (the caps a half mix with 0x2299DE). The blend
 * is the width plus `mp_highlight_blend_bias` times `mp_highlight_blend_scale`, limited to 0..1. The top and bottom
 * arguments are not used.
 */
__asm__(".extern D_L39_00247A80, 16");
__asm__(".extern D_L39_00247A84, 16");
__asm__(".extern D_L39_00247A88, 16");
__asm__(".extern D_L39_00247A8C, 16");
extern f32 mp_highlight_cap_offset_x;
extern f32 mp_highlight_cap_offset_y;
extern f32 mp_highlight_blend_scale;
extern f32 mp_highlight_blend_bias;
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_model_set_frame(s32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);

void mp_scene_highlight_set(f32 x, f32 y, f32 w, f32 h, f32 dy, s32 top, s32 bottom) {
    s32 cap_colour;
    f32 blend;

    gui_element_set_flags(0x450023, 1, 1);
    gui_element_set_flags(0x450024, 1, 0);
    gui_element_set_flags(0x450025, 1, 0);
    gui_element_set_position(0x450023, x, y);
    gui_element_set_size(0x450023, w, h);
    gui_element_set_position(0x450024, x + mp_highlight_cap_offset_x, (y - dy) + mp_highlight_cap_offset_y);
    gui_element_set_position(0x450025, x + mp_highlight_cap_offset_x, (y + dy) + mp_highlight_cap_offset_y);
    gui_element_set_size(0x450024, 0.5f, 0.5f);
    gui_element_set_size(0x450025, 0.5f, -0.5f);
    blend = (w + mp_highlight_blend_bias) * mp_highlight_blend_scale;
    if (blend > 1.0f) {
        blend = 1.0f;
    } else if (blend < 0.0f) {
        blend = 0.0f;
    }
    gui_model_set_frame(0x450024, blend);
    gui_model_set_frame(0x450025, blend);
    cap_colour = colour_lerp(0x332299DE, 0x2299DE, 0.5f);
    gui_element_set_colour(0x450024, cap_colour);
    gui_element_set_colour(0x450023, 0x332299DE);
    gui_element_set_colour(0x450025, cap_colour);
    gui_l01_element_set_alignment(0x450023, 3, 3);
    gui_l01_element_set_alignment(0x450024, 3, 3);
    gui_l01_element_set_alignment(0x450025, 3, 3);
}
/* localdecomp:end func_L39_0067D410 */

/* localdecomp:start func_L39_0067D658 */
/*
 * Releases GUI slots 0 and 1 of the menu's GUI manager (`gui_slot_release_mp`) and runs
 * `mp_image_buffers_free`.
 */
void gui_slot_release_mp(s32);
void mp_image_buffers_free();

void mp_menu_gui_release(void) {
    gui_slot_release_mp(0);
    gui_slot_release_mp(1);
    mp_image_buffers_free();
}
/* localdecomp:end func_L39_0067D658 */

/* localdecomp:start func_L39_0067D688 */
/*
 * Updates the text element 0x450010 of the scene built by `mp_text_list_scene_setup`. It looks up the
 * entry `mp_net_config_selected` of the table `mp_net_config_list` (`ez_net_cnf_get_combination`); if the entry's first word
 * is not negative its name (at +0x88) is shown in the element, otherwise the element is cleared
 * and hidden.
 */
typedef struct { s32 f0; u8 pad[0x84]; s32 f88; } S_0067D688;
extern S_0067D688 *ez_net_cnf_get_combination(void *, s32);
extern s32 gui_element_set_text(s32, s32);
__asm__(".extern D_L39_0024D110, 16");
extern s32 mp_net_config_selected;
extern u8 mp_net_config_list[];
__asm__(".extern D_001DB1C8_sda, 4");
extern f32 D_001DB1C8_sda;
__asm__(".extern D_L39_002468DC, 16");
extern f32 mp_net_config_name_y;

void mp_net_config_name_update(void) {
    S_0067D688 *entry = ez_net_cnf_get_combination(mp_net_config_list, mp_net_config_selected);

    gui_element_set_position(0x450010, D_001DB1C8_sda, mp_net_config_name_y);
    gui_l01_element_set_alignment(0x450010, 3, 3);
    gui_element_set_colour(0x450010, 0x8066CCFF);
    if (entry->f0 >= 0) {
        gui_element_set_text(0x450010, (s32)&entry->f88);
        gui_element_set_flags(0x450010, 1, 1);
    } else {
        gui_element_set_text(0x450010, 0);
        gui_element_set_flags(0x450010, 1, 0);
    }
}
/* localdecomp:end func_L39_0067D688 */

/* localdecomp:start func_L39_0067D758 */
/*
 * mp_net_setup_update: Per-frame update of the network start-up screen, the scene made by
 * `mp_text_list_scene_setup`. First it fades the scene in or out (`mp_menu_transition_time`, tint `mp_menu_fade_colour`)
 * and, when fading out is done, leaves the screen through `game_mode_push_mp` (10 when the state
 * is 12, else 12 with the entry mode `mp_menu_entry_mode` reset to 0). Then it runs a state machine
 * on `mp_net_setup_state`: states 1 to 10 check the memory card (`mp_card_poll`), look for the saved
 * network configurations (`ez_net_cnf_get_combination_list`, `ez_net_cnf_get_properties`, `mp_ez_net_ctl_set_properties` and the entry tables),
 * let the player pick one with the pad and apply it (`ez_net_ctl_get_status`), and time the steps with
 * the clock (`mp_milliseconds`). State 11 shows the message that was copied into the text
 * buffer `mp_net_setup_message` (an error from `text_get`'s text table) and waits for a button,
 * state 12 closes the screen, and 13 is the entry list. The message numbers come from the table
 * `mp_net_setup_strings`.
 */
typedef struct { s32 f0; s32 f4; u8 f8[0x40]; u8 f48[0x40]; u8 f88[0x40]; } MpNetConfig;
__asm__(".extern D_001DB154_sda, 4");
__asm__(".extern D_001DB1F8_sda, 4");
__asm__(".extern D_001DB158_sda, 4");
__asm__(".extern D_001DB15C_sda, 4");
__asm__(".extern D_001DB160_sda, 4");
__asm__(".extern D_001DB164_sda, 4");
__asm__(".extern D_001DB168_sda, 4");
__asm__(".extern D_001DB16C_sda, 4");
__asm__(".extern D_001DB170_sda, 4");
__asm__(".extern D_001DB171_sda, 4");
__asm__(".extern D_001DB1D0_sda, 4");
__asm__(".extern D_001DB1D4_sda, 4");
__asm__(".extern D_001DB1D8_sda, 4");
__asm__(".extern D_001DB1DC_sda, 4");
typedef struct { u8 pad[0x1C4]; s32 f1C4; } MpPad;
extern s32 mp_pending_game_mode;
extern f32 mp_menu_transition_time;
extern u8 mp_menu_transition_pending;
extern s32 mp_menu_fade_colour;
extern s32 mp_menu_entry_mode;
extern MpPad *mp_active_pad;
extern s32 mp_net_config_selected;
extern s32 mp_net_config_count;
typedef struct { char s[8]; s32 id[11]; } MpNetSetupStrings;
extern MpNetSetupStrings mp_net_setup_strings_0067D758 __attribute__((section(".sdata")));
typedef struct { u8 message[0x28]; s32 a; s32 error_code; s32 state; } MpNetInterfaceStatus;
extern MpNetInterfaceStatus D_L39_0024D118_0067D758 __attribute__((section(".sdata")));
extern f32 mp_text_screen_width;
extern s32 mp_menu_frame_count_l39;
extern u8 mp_net_cnf_name[];
extern char mp_net_title_format[];
extern char mp_net_setup_strings[];
extern char mp_text_list_rows[];
extern char mp_net_message_box_text[];
extern u8 mp_net_config_list[];
extern u8 mp_net_config_properties[];
extern char mp_net_setup_message[];
extern char mp_net_config_name[];
extern s32 mp_first_card_type[];
extern s32 mp_net_setup_state;
extern s32 D_001DB1F8_sda;
extern s32 D_001DB158_sda;
extern s32 D_001DB15C_sda;
extern s32 D_001DB160_sda;
extern s32 D_001DB164_sda;
extern s32 mp_net_timer_start_tick;
extern s32 D_001DB16C_sda;
extern u8 D_001DB170_sda;
extern u8 D_001DB171_sda;
extern f32 D_001DB1D0_sda;
extern f32 D_001DB1D4_sda;
extern f32 D_001DB1D8_sda;
extern s32 D_001DB1DC_sda;
extern f32 approach_float(f32 *, f32, f32);
extern s32 gui_element_set_rotation(s32, f32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern void func_L01_00518670(s32, s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern s32 level_sound_play_mp(s32, s32, void *);
extern void gui_element_get_rect_mp(s32, char *);
extern f32 fast_sin(f32);
extern void font_select(s32);
extern s32 font_string_width(char *, s32, f32);
extern void gui_sources_update(void);
extern void ascii_to_charset_inplace_b(char *);
extern void mp_entry_alt(void);
extern s32 mp_milliseconds();
extern void mp_net_config_name_update(void);
extern void mp_scene_highlight_set(f32, f32, f32, f32, f32, s32, s32);
extern s32 mp_net_timer_start(void);
extern int mp_net_timer_elapsed(void);
extern s32 mp_sprintf(char *, char *, ...);
extern void *mp_strcpy(void *, void *);
extern s32 mp_strlen(char *);
extern void mp_strncpy(void *, void *, s32);
extern void mp_flush_cache(s32);
extern s32 ez_net_cnf_get_combination_list(void *, s32, void *);
extern s32 ez_net_cnf_get_properties(void *, void *, void *);
extern s32 mp_ez_net_ctl_set_properties(void *);
extern void ez_net_ctl_up_interface(void);
extern void ez_net_ctl_get_status(void *, void *, s32);
extern char *text_get(s32);

void mp_net_setup_update(void) {
    char message[0x100];
    MpNetConfig *config;
    u8 *name;
    s32 now, card_type, config_count, entry_no, waited, time_now, started, since_start, next_mode, text_colour, tint, pressed, found, i, candidate, text_len, blink_frame;
    f32 y, angle;
    char *entry_text, *pc;
    s32 id, text_id;

    if (mp_pending_game_mode == -2) {
        if (mp_menu_transition_pending != 0) {
            approach_float(&mp_menu_transition_time, 0.0f, 0.07792208f);
        } else {
            approach_float(&mp_menu_transition_time, 1.0f, 0.07792208f);
        }
        tint = colour_lerp(mp_menu_fade_colour & 0xFFFFFF, mp_menu_fade_colour, mp_menu_transition_time);
        gui_element_set_colour(0x450001, tint);
        gui_element_set_colour(0x450002, tint);
        if (mp_menu_transition_pending != 0) {
            if (mp_menu_transition_time == 0.0f) {
                if (mp_net_setup_state == 12) {
                    next_mode = 10;
                    mp_pending_game_mode = -2;
                } else {
                    mp_menu_entry_mode = 0;
                    mp_pending_game_mode = -2;
                    next_mode = 12;
                }
                game_mode_push_mp(next_mode, 2, 0, 0, 0);
            }
            return;
        }
    }
    gui_element_set_flags(0x450026, 1, 0);
    name = mp_net_cnf_name;
    D_001DB1DC_sda++;
    switch (mp_net_setup_state) {
    case 1:
        if (D_001DB171_sda != 0) {
            D_001DB171_sda = 0;
            mp_net_setup_state = 3;
        } else {
            D_001DB171_sda = 0;
            mp_net_setup_state = 2;
        }
        break;
    case 2:
        now = mp_milliseconds();
        card_type = mp_first_card_type[0];
        if (card_type != 2) {
            D_001DB164_sda = 0;
            mp_sprintf(mp_net_setup_message, text_get(mp_net_setup_strings_0067D758.id[1]), 1);
            mp_net_setup_state = 11;
            D_001DB158_sda = 2;
            D_001DB160_sda = 13;
            D_001DB15C_sda = 0;
            break;
        }
        if (D_001DB164_sda == 0 || now - D_001DB164_sda > 1000) {
            D_001DB164_sda = now;
            mp_net_config_count = config_count = ez_net_cnf_get_combination_list(name, 6, mp_net_config_list);
            if (config_count > 0) {
                mp_net_setup_state = 3;
            } else {
                if (config_count == -15) {
                    mp_strcpy(mp_net_setup_message, text_get(mp_net_setup_strings_0067D758.id[2]));
                    mp_net_setup_state = 11;
                    D_001DB158_sda = 2;
                    D_001DB160_sda = 13;
                    D_001DB15C_sda = 0;
                } else if (config_count == 0) {
                    mp_strcpy(mp_net_setup_message, text_get(mp_net_setup_strings_0067D758.id[0]));
                    mp_net_setup_state = 11;
                    D_001DB158_sda = 2;
                    D_001DB160_sda = 13;
                    D_001DB15C_sda = 0;
                } else {
                    mp_sprintf(mp_net_setup_message, text_get(mp_net_setup_strings_0067D758.id[3]), 1);
                    mp_net_setup_state = 11;
                    D_001DB158_sda = 2;
                    D_001DB160_sda = 13;
                    D_001DB15C_sda = 0;
                }
            }
        }
        break;
    case 3:
        if (mp_first_card_type[0] == 2) {
            mp_net_config_selected = -1;
            for (entry_no = 1; entry_no < 5; entry_no++) {
                if (ez_net_cnf_get_combination(mp_net_config_list, entry_no)->f0 >= 0) {
                    mp_net_config_selected = entry_no;
                    break;
                }
            }
            if (mp_net_config_selected >= 0) {
                mp_net_setup_state = 4;
            } else {
                mp_sprintf(mp_net_setup_message, text_get(D_001DB1F8_sda));
                mp_net_setup_state = 11;
                D_001DB15C_sda = 3;
                D_001DB160_sda = 13;
                D_001DB158_sda = 0;
            }
        } else {
            mp_sprintf(mp_net_setup_message, text_get(mp_net_setup_strings_0067D758.id[8]));
            mp_net_setup_state = 11;
            D_001DB158_sda = 2;
            D_001DB160_sda = 13;
            D_001DB15C_sda = 0;
        }
        break;
    case 4:
        if (mp_first_card_type[0] != 2) {
            mp_net_setup_state = 2;
            break;
        }
        mp_net_config_name_update();
        pressed = mp_active_pad->f1C4;
        if (pressed & 0x4000) {
            level_sound_play_mp(3, 0, 0);
            found = 0;
            for (i = 1; i < 5; i++) {
                candidate = mp_net_config_selected + i;
                if (candidate >= 5) {
                    candidate -= 4;
                }
                if (ez_net_cnf_get_combination(mp_net_config_list, candidate)->f0 >= 0) {
                    mp_net_config_selected = candidate;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                mp_strcpy(mp_net_setup_message, text_get(mp_net_setup_strings_0067D758.id[0]));
                mp_net_setup_state = 11;
                D_001DB15C_sda = 3;
                D_001DB160_sda = 13;
                D_001DB158_sda = 0;
            }
        } else if (pressed & 0x1000) {
            level_sound_play_mp(3, 0, 0);
            found = 0;
            for (i = 1; i < 5; i++) {
                candidate = mp_net_config_selected - i;
                if (candidate <= 0) {
                    candidate += 4;
                }
                if (ez_net_cnf_get_combination(mp_net_config_list, candidate)->f0 >= 0) {
                    mp_net_config_selected = candidate;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                mp_strcpy(mp_net_setup_message, text_get(mp_net_setup_strings_0067D758.id[0]));
                mp_net_setup_state = 11;
                D_001DB15C_sda = 3;
                D_001DB160_sda = 13;
                D_001DB158_sda = 0;
            }
        } else if (pressed & 0x840) {
            mp_net_setup_message[0] = 0;
            mp_text_list_rows[0] = 0;
            level_sound_play_mp(4, 0, 0);
            mp_net_setup_state = 5;
        } else if (pressed & 0x10) {
            level_sound_play_mp(0x17, 0, 0);
            mp_net_setup_state = 13;
        } else if (pressed & 0x80) {
            level_sound_play_mp(4, 0, 0);
            mp_entry_alt();
        }
        break;
    case 5:
        config = (MpNetConfig *)ez_net_cnf_get_combination(mp_net_config_list, mp_net_config_selected);
        if (config != 0) {
            mp_strncpy(mp_net_config_name, config->f88, 0x31);
            mp_net_config_name[0x32] = 0;
        }
        if (ez_net_cnf_get_properties(name, config->f8, mp_net_config_properties) < 0) {
            mp_strcpy(mp_net_setup_message, text_get(mp_net_setup_strings_0067D758.id[4]));
            mp_net_setup_state = 11;
            D_001DB15C_sda = 5;
            D_001DB160_sda = 13;
            D_001DB158_sda = 0;
        } else {
            mp_net_setup_state = 6;
        }
        break;
    case 6:
        mp_net_setup_state = 7;
        break;
    case 7:
        time_now = mp_milliseconds();
        started = mp_net_timer_start_tick;
        since_start = started < 0 ? 3000 : time_now - started;
        if (since_start >= 3000) {
            D_001DB16C_sda = time_now;
            mp_flush_cache(0);
            if (mp_ez_net_ctl_set_properties(mp_net_config_properties) == -1) {
                mp_sprintf(mp_net_setup_message, text_get(mp_net_setup_strings_0067D758.id[5]), mp_net_config_name);
                mp_net_setup_state = 11;
                D_001DB158_sda = 1;
                D_001DB160_sda = 13;
                D_001DB15C_sda = 0;
            } else {
                ez_net_ctl_up_interface();
                mp_net_setup_state = 8;
            }
        }
        break;
    case 8:
        waited = mp_milliseconds() - D_001DB16C_sda;
        ez_net_ctl_get_status(&D_L39_0024D118_0067D758, mp_net_setup_message, 0x100);
        ascii_to_charset_inplace_b(mp_net_setup_message);
        if (D_L39_0024D118_0067D758.a == 4) {
            if (D_L39_0024D118_0067D758.error_code == 0) {
                mp_strcpy(mp_net_setup_message, text_get(0x1285));
            } else if (D_L39_0024D118_0067D758.error_code == -302) {
                mp_strcpy(mp_net_setup_message, text_get(0x1281));
            } else {
                mp_strcpy(mp_net_setup_message, text_get(0x1281));
            }
        }
        if (D_L39_0024D118_0067D758.state == 3) {
            mp_net_setup_state = 12;
        } else if (D_L39_0024D118_0067D758.state == 5) {
            mp_net_setup_state = 9;
            D_001DB15C_sda = 7;
            D_001DB160_sda = 13;
            D_001DB158_sda = 0;
            D_001DB170_sda = 0;
        } else if (waited > 30000) {
            mp_strcpy(mp_net_setup_message, text_get(mp_net_setup_strings_0067D758.id[6]));
            mp_net_setup_state = 9;
            D_001DB15C_sda = 7;
            D_001DB160_sda = 13;
            D_001DB170_sda = 1;
            D_001DB158_sda = 0;
        }
        if (mp_active_pad->f1C4 & 0x10) {
            level_sound_play_mp(0x17, 0, 0);
            mp_net_setup_state = 9;
            D_001DB158_sda = 13;
        }
        break;
    case 9:
        mp_net_timer_start();
        mp_net_setup_state = 10;
        break;
    case 10:
        ez_net_ctl_get_status(&D_L39_0024D118_0067D758, message, 0x100);
        if (D_001DB158_sda == 13) {
            mp_net_setup_state = 13;
        } else if (D_L39_0024D118_0067D758.state == 5 || mp_net_timer_elapsed() > 30000) {
            mp_net_setup_state = 11;
        }
        break;
    case 11:
        if ((D_001DB158_sda != 0 || D_001DB15C_sda != 0) && (mp_active_pad->f1C4 & 0x40)) {
            if (D_001DB158_sda != 0) {
                mp_net_setup_state = D_001DB158_sda;
                mp_net_setup_message[0] = 0;
                D_001DB158_sda = 0;
                D_001DB15C_sda = 0;
                D_001DB160_sda = 0;
            } else if (D_001DB15C_sda != 0) {
                mp_net_setup_state = D_001DB15C_sda;
                mp_net_setup_message[0] = 0;
                D_001DB158_sda = 0;
                D_001DB15C_sda = 0;
                D_001DB160_sda = 0;
            }
        } else if (D_001DB160_sda != 0 && (mp_active_pad->f1C4 & 0x10)) {
            level_sound_play_mp(0x17, 0, 0);
            mp_net_setup_message[0] = 0;
            mp_net_setup_state = D_001DB160_sda;
            D_001DB158_sda = 0;
            D_001DB15C_sda = 0;
            D_001DB160_sda = 0;
        } else if (mp_active_pad->f1C4 & 0x80) {
            mp_entry_alt();
        }
        break;
    case 12:
    case 13:
        break;
    }
    for (id = 0x45000E; id <= 0x45001C; id++) {
        gui_element_set_flags(id, 1, 0);
        mp_text_list_rows[(id - 0x45000E) * 0x100] = 0;
    }
    gui_element_set_flags(0x45001E, 1, 0);
    gui_l01_element_set_alignment(0x45000E, 1, 3);
    gui_element_set_flags(0x45000C, 1, 0);
    switch (mp_net_setup_state) {
    case 1:
        mp_sprintf(mp_text_list_rows, mp_net_title_format, text_get(0x12C0));
        gui_element_set_flags(0x45000E, 1, 1);
        gui_l01_element_set_alignment(0x45000E, 3, 3);
        gui_element_set_position(0x45000E, 0.5f, 0.2f);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        gui_element_set_flags(0x45000A, 1, 0);
        break;
    case 2:
        mp_sprintf(mp_text_list_rows, mp_net_title_format, text_get(0x1193));
        gui_element_set_flags(0x45000E, 1, 1);
        gui_element_set_position(0x45000E, 0.1f, 0.2f);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        gui_element_set_flags(0x45000A, 1, 0);
        break;
    case 3:
        mp_sprintf(mp_text_list_rows, mp_net_title_format, text_get(0x1193));
        gui_element_set_flags(0x45000E, 1, 1);
        gui_element_set_position(0x45000E, 0.15f, 0.2f);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        gui_element_set_flags(0x45000A, 1, 0);
        break;
    case 4:
        gui_element_set_flags(0x450026, 1, 1);
        mp_sprintf(mp_text_list_rows, text_get(0x1194));
        gui_l01_element_set_alignment(0x45000E, 3, 3);
        gui_element_set_flags(0x45000E, 1, 1);
        gui_element_set_flags(0x45000E, 0x40, 1);
        gui_element_set_position(0x45000E, 0.5f, 0.2f);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        gui_element_set_size(0x45001F, 0.82f, D_001DB1D8_sda);
        gui_element_set_text(0x45000A, (s32)text_get(0x124));
        gui_element_set_flags(0x45000A, 1, 1);
        gui_element_set_flags(0x450010, 1, 1);
        font_select(1);
        for (i = 1; i < 5; i++) {
            y = ((f32)(i - 1) - 1.5f) * (D_001DB1D8_sda - 0.02f) * 0.25f + 0.5f;
            text_id = i + 0x450010;
            config = (MpNetConfig *)ez_net_cnf_get_combination(mp_net_config_list, i);
            if (config->f0 >= 0) {
                if (i < 4) {
                    gui_element_set_position(i + 0x45001F, 0.5f,
                                      ((f32)(i - 1) + 0.5f - 1.5f) * (D_001DB1D8_sda - 0.02f) * 0.25f + 0.5f);
                }
                if (i == mp_net_config_selected) {
                    mp_scene_highlight_set(0.5f, y, 0.8f, D_001DB1D0_sda, D_001DB1D4_sda, i >= 2, i < 4);
                    blink_frame = D_001DB1DC_sda % 40;
                    text_colour = colour_lerp(0x8066CCFF, 0x80FFFFFF, fast_sin((f32)blink_frame * 3.1415927f / 20.0f) * 0.5f + 0.5f);
                } else {
                    text_colour = 0x8066CCFF;
                }
                gui_element_set_colour(text_id, text_colour);
                gui_element_set_font(text_id, 1);
                gui_element_set_position(text_id, 0.12f, y);
                entry_text = &mp_text_list_rows[0x200] + (i << 8);
                mp_sprintf(entry_text, mp_net_setup_strings, i, config->f48);
                text_len = mp_strlen(entry_text);
                if ((f32)font_string_width(entry_text, text_len, 1.0f) * (1.0f / mp_text_screen_width) > 0.76f) {
                    do {
                        entry_text[text_len - 1] = '.';
                        entry_text[text_len] = '.';
                        entry_text[text_len + 1] = '.';
                        entry_text[text_len + 2] = 0;
                        text_len--;
                    } while ((f32)font_string_width(entry_text, mp_strlen(entry_text), 1.0f) * (1.0f / mp_text_screen_width) > 0.76f);
                }
                gui_element_get_rect_mp(text_id, message);
                gui_element_set_flags(text_id, 1, 1);
            } else {
                if (i < 4) {
                    gui_element_set_position(i + 0x45001F, 0.5f, 2.0f);
                }
                gui_element_set_colour(text_id, 0x8066CCFF);
                gui_element_set_position(text_id, 0.15f, (f32)(i - 1) * 0.05f + 0.3f);
                gui_element_set_flags(text_id, 1, 0);
                mp_sprintf(&mp_text_list_rows[0x200] + (i << 8), text_get(mp_net_setup_strings_0067D758.id[10]), i);
            }
        }
        gui_element_set_colour(0x45001C, 0x8066CCFF);
        gui_l01_element_set_alignment(0x45001C, 3, 3);
        gui_element_set_position(0x45001C, 0.5f, 0.93f);
        gui_element_set_flags(0x45001C, 1, 1);
        gui_element_set_flags(0x45001C, 0x40, 1);
        gui_element_set_size(0x45001C, 0.9f, 0.9f);
        mp_sprintf(&mp_text_list_rows[0xE00], text_get(0x12C1));
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        angle = (f32)(mp_menu_frame_count_l39 % 60) * -6.2831855f / 60.0f + 3.1415927f;
        gui_element_set_flags(0x45000C, 1, 1);
        gui_element_set_rotation(0x45000C, angle);
        mp_sprintf(mp_text_list_rows, mp_net_setup_message);
        gui_element_set_flags(0x45000E, 1, 1);
        gui_element_set_position(0x45000E, 0.5f, 0.2f);
        gui_l01_element_set_alignment(0x45000E, 3, 3);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        gui_text_set_shrink_to_fit(0x45000E, 1);
        gui_text_set_fit(0x45000E, 0.8f, 0.0f);
        gui_element_set_flags(0x45000A, 1, 0);
        break;
    case 11:
        mp_sprintf(mp_text_list_rows, text_get(mp_net_setup_strings_0067D758.id[9]));
        gui_element_set_flags(0x45000E, 1, 1);
        gui_element_set_position(0x45000E, 0.15f, 0.2f);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        mp_sprintf(mp_net_message_box_text, mp_net_setup_message);
        gui_element_set_flags(0x45001E, 1, 1);
        gui_element_set_position(0x45001E, 0.5f, 0.3f);
        gui_element_set_size(0x45001E, 0.8f, 0.2f);
        func_L01_00518670(0x45001E, 1, 1);
        gui_element_set_font(0x45001E, 1);
        gui_element_set_colour(0x45001E, colour_lerp(0x80000000, 0x8066CCFF, 0.75f));
        gui_element_set_text(0x45000A, (s32)text_get(0x125D));
        gui_element_set_flags(0x45000A, 1, 1);
        gui_element_set_colour(0x45001C, 0x8066CCFF);
        gui_l01_element_set_alignment(0x45001C, 3, 3);
        gui_element_set_position(0x45001C, 0.5f, 0.93f);
        gui_element_set_flags(0x45001C, 1, 1);
        gui_element_set_flags(0x45001C, 0x40, 1);
        gui_element_set_size(0x45001C, 0.9f, 0.9f);
        mp_sprintf(&mp_text_list_rows[0xE00], text_get(0x12C1));
        break;
    case 12:
    case 13:
        break;
    }
    gui_sources_update();
    if (mp_net_setup_state == 13) {
        mp_menu_transition_pending = 1;
    } else if (mp_net_setup_state == 12) {
        mp_menu_transition_pending = 1;
    }
}
/* localdecomp:end func_L39_0067D758 */

/* localdecomp:start func_L39_0067EB98 */
/*
 * mp_net_timer_start: Stores the current tick (`mp_milliseconds`) in `mp_net_timer_start_tick`, runs
 * `ez_net_ctl_down_interface`, sets D_001A5DF0[0] to 2 and returns 0. The elapsed time is read with
 * mp_net_timer_elapsed (`mp_net_timer_elapsed`).
 */
void ez_net_ctl_down_interface();
s32 mp_milliseconds();
extern s32 D_001A5DF0[];
extern s32 mp_net_timer_start_tick;

s32 mp_net_timer_start(void) {
    mp_net_timer_start_tick = mp_milliseconds();
    ez_net_ctl_down_interface();
    D_001A5DF0[0] = 2;
    return 0;
}
/* localdecomp:end func_L39_0067EB98 */

/* localdecomp:start func_L39_0067EBD0 */
/*
 * mp_net_timer_elapsed: Returns the ticks since mp_net_timer_start (`mp_net_timer_start`), or 3000
 * if the timer was never started (`mp_net_timer_start_tick` negative).
 */
extern s32 mp_milliseconds(void);
extern s32 mp_net_timer_start_tick;
__asm__(".extern D_001DB168_sda, 4");

s32 mp_net_timer_elapsed(void) {
    s32 now = mp_milliseconds();
    s32 started = mp_net_timer_start_tick;
    return started < 0 ? 3000 : now - started;
}
/* localdecomp:end func_L39_0067EBD0 */

/* localdecomp:start func_L39_0067EC00 */
/*
 * Sets the calling thread's priority to 0x3C (`mp_change_thread_priority`) and keeps the previous one in
 * `mp_saved_thread_priority`, then runs `input_resume_polling`. `mp_keyboard_polling_stop` undoes it. Same code as rac4-decomp's
 * func_L00_00708228.
 */
extern int mp_get_thread_id(void);
extern int mp_change_thread_priority(int arg0, int arg1);
extern void input_resume_polling(void);
extern int mp_restore_thread_priority_sda;

/* from rac4-decomp's func_L00_00708228 */
void mp_keyboard_polling_start(void) {
    mp_restore_thread_priority_sda = mp_change_thread_priority(mp_get_thread_id(), 0x3C);
    input_resume_polling();
}
/* localdecomp:end func_L39_0067EC00 */

/* localdecomp:start func_L39_0067EC30 */
/*
 * mp_card_poll: Polls the memory card state for the network configuration load. It clears the
 * 0x18-byte result `mp_keyboard_event_count`. While no card handle is known (`mp_network_state`[4] is -1) it asks
 * the card library for one (`keyboard_assign`, `keyboard_open`). Otherwise it reads the card's
 * information (`keyboard_read_events`); if a file list exists it reads it (`keyboard_translate_events`) and its count,
 * and releases the buffer (`keyboard_get_held`). If the information call fails it closes the handle
 * (`keyboard_close`) and returns the result record. Otherwise it returns D_001E1A48.
 */
typedef struct MpKeyboardEventBuffer {
    u8 pad0[2];
    u16 count;
    u8 pad4[0xAC];
} MpKeyboardEventBuffer;

extern int mp_network_state[];
typedef struct S_0067EC30_D { int a; u8 pad[0x14]; } S_0067EC30_D;
__asm__(".extern D_L39_0024D158, 16");
extern int mp_keyboard_event_count;
extern int mp_keyboard_event_count_sda;
extern void *mp_memset(void *, s32, s32);
extern int keyboard_assign(int, void *);
extern void keyboard_open(int, int *);
extern int keyboard_read_events(int, MpKeyboardEventBuffer *);
extern void keyboard_translate_events(int, MpKeyboardEventBuffer *, int *);
extern void keyboard_get_held(int, void *);
extern int keyboard_close(int);

int mp_card_poll(void) {
    u8 held_keys[0x20];
    u8 device_info[0x10];
    MpKeyboardEventBuffer events;
    int index;

    /* The calls below are the USB keyboard library and `mp_network_state`[4] is the keyboard handle; no
       memory card is involved. */
    mp_memset(&mp_keyboard_event_count, 0, 0x18);
    if (mp_network_state[4] == -1) {
        if (keyboard_assign(0, device_info) == 0) {
            keyboard_open(0, &mp_network_state[4]);
        }
    } else if (keyboard_read_events(mp_network_state[4], &events) == 0) {
        if (events.count != 0) {
            keyboard_translate_events(mp_network_state[4], &events, &mp_keyboard_event_count);
            for (index = 0; index < events.count; index++) {
            }
            keyboard_get_held(mp_network_state[4], held_keys);
        }
    } else {
        keyboard_close(mp_network_state[4]);
        mp_network_state[4] = -1;
        return mp_keyboard_event_count;
    }
    return mp_keyboard_event_count_sda;
}
/* localdecomp:end func_L39_0067EC30 */

/* localdecomp:start func_L39_0067ED40 */
/*
 * The reverse of `mp_keyboard_polling_start`: closes the card handle in `mp_network_state`[4] (`keyboard_close`),
 * sets it to -1, runs `input_suspend_polling` and restores the thread priority saved in `mp_restore_thread_priority`.
 */
extern int mp_network_state[];
__asm__(".extern D_L39_0024D170, 16");
extern int mp_restore_thread_priority;
extern int keyboard_close(int);
extern void input_suspend_polling(void);
extern int mp_get_thread_id(void);
extern int mp_change_thread_priority(int, int);

void mp_keyboard_polling_stop(void) {
    int *keyboard_state = mp_network_state;
    keyboard_close(keyboard_state[4]);
    keyboard_state[4] = -1;
    input_suspend_polling();
    mp_change_thread_priority(mp_get_thread_id(), mp_restore_thread_priority);
}
/* localdecomp:end func_L39_0067ED40 */

/* localdecomp:start func_L39_0067ED90 */
/*
 * Calls `net_status_set_tables` with the three ints of entry i of the table `mp_net_status_table_sets` when i is
 * below 6.
 */
extern T mp_net_status_table_sets[];
extern void net_status_set_tables(int, int, int);
void mp_net_status_tables_set(unsigned int index) {
    if (index < 6) net_status_set_tables(mp_net_status_table_sets[index].a, mp_net_status_table_sets[index].b, mp_net_status_table_sets[index].c);
}
/* localdecomp:end func_L39_0067ED90 */

LINKER_REMNANT("asm/levels", func_L39_0067EDD8);
