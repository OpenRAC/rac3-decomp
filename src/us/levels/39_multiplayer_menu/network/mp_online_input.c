#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_006AF078 */
typedef struct OnlineWidget OnlineWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*unk_1C)(OnlineWidget *, s32, s32);
    u8 pad20[0x30 - 0x20];
    void (*unk_30)(OnlineWidget *, f32 *, f32 *);
    u8 pad34[0x8C - 0x34];
    s32 (*unk_8C)(OnlineWidget *);
    u8 pad90[0x9C - 0x90];
    s32 (*unk_9C)(OnlineWidget *, f32 *, f32 *);
    u8 padA0[0xB8 - 0xA0];
    void (*unk_B8)(OnlineWidget *, char *);
    u8 padBC[0xDC - 0xBC];
    void (*unk_DC)(OnlineWidget *, s32);
} OnlineWidgetMethods;
struct OnlineWidget {
    u8 pad0[0x4];
    s32 unk_04;
    u8 pad8[0x60 - 0x8];
    OnlineWidgetMethods *vt;
};
typedef struct {
    u8 pad0[0x110];
    OnlineWidget *arr[8];
    OnlineWidget *unk_130;
    u8 pad134[0x138 - 0x134];
    OnlineWidget *unk_138;
    OnlineWidget *unk_13C;
    u8 pad140[0x290 - 0x140];
    s32 state;
    u8 pad294[0x2A8 - 0x294];
    s32 unk_2A8;
    s32 unk_2AC;
    s32 state2;
    u8 pad2B4[0x494 - 0x2B4];
    s32 unk_494;
    s32 unk_498[1];
} OnlineScreen;

__asm__(".extern D_L39_00247A74_006AF078, 16");
extern struct MpMenuManager *D_L39_00247A74_006AF078;
__asm__(".extern D_L39_0024D860, 16");
extern struct MpLobbyContext *mp_lobby_context_us;
__asm__(".extern D_001DC1E4_sda, 4");
extern struct MpMenuManager *D_001DC1E4_sda;
extern struct MpNetworkState mp_network_state_us;
extern s32 mp_online_empty_text_us[];

void mp_online_refresh_buddies(OnlineScreen *);
s32 mp_online_quick_play(OnlineScreen *);
s32 mp_online_navigate(OnlineScreen *, s32);
s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_input(void *, s32);
extern char *text_get_us(s32);
s32 mp_menu_message_box(struct Hero *, char *, char *, s32, s32, f32);
void mp_online_reset_account(OnlineScreen *);
void mp_online_close_session(OnlineScreen *);
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
s32 mp_menu_run_city_select(struct Hero *, s32);
s32 mp_online_choose_channel_us(OnlineScreen *, s32 *, s32 *, s32);
s32 mp_online_prepare_city(OnlineScreen *, s32, s32);
void mp_create_prepare_us(void *, s32, s32, s32, s32);
void mp_find_game_select_filters(u8 *, long, s32);
void mp_stats_set_mode(void *, s32);
s32 mp_clan_refresh_us(struct MpLobbyContextClan *, s32);
void mp_player_details_select(void *, s32, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Return the current widget state. */
static __inline__ s32 getType_006B19E0(OnlineWidget *o) {
    return o->unk_04;
}

/* Route commands from the hub and its buddy list. Process quick play while a search is active and
   confirm logout on Back. Return 1 for a handled event, 0 otherwise. */
s32 mp_online_input_us(OnlineScreen *this, s32 event) {
    s32 sel;
    OnlineWidget **pp;
    OnlineWidget *o;
    s32 i;
    s32 first;
    s32 last;
    s32 mode;
    s32 text;
    struct MpMenuManager *g;
    OnlineWidget **arr;
    struct MpLobbyContextClan *n;
    s32 channel;
    s32 sp4;
    f32 a, b;
    f32 x, y;

    mp_online_refresh_buddies(this);
    if (mp_online_quick_play(this)) {
        return 1;
    }
    if (this->state != 10 && this->state >= 0) {
        this->state2 = this->state;
        sel = -1;
        switch (this->state) {
        case 0: sel = 0; break;
        case 1: sel = 1; break;
        case 2: sel = 2; break;
        case 3: sel = 3; break;
        case 4: sel = 4; break;
        case 5: sel = 5; break;
        case 6:
        case 7: sel = 6; break;
        }
        this->unk_130->vt->unk_DC(this->unk_130, sel);
    }
    if (mp_online_navigate(this, event)) {
        level_sound_play_now(3, 0, 0);
        return 1;
    }
    if (mp_menu_input(this, event)) {
        return 1;
    }
    if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
        g = D_L39_00247A74_006AF078;
        if (mp_menu_message_box(g, text_get_us(0xF64), text_get_us(0x1031), 3, 0, 0.6f) != 1) {
            return 1;
        }
        mp_online_reset_account(this);
        mp_online_close_session(this);
    }
    if (event == 7) {
        level_sound_play_now(4, 0, 0);
        switch (this->state) {
        case 0:
            this->unk_2A8 = divide_u64_us(timer_ticks_us(), 0x24000);
            this->unk_2AC = 1;
            return 1;
        case 1: {
            s32 lvl;
            if ((u32)(mp_network_state_us.city_id_7C - 40) >= 60) {
                lvl = mp_lobby_context_us->account->location;
                mp_network_state_us.city_id_7C = lvl;
            } else {
                lvl = mp_network_state_us.city_id_7C;
            }
            while (!((u32)(lvl - 40) < 60)) {
                lvl = mp_menu_run_city_select(D_L39_00247A74_006AF078, 1);
                if (lvl < 0) {
                    return 1;
                }
                mp_network_state_us.city_id_7C = lvl;
            }
            channel = -1;
            if (!mp_online_choose_channel_us(this, mp_online_empty_text_us, &channel, lvl != 99 ? lvl : 40)) {
                return 1;
            }
            if (mp_online_prepare_city(this, channel, 0)) {
                mp_create_prepare_us(D_001DC1E4_sda->screens[12], 0, -1, -1, -1);
                D_L39_00247A74_006AF078->goto_id = 0xC;
            }
            return 1;
        }
        case 2: {
            s32 cur = mp_network_state_us.city_id_7C;
            s32 lvl = cur;
            struct MpMenuManager *menu;
            if (cur == -1) {
                lvl = mp_lobby_context_us->account->location;
            }
            if (cur != -1) {
                mp_find_game_select_filters(D_001DC1E4_sda->screens[15], 0, lvl);
                menu = D_L39_00247A74_006AF078;
            } else {
                mp_find_game_select_filters(D_L39_00247A74_006AF078->screens[15], 0, lvl);
                menu = D_L39_00247A74_006AF078;
            }
            menu->goto_id = 0xF;
            return 1;
        }
        case 6:
            mp_stats_set_mode(D_L39_00247A74_006AF078->screens[35], 1);
            D_L39_00247A74_006AF078->goto_id = 0x23;
            return 1;
        case 3: {
            s32 lvl;
            if (mp_network_state_us.city_id_7C == -1) {
                lvl = mp_lobby_context_us->account->location;
            } else {
                lvl = mp_network_state_us.city_id_7C;
            }
            while (!((u32)(lvl - 40) < 60)) {
                lvl = mp_menu_run_city_select(D_L39_00247A74_006AF078, 1);
                if (lvl < 0) {
                    return 1;
                }
                mp_network_state_us.city_id_7C = lvl;
            }
            sp4 = -1;
            if (!mp_online_choose_channel_us(this, mp_online_empty_text_us, &sp4, lvl != 99 ? lvl : 40)) {
                return 1;
            }
            mp_online_prepare_city(this, sp4, 1);
            return 1;
        }
        case 4:
            D_L39_00247A74_006AF078->goto_id = 4;
            return 1;
        case 5:
            n = mp_lobby_context_us->clan;
            mp_clan_refresh_us(n, 0);
            if (n->is_leader != 0) {
                D_001DC1E4_sda->goto_id = 9;
                return 1;
            }
            if (n->clan_id == -1) {
                D_L39_00247A74_006AF078->goto_id = 8;
                return 1;
            }
            D_001DC1E4_sda->goto_id = 6;
            return 1;
        case 7:
            D_L39_00247A74_006AF078->goto_id = 0x26;
            return 1;
        case 10: {
            s32 sel2 = this->unk_138->vt->unk_8C(this->unk_138);
            if (sel2 != -1) {
                mp_player_details_select(D_L39_00247A74_006AF078->screens[27], this->unk_498[sel2], 1);
                D_L39_00247A74_006AF078->goto_id = 0x1B;
            }
            return 1;
        }
        }
    }
    if (this->state == 10) {
        arr = this->arr;
        this->unk_138->vt->unk_9C(this->unk_138, &a, &b);
        arr += this->state;
        {
            s32 cur = (*arr)->vt->unk_8C(*arr);
            s32 arrows = cur > 0;
            if (cur < this->unk_494 - 1) {
                arrows |= 2;
            }
            mp_menu_highlight_set(this, arrows, 3, 3, 0.728f, b + 0.0035f, 0.32700002f, 0.032f, 0.041f, 1.0f);
        }
    } else {
        arr = this->arr;
        pp = &arr[this->state]; o = *pp;
        o->vt->unk_30(o, &x, &y);
        first = -1;
        last = -1;
        for (i = 0; i < 8; i++, arr++) {
            if (getType_006B19E0(*arr) == 3 || getType_006B19E0(*arr) == 4 || getType_006B19E0(*arr) == 5) {
                if (first == -1) {
                    first = i;
                }
                last = i;
            }
        }
        mode = this->state != first;
        if (this->state != last) {
            mode |= 2;
        }
        mp_menu_highlight_set(this, mode, 3, 3, x, y + 0.0f, 0.33200002f, 0.034f, 0.041f, 1.0f);
    }
    text = -1;
    switch (this->state) {
    case 0: text = 0x10DC; break;
    case 2: text = 0x10DD; break;
    case 3: text = 0x10DE; break;
    case 4: text = 0x10DF; break;
    case 6: text = 0x10E1; break;
    case 5: text = 0x10E0; break;
    case 1: text = 0x11F0; break;
    }
    if (text >= 0) {
        this->unk_13C->vt->unk_B8(this->unk_13C, text_get_us(text));
        this->unk_13C->vt->unk_1C(this->unk_13C, 1, 0);
    } else {
        this->unk_13C->vt->unk_1C(this->unk_13C, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L39_006AF078 */
