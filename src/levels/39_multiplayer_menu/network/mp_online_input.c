#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_online_input.h"

/* declared by functions of L39_006B0720.c, which this file was cut from */
void mp_menu_destroy(void *, s32);

/* localdecomp:start func_L39_006B19E0 */
typedef struct OnlineWidget OnlineWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(OnlineWidget *, s32, s32);
    u8 pad20[0x30 - 0x20];
    void (*getPosition)(OnlineWidget *, f32 *, f32 *);
    u8 pad34[0x8C - 0x34];
    s32 (*getSelection)(OnlineWidget *);
    u8 pad90[0x9C - 0x90];
    s32 (*getRowPosition)(OnlineWidget *, f32 *, f32 *);
    u8 padA0[0xB8 - 0xA0];
    void (*setEditText)(OnlineWidget *, char *);
    u8 padBC[0xDC - 0xBC];
    void (*setImage)(OnlineWidget *, s32);
} OnlineWidgetMethods;
struct OnlineWidget {
    u8 pad0[0x4];
    s32 state;
    u8 pad8[0x60 - 0x8];
    OnlineWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    OnlineWidget *items[8];
    OnlineWidget *item8;
    u8 pad134[0x138 - 0x134];
    OnlineWidget *buddyList;
    OnlineWidget *help;
    u8 pad140[0x290 - 0x140];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 searchTime;
    s32 searchState;
    s32 lastAction;
    u8 pad2B4[0x494 - 0x2B4];
    s32 buddyCount;
    s32 buddyIds[1];
} OnlineScreen;
typedef struct {
    u8 pad0[0x94];
    void *createPage;
    u8 pad98[0xA0 - 0x98];
    void *findGame;
    u8 padA4[0xD0 - 0xA4];
    void *details;
    u8 padD4[0xF0 - 0xD4];
    void *stats;
    u8 padF4[0x284 - 0xF4];
    s32 nextScreen;
} OnlineMenuStack;
typedef struct {
    s32 clanId;
    u8 pad4[0x34 - 0x4];
    u8 isLeader;
} OnlineClanIdData;
typedef struct {
    u8 pad0[0x28];
    s32 location;
} OnlineLocationData;
typedef struct {
    u8 pad0[0x30];
    OnlineLocationData *account;
    u8 pad34[0x38 - 0x34];
    OnlineClanIdData *clan;
} OnlineAccountData;
typedef struct {
    u8 pad0[0x7C];
    s32 cityId;
} OnlineCityIdData;

__asm__(".extern D_L39_00247914, 16");
extern OnlineMenuStack *mp_menu_manager;
__asm__(".extern D_L39_0024D760, 16");
extern OnlineAccountData *mp_lobby_context;
__asm__(".extern D_001DC204_sda, 4");
extern OnlineMenuStack *mp_menu_manager_sda;
extern OnlineCityIdData mp_network_state;
extern s32 mp_online_empty_text[];

void mp_online_refresh_buddies(OnlineScreen *);
s32 mp_online_quick_play(OnlineScreen *);
s32 mp_online_navigate(OnlineScreen *, s32);
s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_input(void *, s32);
extern char *text_get(s32);
s32 mp_menu_message_box(OnlineMenuStack *, char *, char *, s32, s32, f32);
void mp_online_reset_account(OnlineScreen *);
void mp_online_close_session(OnlineScreen *);
extern long timer_ticks(void);
extern long func_00130760(long, long);
s32 mp_menu_run_city_select(OnlineMenuStack *, s32);
s32 mp_online_choose_channel(OnlineScreen *, s32 *, s32 *, s32);
s32 mp_online_prepare_city(OnlineScreen *, s32, s32);
void mp_create_prepare(void *, s32, s32, s32, s32);
void mp_find_game_select_filters(u8 *, long, s32);
void mp_stats_set_mode(void *, s32);
s32 mp_clan_refresh(OnlineClanIdData *, s32);
void mp_player_details_select(void *, s32, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* getType_006B19E0: (widget) Return the current widget state. */
static __inline__ s32 getType_006B19E0(OnlineWidget *widget) {
    return widget->state;
}

/* mp_online_input: (screen, event) Route commands from the hub and its buddy list. Process
 * quick play while a search is active and confirm logout on Back. Return 1 for a handled event,
 * 0 otherwise. */
s32 mp_online_input(OnlineScreen *screen, s32 event) {
    s32 selection;
    OnlineWidget **itemPtr;
    OnlineWidget *widget;
    s32 i;
    s32 first;
    s32 last;
    s32 state;
    s32 text;
    OnlineMenuStack *manager;
    OnlineWidget **rows;
    OnlineClanIdData *lobby;
    s32 createChannel;
    s32 cityChannel;
    f32 left, right;
    f32 x, y;

    mp_online_refresh_buddies(screen);
    if (mp_online_quick_play(screen)) {
        return 1;
    }
    if (screen->focus != 10 && screen->focus >= 0) {
        screen->lastAction = screen->focus;
        selection = -1;
        switch (screen->focus) {
        case 0: selection = 0; break;
        case 1: selection = 1; break;
        case 2: selection = 2; break;
        case 3: selection = 3; break;
        case 4: selection = 4; break;
        case 5: selection = 5; break;
        case 6:
        case 7: selection = 6; break;
        }
        screen->item8->methods->setImage(screen->item8, selection);
    }
    if (mp_online_navigate(screen, event)) {
        level_sound_play_now(3, 0, 0);
        return 1;
    }
    if (mp_menu_input(screen, event)) {
        return 1;
    }
    if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
        manager = mp_menu_manager;
        if (mp_menu_message_box(manager, text_get(0xF64), text_get(0x1031), 3, 0, 0.6f) != 1) {
            return 1;
        }
        mp_online_reset_account(screen);
        mp_online_close_session(screen);
    }
    if (event == 7) {
        level_sound_play_now(4, 0, 0);
        switch (screen->focus) {
        case 0:
            screen->searchTime = func_00130760(timer_ticks(), 0x24000);
            screen->searchState = 1;
            return 1;
        case 1: {
            s32 cityId;
            if ((u32)(mp_network_state.cityId - 40) >= 60) {
                cityId = mp_lobby_context->account->location;
                mp_network_state.cityId = cityId;
            } else {
                cityId = mp_network_state.cityId;
            }
            while (!((u32)(cityId - 40) < 60)) {
                cityId = mp_menu_run_city_select(mp_menu_manager, 1);
                if (cityId < 0) {
                    return 1;
                }
                mp_network_state.cityId = cityId;
            }
            createChannel = -1;
            if (!mp_online_choose_channel(screen, mp_online_empty_text, &createChannel, cityId != 99 ? cityId : 40)) {
                return 1;
            }
            if (mp_online_prepare_city(screen, createChannel, 0)) {
                mp_create_prepare(mp_menu_manager_sda->createPage, 0, -1, -1, -1);
                mp_menu_manager->nextScreen = 0xC;
            }
            return 1;
        }
        case 2: {
            s32 currentCity = mp_network_state.cityId;
            s32 cityId = currentCity;
            OnlineMenuStack *menu;
            if (currentCity == -1) {
                cityId = mp_lobby_context->account->location;
            }
            if (currentCity != -1) {
                mp_find_game_select_filters(mp_menu_manager_sda->findGame, 0, cityId);
                menu = mp_menu_manager;
            } else {
                mp_find_game_select_filters(mp_menu_manager->findGame, 0, cityId);
                menu = mp_menu_manager;
            }
            menu->nextScreen = 0xF;
            return 1;
        }
        case 6:
            mp_stats_set_mode(mp_menu_manager->stats, 1);
            mp_menu_manager->nextScreen = 0x23;
            return 1;
        case 3: {
            s32 cityId;
            if (mp_network_state.cityId == -1) {
                cityId = mp_lobby_context->account->location;
            } else {
                cityId = mp_network_state.cityId;
            }
            while (!((u32)(cityId - 40) < 60)) {
                cityId = mp_menu_run_city_select(mp_menu_manager, 1);
                if (cityId < 0) {
                    return 1;
                }
                mp_network_state.cityId = cityId;
            }
            cityChannel = -1;
            if (!mp_online_choose_channel(screen, mp_online_empty_text, &cityChannel, cityId != 99 ? cityId : 40)) {
                return 1;
            }
            mp_online_prepare_city(screen, cityChannel, 1);
            return 1;
        }
        case 4:
            mp_menu_manager->nextScreen = 4;
            return 1;
        case 5:
            lobby = mp_lobby_context->clan;
            mp_clan_refresh(lobby, 0);
            if (lobby->isLeader != 0) {
                mp_menu_manager_sda->nextScreen = 9;
                return 1;
            }
            if (lobby->clanId == -1) {
                mp_menu_manager->nextScreen = 8;
                return 1;
            }
            mp_menu_manager_sda->nextScreen = 6;
            return 1;
        case 7:
            mp_menu_manager->nextScreen = 0x26;
            return 1;
        case 10: {
            s32 buddyIndex = screen->buddyList->methods->getSelection(screen->buddyList);
            if (buddyIndex != -1) {
                mp_player_details_select(mp_menu_manager->details, screen->buddyIds[buddyIndex], 1);
                mp_menu_manager->nextScreen = 0x1B;
            }
            return 1;
        }
        }
    }
    if (screen->focus == 10) {
        rows = screen->items;
        screen->buddyList->methods->getRowPosition(screen->buddyList, &left, &right);
        rows += screen->focus;
        {
            s32 currentCity = (*rows)->methods->getSelection(*rows);
            s32 arrows = currentCity > 0;
            if (currentCity < screen->buddyCount - 1) {
                arrows |= 2;
            }
            mp_menu_highlight_set(screen, arrows, 3, 3, 0.728f, right + 0.0035f, 0.32700002f, 0.032f, 0.041f, 1.0f);
        }
    } else {
        rows = screen->items;
        itemPtr = &rows[screen->focus]; widget = *itemPtr;
        widget->methods->getPosition(widget, &x, &y);
        first = -1;
        last = -1;
        for (i = 0; i < 8; i++, rows++) {
            if (getType_006B19E0(*rows) == 3 || getType_006B19E0(*rows) == 4 || getType_006B19E0(*rows) == 5) {
                if (first == -1) {
                    first = i;
                }
                last = i;
            }
        }
        state = screen->focus != first;
        if (screen->focus != last) {
            state |= 2;
        }
        mp_menu_highlight_set(screen, state, 3, 3, x, y + 0.0f, 0.33200002f, 0.034f, 0.041f, 1.0f);
    }
    text = -1;
    switch (screen->focus) {
    case 0: text = 0x10DC; break;
    case 2: text = 0x10DD; break;
    case 3: text = 0x10DE; break;
    case 4: text = 0x10DF; break;
    case 6: text = 0x10E1; break;
    case 5: text = 0x10E0; break;
    case 1: text = 0x11F0; break;
    }
    if (text >= 0) {
        screen->help->methods->setEditText(screen->help, text_get(text));
        screen->help->methods->setState(screen->help, 1, 0);
    } else {
        screen->help->methods->setState(screen->help, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L39_006B19E0 */
