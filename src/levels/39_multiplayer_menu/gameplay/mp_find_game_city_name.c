#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/mp_find_game_city_name.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006A29D0 */
typedef struct FindGameCity {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ s32 id;
    /* 0x1C */ u8 name[1];
} FindGameCity;
typedef struct FindGameSList {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ s32 count;
    /* 0x08 */ FindGameCity **items;
} FindGameSList;
typedef struct FindGameSObj {
    /* 0x00 */ u8 pad[0xD];
    /* 0x0D */ u8 has_list;
    /* 0x0E */ u8 pad2[6];
    /* 0x14 */ FindGameSList list;
} FindGameSObj;
__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;
extern u8 mp_find_game_unknown_city_text[];
extern void *text_get(s32);

/* Return the city label, the Any text for zero or an empty string for an unknown id. */
void *mp_find_game_city_name(s32 unused, s32 cityId) {
    FindGameSList *list = ((struct FindGameSObj *)mp_lobby_context->cities)->has_list ? &((struct FindGameSObj *)mp_lobby_context->cities)->list : 0;
    s32 i;
    s32 count;

    if (cityId == 0) {
        return text_get(0xFBF);
    }
    if (list) {
        count = list->count;
        for (i = 0; i < count; i++) {
            if (list->items[i]->id == cityId) {
                return list->items[i]->name;
            }
        }
    }
    return mp_find_game_unknown_city_text;
}
/* localdecomp:end func_L39_006A29D0 */

/* localdecomp:start func_L39_006A2A58 */
typedef struct FindGameGameEntry {
    u8 pad0[0x1C];
    s32 worldId;
    u8 pad20[0x20];
    s32 gameField;
    u8 pad44[0x8];
    u8 name[0x12];
    u8 nameEnd;
} FindGameGameEntry;
typedef struct FindGameSGroup {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ s32 count;
    /* 0x08 */ FindGameGameEntry **items;
} FindGameSGroup;
typedef struct FindGamePendingData {
    u8 pad0[0x18];
    s32 idx;
    u8 pending;
    u8 pad1D[7];
    s32 revision;
    u8 pad28[4];
    FindGameSGroup groups[1];
} FindGamePendingData;
typedef struct FindGameWidgetMethods {
    u8 pad0[0x20];
    void (*changeState)(void *, s32, s32);
    u8 pad24[0x48];
    void (*setChoices)(void *, s32, u8 **);
    u8 pad70[0x18];
    void (*setSelection)(void *, s32);
    s32 (*getSelection)(void *);
} FindGameWidgetMethods;
typedef struct FindGameWidget {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ FindGameWidgetMethods *methods;
} FindGameWidget;
typedef struct FindGameScreen {
    u8 pad0[0x130];
    FindGameWidget *gameList;
    u8 pad134[0x2AC - 0x134];
    s32 location;
    s32 cityId;
    s32 skill;
    u8 refresh;
    u8 firstPass;
    u8 secondPass;
    u8 pad2BB;
    s32 revision;
    s32 count;
    s32 worldIds[0xE0];
    s32 rowFields[0xE0];
    s32 levels[0xE0];
    s32 gameFields[0xE0];
    u8 pad10C4[0x1640 - 0x10C4];
    void *filters;
} FindGameScreen;
typedef struct FindGameSCtx {
    /* 0x000 */ u8 data[0x1E0];
} FindGameSCtx;

__asm__(".extern D_L39_0024D760, 16");
extern u8 mp_find_game_row_buffers[][0x45];
extern u8 mp_find_game_row_name_format[];
extern u8 mp_find_game_display_names[];
extern u8 D_001DCF1E_sda;
extern u8 D_001DCF1F_sda;
extern u8 D_001DCF20_sda;
extern s32 mp_find_game_row_count;
extern void mp_game_settings_set_filter(void *, s32, s32, s32);
extern void mp_game_settings_clear_filter(void *, s32);
extern s32 mp_game_settings_apply_filters(void *);
extern s32 mp_game_list_refresh(u8 *);
extern s32 mp_game_settings_matches(void *, FindGameGameEntry *, s32);
extern void *mp_game_settings_create(void *);
extern void mp_game_settings_unpack_listing(FindGameSCtx *, FindGameGameEntry *);
extern s32 mp_game_settings_get(FindGameSCtx *, s32);
extern void mp_game_settings_dispose(FindGameSCtx *, s32);
extern void text_from_utf8_n(u8 *, u8 *, s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 mp_strlen(u8 *);

/*
 * Poll for a new list, filter up to 224 games and restore selection by world id after converting
 * the names.
 */
void mp_find_game_refresh(FindGameScreen *screen) {
    u8 *rows[0xE0];
    FindGameSCtx settings;
    FindGameSGroup *group = 0;
    FindGamePendingData *gameList = ((struct MpLobbyContext *)mp_lobby_context)->browser;
    FindGameGameEntry *record;
    s32 i;
    s32 remaining;
    s32 row;
    s32 j;
    s32 len;
    s32 total;
    s32 selectedWorld;
    s32 found;
    s32 selectedRow;
    u8 *name;

    if (gameList->idx >= 0) {
        group = &gameList->groups[gameList->idx];
    }
    /* The two passes swap the clan ids in filter fields 13 and 14. */
    if (screen->firstPass == 1) {
        if (!gameList->pending) {
            mp_game_settings_set_filter(screen->filters, 0xD, 2, screen->location);
            if (screen->cityId == 0) {
                mp_game_settings_clear_filter(screen->filters, 0xE);
            } else {
                mp_game_settings_set_filter(screen->filters, 0xE, 2, screen->cityId);
            }
            mp_game_settings_apply_filters(screen->filters);
            mp_game_list_refresh((u8 *)gameList);
            screen->revision = gameList->revision;
            D_001DCF1E_sda = 1;
            D_001DCF1F_sda = 0;
            screen->firstPass = 0;
            D_001DCF20_sda = 1;
        }
    } else if (screen->secondPass == 1) {
        if (!gameList->pending) {
            if (screen->cityId == 0) {
                mp_game_settings_clear_filter(screen->filters, 0xD);
            } else {
                mp_game_settings_set_filter(screen->filters, 0xD, 2, screen->cityId);
            }
            mp_game_settings_set_filter(screen->filters, 0xE, 2, screen->location);
            mp_game_settings_apply_filters(screen->filters);
            mp_game_list_refresh((u8 *)gameList);
            screen->revision = gameList->revision;
            D_001DCF1F_sda = 1;
            D_001DCF1E_sda = 0;
            screen->secondPass = 0;
            D_001DCF20_sda = 0;
        }
    } else if (screen->refresh == 1 && !gameList->pending) {
        mp_game_list_refresh((u8 *)gameList);
        screen->revision = gameList->revision;
        D_001DCF1E_sda = 1;
        D_001DCF1F_sda = 1;
        screen->refresh = 0;
        D_001DCF20_sda = 0;
    }

    if (group == 0 || gameList->revision == screen->revision) {
        return;
    }
    if (D_001DCF20_sda == 1) {
        D_001DCF20_sda = 0;
        screen->secondPass = 1;
    }
    if (D_001DCF1E_sda == 1) {
        mp_find_game_row_count = 0;
    }
    screen->revision = gameList->revision;
    remaining = 0xE0 - mp_find_game_row_count;
    total = group->count;
    screen->count = total;
    if (remaining < total) {
        screen->count = remaining;
    }
    for (j = 0xDF; j >= 0; j--) {
        rows[j] = mp_find_game_row_buffers[j];
    }
    selectedWorld = -1;
    selectedRow = screen->gameList->methods->getSelection(screen->gameList);
    if (selectedRow != -1) {
        selectedWorld = screen->worldIds[selectedRow];
    }
    found = 0;
    for (i = 0; i < screen->count; i++) {
        record = group->items[i];
        if (mp_game_settings_matches(screen->filters, record, screen->skill)) {
            mp_game_settings_create(&settings);
            mp_game_settings_unpack_listing(&settings, record);
            screen->worldIds[mp_find_game_row_count] = record->worldId;
            screen->gameFields[mp_find_game_row_count] = record->gameField;
            screen->levels[mp_find_game_row_count] = mp_game_settings_get(&settings, 2);
            record->nameEnd = 0;
            mp_sprintf(mp_find_game_row_buffers[mp_find_game_row_count], mp_find_game_row_name_format, record->name);
            mp_find_game_row_buffers[mp_find_game_row_count][0x44] = 0;
            name = mp_find_game_row_buffers[mp_find_game_row_count];
            len = mp_strlen(name) - 1;
            while (len > 0 && name[len] == ' ') {
                len--;
            }
            name[len + 1] = 0;
            if (selectedWorld == record->worldId) {
                found = mp_find_game_row_count;
            }
            mp_find_game_row_count++;
            mp_game_settings_dispose(&settings, 2);
        }
    }
    if (D_001DCF1F_sda == 1) {
        screen->count = mp_find_game_row_count;
        for (j = mp_find_game_row_count; j < 0xE0; j++) {
            screen->worldIds[j] = -1;
            screen->gameFields[j] = 0;
            screen->levels[j] = -1;
        }
        for (row = 0; row < screen->count; row++) {
            text_from_utf8_n(mp_find_game_display_names + row * 0x50, rows[row], mp_strlen(rows[row]));
            rows[row] = mp_find_game_display_names + row * 0x50;
        }
        screen->gameList->methods->setChoices(screen->gameList, screen->count, rows);
        screen->gameList->methods->setSelection(screen->gameList, found);
        if (screen->count > 0) {
            screen->gameList->methods->changeState(screen->gameList, 3, 0);
        } else {
            screen->gameList->methods->changeState(screen->gameList, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_006A2A58 */

LINKER_REMNANT("asm/levels", func_L39_006A2F38);
