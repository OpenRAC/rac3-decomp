#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profiles_screen_input.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


/* declared by functions of L39_0068B768.c, which this file was cut from */

/* declared by functions of L39_0068B950.c, which this file was cut from */
extern s32 text_get(s32);

/* localdecomp:start func_L39_0068BAD8 */
typedef struct {
    /* 0x000 */ char pad[0x290];
    /* 0x290 */ s32 highlighted;
    /* 0x294 */ char pad2[0x26];
    /* 0x2BA */ u8 disconnecting;
    /* 0x2BB */ u8 signing_in;
    /* 0x2BC */ char net_status[0x30];
    /* 0x2EC */ s32 net_state;
    /* 0x2F0 */ char pad3[4];
    /* 0x2F4 */ char status_text[0x40];
    /* 0x334 */ s32 profile_count;
    /* 0x338 */ s32 busy;
} MpProfilesInputScreen;

extern s32 mp_memcard_block[];
extern struct MpNetworkState mp_network_state;
extern struct MpPlayerProfiles mp_player_profiles[];
extern struct MpRecentPlayers mp_recent_players[];
extern struct MpMenuManager *mp_menu_manager_l39;
__asm__(".extern D_00247914, 16");
extern struct MpLobbyServices *mp_lobby_services;
__asm__(".extern D_0024D760, 16");
extern s32 D_0024D770;
__asm__(".extern D_0024D770, 16");
extern s32 D_0024D7A8;
__asm__(".extern D_0024D7A8, 16");
extern s32 mp_city_chat_pending;
extern struct MpLobbyContext *mp_lobby_context;
extern struct MpMenuManager *mp_menu_manager;
extern u8 mp_menu_transition_pending;

extern s32 mp_profiles_check_card_dialog(void);
extern void mp_profiles_screen_refresh(MpProfilesInputScreen *);
extern s32 mp_menu_two_choice_popup(struct MpMenuManager *, s32, s32, s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_message_box(struct MpMenuManager *, s32, s32, s32, s32, f32);
extern void mp_profiles_delete(MpProfilesInputScreen *, s32);
extern void mission_screen_set_mode(s32, s32);
extern s32 mp_profiles_connect(MpProfilesInputScreen *);
extern s32 mp_profiles_login(MpProfilesInputScreen *, s32);
extern void mp_skill_load_local(void);
extern void mp_skill_refresh_membership(void);
extern s32 mp_strcpy(char *, char *);
extern s32 mp_cities_request(s32);
extern s32 mp_lobby_stop(struct MpLobbyContext *);
extern s32 net_stop_session(void);
extern char *ez_net_ctl_get_status(char *, char *, s32);
extern s32 mp_net_timer_start(void);
extern void mp_text_widen_copy(char *);
extern void mp_menu_status_line_set(MpProfilesInputScreen *, char *);
extern s32 mp_net_timer_elapsed(void);
extern s32 mp_ladder_read_stats(s32, s32, s32, s32 *);
extern void mp_ladder_write_stats(s32, s32, s32 *);
extern s32 mp_menu_run_city_select(struct MpMenuManager *, s32);


static __inline__ u8 swap_0068BAD8(struct MpMenuManager *w, u8 city) { u8 o = w->idle_disabled; w->idle_disabled = city; return o; }

/* Input of the profile screen: picks, makes, changes or deletes a profile, or connects with it.
   */
s32 mp_profiles_screen_input(MpProfilesLeaveWithConfirmView *menu, s32 *event) {
    MpProfilesInputScreen *screen = (MpProfilesInputScreen *)menu;
    s32 stats[100];
    s32 new_stats[100];

    if (mp_memcard_block[0x57] >= 3) goto done;
    if (mp_memcard_block[0x59] >= 0) goto done;
    if (mp_profiles_check_card_dialog() != 0) goto done;
    mp_profiles_screen_refresh(screen);
    if (screen->busy == 0 && screen->signing_in == 0) {
        s32 event_value;
        do { event_value = *event; } while (0);
        /* A profile equal to profile_count is the new-profile row. Of the popup's two choices, 1
           deletes the profile and 0 goes on to the profile editor (screen 29). */
        if (event_value == 7) {
            s32 profile = screen->highlighted - 1;
            event_value = profile == screen->profile_count;
            if (!event_value && mp_memcard_block[2] == 2) {
                struct MpMenuManager *manager = mp_menu_manager_l39;
                s32 answer = mp_menu_two_choice_popup(manager, text_get(0x1923), text_get(0x1255), 1);
                if (answer != 0) {
                    if (answer != 1) goto done;
                    level_sound_play_now(4, 0, 0);
                    manager = mp_menu_manager_l39;
                    answer = mp_menu_message_box(manager, text_get(0x1255), text_get(0x1031), 0x43, 0, 0.6f);
                    if (answer == 0x40) goto done;
                    if (answer == 1) mp_profiles_delete(screen, profile);
                    goto done;
                }
            }
            level_sound_play_now(4, 0, 0);
            mission_screen_set_mode(profile, event_value);
            mp_menu_manager_l39->goto_id = 0x1D;
            goto done;
        }
        if (event_value == 6 && mp_network_state.game_type == 0) {
            s32 profile = screen->highlighted - 1;
            s32 offset = profile * 0x1F0;
            if (((struct MpPlayerProfiles *)((char *)mp_player_profiles + offset))->active != 0) {
                s32 i;
                level_sound_play_now(4, 0, 0);
                if (mp_profiles_connect(screen) == 0) goto done;
                if (mp_profiles_login(screen, profile) == 0) goto done;
                screen->busy++;
                mp_skill_load_local();
                mp_skill_refresh_membership();
                mp_strcpy(mp_network_state.name, ((s8 *)&mp_player_profiles[profile].name));
                if (mp_cities_request(mp_lobby_services->service)) screen->signing_in = 1;
                for (i = 0; i < 11; i++) {
                    mp_recent_players[i].id = -1;
                    mp_recent_players[i].unk_04 = 0;
                    mp_recent_players[i].name = 0;
                }
                screen->busy--;
                D_0024D770 = 0;
                D_0024D7A8 = 0;
                mp_city_chat_pending = 0;
                goto done;
            }
            level_sound_play_now(5, 0, 0);
            {
                struct MpMenuManager *manager = mp_menu_manager_l39;
                mp_menu_message_box(manager, text_get(0x1EBF), 0, 4, 0, 0.6f);
            }
        } else if (event_value == 5) {
            level_sound_play_now(0x17, 0, 0);
            if (mp_network_state.game_type == 0) {
                struct MpMenuManager *manager = mp_menu_manager_l39;
                s32 answer = mp_menu_message_box(manager, text_get(0xF5F), text_get(0x1031), 3, 0, 0.6f);
                if (answer == 1) {
                    s32 old_flag = swap_0068BAD8(mp_menu_manager_l39, answer);
                    screen->busy++;
                    if (mp_network_state.active == answer) mp_lobby_stop(mp_lobby_context);
                    net_stop_session();
                    mp_menu_manager_l39->idle_disabled = old_flag;
                    ez_net_ctl_get_status(screen->net_status, screen->status_text, 0x40);
                    if (screen->net_state != 5) {
                        screen->disconnecting = answer;
                        mp_net_timer_start();
                    } else {
                        mp_menu_manager->goto_id = 0x18;
                    }
                }
            } else {
                mp_menu_transition_pending = 1;
                return 1;
            }
            goto done;
        }
    }
    if (screen->disconnecting) {
        ez_net_ctl_get_status(screen->net_status, screen->status_text, 0x40);
        mp_text_widen_copy(screen->status_text);
        mp_menu_status_line_set(screen, screen->status_text);
        if (screen->net_state != 5) {
            if (mp_net_timer_elapsed() < 30001) goto done;
        }
        screen->disconnecting = 0;
        mp_menu_manager_l39->goto_id = 0x18;
        goto done;
    }
    if (screen->signing_in) {
        struct MpLobbyContextCities *city_query = mp_lobby_context->cities;
        if (city_query->pending == 0) {
            s32 city = 0;
            s32 city_ok;
            screen->signing_in = 0;
            city_ok = mp_ladder_read_stats(mp_lobby_services->ladder, *mp_lobby_services->unk_30, 0, stats);
            if (city_ok == 1) {
                MpCityList *list;
                s32 i;
                city = stats[0];
                list = city_query->available ? &city_query->list : 0;
                city_ok = 0;
                for (i = 0; i < list->n; i++) {
                    s32 city_id = list->arr[i]->city_id;
                    if ((u32)(city_id - 0x28) < 0x3C && city == city_id) {
                        city_ok = 1;
                        break;
                    }
                }
            }
            if (city == 0 || !city_ok) {
                s32 ladder;
                goto test;
                do {
                    city = mp_menu_run_city_select(mp_menu_manager, 0);
                test:;
                } while ((u32)(city - 0x28) >= 0x3C);
                ladder = mp_lobby_services->ladder;
                if (mp_ladder_read_stats(ladder, *mp_lobby_services->unk_30, 0, new_stats)) {
                    new_stats[0] = city;
                    mp_ladder_write_stats(ladder, 0, new_stats);
                }
            }
            if (city) {
                ((MpLobbyPlayerView *)mp_lobby_context->account)->city = city;
                mp_network_state.city_id = city;
                if (((MpLobbyPlayerView *)mp_lobby_context->account)->unk_2C == 0) mp_menu_manager->goto_id = 0x14;
                else mp_menu_manager->goto_id = 2;
            }
        }
    }
    if (screen->busy != 0 || screen->signing_in != 0) {
done:
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0068BAD8 */
