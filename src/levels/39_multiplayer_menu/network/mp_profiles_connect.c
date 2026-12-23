#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0068C210 */
/*
 * mp_profiles_connect: Connects the chosen profile to the online service: shows the status
 * texts 0xF6A (connecting), 0xF6B (connected) or 0xF6C (failed), waits two frames, then, unless
 * a connection already exists, logs the profile in with its name and key (`mp_session_open_session`).
 * On success it stores the result (+0x2B8). On failure it asks, in a message box (text 0x130E),
 * whether to retry; the other answer offers to disconnect (text 0xF5F), which starts the
 * disconnect step (+0x2BA) and returns 0. Returns the connect result.
 */
typedef struct {
    /* 0x000 */ u8 pad0[0x280];
    /* 0x280 */ u8 idle_disabled;
    /* 0x284 */ s32 request;
} MpConnectMenuManager;

typedef struct {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ u8 *unk50;
} MpConnectLobbyServices;

typedef struct {
    /* 0x00 */ u8 pad0[0x4E];
    /* 0x4E */ u8 unk4E;
    /* 0x4F */ u8 pad4F[0x1F0 - 0x4F];
} MpConnectPlayerProfile;

typedef struct {
    /* 0x000 */ u8 pad0[0x180];
    /* 0x180 */ u8 unk180;
    /* 0x181 */ u8 unk181;
    /* 0x182 */ char unk182[0x142];
    /* 0x2C4 */ s32 unk2C4;
    /* 0x2C8 */ u8 pad2C8[0x1C];
    /* 0x2E4 */ u8 unk2E4;
} MpConnectNetworkState;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 pad2[0x13];
    /* 0x15 */ char unk15[0x3B];
} MpDnasReportRequest;

typedef struct {
    /* 0x000 */ u8 pad0[0x290];
    /* 0x290 */ s32 highlighted;
    /* 0x294 */ u8 pad294[0x24];
    /* 0x2B8 */ u8 connected;
    /* 0x2B9 */ u8 unk2B9;
    /* 0x2BA */ u8 disconnecting;
    /* 0x2BB */ u8 unk2BB;
    /* 0x2BC */ u8 net_status[0x30];
    /* 0x2EC */ s32 net_state;
    /* 0x2F0 */ s32 unk2F0;
    /* 0x2F4 */ u8 status_text[0x44];
    /* 0x338 */ s32 busy;
} MpProfilesScreen;

extern MpConnectLobbyServices *mp_lobby_context;
extern MpConnectMenuManager *mp_menu_manager;
extern u16 mp_dnas_report_prefix __attribute__((section(".data")));
extern char mp_profiles_connect_empty_text[];
extern MpConnectPlayerProfile mp_player_profiles[];
extern char mp_login_name[][0x60];
extern MpConnectNetworkState mp_network_state;

extern s32 text_get(s32);
extern void mp_menu_status_line_set(MpProfilesScreen *, s32);
extern void mp_net_pump(void);
extern void mp_strcpy(char *, char *);
extern s32 mp_session_open_session(u8 *, s32, char *, s32);
extern void mp_name_field_init(MpDnasReportRequest *);
extern s32 medius_send_dnas_signature_report(MpDnasReportRequest *);
extern s32 mp_menu_message_box(MpConnectMenuManager *, s32, s32, s32, f32, s32);
extern s32 mp_lobby_stop(MpConnectLobbyServices *);
extern s32 net_stop_session(void);
extern void ez_net_ctl_get_status(void *, void *, s32);
extern s32 mp_net_timer_start(void);

s32 mp_profiles_connect(MpProfilesScreen *screen) {
    MpDnasReportRequest login_msg;
    s32 result;
    s32 answer;
    s32 disconnect_answer;
    MpConnectMenuManager *manager;
    MpConnectMenuManager *manager2;
    s32 question_text;

retry:
    mp_menu_status_line_set(screen, text_get(0xF6A));
    mp_net_pump();
    mp_net_pump();
    result = mp_lobby_context->unk50[0x9D];
    if (result == 0) {
        s32 profile = screen->highlighted - 1;
        MpConnectPlayerProfile *profiles = mp_player_profiles;

        screen->busy++;
        if (profiles[profile].unk4E == 0) {
            mp_strcpy(mp_login_name[0], mp_login_name[3]);
        } else {
            mp_strcpy(mp_login_name[0], mp_login_name[2]);
        }
        result = mp_session_open_session(mp_lobby_context->unk50, mp_network_state.unk180, mp_network_state.unk182, mp_network_state.unk2C4);
        screen->busy--;
    }
    if (result != 0) {
        screen->busy++;
        mp_menu_status_line_set(screen, text_get(0xF6B));
        login_msg.unk0 = mp_dnas_report_prefix;
        mp_strcpy(login_msg.unk15, (char *)mp_lobby_context->unk50);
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
                if (mp_network_state.unk2E4 != 0) {
                    mp_lobby_stop(mp_lobby_context);
                }
                net_stop_session();
                mp_menu_manager->idle_disabled = disconnect_answer;
                ez_net_ctl_get_status(screen->net_status, screen->status_text, 0x40);
                if (screen->net_state == 5) {
                    mp_menu_manager->request = 0x18;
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
