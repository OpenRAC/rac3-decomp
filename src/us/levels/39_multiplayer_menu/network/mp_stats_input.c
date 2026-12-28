#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/hero.h"
#include "structs/network_types.h"

extern struct MpStatsDefinitions mp_stats_definitions_us[][25];
extern u8 mp_stats_empty_text_us[];
extern void *text_get_us(s32);
extern s32 mp_sprintf_us(char *, char *, ...);

/* localdecomp:start func_L39_006C31B8 */
typedef struct StatsWidget StatsWidget;
typedef struct StatsWidgetMethods {
    u8 pad0[0x1C];
    s32 (*unk_1C)(StatsWidget *, s32, s32);
    u8 pad20[0x30 - 0x20];
    void (*unk_30)(StatsWidget *, f32 *, f32 *);
    u8 pad34[0x50 - 0x34];
    void (*unk_50)(StatsWidget *, u32);
    u8 pad54[0x78 - 0x54];
    s32 (*unk_78)(StatsWidget *);
    u8 pad7C[0x88 - 0x7C];
    void (*unk_88)(StatsWidget *, s32);
    s32 (*unk_8C)(StatsWidget *);
    u8 pad90[0x9C - 0x90];
    s32 (*unk_9C)(StatsWidget *, f32 *, f32 *);
    s32 (*unk_A0)(StatsWidget *, f32 *, f32 *);
    u8 padA4[0xC4 - 0xA4];
    s32 (*unk_C4)(StatsWidget *);
} StatsWidgetMethods;
struct StatsWidget {
    u8 pad0[4];
    s32 unk_04;
    u8 pad8[0x60 - 8];
    StatsWidgetMethods *vt;
};
typedef struct StatsScreen {
    u8 pad0[0x110];
    StatsWidget *w[35];
    u8 pad19C[0x290 - 0x19C];
    s32 focus;
    u8 pad294[0x2AC - 0x294];
    u8 request_players;
    u8 pad2AD[0x2BC - 0x2AD];
    s32 account_ids[10];
    u8 pad2E4[0xB2C - 0x2E4];
    u8 request_clans;
    u8 padB2D[0xB38 - 0xB2D];
    s32 clan_ids[10];
    u8 has_rows;
    u8 show_scores;
    u8 padB62[0xB64 - 0xB62];
    s32 stat_index;
    u8 padB68[0xBA4 - 0xB68];
    s32 stat_id;
    s32 first_rank;
    s32 last_rank;
    u8 clan_mode;
    u8 padBB1[0xD4C - 0xBB1];
    s32 tab;
    s32 last_tab;
} StatsScreen;
typedef struct {
    s32 first_clan;
    u8 unk_04[0x34 - 4];
    u8 is_leader;
} StatsClanIdData;
typedef struct {
    u8 pad0[0x1C];
    s32 clan_id;
    s32 user;
} StatsClanIdData7;
typedef struct {
    u8 pad0[0x40];
    s32 online;
} StatsOnlineData;
typedef struct {
    u8 pad0[0x38];
    StatsClanIdData *game;
    u8 pad3C[0x48 - 0x3C];
    void *players;
    void *channels;
} StatsClansData;

extern struct MpStatsUnlockSequence mp_stats_unlock_sequence_us;
extern u8 D_L39_002498C8[];
extern u8 mp_stats_blank_prompt_us[];
extern u8 mp_stats_challenge_message_format_us[];
extern struct MpMenuManager *D_L39_00247A74_006C31B8;
__asm__(".extern D_L39_00247A74_006C31B8, 16");
extern struct MpLobbyContext *mp_lobby_context_us;
__asm__(".extern D_L39_0024D860, 16");
extern s32 D_001DE070_sda;
__asm__(".extern D_001DE070_sda, 4");
extern struct MpMenuManager *D_001DC1E4_sda;
extern StatsClansData *D_001E1FD0_sda;
extern u8 D_001E1B10_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1B10_sda, 8");
extern u8 D_001E1B50_sda_006C31B8[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1B50_sda_006C31B8, 8");
extern u8 D_001E1B90_sda_006C31B8[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1B90_sda_006C31B8, 8");
extern f32 D_001DDF28_sda_006C31B8;
__asm__(".extern D_001DDF28_sda_006C31B8, 4");
extern f32 D_001DDF30_sda_006C31B8;
__asm__(".extern D_001DDF30_sda_006C31B8, 4");
extern f32 D_001DDF38_sda;
__asm__(".extern D_001DDF38_sda, 4");
extern f32 D_001DDF48_sda;
__asm__(".extern D_001DDF48_sda, 4");
extern f32 D_001DDF4C_sda_006C31B8;
__asm__(".extern D_001DDF4C_sda_006C31B8, 4");
extern f32 D_001DDF50_sda;
__asm__(".extern D_001DDF50_sda, 4");
extern f32 D_001DDF54_sda_006C31B8;
__asm__(".extern D_001DDF54_sda_006C31B8, 4");
extern f32 D_001DDF58_sda_006C31B8;
__asm__(".extern D_001DDF58_sda_006C31B8, 4");
extern f32 D_001DDF5C_sda_006C31B8;
__asm__(".extern D_001DDF5C_sda_006C31B8, 4");
extern f32 D_001DE01C_sda;
__asm__(".extern D_001DE01C_sda, 4");
extern f32 D_001DE020_sda;
__asm__(".extern D_001DE020_sda, 4");

extern s32 mp_strlen_us(void *);
extern void mp_memset_us(void *, s32, s32);
extern void text_to_utf8_n(void *, void *, s32);
extern void mp_stats_refresh_clans(void *);
extern void mp_stats_refresh_players_us(void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_stats_has_row_focus(void *);
extern void mp_menu_footer_centre_set(void *, u8 *, u32, f32, f32);
extern s32 mp_stats_current_row(void *);
extern s32 mp_menu_input(void *, s32);
extern void mp_player_details_select(void *, s32, s32);
extern s32 mp_menu_message_box(void *, void *, u8 *, s32, f32, s32);
extern StatsClanIdData7 *mp_clan_find_by_name_us(void *, s32);
extern StatsOnlineData *mp_player_lookup_account_info_us(void *, s32);
extern s32 mp_player_lookup_send_private_us(void *, s32, u8 *, s32);
extern s32 mp_channel_join_challenge(void *, s32, s32, s32 *);
extern void mp_clan_set_opponent(void *, s32, s32);
extern void mp_city_set_channel_us(void *, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_stats_enable_rows(void *);
extern void mp_stats_set_layout(void *, s32, s32);
extern void mp_stats_fill_choices(void *, s32);
extern void mp_stats_fill_column(void *, s32, s32, u8 **);
extern void mp_stats_clear_column(void *, s32);
extern void mp_stats_select_row(void *, s32);
extern void mp_menu_select_item_us(void *, s32, s32);
extern void mp_stats_restore_focus(void *);

/* the child widget at index i */
static __inline__ StatsWidget *item_006C5CC8(StatsScreen *self, s32 i)
{
    return self->w[i];
}

/* the cheat-code check: input against the sequence `mp_stats_unlock_sequence_us`, ended by -1 */
static __inline__ void cheat_006C5CC8(StatsScreen *self, s32 input)
{
    struct MpStatsUnlockSequence seq = mp_stats_unlock_sequence_us;
    StatsWidget *w;

    if (input == seq.sequence[D_001DE070_sda]) {
        D_001DE070_sda++;
        if (seq.sequence[D_001DE070_sda] == -1) {
            D_001DE070_sda = 0;
            w = item_006C5CC8(self, 6);
            w->vt->unk_1C(w, 3, 0);
            self->last_tab = 6;
        }
    } else {
        D_001DE070_sda = 0;
    }
}

/* Poll both leaderboards. Switch between categories, stats and ranked rows, page by ten or a
   hundred and handle player details and challenges. Return 1 for a handled event, 0 otherwise. */
s32 mp_stats_input_us(StatsScreen *self, s32 input)
{
    StatsWidget *w;

    mp_stats_refresh_clans(self);
    mp_stats_refresh_players_us(self);

    if (input != 0 && item_006C5CC8(self, 6)->unk_04 == 0) {
        if (item_006C5CC8(self, 5)->unk_04 != 0) {
            cheat_006C5CC8(self, input);
        }
    }

    if (input == 3 || input == 4 || input == 1 || input == 2) {
        if (self->focus >= 0 && self->focus <= self->last_tab) {
            if (self->focus == self->last_tab && input == 2) {
                level_sound_play_now(3, 0, 0);
                mp_menu_select_item_us(self, 0, 0);
                return 1;
            }
            if (self->focus == 0 && input == 1) {
                level_sound_play_now(3, 0, 0);
                mp_menu_select_item_us(self, self->last_tab, 0);
                return 1;
            }
        }
    }

    {
        u8 empty[32];

        if (mp_stats_has_row_focus(self)) {
            u8 buf[32];

            mp_sprintf_us(buf, D_L39_002498C8, text_get_us(0x1340));
            mp_menu_footer_centre_set(self, buf, 0x706EC8FF, 0.8f, 0.9f);
        } else {
            empty[0] = mp_stats_blank_prompt_us[0];
            mp_memset_us(empty + 1, 0, 31);
            mp_menu_footer_centre_set(self, empty, 0x706EC8FF, 1.0f, 1.0f);
        }
    }

    if ((input == 7 KOREA_ONLY(|| input == 6)) && self->focus >= 0 && self->focus <= self->last_tab) {
        level_sound_play_now(4, 0, 0);
        level_sound_play_now(0x15, 0, 0);
        self->tab = self->focus;
        mp_stats_set_layout(self, 1, 0);
        self->show_scores = 1;
        mp_stats_fill_choices(self, -1);
        mp_stats_set_heading(self);
        w = item_006C5CC8(self, 7);
        w->vt->unk_88(w, 0);
        mp_menu_select_item_us(self, 7, 0);
        return 1;
    }

    if (input == 5 && self->focus == 7) {
        level_sound_play_now(0x17, 0, 0);
        level_sound_play_now(0x14, 0, 0);
        mp_stats_set_layout(self, 0, 0);
        self->stat_index = 0;
        self->show_scores = 0;
        mp_menu_select_item_us(self, self->tab, 0);
        return 1;
    }

    if ((input == 3 || input == 4 || input == 1 || input == 2) && self->focus == 7) {
        s32 sel;
        s32 count;

        w = item_006C5CC8(self, 7);
        sel = w->vt->unk_8C(w);
        w = item_006C5CC8(self, self->focus);
        count = w->vt->unk_78(w);

        if (input == 1 && sel == 0) {
            return 1;
        }
        if (input == 2 && sel == count - 1) {
            return 1;
        }
        level_sound_play_now(3, 0, 0);
    }

    if (((input == 7 KOREA_ONLY(|| input == 6)) || input == 4) && self->focus == 7) {
        u8 *strs;
        s32 sel;
        s32 type;
        s32 i;

        level_sound_play_now(0x15, 0, 0);
        level_sound_play_now(4, 0, 0);
        w = item_006C5CC8(self, self->focus);
        sel = w->vt->unk_8C(w);
        self->stat_index = sel;
        mp_stats_set_layout(self, 1, 1);
        type = mp_stats_definitions_us[self->tab][sel].stat_id;
        self->last_rank = 0x7FFFFFFF;
        self->stat_id = type;
        self->first_rank = 1;
        if (type != -1) {
            if (self->clan_mode) {
                self->request_clans = 1;
            } else {
                self->request_players = 1;
            }
        }
        strs = text_get_us(0x1341);
        text_to_utf8_n(D_001E1B10_sda, text_get_us(0x1341), mp_strlen_us(text_get_us(0x1341)));
        strs = D_001E1B10_sda;
        mp_stats_set_heading(self);
        for (i = 0; i < 10; i++) {
            w = item_006C5CC8(self, i + 15);
            w->vt->unk_50(w, 0x8066CCFF);
            w = item_006C5CC8(self, i + 25);
            w->vt->unk_50(w, 0x8066CCFF);
        }
        mp_stats_fill_column(self, 0, 1, &strs);
        mp_stats_clear_column(self, 1);
        mp_stats_select_row(self, 0);
        mp_stats_enable_rows(self);
        if (self->has_rows) {
            mp_stats_restore_focus(self);
        }
        return 1;
    }

    if ((input == 3 || input == 4 || (input == 5 && mp_stats_has_row_focus(self))) && mp_stats_has_row_focus(self)) {
        if (self->show_scores) {
            level_sound_play_now(0x17, 0, 0);
            level_sound_play_now(0x14, 0, 0);
            mp_stats_set_layout(self, 1, 0);
            w = item_006C5CC8(self, 7);
            w->vt->unk_88(w, self->stat_index);
            mp_menu_select_item_us(self, 7, 0);
        }
        return 1;
    }

    if (mp_stats_has_row_focus(self)) {
        if (input == 1) {
            level_sound_play_now(3, 0, 0);
            mp_stats_select_row(self, (mp_stats_current_row(self) + 9) % 10);
            return 1;
        }
        if (input == 2) {
            level_sound_play_now(3, 0, 0);
            mp_stats_select_row(self, (mp_stats_current_row(self) + 1) % 10);
            return 1;
        }
        if (input == 14 || input == 15) {
            u8 *strs;
            s32 step;

            strs = text_get_us(0x1341);
            text_to_utf8_n(D_001E1B50_sda_006C31B8, text_get_us(0x1341), mp_strlen_us(text_get_us(0x1341)));
            strs = D_001E1B50_sda_006C31B8;
            level_sound_play_now(3, 0, 0);
            mp_stats_fill_column(self, 0, 1, &strs);
            mp_stats_clear_column(self, 1);
            if (input == 15) {
                step = 100;
            } else {
                step = 10;
            }
            self->first_rank += step;
            if (self->first_rank > self->last_rank - 10) {
                self->first_rank = self->last_rank - 10;
            }
#ifdef VERSION_ASIA
            /* Fewer than ten rows no longer give a rank below one. */
            if (self->first_rank <= 0) {
                self->first_rank = 1;
            }
#endif
            if (self->clan_mode == 1) {
                self->request_clans = 1;
            } else {
                self->request_players = 1;
            }
            return 1;
        }
        if (input == 11 || input == 12) {
            u8 *strs;
            s32 step;

            level_sound_play_now(3, 0, 0);
            if (self->first_rank < 2) {
                return 1;
            }
            strs = text_get_us(0x1341);
            text_to_utf8_n(D_001E1B90_sda_006C31B8, text_get_us(0x1341), mp_strlen_us(text_get_us(0x1341)));
            strs = D_001E1B90_sda_006C31B8;
            if (input == 12) {
                step = -100;
            } else {
                step = -10;
            }
            self->first_rank += step;
            if (self->first_rank <= 0) {
                self->first_rank = 1;
            }
            mp_stats_fill_column(self, 0, 1, &strs);
            mp_stats_clear_column(self, 1);
            if (self->clan_mode == 1) {
                self->request_clans = 1;
            } else {
                self->request_players = 1;
            }
            return 1;
        }
    }

    if (mp_menu_input(self, input) == 1) {
        return 1;
    }

    if ((input == 7 KOREA_ONLY(|| input == 6)) && mp_stats_has_row_focus(self)) {
        level_sound_play_now(4, 0, 0);
        if (!self->clan_mode) {
            s32 idx = mp_stats_current_row(self);

            if (idx != -1) {
                void *p = D_001DC1E4_sda->screens[27];

                if (p != 0) {
                    mp_player_details_select(p, self->account_ids[idx], 1);
                    D_L39_00247A74_006C31B8->goto_id = 0x1B;
                }
                return 1;
            } else {
                StatsClanIdData *game = mp_lobby_context_us->clan;
                s32 name;
                s32 slot;

                w = item_006C5CC8(self, mp_stats_current_row(self) + 15);
                name = w->vt->unk_C4(w);
                slot = self->clan_ids[mp_stats_current_row(self)];

                if (slot >= 0 && name != 0 && game->is_leader) {
                    u8 msg[80];
                    u8 buf[128];
#ifndef VERSION_ASIA
                    u8 user_name[80];
#endif
                    StatsClanIdData7 *entry;
                    StatsOnlineData *rec;
                    s32 user;
                    s32 out;
                    StatsData ok;
                    struct MpMenuManager *mgr;

                    if (slot == game->first_clan) {
                        mgr = D_L39_00247A74_006C31B8;
                        mp_menu_message_box(mgr, text_get_us(0x1693), mp_stats_empty_text_us, 4, 0.6f, 0);
                        return 1;
                    }
                    mp_sprintf_us(msg, text_get_us(0x1735), name);
                    if (mp_menu_message_box(D_L39_00247A74_006C31B8, msg, mp_stats_empty_text_us, 3, 0.6f, 0) != 1) {
                        return 1;
                    }
                    entry = mp_clan_find_by_name_us(mp_lobby_context_us->clan, name);
                    if (entry == 0) {
                        mp_sprintf_us(buf, text_get_us(0x1694), name);
                        mp_menu_message_box(D_L39_00247A74_006C31B8, buf, mp_stats_empty_text_us, 4, 0.6f, 0);
                        return 1;
                    }
                    user = entry->user;
                    rec = mp_player_lookup_account_info_us(D_001E1FD0_sda->players, user);
                    ok.on = 0;
                    if (rec != 0) {
                        ok.on = rec->online != 0;
                    }
                    if (!ok.on) {
                        mp_sprintf_us(buf, text_get_us(0x1695), name);
                        mp_menu_message_box(D_L39_00247A74_006C31B8, buf, mp_stats_empty_text_us, 4, 0.6f, 0);
                        return 1;
                    }
#ifdef VERSION_ASIA
                    mp_sprintf_us(buf, mp_stats_challenge_message_format_us, 0x43, game->first_clan, &game->unk_04);
#else
                    buf[0] = 0x43;
                    mp_sprintf_us(user_name, text_get_us(0x1696), &game->unk_04);
                    mp_sprintf_us(buf + 1, mp_stats_challenge_message_format_us, game->first_clan, user_name);
#endif
                    if (mp_player_lookup_send_private_us(mp_lobby_context_us->accounts, user, buf, 0)) {
                        if (mp_channel_join_challenge(D_001E1FD0_sda->channels, game->first_clan, entry->clan_id, &out)) {
                            mp_clan_set_opponent(game, entry->clan_id, user);
                            mgr = D_L39_00247A74_006C31B8;
                            mp_menu_message_box(mgr, text_get_us(0x1698), mp_stats_empty_text_us, 4, 0.6f, 0);
                            mp_city_set_channel_us(D_L39_00247A74_006C31B8->screens[31], out);
                            D_L39_00247A74_006C31B8->goto_id = 0x1F;
                        }
                    }
                    return 1;
                }
            }
        }
    }

    if (mp_stats_has_row_focus(self) && input != 0) {
        return 1;
    }

    {
        f32 x, y, x2, y2;

        if (mp_stats_has_row_focus(self)) {
            w = item_006C5CC8(self, self->focus);
            w->vt->unk_30(w, &x, &y);
            mp_menu_highlight_set(self, 0, 3, 3, D_001DDF38_sda, y, D_001DDF30_sda_006C31B8 - 0.025f, 0.0483f,
                              D_001DE01C_sda, D_001DE020_sda);
        } else if (self->focus == 7 && (w = item_006C5CC8(self, 7))->vt->unk_9C(w, &x, &y) &&
                   (w = item_006C5CC8(self, self->focus))->vt->unk_A0(w, &x2, &y2)) {
            mp_menu_highlight_set(self, 0, 3, 3, D_001DDF28_sda_006C31B8, y + 0.003f, D_001DDF30_sda_006C31B8 - 0.025f, y2,
                              D_001DE01C_sda, D_001DE020_sda);
        } else {
            w = item_006C5CC8(self, self->focus);
            w->vt->unk_30(w, &x, &y);
            mp_menu_highlight_set(self, 0, 3, 3, D_001DDF48_sda + x, D_001DDF4C_sda_006C31B8 + y, D_001DDF50_sda, D_001DDF54_sda_006C31B8,
                              D_001DDF58_sda_006C31B8, D_001DDF5C_sda_006C31B8);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006C31B8 */
