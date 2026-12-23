#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_city_input.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_game_settings_dispose(void *, s32);

/* declared by functions of L39_006BBB38.c, which this file was cut from */
extern u8 *mp_lobby_context;
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
void mp_menu_select_item(void *, s32, s32);

/* localdecomp:start func_L39_006BBD80 */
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
    u8 *methods;
} CityWidget;

typedef struct CityScreen {
    u8 pad0[0x110];
    CityWidget *items[12];
    u8 pad140[0x150];
    s32 focus;          /* 0x290 */
    u8 pad294[0x14];
    s32 worldId;
    char title[0x44];    /* 0x2AC */
    s32 channelType;           /* 0x2F0 */
    s32 cityId;
    s32 channelIndex;
    s32 hasPrevious;
    s32 hasNext;
    s32 clanId;
    s32 opponentId;
    s32 challengeId;
    u8 pad310[0x4];
    u8 requestPlayers;
    u8 pad315[0xB];
    s32 count;          /* 0x320 */
    s32 ids[1];         /* 0x324, count entries */
    u8 pad328[0x7EDC];
    u8 requestGames;
    u8 pad8205[0x7];
    s32 gameCount;
    u8 *games[1];       /* 0x8210, one per list row */
    u8 pad8214[0x550];
    s32 selection;
} CityScreen;

__asm__(".extern D_L39_00249414, 4");
__asm__(".extern D_L39_00249418, 4");
__asm__(".extern D_L39_00249424, 4");
__asm__(".extern D_L39_0024942C, 4");
__asm__(".extern D_L39_00249430, 4");
__asm__(".extern D_L39_00249448, 4");
__asm__(".extern D_L39_0024944C, 4");
__asm__(".extern D_L39_00249450, 4");
extern f32 mp_city_button_arrow_offset;
extern f32 D_L39_00249418;
extern f32 mp_city_row_highlight_width_scale;
extern f32 mp_city_focus10_arrow_offset;
extern f32 D_L39_00249430;
extern f32 mp_city_focus7_9_arrow_offset;
extern f32 D_L39_0024944C;
extern f32 mp_city_focus8_arrow_offset;
__asm__(".extern D_L39_0024D760, 16");
extern u8 *mp_lobby_context;
extern s32 *mp_menu_manager;
extern s32 mp_keyboard_event_count;
extern u32 mp_keyboard_events[] __attribute__((section(".sdata")));
extern u8 mp_network_state[];
extern char mp_city_empty_text[];
extern char mp_city_title_format[];
extern char mp_city_channel_title_format[];
extern char mp_city_chat_line_format[];

extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void mp_net_pump(void);
extern s32 mp_sprintf(char *, char *, ...);
extern void *mp_memset(void *, s32, s32);
extern s32 mp_strcmp(char *, char *);
long mp_city_is_active(void *);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
void mp_menu_select_item(void *, s32, s32);
s32 mp_city_check_membership(void *);
void mp_city_refresh_chat(void *);
void mp_city_refresh_players(void *);
void mp_city_refresh_games(void *);
s32 mp_channel_join_game_chat(void *, s32 *);
s32 mp_channel_neighbors(void *, s32, void *, void *);
void mp_city_poll_channels(u8 *);
void mp_menu_set_title(void *, char *);
s32 mp_channel_auto_pick(void *, s32, s32, s32, s32);
void mp_city_set_channel(void *, s32);
void mp_city_reset_lists(void *);
s32 level_sound_play_now(s32, s32, s32);
s32 mp_menu_input(void *, s32);
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void mp_player_details_select(void *, s32, s32);
u8 *mp_news_world_security(void *, s32, s32);
void mp_create_prepare(void *, s32, s32, s32, s32);
void mp_find_game_select_filters(void *, s32, s32);
s32 mp_menu_run_city_select(void *, s32);
s32 mp_menu_text_input(void *, char *, char *, s32, s32, s32, s32);
s32 mp_channel_send_chat(void *, char *);
void mp_chat_text_add(s32, char *);
s32 mp_city_choose_channel(u8 *, s32, s32, s32);
s32 mp_city_reload_channel(void);

/* mp_city_input: (page, event) Service the three live lists and channel changes. Route chat,
 * game selection, player details and the Create and Find commands. Return 1 for a handled
 * event, 0 otherwise. */
s32 mp_city_input(u8 *page, s32 event) {
    CityScreen *screen = (CityScreen *)page;
    char text[0x20];
    char entry[0x40];
    char message[0x70];
    s32 leaveStatus;
    s32 channel;
    s32 changeStatus;
    s32 newChannel;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 state;

    (*(VFF_006BBD80 *)(screen->items[11]->methods + 0x28))(screen->items[11], 0.885f, 0.173f);
    /* Wait for channel identification before polling the lists. */
    if (!mp_city_is_active(screen)) {
        *(s32 *)((u8 *)mp_menu_manager + 0x284) = 0x19;
        return 0;
    }
    if (!mp_city_check_membership(screen)) {
        return 1;
    }
    mp_city_refresh_chat(screen);
    mp_city_refresh_players(screen);
    mp_city_refresh_games(screen);

    if (screen->channelType != 0) {
        if (screen->channelType != 1) {
            (*(VII_006BBD80 *)(screen->items[5]->methods + 0x20))(screen->items[5], 0, 0);
            mp_sprintf(text, mp_city_title_format, *(u8 **)(mp_lobby_context + 0x38) + 4);
        } else {
            u8 *channels = *(u8 **)(mp_lobby_context + 0x4C);
            (*(VII_006BBD80 *)(screen->items[5]->methods + 0x20))(screen->items[5], 3, 0);
            screen->channelIndex = mp_channel_neighbors(channels, screen->worldId, &screen->hasPrevious, &screen->hasNext);
            mp_sprintf(text, mp_city_channel_title_format, screen->title, screen->channelIndex + 1);
            mp_city_poll_channels(page);
        }
        (*(VS_006BBD80 *)(screen->items[0]->methods + 0x24))(screen->items[0], text);
        (*(VI_006BBD80 *)(screen->items[0]->methods + 0x40))(screen->items[0], 2);
        mp_menu_set_title(screen, screen->title);
    } else {
        if (mp_channel_join_game_chat(*(u8 **)(mp_lobby_context + 0x4C), &leaveStatus)) {
            *(s32 *)((u8 *)mp_menu_manager + 0x284) = 0x19;
        }
        return 1;
    }

    if (screen->focus == 0 && screen->channelType == 1 && screen->requestPlayers == 0 && screen->requestGames == 0) {
        channel = -1;
        (*(VII_006BBD80 *)(screen->items[1]->methods + 0x1C))(screen->items[1], screen->hasPrevious != 0, 0);
        (*(VII_006BBD80 *)(screen->items[2]->methods + 0x1C))(screen->items[2], screen->hasNext != 0, 0);
        if (screen->hasPrevious != 0 && event == 0xB) {
            u8 *browser = *(u8 **)(mp_lobby_context + 0x4C);
            u8 *games = *(u8 **)(mp_lobby_context + 0x70);
            s32 ok = 1;
            s32 start;

            browser[0x168] = 0;
            games[0x10] = 0;
            start = func_00130760(timer_ticks(), 0x24000);
            while (browser[0x199] && games[0x1C] && browser[0x15D]) {
                mp_net_pump();
                if ((s32)func_00130760(timer_ticks(), 0x24000) - start >= 15001) {
                    ok = 0;
                    goto end1;
                }
            }
            end1:;
            if (ok) {
                if (mp_channel_auto_pick(browser, screen->cityId, (s32)&channel, screen->channelIndex, 0)) {
                    ((void (*)(void *, s32))mp_city_set_channel)(screen, channel);
                    mp_city_reset_lists(screen);
                    *(s32 *)(mp_network_state + 0x78) = channel;
                }
            }
            {
                s32 interval = 10000;
                u8 enabled = 1;
                browser[0x168] = enabled;
                *(s32 *)(browser + 0x16C) = interval;
                games[0x10] = enabled;
                *(s32 *)(games + 0x14) = interval;
            }
            return 1;
        }
        if (screen->hasNext != 0 && event == 0xC) {
            u8 *browser = *(u8 **)(mp_lobby_context + 0x4C);
            u8 *games = *(u8 **)(mp_lobby_context + 0x70);
            s32 ok = 1;
            s32 start;

            browser[0x168] = 0;
            games[0x10] = 0;
            start = func_00130760(timer_ticks(), 0x24000);
            while (browser[0x199] && games[0x1C] && browser[0x15D]) {
                mp_net_pump();
                if ((s32)func_00130760(timer_ticks(), 0x24000) - start >= 15001) {
                    ok = 0;
                    goto end2;
                }
            }
            end2:;
            if (ok) {
                if (mp_channel_auto_pick(browser, screen->cityId, (s32)&channel, screen->channelIndex, 1)) {
                    ((void (*)(void *, s32))mp_city_set_channel)(screen, channel);
                    mp_city_reset_lists(screen);
                    *(s32 *)(mp_network_state + 0x78) = channel;
                }
            }
            {
                s32 interval = 10000;
                u8 enabled = 1;
                browser[0x168] = enabled;
                *(s32 *)(browser + 0x16C) = interval;
                games[0x10] = enabled;
                *(s32 *)(games + 0x14) = interval;
            }
            return 1;
        }
    } else {
        (*(VII_006BBD80 *)(screen->items[1]->methods + 0x20))(screen->items[1], 0, 0);
        (*(VII_006BBD80 *)(screen->items[2]->methods + 0x20))(screen->items[2], 0, 0);
    }

    if (event == 3 || event == 4) {
        state = screen->focus;
        if (state == 7) {
            if (screen->channelType != 2 && screen->channelType != 3) {
                mp_menu_select_item(screen, 0, 0);
            } else {
                mp_menu_select_item(screen, screen->selection, 0);
            }
        } else if (state == 9) {
            mp_menu_select_item(screen, screen->selection, 0);
        } else if (state == 0) {
            mp_menu_select_item(screen, 7, 0);
        } else if (state >= 4 && state <= 6) {
            screen->selection = state;
            mp_menu_select_item(screen, 9, 0);
        }
        level_sound_play_now(3, 0, 0);
        return 1;
    }

    if (screen->focus == 8) {
        if (event == 1 && (*(GET_006BBD80 *)(screen->items[8]->methods + 0x8C))(screen->items[8]) == 0) {
            return 1;
        }
        if (event == 2) {
            s32 selection = (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x8C))(screen->items[screen->focus]);
            if (selection == (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x78))(screen->items[screen->focus]) - 1) {
                return 1;
            }
        }
    }
    if (screen->focus == 10) {
        if (event == 1 && (*(GET_006BBD80 *)(screen->items[10]->methods + 0x8C))(screen->items[10]) == 0) {
            return 1;
        }
        if (event == 2) {
            s32 selection = (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x8C))(screen->items[screen->focus]);
            if (selection == (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x78))(screen->items[screen->focus]) - 1) {
                return 1;
            }
        }
    }

    if (event == 0xF) {
        s32 selection = (*(GET_006BBD80 *)(screen->items[3]->methods + 0x8C))(screen->items[3]);
        s32 rowCount = (*(GET_006BBD80 *)(screen->items[3]->methods + 0x78))(screen->items[3]);
        s32 pageValue = (*(GET_006BBD80 *)(screen->items[3]->methods + 0x74))(screen->items[3]);
        s32 last = rowCount - 1;
        s32 target = (selection / pageValue + 2) * pageValue - 1;
        (*(VI_006BBD80 *)(screen->items[3]->methods + 0x88))(screen->items[3], last < target ? last : target);
        return 1;
    }
    if (event == 0xE) {
        s32 selection = (*(GET_006BBD80 *)(screen->items[3]->methods + 0x8C))(screen->items[3]);
        s32 pageValue = (*(GET_006BBD80 *)(screen->items[3]->methods + 0x74))(screen->items[3]);
        s32 pageIndex = selection / pageValue;
        if (pageIndex == 0) {
            return 1;
        }
        (*(VI_006BBD80 *)(screen->items[3]->methods + 0x88))(screen->items[3], (pageIndex - 1) * pageValue);
        return 1;
    }
    if (event == 5) {
        state = screen->focus;
        if (state == 10) {
            level_sound_play_now(0x17, 0, 0);
            (*(VI_006BBD80 *)(screen->items[10]->methods + 0x80))(screen->items[10], 0);
            (*(VII_006BBD80 *)(screen->items[10]->methods + 0x20))(screen->items[10], 2, 0);
            mp_menu_select_item(screen, 9, 0);
            return 1;
        }
        if (state == 8) {
            level_sound_play_now(0x17, 0, 0);
            (*(VI_006BBD80 *)(screen->items[8]->methods + 0x80))(screen->items[8], 0);
            (*(VII_006BBD80 *)(screen->items[8]->methods + 0x20))(screen->items[8], 2, 0);
            mp_menu_select_item(screen, 7, 0);
            return 1;
        }
        if (screen->channelType == 2 || screen->channelType == 3) {
            if (*(u8 *)(*(u8 **)(mp_lobby_context + 0x38) + 0x34)) {
                *(s32 *)((u8 *)mp_menu_manager + 0x284) = 9;
            } else {
                *(s32 *)((u8 *)mp_menu_manager + 0x284) = 6;
            }
        } else {
            level_sound_play_now(0x17, 0, 0);
            if (mp_channel_join_game_chat(*(u8 **)(mp_lobby_context + 0x4C), &changeStatus)) {
                *(s32 *)((u8 *)mp_menu_manager + 0x284) = 0x19;
            }
            return 1;
        }
    }
    if (event == 7) {
        state = screen->focus;
        if (state == 9 && screen->count > 0) {
            level_sound_play_now(4, 0, 0);
            (*(VI_006BBD80 *)(screen->items[10]->methods + 0x80))(screen->items[10], 1);
            (*(VII_006BBD80 *)(screen->items[10]->methods + 0x20))(screen->items[10], 3, 0);
            mp_menu_select_item(screen, 10, 0);
            (*(VI_006BBD80 *)(screen->items[10]->methods + 0x84))(screen->items[10], 1);
            (*(VI_006BBD80 *)(screen->items[10]->methods + 0x88))(screen->items[10], 0);
            return 1;
        }
        if (state == 7 && screen->gameCount > 0) {
            level_sound_play_now(4, 0, 0);
            (*(VI_006BBD80 *)(screen->items[8]->methods + 0x80))(screen->items[8], 1);
            (*(VII_006BBD80 *)(screen->items[8]->methods + 0x20))(screen->items[8], 3, 0);
            (*(VI_006BBD80 *)(screen->items[10]->methods + 0x84))(screen->items[10], 1);
            mp_menu_select_item(screen, 8, 0);
            (*(VI_006BBD80 *)(screen->items[8]->methods + 0x88))(screen->items[8], 0);
            return 1;
        }
    }
    if (event == 1) {
        state = screen->focus;
        if (state == 7) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item(screen, 9, 0);
            return 1;
        }
        if (state == 0) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item(screen, 6, 0);
            return 1;
        }
        if (state == 4) {
            level_sound_play_now(3, 0, 0);
            if (screen->channelType != 2 && screen->channelType != 3) {
                mp_menu_select_item(screen, 0, 0);
            } else {
                mp_menu_select_item(screen, 6, 0);
            }
            return 1;
        }
        if (state == 9) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item(screen, 7, 0);
            return 1;
        }
        if (state == 5) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item(screen, 4, 0);
            return 1;
        }
        if (state == 6) {
            level_sound_play_now(3, 0, 0);
            if (screen->channelType != 1) {
                mp_menu_select_item(screen, 4, 0);
            } else {
                mp_menu_select_item(screen, 5, 0);
            }
            return 1;
        }
    }
    if (event == 2) {
        state = screen->focus;
        if (state == 7) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item(screen, 9, 0);
            return 1;
        }
        if (state == 9) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item(screen, 7, 0);
            return 1;
        }
        if (state == 6) {
            level_sound_play_now(3, 0, 0);
            if (screen->channelType != 2 && screen->channelType != 3) {
                mp_menu_select_item(screen, 0, 0);
            } else {
                mp_menu_select_item(screen, 4, 0);
            }
            return 1;
        }
        if (state == 0) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item(screen, 4, 0);
            return 1;
        }
        if (state == 4) {
            level_sound_play_now(3, 0, 0);
            if (screen->channelType != 1) {
                mp_menu_select_item(screen, 6, 0);
            } else {
                mp_menu_select_item(screen, 5, 0);
            }
            return 1;
        }
        if (state == 5) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item(screen, 6, 0);
            return 1;
        }
    }

    if (mp_keyboard_event_count != 0) {
        s32 ok = 1;
        s32 i;

        for (i = 0; ok && i < mp_keyboard_event_count; i++) {
            switch (mp_keyboard_events[i]) {
            case '/':
            case '\\':
            case '`':
            case '~':
                ok = 0;
                break;
            }
        }
        if (ok) {
            event = 7;
            screen->focus = 4;
        }
    }

    if (event == 7) {
        state = screen->focus;
        if (state == 3) {
            (*(VI_006BBD80 *)(screen->items[3]->methods + 0x14))(screen->items[3], 7);
        } else if (state == 10) {
            s32 selection;
            level_sound_play_now(4, 0, 0);
            selection = (*(GET_006BBD80 *)(screen->items[10]->methods + 0x8C))(screen->items[10]);
            if (selection >= 0 && selection < screen->count && screen->ids[selection] != -1) {
                mp_player_details_select(*(void **)((u8 *)mp_menu_manager + 0xD0), screen->ids[selection], 1);
                *(s32 *)((u8 *)mp_menu_manager + 0x284) = 0x1B;
            }
            return 1;
        } else if (state == 8) {
            s32 selection;
            level_sound_play_now(4, 0, 0);
            selection = (*(GET_006BBD80 *)(screen->items[8]->methods + 0x8C))(screen->items[8]);
            if (selection >= 0) {
                if (screen->games[selection] != 0) {
                    s32 worldId = *(s32 *)(screen->games[selection] + 0x1C);
                    if (worldId >= 0) {
                        s32 currentChannel = **(s32 **)(mp_lobby_context + 0x4C);
                        s32 team = 0;
                        u8 *invite = mp_news_world_security(*(void **)(mp_lobby_context + 0x54), 0, worldId);
                        u8 *context;
                        u8 *info;
                        s32 gameField;
                        if (invite != 0) {
                            team = *(s32 *)(invite + 0x24);
                        }
                        gameField = *(s32 *)(screen->games[selection] + 0x48);
                        context = (u8 *)mp_menu_manager;
                        info = *(u8 **)(context + 0xA4);
                        *(s32 *)(info + 0x2A8) = worldId;
                        *(s32 *)(info + 0x2AC) = team;
                        *(s32 *)(info + 0x2B0) = currentChannel;
                        *(s32 *)(info + 0x2B4) = gameField;
                        *(s32 *)(context + 0x284) = 0x10;
                    }
                }
            }
            return 1;
        } else if (state == 6) {
            void *menu;
            level_sound_play_now(4, 0, 0);
            menu = *(void **)((u8 *)mp_menu_manager + 0x94);
            if (screen->channelType == 1) {
                mp_create_prepare(menu, 1, -1, -1, -1);
            } else if (screen->channelType == 2) {
                mp_create_prepare(menu, 2, -1, -1, -1);
            } else if (screen->channelType == 3) {
                mp_create_prepare(menu, 3, screen->clanId, screen->opponentId, screen->challengeId);
            }
            *(s32 *)((u8 *)mp_menu_manager + 0x284) = 0xC;
            return 1;
        } else if (state == 5) {
            void *menu;
            level_sound_play_now(4, 0, 0);
            menu = *(void **)((u8 *)mp_menu_manager + 0xA0);
            if (screen->channelType == 1) {
                mp_find_game_select_filters(menu, 1, screen->cityId);
            } else if (screen->channelType == 2 || screen->channelType == 3) {
                mp_find_game_select_filters(menu, 2, **(s32 **)(mp_lobby_context + 0x38));
            }
            *(s32 *)((u8 *)mp_menu_manager + 0x284) = 0xF;
            return 1;
        } else if (state == 0) {
            s32 mode;
            level_sound_play_now(4, 0, 0);
            mode = screen->channelType;
            if (mode == 1) {
                s32 room = mp_menu_run_city_select(mp_menu_manager, 1);
                if (room >= 0x28 && room < 0x64) {
                    u8 *context = mp_network_state;
                    if (room != *(s32 *)(context + 0x7C)) {
                        s32 ok;
                        newChannel = -1;
                        ok = mp_city_choose_channel(page, (s32)mp_city_empty_text, (s32)&newChannel, room);
                        if (ok == 1 && ((s32 (*)(void *, s32))mp_city_reload_channel)(screen, newChannel) == 1) {
                            *(s32 *)(context + 0x7C) = room;
                            ((void (*)(void *, s32))mp_city_set_channel)(screen, newChannel);
                            mp_city_reset_lists(screen);
                        }
                    }
                }
            }
            return 1;
        } else if (state == 4) {
            u8 *context;
            s32 ok;
            level_sound_play_now(4, 0, 0);
            context = mp_network_state;
            ok = 1;
            if ((f32)*(s32 *)(context + 0x2E0) > 50.0f) {
                switch (*(s32 *)(context + 0x2DC)) {
                case 2:
                case 13:
                case 35:
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                s32 length = 0;
                s32 i;

                mp_memset(entry, 0, 0x40);
                for (i = 0; i < mp_keyboard_event_count; i++) {
                    u32 character = mp_keyboard_events[i];
                    if (character != 8 && character != 0x1B && character != 9 && character != 10 && !(character & 0x80000000)
                        && (character >= 0x20 && character <= 0x100)) {
                        entry[length++] = mp_keyboard_events[i];
                    }
                }
                entry[length] = 0;
                mp_menu_text_input(mp_menu_manager, mp_city_empty_text, entry, 0, 0x3E, 0, 0);
                if (mp_strcmp(entry, mp_city_empty_text)) {
                    mp_sprintf(message, mp_city_chat_line_format, *(u8 **)(mp_lobby_context + 0x30) + 4, entry);
                    if (mp_channel_send_chat(*(u8 **)(mp_lobby_context + 0x4C), entry)) {
                        mp_chat_text_add(0, message);
                    }
                }
                return 1;
            }
        }
    }

    if (mp_menu_input(screen, event) == 1) {
        return 1;
    }

    state = screen->focus;
    if (state == 8 || state == 10) {
        f32 layout;
        s32 selection;
        s32 last;
        s32 arrow;

        (*(VPP_006BBD80 *)(screen->items[state]->methods + 0x9C))(screen->items[state], &x, &y);
        (*(VPP_006BBD80 *)(screen->items[screen->focus]->methods + 0xA0))(screen->items[screen->focus], &width, &height);
        if (screen->focus == 8) {
            layout = mp_city_focus8_arrow_offset;
            y += -0.005f;
        } else {
            layout = mp_city_focus10_arrow_offset;
            y += -0.001f;
        }
        mp_menu_highlight_set(screen, 0, 3, 3, x + width * 0.5f, y, width * mp_city_row_highlight_width_scale, height * 0.75f, layout, D_L39_00249430);
        arrow = 3;
        selection = (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x8C))(screen->items[screen->focus]);
        last = (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x78))(screen->items[screen->focus]) - 1;
        if (selection == 0) {
            arrow = 2;
            if (last == 0) {
                arrow = 0;
            }
        } else if (selection == (*(GET_006BBD80 *)(screen->items[screen->focus]->methods + 0x78))(screen->items[screen->focus]) - 1) {
            arrow = 1;
        }
        mp_menu_highlight_move(screen, arrow, 3, 3, x + width * 0.5f + 0.001f, y);
    } else if (state == 7 || state == 9) {
        (*(VPP_006BBD80 *)(screen->items[state]->methods + 0x30))(screen->items[state], &x, &y);
        (*(VPP_006BBD80 *)(screen->items[screen->focus]->methods + 0x34))(screen->items[screen->focus], &width, &height);
        mp_menu_highlight_set(screen, 0, 3, 3, x, y, width, height, mp_city_focus7_9_arrow_offset, D_L39_0024944C);
        mp_menu_highlight_move(screen, 0, 1, 3, x + -0.005f, y);
    } else {
        s32 arrow;
        switch (state) {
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
        (*(VPP_006BBD80 *)(screen->items[state]->methods + 0x30))(screen->items[state], &x, &y);
        (*(VPP_006BBD80 *)(screen->items[screen->focus]->methods + 0x34))(screen->items[screen->focus], &width, &height);
        mp_menu_highlight_set(screen, 0, 3, 3, x, y, width, height * 1.15f, mp_city_button_arrow_offset, D_L39_00249418);
        mp_menu_highlight_move(screen, arrow, 3, 3, x, y);
    }
    (*(VFF_006BBD80 *)(screen->items[3]->methods + 0x28))(screen->items[3], 0.31f, 0.44f);
    (*(VFF_006BBD80 *)(screen->items[3]->methods + 0x38))(screen->items[3], 0.4f, 0.44f);
    (*(VF_006BBD80 *)(screen->items[3]->methods + 0x94))(screen->items[3], 1.0f);
    (*(VF_006BBD80 *)(screen->items[3]->methods + 0x90))(screen->items[3], 0.045f);
    (*(VF_006BBD80 *)(screen->items[8]->methods + 0xE4))(screen->items[8], 0.23f);
    return 0;
}
/* localdecomp:end func_L39_006BBD80 */

/* localdecomp:start func_L39_006BD290 */
void mp_game_settings_create(void *);
void mp_game_settings_unpack_listing(void *, s32);
s32 mp_game_settings_get(void *, s32);
void mp_menu_update(void *);

typedef struct CityGamesData {
    u8 pad0[0x130];
    u8 *list;
    u8 pad134[0xC];
    u8 *icons[4][4];
    u8 pad180[0x8210 - 0x180];
    s32 games[1];
} CityGamesData;

/* mp_city_draw_skill: (screenPtr) Read option 3 of each visible game and show the matching
 * number of icons in its four-cell row. */
void mp_city_draw_skill(u8 *screenPtr) {
    CityGamesData *screen = (CityGamesData *)screenPtr;
    u8 settings[0x1E0];
    s32 i;
    s32 j;
    s32 skill;
    s32 firstVisible;
    s32 index;
    s32 record;
    u8 *item;
    u8 **row;
    u8 **icons;

    mp_game_settings_create(settings);
    item = screen->list;
    firstVisible = (*(s32 (**)(void *))(*(u8 **)(item + 0x60) + 0xEC))(item);
    for (i = 0; i < 4; i++) {
        index = firstVisible + i;
        item = screen->list;
        if ((*(s32 (**)(void *, s32))(*(u8 **)(item + 0x60) + 0xF0))(item, index)) {
            record = screen->games[index];
            if (record == 0) {
                skill = 0;
            } else {
                mp_game_settings_unpack_listing(settings, record);
                skill = mp_game_settings_get(settings, 3);
                if (skill >= 9) {
                    skill -= 8;
                }
            }
        } else {
            skill = 0;
        }
        row = (u8 **)(screenPtr + i * 16) + 0x50;
        icons = row;
        for (j = 0; j < 4; j++) {
            if (j < skill) {
                item = *row;
                (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 1, 0);
            } else {
                item = *icons;
                (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 0, 0);
            }
            icons++;
            row++;
        }
    }
    mp_menu_update(screenPtr);
    mp_game_settings_dispose(settings, 2);
}
/* localdecomp:end func_L39_006BD290 */

/* localdecomp:start func_L39_006BD408 */
typedef struct {
    char _p0[0x2A8];
    s32 worldId;
    char title[0x2EB - 0x2AC];
    u8 flag;
    char _p2EC[0x2F0 - 0x2EC];
    s32 channelType;
    s32 cityId;
    char _p2F8[0x304 - 0x2F8];
    s32 clanId;
    s32 opponentId;
    s32 challengeId;
} CityScreen4;
typedef struct {
    s32 header;
    s32 count;
    s32 **list;
} CityHeaderData;
typedef struct {
    u8 pending;
    char _p1[0xD - 0x1];
    u8 available;
    char _pE[0x14 - 0xE];
    CityHeaderData locations;
} CityPendingData;
typedef struct {
    s32 id;
    char name[1];
} CityIdData;
typedef struct {
    char _p0[0x78];
    CityPendingData *cities;
} CityCitiesData;

__asm__(".extern D_L39_0024D760, 16");
extern u8 *mp_lobby_context;
extern u8 mp_network_state[];
extern CityCitiesData *mp_lobby_context_sda;
extern char mp_city_id_format[];
extern char mp_city_id_pair_format[];
extern char mp_city_versus_title_format[];
extern u8 *mp_channel_get_info(s32 *, s32);
extern s32 mp_sscanf(void *, char *, ...);
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void mp_net_pump(void);
extern s32 mp_cities_request(void *);
extern void mp_lobby_update(void *);
extern void *mp_strncpy(void *, void *, s32);
extern s32 mp_clan_refresh(void *, s32);
extern s32 mp_clan_get_opponent(void *, s32 *, s32 *);
extern u8 *mp_clan_find_by_id(void *, s32, s32);
extern s32 mp_strlen(char *);
extern void text_from_utf8_n(char *, char *, s32);
extern s32 mp_snprintf(char *, s32, const char *, ...);
extern s32 text_get(s32);

/* mp_city_set_channel: (page, worldId) Decode the CY, CR or CC prefix in the channel name.
 * Resolve the city or clan title and save the channel type. */
void mp_city_set_channel(void *page, s32 worldId) {
    CityScreen4 *screen = (CityScreen4 *)page;
    char clanName[0x40];
    s32 firstId;
    s32 secondId;
    s32 *firstOut;
    s32 *secondOut;
    u8 *channel;
    u8 *prefix;
    s32 kind;

    screen->worldId = worldId;
    if (*(s32 *)(mp_network_state + 0x2DC) != 0) {
        return;
    }
    channel = mp_channel_get_info(*(s32 **)(mp_lobby_context + 0x4C), worldId);
    screen->title[0] = 0;
    screen->channelType = 0;
    if (channel == 0) {
        return;
    }
    prefix = channel + 0x1C;
    firstOut = &firstId;
    secondOut = &secondId;
    kind = 8;
    /* CY encodes a city, CR a clan room and CC a clan challenge. */
    if (prefix[0] == 'C') {
        if (prefix[1] == 'Y') {
            kind = 1;
            mp_sscanf(channel + 0x1E, mp_city_id_format, firstOut, secondOut);
        } else if (prefix[1] == 'R') {
            kind = 4;
            mp_sscanf(channel + 0x1E, mp_city_id_format, firstOut, secondOut);
        } else if (prefix[1] == 'C') {
            kind = 2;
            mp_sscanf(channel + 0x1E, mp_city_id_pair_format, firstOut, secondOut);
        }
    } else if (prefix[0] == 'H') {
        kind = 6;
        mp_sscanf(channel + 0x1E, mp_city_id_format, firstOut, secondOut);
    }
    switch (kind) {
    case 1: {
        CityPendingData *cities = mp_lobby_context_sda->cities;
        s32 id = firstId + 0x28;
        CityHeaderData *locations = cities->available ? &cities->locations : 0;
        s32 start = func_00130760(timer_ticks(), 0x24000);
        s32 i;
        s32 count;
        s32 *location;

        while (locations == 0) {
            mp_cities_request(cities);
            while (cities->pending != 0) {
                mp_net_pump();
                if ((s32)func_00130760(timer_ticks(), 0x24000) - start >= 0x3A99) {
                    return;
                }
                if (mp_lobby_context_sda != 0) {
                    mp_lobby_update(mp_lobby_context_sda);
                }
            }
            locations = cities->available ? &cities->locations : 0;
        }
        for (i = 0; i < locations->count; i++) {
            location = locations->list[i];
            if (location[0x18 / 4] == id) {
                mp_strncpy(screen->title, (u8 *)location + 0x1C, 0x40);
                screen->cityId = id;
                screen->channelType = 1;
                screen->flag = 0;
                break;
            }
        }
        break;
    }
    case 2: {
        CityIdData *clan = *(CityIdData **)(mp_lobby_context + 0x38);
        u8 *record;

        if (mp_clan_refresh(clan, 0) == 0) {
            return;
        }
        screen->clanId = clan->id;
        if (mp_clan_get_opponent(clan, &screen->opponentId, &screen->challengeId) != 0) {
            record = mp_clan_find_by_id(clan, screen->challengeId, screen->opponentId);
            if (record != 0) {
                text_from_utf8_n(clanName, (char *)record + 0x20, mp_strlen((char *)record + 0x20));
                mp_snprintf(screen->title, 0x40, mp_city_versus_title_format, clan->name, clanName);
            } else {
                mp_snprintf(screen->title, 0x40, clan->name);
            }
        } else {
            mp_snprintf(screen->title, 0x40, clan->name);
        }
        screen->flag = 0;
        screen->channelType = 3;
        break;
    }
    case 4: {
        CityIdData *clan = *(CityIdData **)(mp_lobby_context + 0x38);

        if (mp_clan_refresh(clan, 0) == 0) {
            return;
        }
        if (clan->id == -1) {
            return;
        }
        mp_snprintf(screen->title, 0x40, (char *)text_get(0x14A0), clan->name);
        screen->channelType = 2;
        screen->flag = 0;
        break;
    }
    }
}
/* localdecomp:end func_L39_006BD408 */

/* localdecomp:start func_L39_006BD788 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_0024D764, 16");
__asm__(".extern D_L39_0024D76C, 16");
extern u8 mp_chat_text_enabled;
extern u8 *mp_lobby_context;
extern s32 mp_city_chat_pending;
extern s32 mp_city_chat_count;
extern s32 text_get(s32);
extern void *mp_memset(void *, s32, s32);
void mp_game_settings_create(void *);
void mp_game_settings_dispose(void *, s32);
void mp_game_settings_set_filter(void *, s32, s32, s32);
s32 mp_game_settings_apply_filters(void *);
void mp_menu_element_set_flags(void *, s32, s32);

/* mp_city_reset_lists: (page) Replace stale lists with waiting text and submit new filters for
 * the active channel. */
void mp_city_reset_lists(void *page) {
    u8 *screen = page;
    u8 filters[0x1E0];
    s32 playerText;
    s32 gameText;
    u8 *item;
    u8 *channels;
    u8 *games;
    u8 *lobby;
    u8 enabled = 1;

    playerText = text_get(0x1009);
    item = *(u8 **)(screen + 0x138);
    (*(void (**)(void *, s32, void *))(*(u8 **)(item + 0x60) + 0x6C))(item, 1, &playerText);
    item = *(u8 **)(screen + 0x138);
    (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 2, 0);
    gameText = text_get(0x1008);
    item = *(u8 **)(screen + 0x130);
    (*(void (**)(void *, f32))(*(u8 **)(item + 0x60) + 0xE4))(item, 1.0f);
    item = *(u8 **)(screen + 0x130);
    (*(void (**)(void *, s32, void *))(*(u8 **)(item + 0x60) + 0x6C))(item, 1, &gameText);
    item = *(u8 **)(screen + 0x130);
    (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 2, 0);
    item = *(u8 **)(screen + 0x11C);
    (*(void (**)(void *))(*(u8 **)(item + 0x60) + 0x68))(item);
    item = *(u8 **)(screen + 0x11C);
    (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 2, 0);
    mp_memset(screen + 0x8210, 0, 0x380);
    lobby = mp_lobby_context;
    mp_city_chat_pending = 0;
    channels = *(u8 **)(lobby + 0x4C);
    games = *(u8 **)(lobby + 0x70);
    mp_city_chat_count = 0;
    mp_game_settings_create(filters);
    mp_game_settings_set_filter(filters, 2, 2, *(s32 *)channels);
    mp_game_settings_set_filter(filters, 3, 0, 8);
    mp_game_settings_apply_filters(filters);
    channels[0x168] = enabled;
    *(s32 *)(channels + 0x16C) = 10000;
    games[0x10] = enabled;
    *(s32 *)(games + 0x14) = 10000;
    screen[0x314] = enabled;
    screen[0x8204] = enabled;
    item = *(u8 **)(screen + 0x130);
    (*(void (**)(void *, s32))(*(u8 **)(item + 0x60) + 0x84))(item, 1);
    item = *(u8 **)(screen + 0x138);
    (*(void (**)(void *, s32))(*(u8 **)(item + 0x60) + 0x84))(item, 1);
    item = *(u8 **)(screen + 0x11C);
    (*(void (**)(void *, s32))(*(u8 **)(item + 0x60) + 0x84))(item, 1);
    item = *(u8 **)(screen + 0x11C);
    (*(void (**)(void *, s32, s32))(*(u8 **)(item + 0x60) + 0x1C))(item, 3, 0);
    mp_menu_element_set_flags(screen, 0x40, 1);
    mp_chat_text_enabled = enabled;
    mp_game_settings_dispose(filters, 2);
}
/* localdecomp:end func_L39_006BD788 */
