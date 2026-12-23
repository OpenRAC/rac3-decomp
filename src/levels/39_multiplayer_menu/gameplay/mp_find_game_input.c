#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/mp_find_game_input.h"

typedef struct { char pad[0x70]; char *f70; } T;

/* declared by functions of L39_006A0E68.c, which this file was cut from */
extern T *mp_lobby_context;
extern s32 text_get(s32);

/* localdecomp:start func_L39_006A21B8 */
typedef struct FindGameWidget FindGameWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(FindGameWidget *, s32, s32);
    void (*changeState)(FindGameWidget *, s32, s32);
    u8 pad24[0x30 - 0x24];
    void (*getPosition)(FindGameWidget *, f32 *, f32 *);
    u8 pad34[0x6C - 0x34];
    s32 (*setChoices)(FindGameWidget *, s32, void *);
    u8 pad70[0x8C - 0x70];
    s32 (*getSelection)(FindGameWidget *);
    u8 pad90[0x9C - 0x90];
    void (*getRowPosition)(FindGameWidget *, f32 *, f32 *);
    void (*getRowSize)(FindGameWidget *, f32 *, f32 *);
    s32 (*hasChanged)(FindGameWidget *);
} FindGameWidgetMethods;
struct FindGameWidget { u8 pad[0x60]; FindGameWidgetMethods *methods; };
typedef struct FindGameScreen FindGameScreen;
struct FindGameScreen {
    u8 pad0[0x110];
    FindGameWidget *items[13];
    u8 pad144[0x284 - 0x144];
    s32 nextScreen;
    u8 pad288[0x290 - 0x288];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 initialized;
    s32 location;
    s32 cityId;
    s32 skill;
    u8 refresh;
    u8 firstPass;
    u8 secondPass;
    u8 pad2BB[0x2C4 - 0x2BB];
    s32 worldIds[224];
    s32 rowFields[224];
    s32 levels[224];
    s32 gameFields[224];
    u8 pad10C4[0x1640 - 0x10C4];
    void *filters;
};
typedef struct {
    u8 pad0[0x38];
    s32 *clan;
} FindGameClanData;
typedef struct {
    u8 pad0[0xA4];
    FindGameScreen *gameInfo;
    u8 padA8[0x284 - 0xA8];
    s32 nextScreen;
} FindGameMenuStack;
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00247914, 16");
extern FindGameMenuStack *mp_menu_manager;
extern FindGameClanData *mp_lobby_context_sda;
extern void *mp_menu_manager_sda;
__asm__(".extern D_001E1AA8_sda, 8");
__asm__(".extern D_001E1AE8_sda, 8");
extern u8 D_001E1AA8_sda[] __attribute__((section(".sdata")));
extern u8 D_001E1AE8_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DCEC4_sda, 4");
__asm__(".extern D_001DCEC8_sda, 4");
extern f32 D_001DCEC4_sda;
extern f32 D_001DCEC8_sda;
extern void mp_find_game_refresh(void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_select_item(void *, s32, s32);
extern s32 mp_menu_run_city_select(void *, s32);
extern s32 mp_find_game_city_name(void *, s32);
extern void mp_game_settings_clear_filter(void *, s32);
extern void mp_game_settings_set_filter(void *, s32, s32, s32);
extern s32 mp_game_settings_apply_filters(void *);
extern void mp_find_game_show_skill(void *);
extern s32 mp_menu_input(void *, s32);
extern void mp_find_game_select_filters(void *, s32, s32);
extern void text_to_utf8_n(void *, void *, s32);
extern s32 mp_strlen(void *);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* mp_find_game_input: (screen, event) Move between criteria and results. Start a search or open
 * Game Info with the selected world id. Return 1 for a handled event, 0 otherwise. */
s32 mp_find_game_input(FindGameScreen *screen, s32 event) {
    s32 handled;
    s32 worldId;
    s32 cityLabel[1];
    void *searchRow[1];
    void *emptyRow[1];
    FindGameWidget *widget;
    FindGameWidget **itemPtr;
    f32 focusX, focusY, width, height;

    mp_find_game_refresh(screen);
    if (screen->focus == 8 && (u32)(event - 3) < 2) {
        level_sound_play_now(3, 0, 0);
        mp_menu_select_item(screen, 6, 0);
        return 1;
    } else if (screen->focus == 6 && event == 4) {
        level_sound_play_now(3, 0, 0);
        mp_menu_select_item(screen, 8, 0);
        return 1;
    } else if (event == 1 && screen->focus == 0) {
        level_sound_play_now(3, 0, 0);
        mp_menu_select_item(screen, 6, 0);
        return 1;
    } else if (event == 2 && screen->focus == 6) {
        level_sound_play_now(3, 0, 0);
        mp_menu_select_item(screen, 0, 0);
        return 1;
    }
    if (screen->focus == 3) {
        if (event == 3 || event == 7) {
            screen->skill = screen->skill + 1;
            if (screen->skill >= 5) screen->skill = 0;
            level_sound_play_now(3, 0, 0);
        }
        if (event == 4) {
            screen->skill = screen->skill - 1;
            if (screen->skill < 0) screen->skill = 4;
            level_sound_play_now(3, 0, 0);
        }
    }
    if (event == 7 && screen->focus == 5) {
        s32 cityId = mp_menu_run_city_select(mp_menu_manager_sda, 2);
        if (cityId != -1) {
            screen->cityId = cityId;
            /* The city picker uses 99 for the default location, stored as 40. */
            if (cityId == 99) screen->cityId = 40;
            cityLabel[0] = mp_find_game_city_name(screen, screen->cityId);
            screen->items[5]->methods->setChoices(screen->items[5], 1, cityLabel);
            if (screen->cityId == 0) {
                mp_game_settings_clear_filter(screen->filters, 0xD);
            } else {
                mp_game_settings_set_filter(screen->filters, 0xD, 2, screen->cityId);
            }
            mp_game_settings_clear_filter(screen->filters, 0xE);
        }
    }
    mp_find_game_show_skill(screen);
    {
        s32 choice = screen->items[0]->methods->getSelection(screen->items[0]);
        if (choice == 0) {
            screen->items[5]->methods->changeState(screen->items[5], 3, 0);
        } else if (choice == 1) {
            screen->items[5]->methods->changeState(screen->items[5], 0, 0);
        }
    }
    if (screen->items[4]->methods->hasChanged(screen->items[4])) {
        s32 choice = screen->items[4]->methods->getSelection(screen->items[4]);
        if (choice > 0) {
            mp_game_settings_set_filter(screen->filters, 1, 2, choice + 1);
        } else {
            mp_game_settings_clear_filter(screen->filters, 1);
        }
    }
    handled = mp_menu_input(screen, event);
    if (screen->items[1]->methods->hasChanged(screen->items[1])) {
        s32 choice = screen->items[1]->methods->getSelection(screen->items[1]);
        if (choice > 0) {
            mp_game_settings_set_filter(screen->filters, 0x10, 2, choice);
        } else {
            mp_game_settings_clear_filter(screen->filters, 0x10);
        }
    }
    if (screen->items[2]->methods->hasChanged(screen->items[2])) {
        s32 choice = screen->items[2]->methods->getSelection(screen->items[2]);
        if (choice == 1) {
            mp_game_settings_set_filter(screen->filters, 0x11, 2, 0);
        } else if (choice == 2) {
            mp_game_settings_set_filter(screen->filters, 0x11, 2, 1);
        } else if (choice == 3) {
            mp_game_settings_set_filter(screen->filters, 0x11, 2, 2);
        } else {
            mp_game_settings_clear_filter(screen->filters, 0x11);
        }
    }
    if (screen->items[0]->methods->hasChanged(screen->items[0])) {
        s32 choice = screen->items[0]->methods->getSelection(screen->items[0]);
        if (choice == 0) {
            if (screen->filters != (u8 *)screen + 0x1298) {
                mp_find_game_select_filters(screen, 1, screen->cityId);
            }
            mp_game_settings_set_filter(screen->filters, 0xC, 2, 0);
        } else if (choice == 1) {
            if (((FindGameClanData *)mp_lobby_context)->clan[0] != -1) {
                if (screen->filters != (u8 *)screen + 0x146C) {
                    mp_find_game_select_filters(screen, 2, ((FindGameClanData *)mp_lobby_context)->clan[0]);
                }
                mp_game_settings_set_filter(screen->filters, 0xC, 2, 1);
                }
        }
    }
    worldId = 1;
    if (handled == worldId) return 1;
    if (event == 7) {
        if (screen->focus == 8) {
            s32 choice = screen->items[8]->methods->getSelection(screen->items[8]);
            if (choice >= 0) {
                worldId = screen->worldIds[choice];
                if (worldId >= 0) {
                    FindGameScreen *gameInfo;
                    level_sound_play_now(4, 0, 0);
                    {
                        s32 level = screen->levels[choice];
                        s32 gameField = screen->gameFields[choice];
                        s32 rowField = screen->rowFields[choice];
                        gameInfo = mp_menu_manager->gameInfo;
                        gameInfo->initialized = worldId;
                        gameInfo->location = gameField;
                        gameInfo->cityId = level;
                        gameInfo->skill = rowField;
                    }
                    mp_menu_manager->nextScreen = 0x10;
                    return 1;
                }
            }
        } else if (screen->focus == 6) {
            level_sound_play_now(4, 0, 0);
            searchRow[0] = (void *)text_get(0x1008);
            {
                void *waitingText = (void *)text_get(0x1008);
                text_to_utf8_n(D_001E1AA8_sda, waitingText, mp_strlen((void *)text_get(0x1008)));
            }
            searchRow[0] = D_001E1AA8_sda;
            screen->items[8]->methods->setChoices(screen->items[8], 1, searchRow);
            screen->items[8]->methods->setState(screen->items[8], 2, 0);
            if (screen->items[0]->methods->getSelection(screen->items[0]) == 0) {
                if (screen->cityId == 0) {
                    mp_game_settings_clear_filter(screen->filters, 0xD);
                } else {
                    mp_game_settings_set_filter(screen->filters, 0xD, 2, screen->cityId);
                }
                mp_game_settings_clear_filter(screen->filters, 0xE);
                mp_game_settings_apply_filters(screen->filters);
                screen->firstPass = 0;
                screen->refresh = 1;
                screen->secondPass = 0;
            } else if (mp_lobby_context_sda->clan[0] != -1) {
                mp_game_settings_apply_filters(screen->filters);
                screen->refresh = worldId;
                screen->firstPass = 0;
                screen->secondPass = 0;
            } else {
                emptyRow[0] = (void *)text_get(0x131C);
                {
                    void *waitingText = (void *)text_get(0x1008);
                    text_to_utf8_n(D_001E1AE8_sda, waitingText, mp_strlen((void *)text_get(0x1008)));
                }
                emptyRow[0] = D_001E1AE8_sda;
                screen->items[8]->methods->setChoices(screen->items[8], 1, emptyRow);
            }
        }
    }
    if (screen->focus == 8) {
        itemPtr = screen->items;
        screen->items[8]->methods->getRowPosition(screen->items[8], &focusX, &focusY);
        itemPtr += screen->focus;
        (*itemPtr)->methods->getRowSize(*itemPtr, &width, &height);
        height = height * 0.54f;
        mp_menu_highlight_set(screen, 0, 3, 3, focusX + width * 0.5f, focusY, width, height, D_001DCEC4_sda, D_001DCEC8_sda);
    } else {
        screen->items[screen->focus]->methods->getPosition(screen->items[screen->focus], &focusX, &focusY);
        mp_menu_highlight_set(screen, 0, 3, 3, 0.3f, focusY, 0.4f, 0.055f, 0.035f, 0.22f);
    }
    return 0;
}
/* localdecomp:end func_L39_006A21B8 */
