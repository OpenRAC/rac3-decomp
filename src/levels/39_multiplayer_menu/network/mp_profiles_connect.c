#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0068C210 */


typedef struct {
    /* 0x000 */ u8 pad0[0x290];
    /* 0x290 */ s32 highlighted;
    /* 0x294 */ u8 pad294[0x24];
    /* 0x2B8 */ u8 connected;
    /* 0x2B9 */ u8 unk_2B9;
    /* 0x2BA */ u8 disconnecting;
    /* 0x2BB */ u8 signing_in;
    /* 0x2BC */ u8 net_status[0x30];
    /* 0x2EC */ s32 net_state;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 status_text[0x44];
    /* 0x338 */ s32 busy;
} MpProfilesScreen;

extern struct MpLobbyContext *mp_lobby_context;
extern struct MpMenuManager *mp_menu_manager;
extern u16 mp_dnas_report_prefix __attribute__((section(".data")));
extern char mp_profiles_connect_empty_text[];
extern struct MpPlayerProfiles mp_player_profiles[];
extern char mp_login_name[][0x60];
extern struct MpNetworkState mp_network_state;

extern s32 text_get(s32);
extern void mp_menu_status_line_set(MpProfilesScreen *, s32);
extern void mp_net_pump(void);
extern void mp_strcpy(char *, char *);
extern s32 mp_session_open_session(u8 *, s32, char *, s32);
extern void mp_name_field_init(MpDnasReportRequest *);
extern s32 medius_send_dnas_signature_report(MpDnasReportRequest *);
extern s32 mp_menu_message_box(struct MpMenuManager *, s32, s32, s32, f32, s32);
extern s32 mp_lobby_stop(struct MpLobbyContext *);
extern s32 net_stop_session(void);
extern void ez_net_ctl_get_status(void *, void *, s32);
extern s32 mp_net_timer_start(void);

/*
 * Connects to the server with the chosen profile. Shows a message and stops the network if that
 * fails. Connects the chosen profile to the online service: shows the status texts 0xF6A
 * (connecting), 0xF6B (connected) or 0xF6C (failed), waits two frames, then, unless a connection
 * already exists, logs the profile in with its name and key (`mp_session_open_session`).
 */
s32 mp_profiles_connect(MpProfilesScreen *screen) {
    MpDnasReportRequest login_msg;
    s32 result;
    s32 answer;
    s32 disconnect_answer;
    struct MpMenuManager *manager;
    struct MpMenuManager *manager2;
    s32 question_text;

retry:
    mp_menu_status_line_set(screen, text_get(0xF6A));
    mp_net_pump();
    mp_net_pump();
    result = mp_lobby_context->connection->unk_9D;
    if (result == 0) {
        s32 profile = screen->highlighted - 1;
        struct MpPlayerProfiles *profiles = mp_player_profiles;

        screen->busy++;
        if (profiles[profile].name[49] == 0) {
            mp_strcpy(mp_login_name[0], mp_login_name[3]);
        } else {
            mp_strcpy(mp_login_name[0], mp_login_name[2]);
        }
        result = mp_session_open_session((u8 *)mp_lobby_context->connection, mp_network_state.online, mp_network_state.unk_182, mp_network_state.port);
        screen->busy--;
    }
    if (result != 0) {
        screen->busy++;
        mp_menu_status_line_set(screen, text_get(0xF6B));
        login_msg.unk_00 = mp_dnas_report_prefix;
        mp_strcpy(login_msg.unk_15, (u8 *)mp_lobby_context->connection);
        mp_name_field_init(&login_msg);
        medius_send_dnas_signature_report(&login_msg);
        screen->busy--;
    } else {
        mp_menu_status_line_set(screen, text_get(0xF6C));
        manager = mp_menu_manager;
        answer = mp_menu_message_box(manager, text_get(0x130E), (s32)mp_profiles_connect_empty_text, 3, 0.6f, 0);
        if (answer == 1) {
            goto retry;
        }
        if (answer == 2) {
            manager2 = mp_menu_manager;
            question_text = text_get(0xF5F);
            disconnect_answer = mp_menu_message_box(manager2, question_text, text_get(0x1031), 3, 0.6f, 0);
            if (disconnect_answer == 1) {
                screen->busy++;
                if (mp_network_state.active != 0) {
                    mp_lobby_stop(mp_lobby_context);
                }
                net_stop_session();
                mp_menu_manager->idle_disabled = disconnect_answer;
                ez_net_ctl_get_status(screen->net_status, screen->status_text, 0x40);
                if (screen->net_state == 5) {
                    mp_menu_manager->goto_id = 0x18;
                    return 0;
                }
                screen->disconnecting = disconnect_answer;
                mp_net_timer_start();
                mp_menu_manager->idle_disabled = 0;
                screen->busy--;
            } else if (disconnect_answer == answer) {
                goto retry;
            }
        }
    }
    screen->connected = result;
    return result;
}
/* localdecomp:end func_L39_0068C210 */
