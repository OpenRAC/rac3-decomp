#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00697130 (src/levels/39_multiplayer_menu/L39_00697130.c) */
/* localdecomp:start func_L39_00694A20 */
typedef struct MpClanInputWidget MpClanInputWidget;
typedef struct MpClanInputWidgetVtbl {
    char pad0[0x1C];
    void (*f1C)(MpClanInputWidget *, s32, s32);
    char pad20[0x10];
    void (*f30)(MpClanInputWidget *, f32 *, f32 *);
    char pad34[0x58];
    s32 (*f8C)(MpClanInputWidget *);
    char pad90[0x8];
    s32 (*f98)(MpClanInputWidget *);
    s32 (*f9C)(MpClanInputWidget *, f32 *, f32 *);
    char padA0[0x18];
    void (*fB8)(MpClanInputWidget *, void *);
} MpClanInputWidgetVtbl;
struct MpClanInputWidget {
    s32 f0;
    s32 f4;
    char pad8[0x58];
    MpClanInputWidgetVtbl *f60;
};
typedef struct MpClanInputScreen {
    char pad0[0x110];
    MpClanInputWidget *f110[17];
    char pad154[0x290 - 0x154];
    s32 f290;
    char pad294[0x2A8 - 0x294];
    u8 f2A8;
    char pad2A9[0x2B0 - 0x2A9];
    s32 f2B0;
    s32 f2B4[66];
    s32 f3BC[65];
    s32 f4C0;
} MpClanInputScreen;
typedef struct MpClanInputClan {
    s32 f0;
} MpClanInputClan;
typedef struct MpClanInputServices {
    char pad0[0x30];
    s32 *f30;
    char pad34[4];
    MpClanInputClan *f38;
    char pad3C[0xC];
    void *f48;
    void *f4C;
    char pad50[4];
    void *f54;
} MpClanInputServices;
typedef struct MpClanInputMenuManager {
    char pad0[0x284];
    s32 f284;
    s32 f288;
} MpClanInputMenuManager;
typedef struct MpClanInputPagePointers {
    char pad0[0xD0];
    void *fD0;
    char padD4[0xC];
    void *fE0;
    void *fE4;
} MpClanInputPagePointers;
typedef struct MpClanInputLocalState {
    char pad0[0x34];
    s32 f34;
    char pad38[0x80 - 0x38];
    u8 f80;
} MpClanInputLocalState;

extern MpClanInputServices *mp_lobby_context_us;
__asm__(".extern D_L39_0024D860, 16");
extern MpClanInputMenuManager *D_L39_00247A74_00694A20;
__asm__(".extern D_L39_00247A74_00694A20, 16");
extern MpClanInputPagePointers *D_001DC1E4_sda;
extern MpClanInputServices *D_001E1FD0_sda;
extern MpClanInputLocalState mp_network_state_us;
extern u8 mp_local_clan_tag_us[];
extern char mp_clan_tag_format_us[];
extern char mp_clan_player_message_format_us[];

extern void mp_clan_lobby_screen_refresh(MpClanInputScreen *);
extern void mp_clan_lobby_screen_update_member_list(MpClanInputScreen *);
extern void mp_clan_lobby_screen_update_member_details(MpClanInputScreen *);
extern s32 mp_clan_lobby_screen_check_state(MpClanInputScreen *);
extern void mp_menu_row_bars_set(MpClanInputScreen *, s32, s32, f32, f32, f32, f32, s32);
extern s32 mp_clan_lobby_screen_move_highlight(MpClanInputScreen *, s32);
extern s32 mp_menu_input(MpClanInputScreen *, s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern void mp_player_details_select(void *, s32, s32);
extern s32 mp_channel_join_clan(void *, s32, s32 *);
extern void mp_city_set_channel_us(void *, s32);
extern char *func_0037DF98(s32);
extern void *func_001206F4(void *, void *);
extern void *func_00120D28(void *, void *, s32);
extern s32 func_00120048(u8 *, char *, ...);
extern s32 mp_menu_text_input(MpClanInputMenuManager *, char *, u8 *, s32, s32, s32, s32);
extern s32 mp_news_check_text_us(void *, u8 *, s32);
extern void mp_clan_set_tag(MpClanInputClan *, u8 *);
extern void mp_clan_lobby_screen_challenge_us(MpClanInputScreen *);
extern s32 mp_clan_get_opponent(MpClanInputClan *, s32 *, s32 *);
extern void mp_player_lookup_send_private_us(void *, s32, u8 *, s32);
extern s32 mp_clan_set_opponent(MpClanInputClan *, s32, s32);
extern void mp_menu_select_item_us(MpClanInputScreen *, s32, s32);
extern s32 mp_channel_join_challenge(void *, s32, s32, s32 *);
extern s32 mp_menu_two_choice_popup(MpClanInputMenuManager *, char *, char *, s32);
extern s32 mp_menu_message_box(MpClanInputMenuManager *, void *, char *, s32, s32, f32);
extern void func_L39_006CC918_00694A20(MpClanInputClan *);
extern void mp_clan_refresh_us(MpClanInputClan *, s32);
extern s32 mp_menu_titled_list(MpClanInputMenuManager *, char *, s32 *, s32, s32);
extern s32 mp_clan_transfer_leadership_us(MpClanInputClan *, s32, s32);
extern void mp_clan_remove_member_us(MpClanInputClan *, s32);
extern void mp_menu_highlight_set(MpClanInputScreen *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

s32 mp_clan_lobby_screen_input(MpClanInputScreen *self, s32 msg)
{
    u8 name[16];
    u8 label[16];
    u8 text[128];
    u8 text2[256];
    s32 id;
    s32 a, b;
    s32 c, d;
    s32 e;
    f32 x0, y0;
    f32 x1, y1;
    MpClanInputClan *m = mp_lobby_context_us->f38;
    s32 cnt;
    s32 sel;
    s32 flags;
    s32 flags2;
    s32 n;
    s32 i;
    s32 first;
    s32 last;
    s32 type;

    mp_clan_lobby_screen_refresh(self);
    mp_clan_lobby_screen_update_member_list(self);
    mp_clan_lobby_screen_update_member_details(self);
    if (mp_clan_lobby_screen_check_state(self)) {
        return 1;
    }
    cnt = self->f2B0;
    if (cnt > 12) {
        cnt = 12;
    }
    if (cnt < 1) {
        cnt = 1;
    }
    mp_menu_row_bars_set(self, 0, cnt, 0.274f, 0.244999975f, 0.048f, 0.325000018f, 0x331465B7);
    if (mp_clan_lobby_screen_move_highlight(self, msg)) {
        return 1;
    }
    if (mp_menu_input(self, msg)) {
        return 1;
    }
    if (msg == 7) {
        level_sound_play_now(4, 0, 0);
        switch (self->f290) {
        case 1:
            if (self->f4C0 >= 0) {
                mp_player_details_select(D_001DC1E4_sda->fD0, self->f4C0, 1);
                D_L39_00247A74_00694A20->f284 = 0x1B;
            }
            return 1;
        case 9:
            if (m->f0 != -1) {
                if (mp_channel_join_clan(D_001E1FD0_sda->f4C, m->f0, &id)) {
                    mp_city_set_channel_us(D_001DC1E4_sda->fE4, id);
                    D_L39_00247A74_00694A20->f284 = 0x20;
                }
            }
            return 1;
        case 15: {
            u8 *src = mp_local_clan_tag_us;
            s32 ok;

            MpClanInputMenuManager *g;

            func_001206F4(name, src);
            g = D_L39_00247A74_00694A20;
            mp_menu_text_input(g, func_0037DF98(0x168F), name, 0, 5, 0, 0);
            ok = 1;
            if (name[0] != 0) {
                ok = mp_news_check_text_us(mp_lobby_context_us->f54, name, 0);
            }
            if (ok) {
                mp_clan_set_tag(m, name);
                func_00120D28(src, name, 5);
                src[5] = 0;
                func_00120048(label, mp_clan_tag_format_us, name);
                self->f110[7]->f60->fB8(self->f110[7], label);
            }
            return 1;
        }
        case 10:
            D_L39_00247A74_00694A20->f284 = 10;
            return 1;
        case 11:
            D_L39_00247A74_00694A20->f284 = 7;
            return 1;
        case 12:
            mp_clan_lobby_screen_challenge_us(self);
            return 1;
        case 13:
            b = -1;
            a = -1;
            if (mp_clan_get_opponent(m, &a, &b)) {
                func_00120048(text, mp_clan_player_message_format_us, 0x4D, func_0037DF98(0x1733));
                mp_player_lookup_send_private_us(mp_lobby_context_us->f48, b, text, 0);
            }
            mp_clan_set_opponent(m, -1, -1);
            self->f110[12]->f60->f1C(self->f110[12], 3, 0);
            self->f110[13]->f60->f1C(self->f110[13], 0, 0);
            self->f110[14]->f60->f1C(self->f110[14], 2, 0);
            self->f110[8]->f60->fB8(self->f110[8], func_0037DF98(0x1328));
            mp_menu_select_item_us(self, 12, 0);
            return 1;
        case 14:
            if (mp_clan_get_opponent(m, &c, &d)) {
                if (mp_channel_join_challenge(D_001E1FD0_sda->f4C, c, m->f0, &e)) {
                    mp_city_set_channel_us(D_001DC1E4_sda->fE0, e);
                    D_L39_00247A74_00694A20->f284 = 0x1F;
                }
            }
            return 1;
        case 16: {
            s32 r = 0;
            s32 j;

            if (self->f2B0 >= 2) {
                MpClanInputMenuManager *g = D_L39_00247A74_00694A20;
                char *t0 = func_0037DF98(0xFD2);
                char *t1 = func_0037DF98(0x1706);
                r = mp_menu_two_choice_popup(g, t0, t1, 0);
            }
            if (r == 0) {
                MpClanInputMenuManager *g = D_L39_00247A74_00694A20;
                char *t0 = func_0037DF98(0x1037);
                char *t1 = func_0037DF98(0x1031);
                if (mp_menu_message_box(g, t0, t1, 3, 0, 0.6f) == 1) {
                    func_00120048(text2, mp_clan_player_message_format_us, 0x4D, func_0037DF98(0x1732));
                    for (j = 0; j < self->f2B0; j++) {
                        if (self->f2B4[j] != mp_network_state_us.f34) {
                            mp_player_lookup_send_private_us(D_001E1FD0_sda->f48, self->f2B4[j], text2, 1);
                        }
                    }
                    mp_clan_set_opponent(m, -1, -1);
                    func_L39_006CC918_00694A20(m);
                    mp_clan_refresh_us(m, 0);
                    D_L39_00247A74_00694A20->f288 = 8;
                }
            } else if (r == 1) {
                MpClanInputMenuManager *g = D_L39_00247A74_00694A20;
                s32 k = mp_menu_titled_list(g, func_0037DF98(0x1707), self->f3BC, self->f2B0, 0);
                if (k >= 0) {
                    mp_clan_set_opponent(m, -1, -1);
                    mp_clan_transfer_leadership_us(m, self->f2B4[k], self->f3BC[k]);
                    mp_clan_refresh_us(m, 0);
                    D_L39_00247A74_00694A20->f288 = 6;
                }
            }
            mp_network_state_us.f80 = 0;
            return 1;
        }
        }
    }
    sel = self->f290;
    if (msg == 8 && sel == 1 && self->f4C0 >= 0 && self->f4C0 != *D_001E1FD0_sda->f30) {
        char *fmt = func_0037DF98(0x1038);
        MpClanInputMenuManager *g;
        char *t1;

        func_00120048(name, fmt, self->f110[1]->f60->f98(self->f110[1]));
        g = D_L39_00247A74_00694A20;
        t1 = func_0037DF98(0x1031);
        if (mp_menu_message_box(g, name, t1, 3, 0, 0.6f) == 1) {
            mp_clan_remove_member_us(mp_lobby_context_us->f38, self->f4C0);
            self->f2A8 = 1;
        }
        return 1;
    }
    if (sel == 1) {
        MpClanInputWidget **p = self->f110;

        self->f110[1]->f60->f9C(self->f110[1], &x0, &y0);
        p += self->f290;
        n = (*p)->f60->f8C(*p);
        flags = 0;
        if (n > 0) {
            flags = sel;
        }
        if (n < self->f2B0 - 1) {
            flags |= 2;
        }
        mp_menu_highlight_set(self, flags, 3, 3, 0.274f, y0 + -0.001f, 0.325000018f, 0.032f, 0.04f, 1.0f);
    } else {
        self->f110[self->f290]->f60->f30(self->f110[self->f290], &x1, &y1);
        first = -1;
        last = -1;
        for (i = 9; i < 17; i++) {
            if ((type = self->f110[i]->f4) == 3 || type == 4 || type == 5) {
                if (first == -1) {
                    first = i;
                }
                last = i;
            }
        }
        flags2 = self->f290 != first;
        if (self->f290 != last) {
            flags2 |= 2;
        }
        mp_menu_highlight_set(self, flags2, 3, 3, x1, y1 + 0.0005f, 0.405f, 0.032f, 0.041f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_00694A20 */
