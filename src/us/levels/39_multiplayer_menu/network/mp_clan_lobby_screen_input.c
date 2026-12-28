#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/hero.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_00694A20 */
typedef struct MpClanInputWidget MpClanInputWidget;
typedef struct MpClanInputScreen {
    char pad0[0x110];
    MpClanInputWidget *unk_110[17];
    char pad154[0x290 - 0x154];
    s32 state;
    char pad294[0x2A8 - 0x294];
    u8 unk_2A8;
    char pad2A9[0x2B0 - 0x2A9];
    s32 count;
    s32 member_ids[66];
    s32 texts[65];
    s32 member_id;
} MpClanInputScreen;
typedef struct MpClanInputServices {
    char pad0[0x30];
    s32 *unk_30;
    char pad34[4];
    struct MpLobbyContextClan *clan;
    char pad3C[0xC];
    void *unk_48;
    void *channels;
    char pad50[4];
    void *news;
} MpClanInputServices;

extern struct MpLobbyContext *mp_lobby_context_us;
__asm__(".extern D_L39_0024D860, 16");
extern struct MpMenuManager *D_L39_00247A74_00694A20;
__asm__(".extern D_L39_00247A74_00694A20, 16");
extern struct MpMenuManager *D_001DC1E4_sda;
extern MpClanInputServices *D_001E1FD0_sda;
extern struct MpNetworkState mp_network_state_us;
extern u8 mp_local_clan_tag_us[];
extern char mp_clan_tag_format_us[];
extern char mp_clan_player_message_format_us[];

extern void mp_clan_lobby_screen_refresh_us(MpClanInputScreen *);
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
extern char *text_get_us(s32);
extern void *mp_strcpy_us(void *, void *);
extern void *mp_strncpy_us(void *, void *, s32);
extern s32 mp_sprintf_us(u8 *, char *, ...);
extern s32 mp_menu_text_input(struct Hero *, char *, u8 *, s32, s32, s32, s32);
extern s32 mp_news_check_text_us(void *, u8 *, s32);
extern void mp_clan_set_tag(struct MpLobbyContextClan *, u8 *);
extern void mp_clan_lobby_screen_challenge_us(MpClanInputScreen *);
extern s32 mp_clan_get_opponent(struct MpLobbyContextClan *, s32 *, s32 *);
extern void mp_player_lookup_send_private_us(void *, s32, u8 *, s32);
extern s32 mp_clan_set_opponent(struct MpLobbyContextClan *, s32, s32);
extern void mp_menu_select_item_us(MpClanInputScreen *, s32, s32);
extern s32 mp_channel_join_challenge(void *, s32, s32, s32 *);
extern s32 mp_menu_two_choice_popup(struct Hero *, char *, char *, s32);
extern s32 mp_menu_message_box(struct Hero *, void *, char *, s32, s32, f32);
extern void func_L39_006CC918_00694A20(struct MpLobbyContextClan *);
extern void mp_clan_refresh_us(struct MpLobbyContextClan *, s32);
extern s32 mp_menu_titled_list(struct Hero *, char *, s32 *, s32, s32);
extern s32 mp_clan_transfer_leadership_us(struct MpLobbyContextClan *, s32, s32);
extern void mp_clan_remove_member_us(struct MpLobbyContextClan *, s32);
extern void mp_menu_highlight_set(MpClanInputScreen *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Handles one menu event for the clan lobby screen (screen 9), the leader's page, and returns 1
   when used. Cross (7) acts on the highlighted widget: member details, clan channel, edit the
   clan tag, open pages 10 and 7, issue or withdraw a challenge, join the challenge channel, or
   disband the clan or pass on leadership. Event 8 on a member other than the player asks before
   removing them. */
s32 mp_clan_lobby_screen_input_us(MpClanInputScreen *self, s32 msg)
{
    u8 name[16];
    u8 label[16];
    u8 text[128];
#ifndef VERSION_ASIA
    u8 text2[256];
#endif
    s32 id;
    s32 a, b;
    s32 c, d;
    s32 e;
    f32 x0, y0;
    f32 x1, y1;
    struct MpLobbyContextClan *m = mp_lobby_context_us->clan;
    s32 cnt;
    s32 sel;
    s32 flags;
    s32 flags2;
    s32 n;
    s32 i;
    s32 first;
    s32 last;
    s32 type;

    mp_clan_lobby_screen_refresh_us(self);
    mp_clan_lobby_screen_update_member_list(self);
    mp_clan_lobby_screen_update_member_details(self);
    if (mp_clan_lobby_screen_check_state(self)) {
        return 1;
    }
    cnt = self->count;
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
    if (msg == 7 KOREA_ONLY(|| msg == 6)) {
        level_sound_play_now(4, 0, 0);
        switch (self->state) {
        case 1:
            if (self->member_id >= 0) {
                mp_player_details_select(D_001DC1E4_sda->screens[27], self->member_id, 1);
                D_L39_00247A74_00694A20->goto_id = 0x1B;
            }
            return 1;
        case 9:
            if (m->clan_id != -1) {
                if (mp_channel_join_clan(D_001E1FD0_sda->channels, m->clan_id, &id)) {
                    mp_city_set_channel_us(D_001DC1E4_sda->screens[32], id);
                    D_L39_00247A74_00694A20->goto_id = 0x20;
                }
            }
            return 1;
        case 15: {
            u8 *src = mp_local_clan_tag_us;
            s32 ok;

            struct MpMenuManager *g;

            mp_strcpy_us(name, src);
            g = D_L39_00247A74_00694A20;
            mp_menu_text_input(g, text_get_us(0x168F), name, 0, 5, 0, 0);
            ok = 1;
            if (name[0] != 0) {
                ok = mp_news_check_text_us(mp_lobby_context_us->news, name, 0);
            }
            if (ok) {
                mp_clan_set_tag(m, name);
                mp_strncpy_us(src, name, 5);
                src[5] = 0;
                mp_sprintf_us(label, mp_clan_tag_format_us, name);
                self->unk_110[7]->unk_60->unk_B8(self->unk_110[7], label);
            }
            return 1;
        }
        case 10:
            D_L39_00247A74_00694A20->goto_id = 10;
            return 1;
        case 11:
            D_L39_00247A74_00694A20->goto_id = 7;
            return 1;
        case 12:
            mp_clan_lobby_screen_challenge_us(self);
            return 1;
        case 13:
            b = -1;
            a = -1;
            if (mp_clan_get_opponent(m, &a, &b)) {
                mp_sprintf_us(text, mp_clan_player_message_format_us, 0x4D, text_get_us(0x1733));
                mp_player_lookup_send_private_us(mp_lobby_context_us->accounts, b, text, 0);
            }
            mp_clan_set_opponent(m, -1, -1);
            self->unk_110[12]->unk_60->unk_1C(self->unk_110[12], 3, 0);
            self->unk_110[13]->unk_60->unk_1C(self->unk_110[13], 0, 0);
            self->unk_110[14]->unk_60->unk_1C(self->unk_110[14], 2, 0);
            self->unk_110[8]->unk_60->unk_B8(self->unk_110[8], text_get_us(0x1328));
            mp_menu_select_item_us(self, 12, 0);
            return 1;
        case 14:
            if (mp_clan_get_opponent(m, &c, &d)) {
                if (mp_channel_join_challenge(D_001E1FD0_sda->channels, c, m->clan_id, &e)) {
                    mp_city_set_channel_us(D_001DC1E4_sda->screens[31], e);
                    D_L39_00247A74_00694A20->goto_id = 0x1F;
                }
            }
            return 1;
        case 16: {
            s32 r = 0;
#ifndef VERSION_ASIA
            s32 j;
#endif

            if (self->count >= 2) {
                struct MpMenuManager *g = D_L39_00247A74_00694A20;
                char *t0 = text_get_us(0xFD2);
                char *t1 = text_get_us(0x1706);
                r = mp_menu_two_choice_popup(g, t0, t1, 0);
            }
            if (r == 0) {
                struct MpMenuManager *g = D_L39_00247A74_00694A20;
                char *t0 = text_get_us(0x1037);
                char *t1 = text_get_us(0x1031);
                if (mp_menu_message_box(g, t0, t1, 3, 0, 0.6f) == 1) {
#ifndef VERSION_ASIA
                    mp_sprintf_us(text2, mp_clan_player_message_format_us, 0x4D, text_get_us(0x1732));
                    for (j = 0; j < self->count; j++) {
                        if (self->member_ids[j] != mp_network_state_us.account) {
                            mp_player_lookup_send_private_us(D_001E1FD0_sda->unk_48, self->member_ids[j], text2, 1);
                        }
                    }
#endif
                    mp_clan_set_opponent(m, -1, -1);
                    func_L39_006CC918_00694A20(m);
                    mp_clan_refresh_us(m, 0);
                    D_L39_00247A74_00694A20->replace_id = 8;
                }
            } else if (r == 1) {
                struct MpMenuManager *g = D_L39_00247A74_00694A20;
                s32 k = mp_menu_titled_list(g, text_get_us(0x1707), self->texts, self->count, 0);
                if (k >= 0) {
                    mp_clan_set_opponent(m, -1, -1);
                    mp_clan_transfer_leadership_us(m, self->member_ids[k], self->texts[k]);
                    mp_clan_refresh_us(m, 0);
                    D_L39_00247A74_00694A20->replace_id = 6;
                }
            }
            mp_network_state_us.clan_tag = 0;
            return 1;
        }
        }
    }
    sel = self->state;
    if (msg == 8 && sel == 1 && self->member_id >= 0 && self->member_id != *D_001E1FD0_sda->unk_30) {
        char *fmt = text_get_us(0x1038);
        struct MpMenuManager *g;
        char *t1;

        mp_sprintf_us(name, fmt, self->unk_110[1]->unk_60->unk_98(self->unk_110[1]));
        g = D_L39_00247A74_00694A20;
        t1 = text_get_us(0x1031);
        if (mp_menu_message_box(g, name, t1, 3, 0, 0.6f) == 1) {
            mp_clan_remove_member_us(mp_lobby_context_us->clan, self->member_id);
            self->unk_2A8 = 1;
        }
        return 1;
    }
    if (sel == 1) {
        MpClanInputWidget **p = self->unk_110;

        self->unk_110[1]->unk_60->unk_9C(self->unk_110[1], &x0, &y0);
        p += self->state;
        n = (*p)->unk_60->unk_8C(*p);
        flags = 0;
        if (n > 0) {
            flags = sel;
        }
        if (n < self->count - 1) {
            flags |= 2;
        }
        mp_menu_highlight_set(self, flags, 3, 3, 0.274f, y0 + -0.001f, 0.325000018f, 0.032f, 0.04f, 1.0f);
    } else {
        self->unk_110[self->state]->unk_60->unk_30(self->unk_110[self->state], &x1, &y1);
        first = -1;
        last = -1;
        for (i = 9; i < 17; i++) {
            if ((type = self->unk_110[i]->unk_04) == 3 || type == 4 || type == 5) {
                if (first == -1) {
                    first = i;
                }
                last = i;
            }
        }
        flags2 = self->state != first;
        if (self->state != last) {
            flags2 |= 2;
        }
        mp_menu_highlight_set(self, flags2, 3, 3, x1, y1 + 0.0005f, 0.405f, 0.032f, 0.041f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_00694A20 */
