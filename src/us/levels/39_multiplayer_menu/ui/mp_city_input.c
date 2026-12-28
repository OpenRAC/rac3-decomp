#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/ui_types.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"

extern u8 *mp_lobby_context_us;
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
void mp_menu_select_item_us(void *, s32, s32);

/* localdecomp:start func_L39_006B9268 */
/* the widgets' virtual methods, by the offset of their slot in the vtable */
typedef void (*VI_006BBD80)(void *, s32);
typedef void (*VII_006BBD80)(void *, s32, s32);
typedef void (*VS_006BBD80)(void *, char *);
typedef void (*VFF_006BBD80)(void *, f32, f32);
typedef void (*VPP_006BBD80)(void *, f32 *, f32 *);
typedef s32 (*GET_006BBD80)(void *);
typedef void (*VF_006BBD80)(void *, f32);

typedef struct CityWidget {
    u8 pad0[0x60];
    u8 *vt;
} CityWidget;

typedef struct CityScreen {
    u8 pad0[0x110];
    CityWidget *objs[12];
    u8 pad140[0x150];
    s32 state;          /* 0x290 */
    u8 pad294[0x14];
    s32 world_id;
    char name[0x44];    /* 0x2AC */
    s32 mode;           /* 0x2F0 */
    s32 city_id;
    s32 channel_index;
    s32 has_previous;
    s32 has_next;
    s32 clan_id;
    s32 opponent_id;
    s32 challenge_id;
    u8 pad310[0x4];
    u8 request_players;
    u8 pad315[0xB];
    s32 count;          /* 0x320 */
    s32 ids[1];         /* 0x324, count entries */
    u8 pad328[0x7EDC];
    u8 request_games;
    u8 pad8205[0x7];
    s32 game_count;
    u8 *games[1];       /* 0x8210, one per list row */
    u8 pad8214[0x550];
    s32 selection;
} CityScreen;

__asm__(".extern D_L39_00249564, 4");
__asm__(".extern D_L39_00249568, 4");
__asm__(".extern D_L39_00249574, 4");
__asm__(".extern D_L39_0024957C, 4");
__asm__(".extern D_L39_00249580, 4");
__asm__(".extern D_L39_00249598, 4");
__asm__(".extern D_L39_0024959C, 4");
__asm__(".extern D_L39_002495A0, 4");
extern f32 mp_city_button_arrow_offset_us;
extern f32 D_L39_00249568;
extern f32 mp_city_row_highlight_width_scale_us;
extern f32 mp_city_focus10_arrow_offset_us;
extern f32 mp_staging_skill_icon_2_x;
extern f32 mp_city_focus7_9_arrow_offset_us;
extern f32 mp_staging_arrow_column_x;
extern f32 mp_city_focus8_arrow_offset_us;
__asm__(".extern D_L39_0024D860, 16");
extern s32 *D_L39_00247A74_006B9268;
extern s32 D_L39_0024D258_006B9268;
extern u32 D_L39_0024D25C_006B9268[] __attribute__((section(".sdata")));
extern struct MpNetworkState mp_network_state_us[];
extern char mp_city_empty_text_us[];
extern char mp_city_title_format_us[];
extern char mp_city_channel_title_format_us[];
extern char mp_city_chat_line_format_us[];

extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void mp_net_pump_us(void);
extern s32 mp_sprintf_us(char *, char *, ...);
extern void mp_memset_us(void *, s32, s32);
extern s32 mp_strcmp_us(char *, char *);


long mp_city_is_active(void *);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
void mp_menu_select_item_us(void *, s32, s32);
s32 mp_city_check_membership_us(void *);
void mp_city_refresh_chat(void *);
void mp_city_refresh_players(void *);
void mp_city_refresh_games(void *);
s32 mp_channel_join_game_chat_us(void *, s32 *);
s32 mp_channel_neighbors(void *, s32, void *, void *);
void mp_city_poll_channels_us(struct MpCityScreen *);
void mp_menu_set_title(void *, char *);
s32 mp_channel_auto_pick_us(void *, s32, s32, s32, s32);
void mp_city_set_channel_us(s32);
void mp_city_reset_lists(void *);
s32 level_sound_play_now(s32, s32, s32);
s32 mp_menu_input(void *, s32);
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void mp_player_details_select(void *, s32, s32);
u8 *mp_news_world_security_us(void *, s32, s32);
void mp_create_prepare_us(void *, s32, s32, s32, s32);
void mp_find_game_select_filters(void *, s32, s32);
s32 mp_menu_run_city_select(void *, s32);
s32 mp_menu_text_input(void *, char *, char *, s32, s32, s32, s32);
s32 mp_channel_send_chat_us(void *, char *);
void mp_chat_text_add_us(s32, char *);
s32 mp_city_choose_channel_us(struct MpCityScreen *, s32, s32, s32);
s32 mp_city_reload_channel(void);

/* Service the three live lists and channel changes. Route chat, game selection, player details
   and the Create and Find commands. Return 1 for a handled event, 0 otherwise. */
s32 mp_city_input_us(struct MpCityScreen *arg0, s32 input) {
    CityScreen *self = (CityScreen *)arg0;
    char text[0x20];
    char entry[0x40];
    char msg[0x70];
    s32 err0;
    s32 slot;
    s32 err1;
    s32 slot2;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    s32 st;

    (*(VFF_006BBD80 *)&((CityWidgetMethodsView *)self->objs[11]->vt)->unk_28)(self->objs[11], 0.885f, 0.173f);
    if (!mp_city_is_active(self)) {
        ((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->unk_284 = 0x19;
        return 0;
    }
    if (!mp_city_check_membership_us(self)) {
        return 1;
    }
    mp_city_refresh_chat(self);
    mp_city_refresh_players(self);
    mp_city_refresh_games(self);

    if (self->mode != 0) {
        if (self->mode != 1) {
            (*(VII_006BBD80 *)&((CityWidgetMethodsView *)self->objs[5]->vt)->unk_20)(self->objs[5], 0, 0);
            mp_sprintf_us(text, mp_city_title_format_us, ((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->clan + 4);
        } else {
            u8 *net = ((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->unk_4C;
            (*(VII_006BBD80 *)&((CityWidgetMethodsView *)self->objs[5]->vt)->unk_20)(self->objs[5], 3, 0);
            self->channel_index = mp_channel_neighbors(net, self->world_id, &self->has_previous, &self->has_next);
            mp_sprintf_us(text, mp_city_channel_title_format_us, self->name, self->channel_index + 1);
            mp_city_poll_channels_us(arg0);
        }
        (*(VS_006BBD80 *)&((CityWidgetMethodsView *)self->objs[0]->vt)->unk_24)(self->objs[0], text);
        (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[0]->vt)->unk_40)(self->objs[0], 2);
        mp_menu_set_title(self, self->name);
    } else {
        if (mp_channel_join_game_chat_us(((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->unk_4C, &err0)) {
            ((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->unk_284 = 0x19;
        }
        return 1;
    }

    if (self->state == 0 && self->mode == 1 && self->request_players == 0 && self->request_games == 0) {
        slot = -1;
        (*(VII_006BBD80 *)&((CityWidgetMethodsView *)self->objs[1]->vt)->unk_1C)(self->objs[1], self->has_previous != 0, 0);
        (*(VII_006BBD80 *)&((CityWidgetMethodsView *)self->objs[2]->vt)->unk_1C)(self->objs[2], self->has_next != 0, 0);
        if (self->has_previous != 0 && input == 0xB) {
            struct MpCityChannels *a = ((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->unk_4C;
            struct MpCityInputGames *b = ((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->games;
            s32 ok = 1;
            s32 start;

            a->enabled = 0;
            b->enabled = 0;
            start = divide_u64_us(timer_ticks_us(), 0x24000);
            while (a->unk_199 && b->unk_1C && a->unk_15D) {
                mp_net_pump_us();
                if ((s32)divide_u64_us(timer_ticks_us(), 0x24000) - start >= 15001) {
                    ok = 0;
                    goto end1;
                }
            }
            end1:;
            if (ok) {
                if (mp_channel_auto_pick_us(a, self->city_id, (s32)&slot, self->channel_index, 0)) {
                    ((void (*)(void *, s32))mp_city_set_channel_us)(self, slot);
                    mp_city_reset_lists(self);
                    mp_network_state_us->channel_id = slot;
                }
            }
            {
                s32 lim = 10000;
                u8 on = 1;
                a->enabled = on;
                a->interval = lim;
                b->enabled = on;
                b->interval = lim;
            }
            return 1;
        }
        if (self->has_next != 0 && input == 0xC) {
            struct MpCityChannels *a = ((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->unk_4C;
            struct MpCityInputGames *b = ((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->games;
            s32 ok = 1;
            s32 start;

            a->enabled = 0;
            b->enabled = 0;
            start = divide_u64_us(timer_ticks_us(), 0x24000);
            while (a->unk_199 && b->unk_1C && a->unk_15D) {
                mp_net_pump_us();
                if ((s32)divide_u64_us(timer_ticks_us(), 0x24000) - start >= 15001) {
                    ok = 0;
                    goto end2;
                }
            }
            end2:;
            if (ok) {
                if (mp_channel_auto_pick_us(a, self->city_id, (s32)&slot, self->channel_index, 1)) {
                    ((void (*)(void *, s32))mp_city_set_channel_us)(self, slot);
                    mp_city_reset_lists(self);
                    mp_network_state_us->channel_id = slot;
                }
            }
            {
                s32 lim = 10000;
                u8 on = 1;
                a->enabled = on;
                a->interval = lim;
                b->enabled = on;
                b->interval = lim;
            }
            return 1;
        }
    } else {
        (*(VII_006BBD80 *)&((CityWidgetMethodsView *)self->objs[1]->vt)->unk_20)(self->objs[1], 0, 0);
        (*(VII_006BBD80 *)&((CityWidgetMethodsView *)self->objs[2]->vt)->unk_20)(self->objs[2], 0, 0);
    }

    if (input == 3 || input == 4) {
        st = self->state;
        if (st == 7) {
            if (self->mode != 2 && self->mode != 3) {
                mp_menu_select_item_us(self, 0, 0);
            } else {
                mp_menu_select_item_us(self, self->selection, 0);
            }
        } else if (st == 9) {
            mp_menu_select_item_us(self, self->selection, 0);
        } else if (st == 0) {
            mp_menu_select_item_us(self, 7, 0);
        } else if (st >= 4 && st <= 6) {
            self->selection = st;
            mp_menu_select_item_us(self, 9, 0);
        }
        level_sound_play_now(3, 0, 0);
        return 1;
    }

    if (self->state == 8) {
        if (input == 1 && (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[8]->vt)->unk_8C)(self->objs[8]) == 0) {
            return 1;
        }
        if (input == 2) {
            s32 sel = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[self->state]->vt)->unk_8C)(self->objs[self->state]);
            if (sel == (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[self->state]->vt)->unk_78)(self->objs[self->state]) - 1) {
                return 1;
            }
        }
    }
    if (self->state == 10) {
        if (input == 1 && (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[10]->vt)->unk_8C)(self->objs[10]) == 0) {
            return 1;
        }
        if (input == 2) {
            s32 sel = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[self->state]->vt)->unk_8C)(self->objs[self->state]);
            if (sel == (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[self->state]->vt)->unk_78)(self->objs[self->state]) - 1) {
                return 1;
            }
        }
    }

    if (input == 0xF) {
        s32 sel = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_8C)(self->objs[3]);
        s32 cnt = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_78)(self->objs[3]);
        s32 page = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_74)(self->objs[3]);
        s32 last = cnt - 1;
        s32 t = (sel / page + 2) * page - 1;
        (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_88)(self->objs[3], last < t ? last : t);
        return 1;
    }
    if (input == 0xE) {
        s32 sel = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_8C)(self->objs[3]);
        s32 page = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_74)(self->objs[3]);
        s32 q = sel / page;
        if (q == 0) {
            return 1;
        }
        (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_88)(self->objs[3], (q - 1) * page);
        return 1;
    }
    if (input == 5) {
        st = self->state;
        if (st == 10) {
            level_sound_play_now(0x17, 0, 0);
            (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[10]->vt)->unk_80)(self->objs[10], 0);
            (*(VII_006BBD80 *)&((CityWidgetMethodsView *)self->objs[10]->vt)->unk_20)(self->objs[10], 2, 0);
            mp_menu_select_item_us(self, 9, 0);
            return 1;
        }
        if (st == 8) {
            level_sound_play_now(0x17, 0, 0);
            (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[8]->vt)->unk_80)(self->objs[8], 0);
            (*(VII_006BBD80 *)&((CityWidgetMethodsView *)self->objs[8]->vt)->unk_20)(self->objs[8], 2, 0);
            mp_menu_select_item_us(self, 7, 0);
            return 1;
        }
        if (self->mode == 2 || self->mode == 3) {
            if (((MpNewsChatReplyMpLobbyContextClan *)((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->clan)->unk_34) {
                ((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->unk_284 = 9;
            } else {
                ((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->unk_284 = 6;
            }
        } else {
            level_sound_play_now(0x17, 0, 0);
            if (mp_channel_join_game_chat_us(((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->unk_4C, &err1)) {
                ((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->unk_284 = 0x19;
            }
            return 1;
        }
    }
    if (input == 7 KOREA_ONLY(|| input == 6)) {
        st = self->state;
        if (st == 9 && self->count > 0) {
            level_sound_play_now(4, 0, 0);
            (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[10]->vt)->unk_80)(self->objs[10], 1);
            (*(VII_006BBD80 *)&((CityWidgetMethodsView *)self->objs[10]->vt)->unk_20)(self->objs[10], 3, 0);
            mp_menu_select_item_us(self, 10, 0);
            (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[10]->vt)->unk_84)(self->objs[10], 1);
            (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[10]->vt)->unk_88)(self->objs[10], 0);
            return 1;
        }
        if (st == 7 && self->game_count > 0) {
            level_sound_play_now(4, 0, 0);
            (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[8]->vt)->unk_80)(self->objs[8], 1);
            (*(VII_006BBD80 *)&((CityWidgetMethodsView *)self->objs[8]->vt)->unk_20)(self->objs[8], 3, 0);
            (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[10]->vt)->unk_84)(self->objs[10], 1);
            mp_menu_select_item_us(self, 8, 0);
            (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[8]->vt)->unk_88)(self->objs[8], 0);
            return 1;
        }
    }
    if (input == 1) {
        st = self->state;
        if (st == 7) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 9, 0);
            return 1;
        }
        if (st == 0) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 6, 0);
            return 1;
        }
        if (st == 4) {
            level_sound_play_now(3, 0, 0);
            if (self->mode != 2 && self->mode != 3) {
                mp_menu_select_item_us(self, 0, 0);
            } else {
                mp_menu_select_item_us(self, 6, 0);
            }
            return 1;
        }
        if (st == 9) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 7, 0);
            return 1;
        }
        if (st == 5) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 4, 0);
            return 1;
        }
        if (st == 6) {
            level_sound_play_now(3, 0, 0);
            if (self->mode != 1) {
                mp_menu_select_item_us(self, 4, 0);
            } else {
                mp_menu_select_item_us(self, 5, 0);
            }
            return 1;
        }
    }
    if (input == 2) {
        st = self->state;
        if (st == 7) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 9, 0);
            return 1;
        }
        if (st == 9) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 7, 0);
            return 1;
        }
        if (st == 6) {
            level_sound_play_now(3, 0, 0);
            if (self->mode != 2 && self->mode != 3) {
                mp_menu_select_item_us(self, 0, 0);
            } else {
                mp_menu_select_item_us(self, 4, 0);
            }
            return 1;
        }
        if (st == 0) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 4, 0);
            return 1;
        }
        if (st == 4) {
            level_sound_play_now(3, 0, 0);
            if (self->mode != 1) {
                mp_menu_select_item_us(self, 6, 0);
            } else {
                mp_menu_select_item_us(self, 5, 0);
            }
            return 1;
        }
        if (st == 5) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item_us(self, 6, 0);
            return 1;
        }
    }

    if (D_L39_0024D258_006B9268 != 0) {
        s32 ok = 1;
        s32 i;

        for (i = 0; ok && i < D_L39_0024D258_006B9268; i++) {
            switch (D_L39_0024D25C_006B9268[i]) {
            case '/':
            case '\\':
            case '`':
            case '~':
                ok = 0;
                break;
            }
        }
        if (ok) {
            input = 7;
            self->state = 4;
        }
    }

    if (input == 7 KOREA_ONLY(|| input == 6)) {
        st = self->state;
        if (st == 3) {
            (*(VI_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_14)(self->objs[3], BY_VERSION(7, 7, input));
        } else if (st == 10) {
            s32 sel;
            level_sound_play_now(4, 0, 0);
            sel = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[10]->vt)->unk_8C)(self->objs[10]);
            if (sel >= 0 && sel < self->count && self->ids[sel] != -1) {
                mp_player_details_select(((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->screen, self->ids[sel], 1);
                ((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->unk_284 = 0x1B;
            }
            return 1;
        } else if (st == 8) {
            s32 sel;
            level_sound_play_now(4, 0, 0);
            sel = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[8]->vt)->unk_8C)(self->objs[8]);
            if (sel >= 0) {
                if (self->games[sel] != 0) {
                    s32 id = ((struct MpCityInputRecord2 *)self->games[sel])->unk_1C;
                    if (id >= 0) {
                        s32 who = *((MpLobbyContextData *)mp_lobby_context_us)->unk_4C;
                        s32 extra = 0;
                        MpCityInputInvite *r = mp_news_world_security_us(((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->news, 0, id);
                        struct MpMenuManager *g;
                        struct MpCityInputRecord *dst;
                        s32 v;
                        if (r != 0) {
                            extra = r->team;
                        }
                        v = ((struct MpCityInputRecord2 *)self->games[sel])->unk_48;
                        g = (struct MpMenuManager *)D_L39_00247A74_006B9268;
                        dst = g->screens[16];
                        dst->world_id = id;
                        dst->team = extra;
                        dst->current_channel = who;
                        dst->game_field = v;
                        g->goto_id = 0x10;
                    }
                }
            }
            return 1;
        } else if (st == 6) {
            void *menu;
            level_sound_play_now(4, 0, 0);
            menu = ((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->menu;
            if (self->mode == 1) {
                mp_create_prepare_us(menu, 1, -1, -1, -1);
            } else if (self->mode == 2) {
                mp_create_prepare_us(menu, 2, -1, -1, -1);
            } else if (self->mode == 3) {
                mp_create_prepare_us(menu, 3, self->clan_id, self->opponent_id, self->challenge_id);
            }
            ((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->unk_284 = 0xC;
            return 1;
        } else if (st == 5) {
            void *menu;
            level_sound_play_now(4, 0, 0);
            menu = ((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->menu2;
            if (self->mode == 1) {
                mp_find_game_select_filters(menu, 1, self->city_id);
            } else if (self->mode == 2 || self->mode == 3) {
                mp_find_game_select_filters(menu, 2, *((MpLobbyContextData *)mp_lobby_context_us)->unk_38);
            }
            ((struct MpClanMessageScreenCheckStateMpMenuManager *)D_L39_00247A74_006B9268)->unk_284 = 0xF;
            return 1;
        } else if (st == 0) {
            s32 mode;
            level_sound_play_now(4, 0, 0);
            mode = self->mode;
            if (mode == 1) {
                s32 room = mp_menu_run_city_select(D_L39_00247A74_006B9268, 1);
                if (room >= 0x28 && room < 0x64) {
                    struct MpMenuManager *g = mp_network_state_us;
                    if (room != *(s32 *)&g->screens[6]) {
                        s32 ok;
                        slot2 = -1;
                        ok = mp_city_choose_channel_us(arg0, (s32)mp_city_empty_text_us, (s32)&slot2, room);
                        if (ok == 1 && ((s32 (*)(void *, s32))mp_city_reload_channel)(self, slot2) == 1) {
                            *(s32 *)&g->screens[6] = room;
                            ((void (*)(void *, s32))mp_city_set_channel_us)(self, slot2);
                            mp_city_reset_lists(self);
                        }
                    }
                }
            }
            return 1;
        } else if (st == 4) {
            struct MpMenuManager *g;
            s32 ok;
            level_sound_play_now(4, 0, 0);
            g = mp_network_state_us;
            ok = 1;
            if ((f32)g->unk_2E0 > 60.0f) {
                switch (g->state) {
                case 2:
                case 13:
                case 35:
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                s32 n = 0;
                s32 i;

                mp_memset_us(entry, 0, 0x40);
                for (i = 0; i < D_L39_0024D258_006B9268; i++) {
                    u32 c = D_L39_0024D25C_006B9268[i];
                    if (c != 8 && c != 0x1B && c != 9 && c != 10 && !(c & 0x80000000)
                        && (c >= 0x20 && c <= 0x100)) {
                        entry[n++] = D_L39_0024D25C_006B9268[i];
                    }
                }
                entry[n] = 0;
                mp_menu_text_input(D_L39_00247A74_006B9268, mp_city_empty_text_us, entry, 0, 0x3E, 0, 0);
                if (mp_strcmp_us(entry, mp_city_empty_text_us)) {
                    mp_sprintf_us(msg, mp_city_chat_line_format_us, ((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->unk_30 + 4, entry);
                    if (mp_channel_send_chat_us(((struct MpNewsChatReplyMpLobbyContext *)mp_lobby_context_us)->unk_4C, entry)) {
                        mp_chat_text_add_us(0, msg);
                    }
                }
                return 1;
            }
        }
    }

    if (mp_menu_input(self, input) == 1) {
        return 1;
    }

    st = self->state;
    if (st == 8 || st == 10) {
        f32 k;
        s32 sel;
        s32 last;
        s32 arrow;

        (*(VPP_006BBD80 *)&((CityWidgetMethodsView *)self->objs[st]->vt)->unk_9C)(self->objs[st], &x, &y);
        (*(VPP_006BBD80 *)&((CityWidgetMethodsView *)self->objs[self->state]->vt)->unk_A0)(self->objs[self->state], &w, &h);
        if (self->state == 8) {
            k = mp_city_focus8_arrow_offset_us;
            y += -0.005f;
        } else {
            k = mp_city_focus10_arrow_offset_us;
            y += -0.001f;
        }
        mp_menu_highlight_set(self, 0, 3, 3, x + w * 0.5f, y, w * mp_city_row_highlight_width_scale_us, h * 0.75f, k, mp_staging_skill_icon_2_x);
        arrow = 3;
        sel = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[self->state]->vt)->unk_8C)(self->objs[self->state]);
        last = (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[self->state]->vt)->unk_78)(self->objs[self->state]) - 1;
        if (sel == 0) {
            arrow = 2;
            if (last == 0) {
                arrow = 0;
            }
        } else if (sel == (*(GET_006BBD80 *)&((CityWidgetMethodsView *)self->objs[self->state]->vt)->unk_78)(self->objs[self->state]) - 1) {
            arrow = 1;
        }
        mp_menu_highlight_move(self, arrow, 3, 3, x + w * 0.5f + 0.001f, y);
    } else if (st == 7 || st == 9) {
        (*(VPP_006BBD80 *)&((CityWidgetMethodsView *)self->objs[st]->vt)->unk_30)(self->objs[st], &x, &y);
        (*(VPP_006BBD80 *)&((CityWidgetMethodsView *)self->objs[self->state]->vt)->unk_34)(self->objs[self->state], &w, &h);
        mp_menu_highlight_set(self, 0, 3, 3, x, y, w, h, mp_city_focus7_9_arrow_offset_us, mp_staging_arrow_column_x);
        mp_menu_highlight_move(self, 0, 1, 3, x + -0.005f, y);
    } else {
        s32 arrow;
        switch (st) {
        case 4:
            arrow = 2;
            break;
        case 5:
            arrow = 3;
            break;
        case 6:
            arrow = 1;
            break;
        default:
            arrow = 0;
            break;
        }
        (*(VPP_006BBD80 *)&((CityWidgetMethodsView *)self->objs[st]->vt)->unk_30)(self->objs[st], &x, &y);
        (*(VPP_006BBD80 *)&((CityWidgetMethodsView *)self->objs[self->state]->vt)->unk_34)(self->objs[self->state], &w, &h);
        mp_menu_highlight_set(self, 0, 3, 3, x, y, w, h * 1.15f, mp_city_button_arrow_offset_us, D_L39_00249568);
        mp_menu_highlight_move(self, arrow, 3, 3, x, y);
    }
    (*(VFF_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_28)(self->objs[3], 0.31f, 0.44f);
    (*(VFF_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_38)(self->objs[3], 0.4f, 0.44f);
    (*(VF_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_94)(self->objs[3], 1.0f);
    (*(VF_006BBD80 *)&((CityWidgetMethodsView *)self->objs[3]->vt)->unk_90)(self->objs[3], 0.045f);
    (*(VF_006BBD80 *)&((CityWidgetMethodsView *)self->objs[8]->vt)->unk_E4)(self->objs[8], 0.23f);
    return 0;
}
/* localdecomp:end func_L39_006B9268 */
