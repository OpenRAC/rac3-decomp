#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0067D758 (src/levels/39_multiplayer_menu/L39_0067D410.c): 0.0779221 -> 0.0666667; one call less, and a call with two arguments where PAL passes three */
typedef struct { int a, b, c; } T;

/* declared by functions of L39_0067A788.c, which this file was cut from */

extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 fe_func_0038DBD8(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
typedef struct { s32 f0; u8 pad[0x84]; s32 f88; } S_0067D688;
extern S_0067D688 *func_00137008(void *, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 mp_net_config_selected_us;
extern u8 mp_net_config_list_us[];

/* localdecomp:start func_L39_0067AC48 */
typedef struct { s32 f0; s32 f4; u8 f8[0x40]; u8 f48[0x40]; u8 f88[0x40]; } MpNetConfig;
__asm__(".extern D_001DB134_sda, 4");
__asm__(".extern D_001DB1D8_sda, 4");
__asm__(".extern D_001DB138_sda, 4");
__asm__(".extern D_001DB13C_sda, 4");
__asm__(".extern D_001DB140_sda, 4");
__asm__(".extern D_001DB144_sda, 4");
__asm__(".extern D_001DB148_sda, 4");
__asm__(".extern D_001DB14C_sda, 4");
__asm__(".extern D_001DB150_sda, 4");
__asm__(".extern D_001DB151_sda, 4");
__asm__(".extern D_001DB1B0_sda, 4");
__asm__(".extern D_001DB1B4_sda, 4");
__asm__(".extern D_001DB1B8_sda, 4");
__asm__(".extern D_001DB1BC_sda, 4");
typedef struct { u8 pad[0x1C4]; s32 f1C4; } MpPad;
extern s32 mp_pending_game_mode_us;
extern f32 mp_menu_transition_time_us;
extern u8 mp_menu_transition_pending_us;
extern s32 mp_menu_fade_colour_us;
extern s32 mp_profiles_start_state_us;
extern MpPad *mp_active_pad_us;
extern s32 mp_net_config_selected_us;
extern s32 mp_net_config_count_us;
typedef struct { char s[8]; s32 id[11]; } MpNetSetupStrings;
extern MpNetSetupStrings D_L39_00246900_0067D758 __attribute__((section(".sdata")));
typedef struct { u8 buf[0x28]; s32 a; s32 b; s32 c; } MpNetInterfaceStatus;
extern MpNetInterfaceStatus D_L39_0024D118_0067D758 __attribute__((section(".sdata")));
extern f32 mp_text_screen_width_us;
extern s32 mp_menu_frame_count_l39_us;
extern u8 mp_net_cnf_name_us[];
extern char mp_net_title_format_us[];
extern char mp_net_setup_strings_us[];
extern char mp_text_list_rows_us[];
extern char mp_net_message_box_text_us[];
extern u8 mp_net_config_list_us[];
extern u8 mp_net_config_properties_us[];
extern char D_L39_00372940_0067AC48[];
extern char mp_net_config_name_us[];
extern s32 mp_first_card_type_us[];
extern s32 D_001DB134_sda;
extern s32 D_001DB1D8_sda;
extern s32 D_001DB138_sda;
extern s32 D_001DB13C_sda;
extern s32 D_001DB140_sda;
extern s32 D_001DB144_sda;
extern s32 D_001DB148_sda;
extern s32 D_001DB14C_sda;
extern u8 D_001DB150_sda;
extern u8 D_001DB151_sda;
extern f32 D_001DB1B0_sda;
extern f32 D_001DB1B4_sda;
extern f32 D_001DB1B8_sda;
extern s32 D_001DB1BC_sda;
extern f32 fe_func_003C4138(f32 *, f32, f32);
extern s32 gui_element_set_rotation(s32, f32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern void func_L01_00514680(s32, s32, s32);
extern s32 fe_func_003E7F20(s32, s32);
extern s32 fe_func_003E8898(s32, f32, f32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern s32 level_sound_play_mp(s32, s32, void *);
extern void gui_element_get_rect_mp(s32, char *);
extern f32 fe_func_0038D0B0(f32);
extern void fe_func_0038E150(s32);
extern s32 fe_func_0038E548(char *, s32, f32);
extern void gui_sources_update(void);
extern void func_U_L39_0067CE48(char *);
extern void mp_entry_alt(void);
extern s32 mp_milliseconds();
extern void mp_net_config_name_update(void);
extern void mp_scene_highlight_set(f32, f32, f32, f32, f32, s32, s32);
extern s32 mp_net_timer_start(void);
extern int mp_net_timer_elapsed(void);
extern s32 func_00120048(char *, char *, ...);
extern void *func_001206F4(void *, void *);
extern s32 func_00120884(char *);
extern void func_00120D28(void *, void *, s32);
extern void func_001264E0(s32);
extern s32 func_00136ED0(void *, s32, void *);
extern s32 func_001370B8(void *, void *, void *);
extern s32 func_00137370(void *);
extern void func_00137490(void);
extern void func_001375B0(void *, void *, s32);
extern char *fe_func_00381FF0(s32);

void mp_net_setup_update(void) {
    char buf[0x100];
    MpNetConfig *e;
    u8 *name;
    s32 now2, mode2, r2, i3, t8, now7, prev7, dt7, a, c, col, pad, found, i, idx, len, t;
    f32 y, ang;
    char *s, *pc;
    s32 id, tid;

    if (mp_pending_game_mode_us == -2) {
        if (mp_menu_transition_pending_us != 0) {
            fe_func_003C4138(&mp_menu_transition_time_us, 0.0f, 0.06666667f);
        } else {
            fe_func_003C4138(&mp_menu_transition_time_us, 1.0f, 0.06666667f);
        }
        col = fe_func_0038DBD8(mp_menu_fade_colour_us & 0xFFFFFF, mp_menu_fade_colour_us, mp_menu_transition_time_us);
        gui_element_set_colour(0x450001, col);
        gui_element_set_colour(0x450002, col);
        if (mp_menu_transition_pending_us != 0) {
            if (mp_menu_transition_time_us == 0.0f) {
                if (D_001DB134_sda == 12) {
                    a = 10;
                    mp_pending_game_mode_us = -2;
                } else {
                    mp_profiles_start_state_us = 0;
                    mp_pending_game_mode_us = -2;
                    a = 12;
                }
                game_mode_push_mp(a, 2, 0, 0, 0);
            }
            return;
        }
    }
    gui_element_set_flags(0x450026, 1, 0);
    name = mp_net_cnf_name_us;
    D_001DB1BC_sda++;
    switch (D_001DB134_sda) {
    case 1:
        if (D_001DB151_sda != 0) {
            D_001DB151_sda = 0;
            D_001DB134_sda = 3;
        } else {
            D_001DB151_sda = 0;
            D_001DB134_sda = 2;
        }
        break;
    case 2:
        now2 = mp_milliseconds();
        mode2 = mp_first_card_type_us[0];
        if (mode2 != 2) {
            D_001DB144_sda = 0;
            func_00120048(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[1]), 1);
            D_001DB134_sda = 11;
            D_001DB138_sda = 2;
            D_001DB140_sda = 13;
            D_001DB13C_sda = 0;
            break;
        }
        if (D_001DB144_sda == 0 || now2 - D_001DB144_sda > 1000) {
            D_001DB144_sda = now2;
            mp_net_config_count_us = r2 = func_00136ED0(name, 6, mp_net_config_list_us);
            if (r2 > 0) {
                D_001DB134_sda = 3;
            } else {
                if (r2 == -15) {
                    func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[2]));
                    D_001DB134_sda = 11;
                    D_001DB138_sda = 2;
                    D_001DB140_sda = 13;
                    D_001DB13C_sda = 0;
                } else if (r2 == 0) {
                    func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[0]));
                    D_001DB134_sda = 11;
                    D_001DB138_sda = 2;
                    D_001DB140_sda = 13;
                    D_001DB13C_sda = 0;
                } else {
                    func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[3]));
                    D_001DB134_sda = 11;
                    D_001DB138_sda = 2;
                    D_001DB140_sda = 13;
                    D_001DB13C_sda = 0;
                }
            }
        }
        break;
    case 3:
        if (mp_first_card_type_us[0] == 2) {
            mp_net_config_selected_us = -1;
            for (i3 = 1; i3 < 5; i3++) {
                if (func_00137008(mp_net_config_list_us, i3)->f0 >= 0) {
                    mp_net_config_selected_us = i3;
                    break;
                }
            }
            if (mp_net_config_selected_us >= 0) {
                D_001DB134_sda = 4;
            } else {
                func_00120048(D_L39_00372940_0067AC48, fe_func_00381FF0(D_001DB1D8_sda));
                D_001DB134_sda = 11;
                D_001DB13C_sda = 3;
                D_001DB140_sda = 13;
                D_001DB138_sda = 0;
            }
        } else {
            func_00120048(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[8]));
            D_001DB134_sda = 11;
            D_001DB138_sda = 2;
            D_001DB140_sda = 13;
            D_001DB13C_sda = 0;
        }
        break;
    case 4:
        if (mp_first_card_type_us[0] != 2) {
            D_001DB134_sda = 2;
            break;
        }
        mp_net_config_name_update();
        pad = mp_active_pad_us->f1C4;
        if (pad & 0x4000) {
            level_sound_play_mp(3, 0, 0);
            found = 0;
            for (i = 1; i < 5; i++) {
                idx = mp_net_config_selected_us + i;
                if (idx >= 5) {
                    idx -= 4;
                }
                if (func_00137008(mp_net_config_list_us, idx)->f0 >= 0) {
                    mp_net_config_selected_us = idx;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[0]));
                D_001DB134_sda = 11;
                D_001DB13C_sda = 3;
                D_001DB140_sda = 13;
                D_001DB138_sda = 0;
            }
        } else if (pad & 0x1000) {
            level_sound_play_mp(3, 0, 0);
            found = 0;
            for (i = 1; i < 5; i++) {
                idx = mp_net_config_selected_us - i;
                if (idx <= 0) {
                    idx += 4;
                }
                if (func_00137008(mp_net_config_list_us, idx)->f0 >= 0) {
                    mp_net_config_selected_us = idx;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[0]));
                D_001DB134_sda = 11;
                D_001DB13C_sda = 3;
                D_001DB140_sda = 13;
                D_001DB138_sda = 0;
            }
        } else if (pad & 0x840) {
            D_L39_00372940_0067AC48[0] = 0;
            mp_text_list_rows_us[0] = 0;
            level_sound_play_mp(4, 0, 0);
            D_001DB134_sda = 5;
        } else if (pad & 0x10) {
            level_sound_play_mp(0x17, 0, 0);
            D_001DB134_sda = 13;
        } else if (pad & 0x80) {
            level_sound_play_mp(4, 0, 0);
            mp_entry_alt();
        }
        break;
    case 5:
        e = (MpNetConfig *)func_00137008(mp_net_config_list_us, mp_net_config_selected_us);
        if (e != 0) {
            func_00120D28(mp_net_config_name_us, e->f88, 0x31);
            mp_net_config_name_us[0x32] = 0;
        }
        if (func_001370B8(name, e->f8, mp_net_config_properties_us) < 0) {
            func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[4]));
            D_001DB134_sda = 11;
            D_001DB13C_sda = 5;
            D_001DB140_sda = 13;
            D_001DB138_sda = 0;
        } else {
            D_001DB134_sda = 6;
        }
        break;
    case 6:
        D_001DB134_sda = 7;
        break;
    case 7:
        now7 = mp_milliseconds();
        prev7 = D_001DB148_sda;
        dt7 = prev7 < 0 ? 3000 : now7 - prev7;
        if (dt7 >= 3000) {
            D_001DB14C_sda = now7;
            func_001264E0(0);
            if (func_00137370(mp_net_config_properties_us) == -1) {
                func_00120048(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[5]), mp_net_config_name_us);
                D_001DB134_sda = 11;
                D_001DB138_sda = 1;
                D_001DB140_sda = 13;
                D_001DB13C_sda = 0;
            } else {
                func_00137490();
                D_001DB134_sda = 8;
            }
        }
        break;
    case 8:
        t8 = mp_milliseconds() - D_001DB14C_sda;
        func_001375B0(&D_L39_0024D118_0067D758, D_L39_00372940_0067AC48, 0x100);
        if (D_L39_0024D118_0067D758.a == 4) {
            if (D_L39_0024D118_0067D758.b == 0) {
                func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(0x1285));
            } else if (D_L39_0024D118_0067D758.b == -302) {
                func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(0x1281));
            } else {
                func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(0x1281));
            }
        }
        if (D_L39_0024D118_0067D758.c == 3) {
            D_001DB134_sda = 12;
        } else if (D_L39_0024D118_0067D758.c == 5) {
            D_001DB134_sda = 9;
            D_001DB13C_sda = 7;
            D_001DB140_sda = 13;
            D_001DB138_sda = 0;
            D_001DB150_sda = 0;
        } else if (t8 > 30000) {
            func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[6]));
            D_001DB134_sda = 9;
            D_001DB13C_sda = 7;
            D_001DB140_sda = 13;
            D_001DB150_sda = 1;
            D_001DB138_sda = 0;
        }
        if (mp_active_pad_us->f1C4 & 0x10) {
            level_sound_play_mp(0x17, 0, 0);
            D_001DB134_sda = 9;
            D_001DB138_sda = 13;
        }
        break;
    case 9:
        mp_net_timer_start();
        D_001DB134_sda = 10;
        break;
    case 10:
        func_001375B0(&D_L39_0024D118_0067D758, buf, 0x100);
        if (D_001DB138_sda == 13) {
            D_001DB134_sda = 13;
        } else if (D_L39_0024D118_0067D758.c == 5 || mp_net_timer_elapsed() > 30000) {
            D_001DB134_sda = 11;
        }
        break;
    case 11:
        if ((D_001DB138_sda != 0 || D_001DB13C_sda != 0) && (mp_active_pad_us->f1C4 & 0x40)) {
            if (D_001DB138_sda != 0) {
                D_001DB134_sda = D_001DB138_sda;
                D_L39_00372940_0067AC48[0] = 0;
                D_001DB138_sda = 0;
                D_001DB13C_sda = 0;
                D_001DB140_sda = 0;
            } else if (D_001DB13C_sda != 0) {
                D_001DB134_sda = D_001DB13C_sda;
                D_L39_00372940_0067AC48[0] = 0;
                D_001DB138_sda = 0;
                D_001DB13C_sda = 0;
                D_001DB140_sda = 0;
            }
        } else if (D_001DB140_sda != 0 && (mp_active_pad_us->f1C4 & 0x10)) {
            level_sound_play_mp(0x17, 0, 0);
            D_L39_00372940_0067AC48[0] = 0;
            D_001DB134_sda = D_001DB140_sda;
            D_001DB138_sda = 0;
            D_001DB13C_sda = 0;
            D_001DB140_sda = 0;
        } else if (mp_active_pad_us->f1C4 & 0x80) {
            mp_entry_alt();
        }
        break;
    case 12:
    case 13:
        break;
    }
    for (id = 0x45000E; id <= 0x45001C; id++) {
        gui_element_set_flags(id, 1, 0);
        mp_text_list_rows_us[(id - 0x45000E) * 0x100] = 0;
    }
    gui_element_set_flags(0x45001E, 1, 0);
    gui_l01_element_set_alignment(0x45000E, 1, 3);
    gui_element_set_flags(0x45000C, 1, 0);
    switch (D_001DB134_sda) {
    case 1:
        func_00120048(mp_text_list_rows_us, mp_net_title_format_us, fe_func_00381FF0(0x12C0));
        gui_element_set_flags(0x45000E, 1, 1);
        gui_l01_element_set_alignment(0x45000E, 3, 3);
        gui_element_set_position(0x45000E, 0.5f, 0.2f);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        gui_element_set_flags(0x45000A, 1, 0);
        break;
    case 2:
        func_00120048(mp_text_list_rows_us, mp_net_title_format_us, fe_func_00381FF0(0x1193));
        gui_element_set_flags(0x45000E, 1, 1);
        gui_element_set_position(0x45000E, 0.1f, 0.2f);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        gui_element_set_flags(0x45000A, 1, 0);
        break;
    case 3:
        func_00120048(mp_text_list_rows_us, mp_net_title_format_us, fe_func_00381FF0(0x1193));
        gui_element_set_flags(0x45000E, 1, 1);
        gui_element_set_position(0x45000E, 0.15f, 0.2f);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        gui_element_set_flags(0x45000A, 1, 0);
        break;
    case 4:
        gui_element_set_flags(0x450026, 1, 1);
        func_00120048(mp_text_list_rows_us, fe_func_00381FF0(0x1194));
        gui_l01_element_set_alignment(0x45000E, 3, 3);
        gui_element_set_flags(0x45000E, 1, 1);
        gui_element_set_flags(0x45000E, 0x40, 1);
        gui_element_set_position(0x45000E, 0.5f, 0.2f);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        gui_element_set_size(0x45001F, 0.82f, D_001DB1B8_sda);
        gui_element_set_text(0x45000A, (s32)fe_func_00381FF0(0x124));
        gui_element_set_flags(0x45000A, 1, 1);
        gui_element_set_flags(0x450010, 1, 1);
        fe_func_0038E150(1);
        for (i = 1; i < 5; i++) {
            y = ((f32)(i - 1) - 1.5f) * (D_001DB1B8_sda - 0.02f) * 0.25f + 0.5f;
            tid = i + 0x450010;
            e = (MpNetConfig *)func_00137008(mp_net_config_list_us, i);
            if (e->f0 >= 0) {
                if (i < 4) {
                    gui_element_set_position(i + 0x45001F, 0.5f,
                                      ((f32)(i - 1) + 0.5f - 1.5f) * (D_001DB1B8_sda - 0.02f) * 0.25f + 0.5f);
                }
                if (i == mp_net_config_selected_us) {
                    mp_scene_highlight_set(0.5f, y, 0.8f, D_001DB1B0_sda, D_001DB1B4_sda, i >= 2, i < 4);
                    t = D_001DB1BC_sda % 40;
                    c = fe_func_0038DBD8(0x8066CCFF, 0x80FFFFFF, fe_func_0038D0B0((f32)t * 3.1415927f / 20.0f) * 0.5f + 0.5f);
                } else {
                    c = 0x8066CCFF;
                }
                gui_element_set_colour(tid, c);
                fe_func_003E7F20(tid, 1);
                gui_element_set_position(tid, 0.12f, y);
                s = &mp_text_list_rows_us[0x200] + (i << 8);
                func_00120048(s, mp_net_setup_strings_us, i, e->f48);
                len = func_00120884(s);
                if ((f32)fe_func_0038E548(s, len, 1.0f) * (1.0f / mp_text_screen_width_us) > 0.76f) {
                    do {
                        s[len - 1] = '.';
                        s[len] = '.';
                        s[len + 1] = '.';
                        s[len + 2] = 0;
                        len--;
                    } while ((f32)fe_func_0038E548(s, func_00120884(s), 1.0f) * (1.0f / mp_text_screen_width_us) > 0.76f);
                }
                gui_element_get_rect_mp(tid, buf);
                gui_element_set_flags(tid, 1, 1);
            } else {
                if (i < 4) {
                    gui_element_set_position(i + 0x45001F, 0.5f, 2.0f);
                }
                gui_element_set_colour(tid, 0x8066CCFF);
                gui_element_set_position(tid, 0.15f, (f32)(i - 1) * 0.05f + 0.3f);
                gui_element_set_flags(tid, 1, 0);
                func_00120048(&mp_text_list_rows_us[0x200] + (i << 8), fe_func_00381FF0(D_L39_00246900_0067D758.id[10]), i);
            }
        }
        gui_element_set_colour(0x45001C, 0x8066CCFF);
        gui_l01_element_set_alignment(0x45001C, 3, 3);
        gui_element_set_position(0x45001C, 0.5f, 0.93f);
        gui_element_set_flags(0x45001C, 1, 1);
        gui_element_set_flags(0x45001C, 0x40, 1);
        gui_element_set_size(0x45001C, 0.9f, 0.9f);
        func_00120048(&mp_text_list_rows_us[0xE00], fe_func_00381FF0(0x12C1));
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        ang = (f32)(mp_menu_frame_count_l39_us % 60) * -6.2831855f / 60.0f + 3.1415927f;
        gui_element_set_flags(0x45000C, 1, 1);
        gui_element_set_rotation(0x45000C, ang);
        func_00120048(mp_text_list_rows_us, D_L39_00372940_0067AC48);
        gui_element_set_flags(0x45000E, 1, 1);
        gui_element_set_position(0x45000E, 0.5f, 0.2f);
        gui_l01_element_set_alignment(0x45000E, 3, 3);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        gui_text_set_shrink_to_fit(0x45000E, 1);
        fe_func_003E8898(0x45000E, 0.8f, 0.0f);
        gui_element_set_flags(0x45000A, 1, 0);
        break;
    case 11:
        func_00120048(mp_text_list_rows_us, fe_func_00381FF0(D_L39_00246900_0067D758.id[9]));
        gui_element_set_flags(0x45000E, 1, 1);
        gui_element_set_position(0x45000E, 0.15f, 0.2f);
        gui_element_set_colour(0x45000E, 0x8066CCFF);
        func_00120048(mp_net_message_box_text_us, D_L39_00372940_0067AC48);
        gui_element_set_flags(0x45001E, 1, 1);
        gui_element_set_position(0x45001E, 0.5f, 0.3f);
        gui_element_set_size(0x45001E, 0.8f, 0.2f);
        func_L01_00514680(0x45001E, 1, 1);
        fe_func_003E7F20(0x45001E, 1);
        gui_element_set_colour(0x45001E, fe_func_0038DBD8(0x80000000, 0x8066CCFF, 0.75f));
        gui_element_set_text(0x45000A, (s32)fe_func_00381FF0(0x125D));
        gui_element_set_flags(0x45000A, 1, 1);
        gui_element_set_colour(0x45001C, 0x8066CCFF);
        gui_l01_element_set_alignment(0x45001C, 3, 3);
        gui_element_set_position(0x45001C, 0.5f, 0.93f);
        gui_element_set_flags(0x45001C, 1, 1);
        gui_element_set_flags(0x45001C, 0x40, 1);
        gui_element_set_size(0x45001C, 0.9f, 0.9f);
        func_00120048(&mp_text_list_rows_us[0xE00], fe_func_00381FF0(0x12C1));
        break;
    case 12:
    case 13:
        break;
    }
    gui_sources_update();
    if (D_001DB134_sda == 13) {
        mp_menu_transition_pending_us = 1;
    } else if (D_001DB134_sda == 12) {
        mp_menu_transition_pending_us = 1;
    }
}
/* localdecomp:end func_L39_0067AC48 */
