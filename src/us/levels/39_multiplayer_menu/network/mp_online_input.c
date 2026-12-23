#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006B19E0 (src/levels/39_multiplayer_menu/L39_006B19E0.c) */
/* localdecomp:start func_L39_006AF078 */
typedef struct OnlineWidget OnlineWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*f1C)(OnlineWidget *, s32, s32);
    u8 pad20[0x30 - 0x20];
    void (*f30)(OnlineWidget *, f32 *, f32 *);
    u8 pad34[0x8C - 0x34];
    s32 (*f8C)(OnlineWidget *);
    u8 pad90[0x9C - 0x90];
    s32 (*f9C)(OnlineWidget *, f32 *, f32 *);
    u8 padA0[0xB8 - 0xA0];
    void (*fB8)(OnlineWidget *, char *);
    u8 padBC[0xDC - 0xBC];
    void (*fDC)(OnlineWidget *, s32);
} OnlineWidgetMethods;
struct OnlineWidget {
    u8 pad0[0x4];
    s32 f4;
    u8 pad8[0x60 - 0x8];
    OnlineWidgetMethods *vt;
};
typedef struct {
    u8 pad0[0x110];
    OnlineWidget *f110[8];
    OnlineWidget *f130;
    u8 pad134[0x138 - 0x134];
    OnlineWidget *f138;
    OnlineWidget *f13C;
    u8 pad140[0x290 - 0x140];
    s32 f290;
    u8 pad294[0x2A8 - 0x294];
    s32 f2A8;
    s32 f2AC;
    s32 f2B0;
    u8 pad2B4[0x494 - 0x2B4];
    s32 f494;
    s32 f498[1];
} OnlineScreen;
typedef struct {
    u8 pad0[0x94];
    void *f94;
    u8 pad98[0xA0 - 0x98];
    void *fA0;
    u8 padA4[0xD0 - 0xA4];
    void *fD0;
    u8 padD4[0xF0 - 0xD4];
    void *fF0;
    u8 padF4[0x284 - 0xF4];
    s32 f284;
} OnlineMenuStack;
typedef struct {
    s32 f0;
    u8 pad4[0x34 - 0x4];
    u8 f34;
} OnlineClanIdData;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
} OnlineLocationData;
typedef struct {
    u8 pad0[0x30];
    OnlineLocationData *f30;
    u8 pad34[0x38 - 0x34];
    OnlineClanIdData *f38;
} OnlineAccountData;
typedef struct {
    u8 pad0[0x7C];
    s32 f7C;
} D_006B19E0;

__asm__(".extern D_L39_00247A74_006AF078, 16");
extern OnlineMenuStack *D_L39_00247A74_006AF078;
__asm__(".extern D_L39_0024D860, 16");
extern OnlineAccountData *mp_lobby_context_us;
__asm__(".extern D_001DC1E4_sda, 4");
extern OnlineMenuStack *D_001DC1E4_sda;
extern D_006B19E0 mp_network_state_us;
extern s32 mp_online_empty_text_us[];

void mp_online_refresh_buddies(OnlineScreen *);
s32 mp_online_quick_play(OnlineScreen *);
s32 mp_online_navigate(OnlineScreen *, s32);
s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_input(void *, s32);
extern char *func_0037DF98(s32);
s32 mp_menu_message_box(OnlineMenuStack *, char *, char *, s32, s32, f32);
void mp_online_reset_account(OnlineScreen *);
void mp_online_close_session(OnlineScreen *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
s32 mp_menu_run_city_select(OnlineMenuStack *, s32);
s32 mp_online_choose_channel_us(OnlineScreen *, s32 *, s32 *, s32);
s32 mp_online_prepare_city(OnlineScreen *, s32, s32);
void mp_create_prepare_us(void *, s32, s32, s32, s32);
void mp_find_game_select_filters(u8 *, long, s32);
void mp_stats_set_mode(void *, s32);
s32 mp_clan_refresh_us(OnlineClanIdData *, s32);
void mp_player_details_select(void *, s32, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

static __inline__ s32 getType_006B19E0(OnlineWidget *o) {
    return o->f4;
}

s32 mp_online_input_us(OnlineScreen *this, s32 arg1) {
    s32 sel;
    OnlineWidget **pp;
    OnlineWidget *o;
    s32 i;
    s32 first;
    s32 last;
    s32 mode;
    s32 text;
    OnlineMenuStack *g;
    OnlineWidget **arr;
    OnlineClanIdData *n;
    s32 sp0;
    s32 sp4;
    f32 a, b;
    f32 x, y;

    mp_online_refresh_buddies(this);
    if (mp_online_quick_play(this)) {
        return 1;
    }
    if (this->f290 != 10 && this->f290 >= 0) {
        this->f2B0 = this->f290;
        sel = -1;
        switch (this->f290) {
        case 0: sel = 0; break;
        case 1: sel = 1; break;
        case 2: sel = 2; break;
        case 3: sel = 3; break;
        case 4: sel = 4; break;
        case 5: sel = 5; break;
        case 6:
        case 7: sel = 6; break;
        }
        this->f130->vt->fDC(this->f130, sel);
    }
    if (mp_online_navigate(this, arg1)) {
        level_sound_play_now(3, 0, 0);
        return 1;
    }
    if (mp_menu_input(this, arg1)) {
        return 1;
    }
    if (arg1 == 5) {
        level_sound_play_now(0x17, 0, 0);
        g = D_L39_00247A74_006AF078;
        if (mp_menu_message_box(g, func_0037DF98(0xF64), func_0037DF98(0x1031), 3, 0, 0.6f) != 1) {
            return 1;
        }
        mp_online_reset_account(this);
        mp_online_close_session(this);
    }
    if (arg1 == 7) {
        level_sound_play_now(4, 0, 0);
        switch (this->f290) {
        case 0:
            this->f2A8 = func_00130760(func_0012DCB0(), 0x24000);
            this->f2AC = 1;
            return 1;
        case 1: {
            s32 lvl;
            if ((u32)(mp_network_state_us.f7C - 40) >= 60) {
                lvl = mp_lobby_context_us->f30->f28;
                mp_network_state_us.f7C = lvl;
            } else {
                lvl = mp_network_state_us.f7C;
            }
            while (!((u32)(lvl - 40) < 60)) {
                lvl = mp_menu_run_city_select(D_L39_00247A74_006AF078, 1);
                if (lvl < 0) {
                    return 1;
                }
                mp_network_state_us.f7C = lvl;
            }
            sp0 = -1;
            if (!mp_online_choose_channel_us(this, mp_online_empty_text_us, &sp0, lvl != 99 ? lvl : 40)) {
                return 1;
            }
            if (mp_online_prepare_city(this, sp0, 0)) {
                mp_create_prepare_us(D_001DC1E4_sda->f94, 0, -1, -1, -1);
                D_L39_00247A74_006AF078->f284 = 0xC;
            }
            return 1;
        }
        case 2: {
            s32 cur = mp_network_state_us.f7C;
            s32 lvl = cur;
            OnlineMenuStack *menu;
            if (cur == -1) {
                lvl = mp_lobby_context_us->f30->f28;
            }
            if (cur != -1) {
                mp_find_game_select_filters(D_001DC1E4_sda->fA0, 0, lvl);
                menu = D_L39_00247A74_006AF078;
            } else {
                mp_find_game_select_filters(D_L39_00247A74_006AF078->fA0, 0, lvl);
                menu = D_L39_00247A74_006AF078;
            }
            menu->f284 = 0xF;
            return 1;
        }
        case 6:
            mp_stats_set_mode(D_L39_00247A74_006AF078->fF0, 1);
            D_L39_00247A74_006AF078->f284 = 0x23;
            return 1;
        case 3: {
            s32 lvl;
            if (mp_network_state_us.f7C == -1) {
                lvl = mp_lobby_context_us->f30->f28;
            } else {
                lvl = mp_network_state_us.f7C;
            }
            while (!((u32)(lvl - 40) < 60)) {
                lvl = mp_menu_run_city_select(D_L39_00247A74_006AF078, 1);
                if (lvl < 0) {
                    return 1;
                }
                mp_network_state_us.f7C = lvl;
            }
            sp4 = -1;
            if (!mp_online_choose_channel_us(this, mp_online_empty_text_us, &sp4, lvl != 99 ? lvl : 40)) {
                return 1;
            }
            mp_online_prepare_city(this, sp4, 1);
            return 1;
        }
        case 4:
            D_L39_00247A74_006AF078->f284 = 4;
            return 1;
        case 5:
            n = mp_lobby_context_us->f38;
            mp_clan_refresh_us(n, 0);
            if (n->f34 != 0) {
                D_001DC1E4_sda->f284 = 9;
                return 1;
            }
            if (n->f0 == -1) {
                D_L39_00247A74_006AF078->f284 = 8;
                return 1;
            }
            D_001DC1E4_sda->f284 = 6;
            return 1;
        case 7:
            D_L39_00247A74_006AF078->f284 = 0x26;
            return 1;
        case 10: {
            s32 sel2 = this->f138->vt->f8C(this->f138);
            if (sel2 != -1) {
                mp_player_details_select(D_L39_00247A74_006AF078->fD0, this->f498[sel2], 1);
                D_L39_00247A74_006AF078->f284 = 0x1B;
            }
            return 1;
        }
        }
    }
    if (this->f290 == 10) {
        arr = this->f110;
        this->f138->vt->f9C(this->f138, &a, &b);
        arr += this->f290;
        {
            s32 cur = (*arr)->vt->f8C(*arr);
            s32 arrows = cur > 0;
            if (cur < this->f494 - 1) {
                arrows |= 2;
            }
            mp_menu_highlight_set(this, arrows, 3, 3, 0.728f, b + 0.0035f, 0.32700002f, 0.032f, 0.041f, 1.0f);
        }
    } else {
        arr = this->f110;
        pp = &arr[this->f290]; o = *pp;
        o->vt->f30(o, &x, &y);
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
        mode = this->f290 != first;
        if (this->f290 != last) {
            mode |= 2;
        }
        mp_menu_highlight_set(this, mode, 3, 3, x, y + 0.0f, 0.33200002f, 0.034f, 0.041f, 1.0f);
    }
    text = -1;
    switch (this->f290) {
    case 0: text = 0x10DC; break;
    case 2: text = 0x10DD; break;
    case 3: text = 0x10DE; break;
    case 4: text = 0x10DF; break;
    case 6: text = 0x10E1; break;
    case 5: text = 0x10E0; break;
    case 1: text = 0x11F0; break;
    }
    if (text >= 0) {
        this->f13C->vt->fB8(this->f13C, func_0037DF98(text));
        this->f13C->vt->f1C(this->f13C, 1, 0);
    } else {
        this->f13C->vt->f1C(this->f13C, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L39_006AF078 */
