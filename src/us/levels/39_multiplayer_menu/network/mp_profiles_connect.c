#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L39_0068C210. */
/* localdecomp:start func_L39_00689760 */
typedef struct {
    /* 0x000 */ u8 pad0[0x280];
    /* 0x280 */ u8 unk280;
    /* 0x284 */ s32 unk284;
} MpConnectMenuManager;

typedef struct {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ u8 *unk50;
} MpConnectLobbyServices;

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
    /* 0x290 */ s32 unk290;
    /* 0x294 */ u8 pad294[0x24];
    /* 0x2B8 */ u8 unk2B8;
    /* 0x2B9 */ u8 unk2B9;
    /* 0x2BA */ u8 unk2BA;
    /* 0x2BB */ u8 unk2BB;
    /* 0x2BC */ u8 unk2BC[0x30];
    /* 0x2EC */ s32 unk2EC;
    /* 0x2F0 */ s32 unk2F0;
    /* 0x2F4 */ u8 unk2F4[0x44];
    /* 0x338 */ s32 unk338;
} MpProfilesScreen;

extern MpConnectLobbyServices *mp_lobby_context_us;
extern MpConnectMenuManager *D_001DC204_sda;
extern u16 D_L39_00247C78 __attribute__((section(".data")));
extern char D_L39_00247C70[];
extern MpConnectNetworkState mp_network_state_us;

extern s32 func_0037DF98(s32);
extern void mp_menu_status_line_set(MpProfilesScreen *, s32);
extern void func_00195500(void);
extern void func_001206F4(char *, char *);
extern s32 mp_session_open_session_us(u8 *, s32, char *, s32);
extern void mp_name_field_init(MpDnasReportRequest *);
extern s32 func_0017E480(MpDnasReportRequest *);
extern s32 mp_menu_message_box(MpConnectMenuManager *, s32, s32, s32, f32, s32);
extern s32 mp_lobby_stop_us(MpConnectLobbyServices *);
extern s32 func_001986B8(void);
extern void func_001375B0(void *, void *, s32);
extern s32 mp_net_timer_start(void);

s32 func_L39_00689760(MpProfilesScreen *this) {
    MpDnasReportRequest msg;
    s32 ret;
    s32 choice;
    s32 choice2;
    MpConnectMenuManager *g;
    MpConnectMenuManager *g2;
    s32 text;

retry:
    mp_menu_status_line_set(this, func_0037DF98(0xF6A));
    func_00195500();
    func_00195500();
    ret = mp_lobby_context_us->unk50[0x9D];
    if (ret == 0) {
        this->unk338++;
        ret = mp_session_open_session_us(mp_lobby_context_us->unk50, mp_network_state_us.unk180, mp_network_state_us.unk182, mp_network_state_us.unk2C4);
        this->unk338--;
    }
    if (ret != 0) {
        this->unk338++;
        mp_menu_status_line_set(this, func_0037DF98(0xF6B));
        msg.unk0 = D_L39_00247C78;
        func_001206F4(msg.unk15, (char *)mp_lobby_context_us->unk50);
        mp_name_field_init(&msg);
        func_0017E480(&msg);
        this->unk338--;
    } else {
        mp_menu_status_line_set(this, func_0037DF98(0xF6C));
        g = D_001DC204_sda;
        choice = mp_menu_message_box(g, func_0037DF98(0x130E), (s32)D_L39_00247C70, 3, 0.6f, 0);
        if (choice == 1) {
            goto retry;
        }
        if (choice == 2) {
            g2 = D_001DC204_sda;
            text = func_0037DF98(0xF5F);
            choice2 = mp_menu_message_box(g2, text, func_0037DF98(0x1031), 3, 0.6f, 0);
            if (choice2 == 1) {
                this->unk338++;
                if (mp_network_state_us.unk2E4 != 0) {
                    mp_lobby_stop_us(mp_lobby_context_us);
                }
                func_001986B8();
                D_001DC204_sda->unk280 = choice2;
                func_001375B0(this->unk2BC, this->unk2F4, 0x40);
                if (this->unk2EC == 5) {
                    D_001DC204_sda->unk284 = 0x18;
                    return 0;
                }
                this->unk2BA = choice2;
                mp_net_timer_start();
                D_001DC204_sda->unk280 = 0;
                this->unk338--;
            } else if (choice2 == choice) {
                goto retry;
            }
        }
    }
    this->unk2B8 = ret;
    return ret;
}
/* localdecomp:end func_L39_00689760 */
