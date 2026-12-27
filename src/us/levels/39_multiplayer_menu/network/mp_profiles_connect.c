#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/hero.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_00689760 */


typedef struct {
    /* 0x000 */ u8 pad0[0x290];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 pad294[0x24];
    /* 0x2B8 */ u8 connected;
    /* 0x2B9 */ u8 unk_2B9;
    /* 0x2BA */ u8 choice;
    /* 0x2BB */ u8 unk_2BB;
    /* 0x2BC */ u8 net_status[0x30];
    /* 0x2EC */ s32 net_state;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 status_text[0x44];
    /* 0x338 */ s32 timer;
} MpProfilesScreen;

extern struct MpLobbyContext *mp_lobby_context_us;
extern struct MpMenuManager *D_001DC204_sda;
extern u16 D_L39_00247C78 __attribute__((section(".data")));
extern char D_L39_00247C70[];
extern struct MpNetworkState mp_network_state_us;

extern s32 text_get_us(s32);
extern void mp_menu_status_line_set_us(MpProfilesScreen *, s32);
extern void mp_net_pump_us(void);
extern void mp_strcpy_us(char *, char *);
extern s32 mp_session_open_session_us(u8 *, s32, char *, s32);
extern void mp_name_field_init(MpDnasReportRequest *);
extern s32 medius_send_dnas_signature_report_us(MpDnasReportRequest *);
extern s32 mp_menu_message_box(struct Hero *, s32, s32, s32, f32, s32);
extern s32 mp_lobby_stop_us(struct MpLobbyContext *);
extern s32 net_stop_session_us(void);
extern void ez_net_ctl_get_status_us(void *, void *, s32);
extern s32 mp_net_timer_start_us(void);

/* Connects to the server with the chosen profile. Shows a message and stops the network if that
   fails. */
s32 mp_profiles_connect_us(MpProfilesScreen *this) {
    MpDnasReportRequest msg;
    s32 ret;
    s32 choice;
    s32 choice2;
    struct MpMenuManager *g;
    struct MpMenuManager *g2;
    s32 text;

retry:
    mp_menu_status_line_set_us(this, text_get_us(0xF6A));
    mp_net_pump_us();
    mp_net_pump_us();
    ret = mp_lobby_context_us->connection->unk_9D;
    if (ret == 0) {
        this->timer++;
        ret = mp_session_open_session_us((u8 *)mp_lobby_context_us->connection, mp_network_state_us.online, mp_network_state_us.unk_182, mp_network_state_us.port);
        this->timer--;
    }
    if (ret != 0) {
        this->timer++;
        mp_menu_status_line_set_us(this, text_get_us(0xF6B));
        msg.unk_00 = D_L39_00247C78;
        mp_strcpy_us(msg.unk_15, (u8 *)mp_lobby_context_us->connection);
        mp_name_field_init(&msg);
        medius_send_dnas_signature_report_us(&msg);
        this->timer--;
    } else {
        mp_menu_status_line_set_us(this, text_get_us(0xF6C));
        g = D_001DC204_sda;
        choice = mp_menu_message_box(g, text_get_us(0x130E), (s32)D_L39_00247C70, 3, 0.6f, 0);
        if (choice == 1) {
            goto retry;
        }
        if (choice == 2) {
            g2 = D_001DC204_sda;
            text = text_get_us(0xF5F);
            choice2 = mp_menu_message_box(g2, text, text_get_us(0x1031), 3, 0.6f, 0);
            if (choice2 == 1) {
                this->timer++;
                if (mp_network_state_us.active != 0) {
                    mp_lobby_stop_us(mp_lobby_context_us);
                }
                net_stop_session_us();
                D_001DC204_sda->idle_disabled = choice2;
                ez_net_ctl_get_status_us(this->net_status, this->status_text, 0x40);
                if (this->net_state == 5) {
                    D_001DC204_sda->goto_id = 0x18;
                    return 0;
                }
                this->choice = choice2;
                mp_net_timer_start_us();
                D_001DC204_sda->idle_disabled = 0;
                this->timer--;
            } else if (choice2 == choice) {
                goto retry;
            }
        }
    }
    this->connected = ret;
    return ret;
}
/* localdecomp:end func_L39_00689760 */
