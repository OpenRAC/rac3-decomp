#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/mp_find_game_input.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/mp_widgets.h"


/* declared by functions of L39_006A0E68.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;
extern s32 text_get(s32);

/* localdecomp:start func_L39_006A21B8 */
typedef struct FindGameScreen FindGameScreen;
struct FindGameScreen {
    /* 0x00 */ u8 pad0[0x110];
    /* 0x110 */ struct MpWidget *items[13];
    /* 0x144 */ u8 pad144[0x284 - 0x144];
    /* 0x284 */ s32 nextScreen;
    /* 0x288 */ u8 pad288[0x290 - 0x288];
    /* 0x290 */ s32 focus;
    /* 0x294 */ u8 pad294[0x2A8 - 0x294];
    /* 0x2A8 */ s32 initialized;
    /* 0x2AC */ s32 location;
    /* 0x2B0 */ s32 cityId;
    /* 0x2B4 */ s32 skill;
    /* 0x2B8 */ u8 refresh;
    /* 0x2B9 */ u8 firstPass;
    /* 0x2BA */ u8 secondPass;
    /* 0x2BB */ u8 pad2BB[0x2C4 - 0x2BB];
    /* 0x2C4 */ s32 worldIds[224];
    /* 0x644 */ s32 rowFields[224];
    /* 0x9C4 */ s32 levels[224];
    /* 0xD44 */ s32 gameFields[224];
    /* 0x10C4 */ u8 unk_10C4[0x1D4];
    /* 0x1298 */ u8 unk_1298[0x1D4];
    /* 0x146C */ u8 unk_146C[0x1D4];
    /* 0x1640 */ void *filters;
};
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00247914, 16");
extern struct MpMenuManager *mp_menu_manager;
extern struct MpLobbyContext *mp_lobby_context_sda;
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

/*
 * Move between criteria and results. Start a search or open Game Info with the selected world id.
 * Return 1 for a handled event, 0 otherwise.
 */
s32 mp_find_game_input(FindGameScreen *screen, s32 event) {
    s32 handled;
    s32 worldId;
    s32 cityLabel[1];
    void *searchRow[1];
    void *emptyRow[1];
    struct MpWidget *widget;
    struct MpWidget **itemPtr;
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
    if ((event == 7 KOREA_ONLY(|| event == 6)) && screen->focus == 5) {
        s32 cityId = mp_menu_run_city_select(mp_menu_manager_sda, 2);
        if (cityId != -1) {
            screen->cityId = cityId;
            /* The city picker uses 99 for the default location, stored as 40. */
            if (cityId == 99) screen->cityId = 40;
            cityLabel[0] = mp_find_game_city_name(screen, screen->cityId);
            screen->items[5]->vtable->set_entries(screen->items[5], 1, cityLabel);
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
        s32 choice = screen->items[0]->vtable->get_cursor(screen->items[0]);
        if (choice == 0) {
            screen->items[5]->vtable->notify_state(screen->items[5], 3, 0);
        } else if (choice == 1) {
            screen->items[5]->vtable->notify_state(screen->items[5], 0, 0);
        }
    }
    if (screen->items[4]->vtable->cursor_changed(screen->items[4])) {
        s32 choice = screen->items[4]->vtable->get_cursor(screen->items[4]);
        if (choice > 0) {
            mp_game_settings_set_filter(screen->filters, 1, 2, choice + 1);
        } else {
            mp_game_settings_clear_filter(screen->filters, 1);
        }
    }
    handled = mp_menu_input(screen, event);
    if (screen->items[1]->vtable->cursor_changed(screen->items[1])) {
        s32 choice = screen->items[1]->vtable->get_cursor(screen->items[1]);
        if (choice > 0) {
            mp_game_settings_set_filter(screen->filters, 0x10, 2, choice);
        } else {
            mp_game_settings_clear_filter(screen->filters, 0x10);
        }
    }
    if (screen->items[2]->vtable->cursor_changed(screen->items[2])) {
        s32 choice = screen->items[2]->vtable->get_cursor(screen->items[2]);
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
    if (screen->items[0]->vtable->cursor_changed(screen->items[0])) {
        s32 choice = screen->items[0]->vtable->get_cursor(screen->items[0]);
        if (choice == 0) {
            if (screen->filters != screen->unk_1298) {
                mp_find_game_select_filters(screen, 1, screen->cityId);
            }
            mp_game_settings_set_filter(screen->filters, 0xC, 2, 0);
        } else if (choice == 1) {
            if (mp_lobby_context->clan->clan_id != -1) {
                if (screen->filters != screen->unk_146C) {
                    mp_find_game_select_filters(screen, 2, mp_lobby_context->clan->clan_id);
                }
                mp_game_settings_set_filter(screen->filters, 0xC, 2, 1);
                }
        }
    }
    worldId = 1;
    if (handled == worldId) return 1;
    if (event == 7 KOREA_ONLY(|| event == 6)) {
        if (screen->focus == 8) {
            s32 choice = screen->items[8]->vtable->get_cursor(screen->items[8]);
            if (choice >= 0) {
                worldId = screen->worldIds[choice];
                if (worldId >= 0) {
                    FindGameScreen *gameInfo;
                    level_sound_play_now(4, 0, 0);
                    {
                        s32 level = screen->levels[choice];
                        s32 gameField = screen->gameFields[choice];
                        s32 rowField = screen->rowFields[choice];
                        gameInfo = mp_menu_manager->screens[16];
                        gameInfo->initialized = worldId;
                        gameInfo->location = gameField;
                        gameInfo->cityId = level;
                        gameInfo->skill = rowField;
                    }
                    mp_menu_manager->goto_id = 0x10;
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
            screen->items[8]->vtable->set_entries(screen->items[8], 1, searchRow);
            screen->items[8]->vtable->on_state_change(screen->items[8], 2, 0);
            if (screen->items[0]->vtable->get_cursor(screen->items[0]) == 0) {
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
            } else if (mp_lobby_context_sda->clan->clan_id != -1) {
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
                screen->items[8]->vtable->set_entries(screen->items[8], 1, emptyRow);
            }
        }
    }
    if (screen->focus == 8) {
        itemPtr = screen->items;
        screen->items[8]->vtable->set_text_position(screen->items[8], &focusX, &focusY);
        itemPtr += screen->focus;
        (*itemPtr)->vtable->set_text_style(*itemPtr, &width, &height);
        height = height * 0.54f;
        mp_menu_highlight_set(screen, 0, 3, 3, focusX + width * 0.5f, focusY, width, height, D_001DCEC4_sda, D_001DCEC8_sda);
    } else {
        screen->items[screen->focus]->vtable->get_position(screen->items[screen->focus], &focusX, &focusY);
        mp_menu_highlight_set(screen, 0, 3, 3, 0.3f, focusY, 0.4f, 0.055f, 0.035f, 0.22f);
    }
    return 0;
}
/* localdecomp:end func_L39_006A21B8 */
