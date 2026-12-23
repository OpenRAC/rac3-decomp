#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_online_navigate.h"
#include "vu0.h"

/* localdecomp:start func_L39_006B2120 */
typedef struct OnlineWidget OnlineWidget;
typedef struct {
    u8 pad0[0x78];
    s32 (*choiceCount)(OnlineWidget *);
    u8 pad7C[0x88 - 0x7C];
    void (*setSelection)(OnlineWidget *, s32);
    s32 (*getSelection)(OnlineWidget *);
} OnlineWidgetMethods;
struct OnlineWidget {
    u8 pad0[0x60];
    OnlineWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    OnlineWidget *items[(0x290 - 0x110) / 4];
    s32 focus;
    u8 pad294[0x2B0 - 0x294];
    s32 lastAction;
    u8 pad2B4[0x494 - 0x2B4];
    s32 buddyCount;
} OnlineScreen;
void mp_menu_select_item();

/* mp_online_navigate: (screen, event) Switch focus between the actions and buddy list and wrap
 * at their ends. Return 1 for handled movement or 0 to delegate. */
s32 mp_online_navigate(OnlineScreen *screen, s32 event) {
    if (event == 3 || event == 4) {
        if (screen->focus == 10) {
            mp_menu_select_item(screen, screen->lastAction, 0);
            return 1;
        }
        if (screen->buddyCount > 0) {
            mp_menu_select_item(screen, 10, 0);
            return 1;
        }
    }
    if (event == 1 && screen->focus == 0) {
        mp_menu_select_item(screen, 6, 0);
        return 1;
    }
    if (event == 2 && screen->focus == 6) {
        mp_menu_select_item(screen, 0, 0);
        return 1;
    }
    if (screen->focus == 10) {
        if (event == 1 && screen->items[screen->focus]->methods->getSelection(screen->items[screen->focus]) == 0) {
            screen->items[screen->focus]->methods->setSelection(screen->items[screen->focus], screen->buddyCount - 1);
            return 1;
        }
        if (event == 2 && screen->items[screen->focus]->methods->getSelection(screen->items[screen->focus]) ==
                             screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1) {
            screen->items[screen->focus]->methods->setSelection(screen->items[screen->focus], 0);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006B2120 */

/* localdecomp:start func_L39_006B22B0 */
typedef struct {
    u8 pad0[0x199];
    u8 pending;
} OnlinePendingData;
typedef struct {
    u8 pad0[0x4C];
    OnlinePendingData *channels;
} OnlineChannelsData;

__asm__(".extern D_L39_0024D760_006B22B0, 16");
extern OnlineChannelsData *mp_lobby_context_006B22B0;
extern long timer_ticks(void);
extern long func_00130760(long, long);
void mp_net_pump(void);
void mp_channel_filter_city(s32, s32);
s32 mp_channel_request_list(OnlinePendingData *);
s32 mp_channel_auto_pick(OnlinePendingData *, s32, s32, s32, s32);
void func_L04_00523E58(OnlinePendingData *);

/* mp_online_choose_channel: (screen, unused, channelOut, cityId) Wait up to 15 seconds for a
 * pending list, then try twice to find an available channel in the city. Return success. */
s32 mp_online_choose_channel(s32 screen, s32 unused, s32 channelOut, s32 cityId) {
    s32 ok = 1;
    OnlinePendingData *channels = mp_lobby_context_006B22B0->channels;
    s32 i;

    {
        s32 startTime = (s32)func_00130760(timer_ticks(), 0x24000);
        while (channels->pending != 0) {
            mp_net_pump();
            if ((s32)func_00130760(timer_ticks(), 0x24000) - startTime > 15000) {
                ok = 0;
                break;
            }
        }
    }
    if (ok) {
        ok = ((s32 (*)(OnlinePendingData *, s32))mp_channel_filter_city)(channels, cityId);
    }
    /* Retry the channel list once if the first pass finds no room. */
    for (i = 2; i != 0; i--) {
        if (ok) {
            ok = mp_channel_request_list(channels);
            if (ok) {
                s32 startTime = (s32)func_00130760(timer_ticks(), 0x24000);
                while (channels->pending != 0) {
                    mp_net_pump();
                    if ((s32)func_00130760(timer_ticks(), 0x24000) - startTime > 15000) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    ok = mp_channel_auto_pick(channels, cityId, channelOut, -1, 0);
                    if (ok) {
                        break;
                    }
                }
            }
        }
    }
    func_L04_00523E58(channels);
    return ok;
}
/* localdecomp:end func_L39_006B22B0 */

/* localdecomp:start func_L39_006B2450 */
__asm__(".extern D_L39_00247914, 16");
extern s32 *mp_menu_manager;
extern char *mp_menu_manager_sda;
void mp_city_set_channel(s32);

/* mp_online_prepare_city: (screen, channel, openNow) Prepare the city screen and optionally
 * request it as the next page. Return 1. */
s32 mp_online_prepare_city(s32 screen, s32 channel, s32 openNow) {
    mp_city_set_channel(mp_menu_manager[0xE0 / 4]);
    if (openNow != 0) {
        *(s32 *)(mp_menu_manager_sda + 0x284) = 0x1F;
    }
    return 1;
}
/* localdecomp:end func_L39_006B2450 */


/* localdecomp:start func_L39_006B2498 */
typedef struct {
    u8 pad0[0x2A8];
    s32 searchTime;
    s32 searchState;
    s32 lastAction;
    s32 mode;
    u8 query[0x1E0];
} OnlineScreen6;

typedef struct {
    u8 pad0[0x1C];
    s32 id;
    u16 min;
    u8 pad22[2];
    u16 max;
    u8 pad26[6];
    s32 version;
    u8 pad30[0x10];
    s32 flags;
    s32 type;
    s32 mode;
} OnlineData;

typedef struct {
    s32 unused;
    s32 count;
    OnlineData **entries;
} OnlineGroup;

typedef struct {
    u8 pad0[0x18];
    s32 selected;
    u8 busy;
    u8 pad1D[0xF];
    OnlineGroup groups[1];
} OnlineBrowser;

typedef struct {
    u8 pad0[0x70];
    OnlineBrowser *browser;
} OnlineHub;

typedef struct {
    u8 pad0[0xC];
    s32 clients;
    u8 pad10[0x78];
    f32 first[4];
    f32 second[4];
} OnlineGame;

extern OnlineHub *mp_lobby_context;
__asm__(".extern D_L39_0024D760, 16");
extern OnlineGame mp_network_state;
extern u8 mp_online_empty_text[];
__asm__(".extern D_L39_00247914, 16");
extern s32 *mp_menu_manager;
extern char *mp_menu_manager_sda;
extern long timer_ticks(void);
extern long func_00130760(long, long);

/* mp_online_quick_play: (screen) Ask for a mode and search for a suitable game by skill. Return
 * nonzero while busy or when the picker is canceled. */
s32 mp_online_quick_play(OnlineScreen6 *screen) {
    extern char *text_get(s32);
    extern s32 mp_menu_titled_list(void *, char *, char **, s32, s32);
    extern void mp_game_settings_reset(void *);
    extern void mp_game_settings_set_filter(void *, s32, s32, s32);
    extern s32 mp_skill_icon_count(f32, f32);
    extern s32 mp_game_settings_apply_filters(void *);
    extern s32 mp_game_list_refresh(OnlineBrowser *);
    extern void *mp_game_settings_create(void *);
    extern void mp_game_settings_dispose(void *, s32);
    extern s32 mp_game_settings_matches(void *, OnlineData *, s32);
    extern s32 mp_game_settings_extract_option(s32, s32);
    extern void mp_game_settings_unpack_listing(void *, OnlineData *);
    extern s32 mp_game_settings_get(void *, s32);
    extern s32 mp_menu_message_box(void *, char *, u8 *, s32, s32, f32);
    OnlineBrowser *browser = mp_lobby_context->browser;

    if (screen->searchState == 1) {
        if (browser->busy == 0) {
            char *choices[4] = { text_get(0xFBF), text_get(0x1024), text_get(0x10E2), text_get(0x1026) };
            char *menu = mp_menu_manager_sda;
            char *title = text_get(0xFEA);
            s32 choice = mp_menu_titled_list(menu, title, choices, 4, 0);

            if (choice < 0) {
                screen->searchState = 0;
                return 1;
            }
            screen->mode = 3;
            mp_game_settings_reset(screen->query);
            mp_game_settings_set_filter(screen->query, 12, 2, 0);
            if (choice == 1) {
                mp_game_settings_set_filter(screen->query, 17, 2, 0);
                screen->mode = 0;
            } else if (choice == 2) {
                mp_game_settings_set_filter(screen->query, 17, 2, 1);
                screen->mode = 2;
            } else if (choice == 3) {
                mp_game_settings_set_filter(screen->query, 17, 2, 2);
                screen->mode = 1;
            }
            mp_game_settings_set_filter(screen->query, 3, 0, mp_skill_icon_count(mp_network_state.first[screen->mode], mp_network_state.second[screen->mode]) + 2);
            mp_game_settings_apply_filters(screen->query);
            mp_game_list_refresh(browser);
            screen->searchTime = (s32)func_00130760(timer_ticks(), 0x24000);
            screen->searchState = 2;
        } else {
            if ((s32)func_00130760(timer_ticks(), 0x24000) - screen->searchTime > 15000) {
                screen->searchState = 0;
            }
        }
        if (screen->searchState == 0) {
            u8 query[0x1E0];

            mp_game_settings_create(query);
            mp_game_settings_apply_filters(query);
            mp_game_settings_dispose(query, 2);
        }
    }
    if (screen->searchState == 2) {
        if (browser->busy == 0) {
            OnlineGroup *group = 0;

            if (browser->selected >= 0) {
                group = &browser->groups[browser->selected];
            }
            if (group) {
                s32 best = -1;
                s32 i = 0;
                OnlineData *selected = 0;
                s32 skill;

                screen->searchState = 0;
                skill = mp_skill_icon_count(mp_network_state.first[screen->mode], mp_network_state.second[screen->mode]);
                for (; i < group->count; i++) {
                    OnlineData *entry = group->entries[i];
                    s32 id = entry->id;
                    s32 flags = entry->flags;
                    u16 min = entry->min;
                    u16 max = entry->max;
                    s32 type = entry->type;

                    if (id >= 0 && flags == 0 && max >= min + mp_network_state.clients && type == 1 &&
                        mp_game_settings_matches(screen->query, entry, 0)) {
                        s32 delta = abs_asm(mp_game_settings_extract_option(3, entry->version) - skill);

                        if (best == -1 || delta < best) {
                            best = delta;
                            selected = entry;
                            if (best == 0) {
                                break;
                            }
                        }
                    }
                }
                if (selected) {
                    u8 query[0x1E0];
                    s32 id = selected->id;
                    s32 flags = selected->flags;
                    s32 value;
                    s32 mode;
                    u8 *screenValue;
                    s32 *menu;

                    mp_game_settings_create(query);
                    mp_game_settings_unpack_listing(query, selected);
                    screenValue = (u8 *)mp_menu_manager[0xA4 / 4];
                    value = mp_game_settings_get(query, 2);
                    mode = selected->mode;
                    menu = mp_menu_manager;
                    *(s32 *)(screenValue + 0x2A8) = id;
                    *(s32 *)(screenValue + 0x2AC) = flags;
                    *(s32 *)(screenValue + 0x2B0) = value;
                    *(s32 *)(screenValue + 0x2B4) = mode;
                    menu[0x284 / 4] = 16;
                    screen->searchState = 2;
                    mp_game_settings_dispose(query, 2);
                } else {
                    s32 *menu = mp_menu_manager;
                    char *message = text_get(0x1766);

                    mp_menu_message_box(menu, message, mp_online_empty_text, 4, 0, 0.6f);
                }
            } else {
                s32 *menu = mp_menu_manager;
                char *message = text_get(0x1766);

                mp_menu_message_box(menu, message, mp_online_empty_text, 4, 0, 0.6f);
                screen->searchState = 0;
            }
        } else {
            if ((s32)func_00130760(timer_ticks(), 0x24000) - screen->searchTime > 15000) {
                screen->searchState = 0;
            }
        }
        if (screen->searchState == 0) {
            u8 query[0x1E0];

            mp_game_settings_create(query);
            mp_game_settings_apply_filters(query);
            mp_game_settings_dispose(query, 2);
        }
    }
    return screen->searchState != 0;
}
/* localdecomp:end func_L39_006B2498 */
