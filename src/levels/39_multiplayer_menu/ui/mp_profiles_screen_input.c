#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profiles_screen_input.h"

typedef struct { char pad[0xF0]; void (*fn)(void *); } VT;
typedef struct { char pad[0x60]; VT *vt; } Obj;

/* declared by functions of L39_0068B768.c, which this file was cut from */
extern s32 D_001DC3F4_sda;

/* declared by functions of L39_0068B950.c, which this file was cut from */
extern s32 text_get(s32);

/* localdecomp:start func_L39_0068BAD8 */
/*
 * mp_profiles_screen_input: Handles one menu event for %s, which lists the player's profiles
 * (the highlighted row minus one is the profile, rows from `mp_player_profiles` at 0x1F0 bytes each).
 * Returns 1 when it used the event or a long step is running. Event 7 (Cross) on a profile that
 * is not the current one, while signed in, asks (texts 0x1923 and 0x1255) and may delete it
 * (`mp_profiles_delete`), else it makes the profile current (`mission_screen_set_mode`) and asks for
 * screen 29. Event 6 (Circle) signs in with the profile: connects (mp_profiles_connect), logs
 * in (mp_profiles_login), copies the profile name into the player record, loads the lobby data
 * and clears the lobby tables; a profile without a stored account refuses with the text 0x1EBF.
 * Event 5 (Triangle) asks whether to disconnect (text 0xF5F) and starts the disconnect, which
 * later returns to screen 24 (main page). While a sign-in is under way (+0x2BB) it waits for
 * the lobby data and, once there is a city (`mp_menu_run_city_select` asks for one if none is stored),
 * goes on to screen 20 (the licence page) or, if the licence is signed, screen 2
 * (announcements). A running disconnect (+0x2BA) shows its message and ends after 30 s with the
 * request for screen 24.
 */
typedef struct { char pad[0x18]; s32 f18; } MpCityEntry;
typedef struct { s32 f0; s32 n; MpCityEntry **arr; } MpCityList;
typedef struct { u8 f0; char pad[0xC]; u8 fD; char pad2[6]; MpCityList list; } MpCityQuery;
typedef struct { char pad[0x28]; s32 f28; u8 f2C; } MpLobbyPlayerView;
typedef struct { char pad[0x30]; MpLobbyPlayerView *f30; char pad2[0x44]; MpCityQuery *f78; } MpLobbyDataView;
typedef struct { char pad[0x30]; s32 *f30; char pad2[0x10]; s32 f44; char pad3[0x30]; s32 f78; } MpLobbyServicesView;
typedef struct { char pad[0x280]; u8 idle_disabled; char pad2[3]; s32 request; } MpMenuManagerView;
typedef struct { char pad[0x5E]; char name[0x12]; s32 city_id; char pad1[0x100]; s32 f174; char pad2[0x16C]; u8 f2E4; } MpProfilesNetworkView;
typedef struct { char pad[0x1D]; char name[0xCF]; u8 fEC; char pad2[0x103]; } MpProfileAccount;
typedef struct { s32 f0; s32 f4; u8 f8; char pad[0x1F]; } MpLobbyTableEntry;
typedef struct {
    char pad[0x290]; s32 highlighted; char pad2[0x26]; u8 disconnecting; u8 signing_in; char net_status[0x30];
    s32 net_state; char pad3[4]; char status_text[0x40]; s32 profile_count; s32 busy;
} MpProfilesInputScreen;

extern s32 mp_memcard_block[];
extern MpProfilesNetworkView mp_network_state;
extern MpProfileAccount mp_player_profiles[];
extern MpLobbyTableEntry mp_recent_players[];
extern MpMenuManagerView *mp_menu_manager_l39;
__asm__(".extern D_00247914, 16");
extern MpLobbyServicesView *mp_lobby_services;
__asm__(".extern D_0024D760, 16");
extern s32 D_0024D770;
__asm__(".extern D_0024D770, 16");
extern s32 D_0024D7A8;
__asm__(".extern D_0024D7A8, 16");
extern s32 mp_city_chat_pending;
extern MpLobbyDataView *mp_lobby_context;
extern MpMenuManagerView *mp_menu_manager;
extern u8 mp_menu_transition_pending;

extern s32 mp_profiles_check_card_dialog(void);
extern void mp_profiles_screen_refresh(MpProfilesInputScreen *);
extern s32 text_get(s32);
extern s32 mp_menu_two_choice_popup(MpMenuManagerView *, s32, s32, s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_message_box(MpMenuManagerView *, s32, s32, s32, s32, f32);
extern void mp_profiles_delete(MpProfilesInputScreen *, s32);
extern void mission_screen_set_mode(s32, s32);
extern s32 mp_profiles_connect(MpProfilesInputScreen *);
extern s32 mp_profiles_login(MpProfilesInputScreen *, s32);
extern void mp_skill_load_local(void);
extern void mp_skill_refresh_membership(void);
extern s32 mp_strcpy(char *, char *);
extern s32 mp_cities_request(s32);
extern s32 mp_lobby_stop(MpLobbyDataView *);
extern s32 net_stop_session(void);
extern char *ez_net_ctl_get_status(char *, char *, s32);
extern s32 mp_net_timer_start(void);
extern void mp_text_widen_copy(char *);
extern void mp_menu_status_line_set(MpProfilesInputScreen *, char *);
extern s32 mp_net_timer_elapsed(void);
extern s32 mp_ladder_read_stats(s32, s32, s32, s32 *);
extern void mp_ladder_write_stats(s32, s32, s32 *);
extern s32 mp_menu_run_city_select(MpMenuManagerView *, s32);


static __inline__ u8 swap_0068BAD8(MpMenuManagerView *w, u8 city) { u8 o = w->idle_disabled; w->idle_disabled = city; return o; }

s32 mp_profiles_screen_input(Obj *menu, s32 *event) {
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
                MpMenuManagerView *manager = mp_menu_manager_l39;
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
            mp_menu_manager_l39->request = 0x1D;
            goto done;
        }
        if (event_value == 6 && mp_network_state.f174 == 0) {
            s32 profile = screen->highlighted - 1;
            s32 offset = profile * 0x1F0;
            if (((MpProfileAccount *)((char *)mp_player_profiles + offset))->fEC != 0) {
                s32 i;
                level_sound_play_now(4, 0, 0);
                if (mp_profiles_connect(screen) == 0) goto done;
                if (mp_profiles_login(screen, profile) == 0) goto done;
                screen->busy++;
                mp_skill_load_local();
                mp_skill_refresh_membership();
                mp_strcpy(mp_network_state.name, mp_player_profiles[profile].name);
                if (mp_cities_request(mp_lobby_services->f78)) screen->signing_in = 1;
                for (i = 0; i < 11; i++) {
                    mp_recent_players[i].f0 = -1;
                    mp_recent_players[i].f4 = 0;
                    mp_recent_players[i].f8 = 0;
                }
                screen->busy--;
                D_0024D770 = 0;
                D_0024D7A8 = 0;
                mp_city_chat_pending = 0;
                goto done;
            }
            level_sound_play_now(5, 0, 0);
            {
                MpMenuManagerView *manager = mp_menu_manager_l39;
                mp_menu_message_box(manager, text_get(0x1EBF), 0, 4, 0, 0.6f);
            }
        } else if (event_value == 5) {
            level_sound_play_now(0x17, 0, 0);
            if (mp_network_state.f174 == 0) {
                MpMenuManagerView *manager = mp_menu_manager_l39;
                s32 answer = mp_menu_message_box(manager, text_get(0xF5F), text_get(0x1031), 3, 0, 0.6f);
                if (answer == 1) {
                    s32 old_flag = swap_0068BAD8(mp_menu_manager_l39, answer);
                    screen->busy++;
                    if (mp_network_state.f2E4 == answer) mp_lobby_stop(mp_lobby_context);
                    net_stop_session();
                    mp_menu_manager_l39->idle_disabled = old_flag;
                    ez_net_ctl_get_status(screen->net_status, screen->status_text, 0x40);
                    if (screen->net_state != 5) {
                        screen->disconnecting = answer;
                        mp_net_timer_start();
                    } else {
                        mp_menu_manager->request = 0x18;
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
        mp_menu_manager_l39->request = 0x18;
        goto done;
    }
    if (screen->signing_in) {
        MpCityQuery *city_query = mp_lobby_context->f78;
        if (city_query->f0 == 0) {
            s32 city = 0;
            s32 city_ok;
            screen->signing_in = 0;
            city_ok = mp_ladder_read_stats(mp_lobby_services->f44, *mp_lobby_services->f30, 0, stats);
            if (city_ok == 1) {
                MpCityList *list;
                s32 i;
                city = stats[0];
                list = city_query->fD ? &city_query->list : 0;
                city_ok = 0;
                for (i = 0; i < list->n; i++) {
                    s32 city_id = list->arr[i]->f18;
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
                ladder = mp_lobby_services->f44;
                if (mp_ladder_read_stats(ladder, *mp_lobby_services->f30, 0, new_stats)) {
                    new_stats[0] = city;
                    mp_ladder_write_stats(ladder, 0, new_stats);
                }
            }
            if (city) {
                mp_lobby_context->f30->f28 = city;
                mp_network_state.city_id = city;
                if (mp_lobby_context->f30->f2C == 0) mp_menu_manager->request = 0x14;
                else mp_menu_manager->request = 2;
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
