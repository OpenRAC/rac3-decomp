#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_notice_handler.h"

typedef struct { u8 pad0[0xF4]; u8 *p; } O_A;

/* localdecomp:start func_L39_006879E0 */
/*
 * mp_menu_notice_handler: Global handler the manager runs before the current screen's own
 * handling of a pad event (arg1). It deals with the notice bar of the lobby. On some screens
 * (the id kinds 0, 2, 0x12, 0x14 to 0x16, 0x18, 0x1D, 0x21) it hides the bar. On the listed
 * lobby screens it shows the bar's three elements pulsing between gold and white and, when a
 * notice is waiting and the player presses Select (9), takes it from the queue
 * (mp_notice_queue_take) and acts on its first letter: 'C' asks in a PRIVATE MESSAGE box
 * whether to accept (text 0x1696 with the sender's name); on acceptance it opens the city lobby
 * (request 0x1F) for the sender, otherwise it sends a refusal reply ('M' plus text 0x1699). 'V'
 * asks whether to join the game of the sender (text 0x1331 with the game title and the player
 * name) and on acceptance opens screen 16 (GAME INFO) with the game's details. 'I' shows an
 * information box with the sender's name (text 0x1170). Anything else is a plain message shown
 * with its text; confirming it sends a reply. Returns 1 when it used the event.
 */
typedef struct S_006879E0_obj {
    u8 pad0[0xE0];
    s32 lobby_screen;
    u8 padE4[0x1C0 - 0xE4];
    s32 ids[44];
    s32 current;
    u8 pad274[0x284 - 0x274];
    s32 goto_id;
} S_006879E0_obj;

typedef struct S_006879E0_slot {
    u8 pad0[0xA4];
    u8 *game_info_screen;
    u8 padA8[0x284 - 0xA8];
    s32 goto_id;
} S_006879E0_slot;

extern s32 mp_menu_frame_elements[];
__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern s32 mp_notice_queue_count;
extern s32 mp_notice_queue_count_sda;
extern u8 *mp_lobby_context_sda;
__asm__(".extern D_001DC204_sda, 4");
extern S_006879E0_slot *mp_menu_manager;
extern char mp_notice_hex_format[];
extern char mp_notice_reply_format[];
extern char mp_notice_name_line_format[];
extern void gui_element_set_flags(int, int, int);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 color_pulse_blend(s32, s32, s32, s32, s32, s32);
extern s32 mp_notice_queue_drop_v(void);
extern void mp_notice_queue_take(s32 *, u8 *);
extern s32 mp_clan_refresh(void *, s32);
extern s32 text_get(s32);
extern s32 mp_sprintf();
extern s32 mp_sscanf();
extern void mp_strncpy(char *, char *, s32);
extern s32 mp_strlen(s32);
extern void mp_clan_set_opponent(void *manager, s32 event, s32 arg2);
extern s32 mp_channel_join_challenge(s32, s32, s32, s32 *);
extern void mp_city_set_channel(s32, s32);
extern u8 *mp_game_get_info(s32, s32);
extern u8 *mp_news_world_security(s32, s32, s32);
extern void *mp_game_settings_create(void *object);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_game_settings_get(s32 *a0, s32 a1);
extern void mp_game_settings_dispose(void *, s32);
extern s32 mp_menu_private_message_box(void *a0, s32 a1, void *a2, void *a3, void *a4);
extern void mp_player_lookup_send_private(s32, s32, char *, s32);


s32 mp_menu_notice_handler(S_006879E0_obj *manager, s32 event) {
    s32 sender_account;
    s32 id;
    s32 channel;
    s32 world_id;
    s32 hide_bar;
    s32 show_bar;
    s32 used;
    s32 kind;
    s32 enabled;

    hide_bar = 0;
    used = 0;
    kind = manager->ids[manager->current];
    if (kind == 0 || kind == 2 || kind == 0x12 || kind == 0x14 || kind == 0x15 || kind == 0x16 || kind == 0x18 ||
        kind == 0x1D || kind == 0x21) {
        hide_bar = 1;
        gui_element_set_flags(mp_menu_frame_elements[0x44 / 4], 1, 0);
        gui_element_set_flags(mp_menu_frame_elements[0x4C / 4], 1, 0);
        gui_element_set_flags(mp_menu_frame_elements[0x48 / 4], 1, 0);
    }
    if (hide_bar == 1) {
        mp_notice_queue_drop_v();
        enabled = mp_notice_queue_count;
    } else {
        enabled = mp_notice_queue_count_sda;
    }
    if (enabled != 0) {
    show_bar = 0;
    kind = manager->ids[manager->current];
    if (kind == 3 || kind == 4 || kind == 0xC || kind == 5 || kind == 6 || kind == 7 || kind == 8 || kind == 9 ||
        kind == 0xA || kind == 0xF || kind == 0x10 || kind == 0x19 || kind == 0x1B || kind == 0x1E || kind == 0x1F ||
        kind == 0x20 || kind == 0x23) {
        show_bar = 1;
    }
    if (show_bar == 1) {
        u8 notice[0x70];
        char msg[0x70];
        s32 pulse_color;

        pulse_color = color_pulse_blend(0x8066CCFF, 0x80FFFFFF, 0x32, 0, 0, 0);
        gui_element_set_colour(mp_menu_frame_elements[0x44 / 4], pulse_color);
        gui_element_set_flags(mp_menu_frame_elements[0x44 / 4], 1, 1);
        gui_element_set_flags(mp_menu_frame_elements[0x4C / 4], 1, 1);
        gui_element_set_flags(mp_menu_frame_elements[0x48 / 4], 1, 1);
        gui_element_set_size(mp_menu_frame_elements[0x34 / 4], 0.85f, 1.0f);
        gui_element_set_size(mp_menu_frame_elements[0x38 / 4], 0.85f, 1.0f);
        if (event == 9) {
        mp_notice_queue_take(&sender_account, notice);
        if (notice[0] == 'C') {
            {
                char name[0x100];
                u8 *o;
                s32 clan_id;

                o = (u8 *)mp_lobby_context[0x38 / 4];
                mp_clan_refresh(o, 0);
                mp_sscanf(notice + 1, mp_notice_hex_format, &id);
                clan_id = *(s32 *)o;
                mp_sprintf(name, text_get(0x1696), notice + 9);
                if (clan_id >= 0 && id >= 0) {
                    if (((s32 (*)(void *, s32, char *, s32, char *))mp_menu_private_message_box)(manager, text_get(0xFE0), name, 0x18, 0) == 8) {
                        if (o[0x34] != 0) {
                            mp_clan_set_opponent(o, id, sender_account);
                        }
                        if (mp_channel_join_challenge(mp_lobby_context[0x4C / 4], id, clan_id, &channel) != 0) {
                            if (manager->lobby_screen != 0) {
                                mp_city_set_channel(manager->lobby_screen, channel);
                                manager->goto_id = 0x1F;
                            }
                            return 1;
                        }
                    } else if (o[0x34] != 0) {
                        mp_sprintf(msg, mp_notice_reply_format, 0x4D, text_get(0x1699));
                        mp_player_lookup_send_private(mp_lobby_context[0x48 / 4], sender_account, msg, 0);
                    }
                }
                used = 1;
            }
        } else if (notice[0] == 'V') {
            {
                u8 name[0x11];
                u8 title[0x21];
                char text[0xD0];
                s32 settings[0x78];
                u8 *p;
                u8 *o;
                u8 *q;
                s32 t;
                s32 r;
                u8 *game_info_screen;

                mp_sscanf(notice + 1, mp_notice_hex_format, &world_id);
                mp_strncpy(name, notice + 9, 0x10);
                name[0x10] = 0;
                mp_strncpy(title, notice + 0x19, 0x20);
                title[0x20] = 0;
                for (p = &name[0x10]; p >= name && *p <= ' '; p--) {
                    *p = 0;
                }
                for (p = &title[0x20]; p >= title && *p <= ' '; p--) {
                    *p = 0;
                }
                mp_sprintf(text, text_get(0x1331), title);
                if (name[0] != 0) {
                    s32 n = mp_strlen((s32)text);
                    text[n] = 1;
                    text[n + 1] = 1;
                    mp_sprintf(&text[n + 2], text_get(0x16DA), name);
                }
                if (((s32 (*)(void *, s32, char *, s32, char *))mp_menu_private_message_box)(manager, text_get(0xFE0), text, 0x18, 0) == 8) {
                    o = mp_game_get_info(mp_lobby_context[0x3C / 4], world_id);
                    if (o != 0) {
                        t = 0;
                        q = mp_news_world_security(*(s32 *)(mp_lobby_context_sda + 0x54), 0, world_id);
                        if (q != 0) {
                            t = *(s32 *)(q + 0x24);
                        }
                        game_info_screen = mp_menu_manager->game_info_screen;
                        mp_game_settings_create(settings);
                        mp_game_settings_unpack(settings, o);
                        r = mp_game_settings_get(settings, 2);
                        {
                            s32 a = *(s32 *)(o + 0x188);
                            s32 id = world_id;
                            S_006879E0_slot *s = mp_menu_manager;
                            *(s32 *)(game_info_screen + 0x2A8) = id;
                            *(s32 *)(game_info_screen + 0x2AC) = t;
                            *(s32 *)(game_info_screen + 0x2B0) = r;
                            *(s32 *)(game_info_screen + 0x2B4) = a;
                            s->goto_id = 0x10;
                        }
                        mp_game_settings_dispose(settings, 2);
                    }
                }
            }
        } else if (notice[0] == 'I') {
            {
                u8 name[0x21];
                char text[0x70];
                u8 *p;

                mp_strncpy(name, notice + 1, 0x20);
                name[0x20] = 0;
                for (p = &name[0x20]; p >= name && *p <= ' '; p--) {
                    *p = 0;
                }
                mp_sprintf(text, mp_notice_name_line_format, name, text_get(0x1170));
                ((s32 (*)(void *, s32, char *, s32, char *))mp_menu_private_message_box)(manager, text_get(0xFE0), text, 5, 0);
            }
        } else {
            msg[1] = 0;
            msg[0] = 'M';
            if (((s32 (*)(void *, s32, char *, s32, char *))mp_menu_private_message_box)(manager, text_get(0xFE0), notice + 1, 5, msg + 1) == 4) {
                mp_player_lookup_send_private(mp_lobby_context[0x48 / 4], sender_account, msg, 0);
            }
        }
        used = 1;
        }
    } else {
    gui_element_set_flags(mp_menu_frame_elements[0x44 / 4], 1, 0);
    gui_element_set_flags(mp_menu_frame_elements[0x4C / 4], 1, 0);
    gui_element_set_flags(mp_menu_frame_elements[0x48 / 4], 1, 0);
    gui_element_set_size(mp_menu_frame_elements[0x34 / 4], 1.0f, 1.0f);
    gui_element_set_size(mp_menu_frame_elements[0x38 / 4], 1.0f, 1.0f);
    }
    }
    return used;
}
/* localdecomp:end func_L39_006879E0 */

/* localdecomp:start func_L39_00688108 */
/*
 * mp_menu_disconnect: The Disconnect step (reached from the disconnect box and the login
 * failures). It remembers and sets the idle-disabled flag (+0x280), refreshes the lobby state
 * and the clan data, then waits, one frame at a time, re-sending the saved connection data
 * (arg1 and arg2 copied to a local buffer) until the connection reports state 5 or 30 seconds
 * (30000 ticks of `mp_net_timer_elapsed`) pass. Screens other than a few lobby ones get their data
 * refreshed through `mp_menu_status_line_set` each round. At the end it asks for screen 24 (the main
 * page, +0x284 = 0x18), clears the idle counter (+0x27C) and restores the idle-disabled flag.
 */
typedef struct S_00688108_in {
    s32 w[14];
} S_00688108_in;

typedef struct S_00688108_buf {
    S_00688108_in in;
    s32 w38;
    s32 w3C;
} S_00688108_buf;

typedef struct S_00688108_obj {
    u8 pad0[0x110];
    s32 ids[44];
    s32 kinds[44];
    s32 current;
    u8 pad274[0x27C - 0x274];
    s32 idle_frames;
} S_00688108_obj;

typedef struct S_00688108_slot {
    u8 pad0[0x64];
    u8 *f64;
    u8 pad68[0x27C - 0x68];
    s32 f27C;
    u8 idle_disabled;
    u8 pad281[3];
    s32 request;
} S_00688108_slot;

__asm__(".extern D_001DC204_sda, 4");
__asm__(".extern D_L39_0024D760, 16");
extern s32 mp_game_leave(s32);
extern s32 func_L01_003A4720(s32);
extern void mp_session_close_session(s32, s32);
extern void mp_lobby_stop(void *);
extern void net_stop_session(void);
extern void *ez_net_ctl_get_status(void *, void *, s32);
extern s32 mp_net_timer_start(void);
extern void mp_net_pump(void);
extern void mp_menu_status_line_set(s32, void *);
extern int mp_net_timer_elapsed(void);
extern void net_reset_room_data(void);
extern void net_clear_status(void);

void mp_menu_disconnect(S_00688108_obj *manager, S_00688108_in *initial_status, void *message) {
    S_00688108_buf status;
    S_00688108_buf *status_ptr = &status;
    s32 old_idle_disabled;
    S_00688108_slot *menus;
    s32 *lobby;
    u8 *profiles_screen;
    s32 depth;
    s32 v;
    s32 screen_id;

    menus = (S_00688108_slot *)mp_menu_manager;
    status_ptr->in = *initial_status;
    v = menus->idle_disabled;
    lobby = mp_lobby_context;
    menus->idle_disabled = 1;
    profiles_screen = menus->f64;
    old_idle_disabled = v;
    v = mp_game_leave(mp_lobby_context[0x3C / 4]);
    if (profiles_screen[0x2B9] != 0) {
        func_L01_003A4720(lobby[0x30 / 4]);
    }
    if (profiles_screen[0x2B8] != 0) {
        mp_session_close_session(lobby[0x50 / 4], 0);
    }
    mp_lobby_stop(mp_lobby_context_sda);
    net_stop_session();
    ez_net_ctl_get_status(status_ptr, message, 0x40);
    if (status_ptr->in.w[0x30 / 4] != 5) {
        mp_net_timer_start();
    }
    do {
        mp_net_pump();
        ez_net_ctl_get_status(status_ptr, message, 0x40);
        depth = manager->current;
        screen_id = manager->kinds[depth];
        if (screen_id != 0x23 && screen_id != 0x20 && screen_id != 0xA && screen_id != 4 && screen_id != 0x1F && screen_id != 0xF && screen_id != 0xC) {
            mp_menu_status_line_set(manager->ids[depth], message);
        }
        if (mp_net_timer_elapsed() > 30000) {
            break;
        }
    } while (status_ptr->in.w[0x30 / 4] != 5);
    mp_menu_manager->goto_id = 0x18;
    manager->idle_frames = 0;
    net_reset_room_data();
    net_clear_status();
    ((S_00688108_slot *)mp_menu_manager)->idle_disabled = old_idle_disabled;
}
/* localdecomp:end func_L39_00688108 */
