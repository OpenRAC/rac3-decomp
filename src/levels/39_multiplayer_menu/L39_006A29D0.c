#include "common.h"

/* localdecomp:start func_L39_006A29D0 */
typedef struct FindGameCity { u8 pad[0x18]; s32 id; u8 name[1]; } FindGameCity;
typedef struct FindGameSList { s32 pad0; s32 count; FindGameCity **items; } FindGameSList;
typedef struct FindGameSObj { u8 pad[0xD]; u8 has_list; u8 pad2[6]; FindGameSList list; } FindGameSObj;
typedef struct FindGameLocationsData { u8 pad[0x78]; FindGameSObj *locations; } FindGameLocationsData;
__asm__(".extern D_L39_0024D760, 16");
extern FindGameLocationsData *D_L39_0024D760;
extern u8 D_L39_00248628[];
extern void *func_00381FF0(s32);

/* mp_find_game_city_name: (unused, cityId) Return the city label, the Any text for zero or an
 * empty string for an unknown id. */
void *func_L39_006A29D0(s32 unused, s32 cityId) {
    FindGameSList *list = D_L39_0024D760->locations->has_list ? &D_L39_0024D760->locations->list : 0;
    s32 i;
    s32 count;

    if (cityId == 0) {
        return func_00381FF0(0xFBF);
    }
    if (list) {
        count = list->count;
        for (i = 0; i < count; i++) {
            if (list->items[i]->id == cityId) {
                return list->items[i]->name;
            }
        }
    }
    return D_L39_00248628;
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
typedef struct FindGameSGroup { s32 pad0; s32 count; FindGameGameEntry **items; } FindGameSGroup;
typedef struct FindGamePendingData {
    u8 pad0[0x18];
    s32 idx;
    u8 pending;
    u8 pad1D[7];
    s32 revision;
    u8 pad28[4];
    FindGameSGroup groups[1];
} FindGamePendingData;
typedef struct FindGameGameListData { u8 pad[0x70]; FindGamePendingData *gameList; } FindGameGameListData;
typedef struct FindGameWidgetMethods {
    u8 pad0[0x20];
    void (*changeState)(void *, s32, s32);
    u8 pad24[0x48];
    void (*setChoices)(void *, s32, u8 **);
    u8 pad70[0x18];
    void (*setSelection)(void *, s32);
    s32 (*getSelection)(void *);
} FindGameWidgetMethods;
typedef struct FindGameWidget { u8 pad[0x60]; FindGameWidgetMethods *methods; } FindGameWidget;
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
typedef struct FindGameSCtx { u8 data[0x1E0]; } FindGameSCtx;

__asm__(".extern D_L39_0024D760, 16");
extern u8 D_L39_00374590[][0x45];
extern u8 D_L39_00248638[];
extern u8 D_L39_003781F0[];
extern u8 D_001DCF1E_sda;
extern u8 D_001DCF1F_sda;
extern u8 D_001DCF20_sda;
extern s32 D_001DCF24_sda;
extern void func_L39_006CC8F0(void *, s32, s32, s32);
extern void func_L39_006CC918(void *, s32);
extern s32 func_L39_006CC930(void *);
extern s32 func_L39_006D5AB8(u8 *);
extern s32 func_L39_006CCA88(void *, FindGameGameEntry *, s32);
extern void *func_L39_006CC120(void *);
extern void func_L39_006CC648(FindGameSCtx *, FindGameGameEntry *);
extern s32 func_L39_006CC350(FindGameSCtx *, s32);
extern void func_L39_006CC158(FindGameSCtx *, s32);
extern void func_L39_005958F8(u8 *, u8 *, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_00120884(u8 *);

/* mp_find_game_refresh: (screen) Poll for a new list, filter up to 224 games and restore
 * selection by world id after converting the names. */
void func_L39_006A2A58(FindGameScreen *screen) {
    u8 *rows[0xE0];
    FindGameSCtx settings;
    FindGameSGroup *group = 0;
    FindGamePendingData *gameList = ((FindGameGameListData *)D_L39_0024D760)->gameList;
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
            func_L39_006CC8F0(screen->filters, 0xD, 2, screen->location);
            if (screen->cityId == 0) {
                func_L39_006CC918(screen->filters, 0xE);
            } else {
                func_L39_006CC8F0(screen->filters, 0xE, 2, screen->cityId);
            }
            func_L39_006CC930(screen->filters);
            func_L39_006D5AB8((u8 *)gameList);
            screen->revision = gameList->revision;
            D_001DCF1E_sda = 1;
            D_001DCF1F_sda = 0;
            screen->firstPass = 0;
            D_001DCF20_sda = 1;
        }
    } else if (screen->secondPass == 1) {
        if (!gameList->pending) {
            if (screen->cityId == 0) {
                func_L39_006CC918(screen->filters, 0xD);
            } else {
                func_L39_006CC8F0(screen->filters, 0xD, 2, screen->cityId);
            }
            func_L39_006CC8F0(screen->filters, 0xE, 2, screen->location);
            func_L39_006CC930(screen->filters);
            func_L39_006D5AB8((u8 *)gameList);
            screen->revision = gameList->revision;
            D_001DCF1F_sda = 1;
            D_001DCF1E_sda = 0;
            screen->secondPass = 0;
            D_001DCF20_sda = 0;
        }
    } else if (screen->refresh == 1 && !gameList->pending) {
        func_L39_006D5AB8((u8 *)gameList);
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
        D_001DCF24_sda = 0;
    }
    screen->revision = gameList->revision;
    remaining = 0xE0 - D_001DCF24_sda;
    total = group->count;
    screen->count = total;
    if (remaining < total) {
        screen->count = remaining;
    }
    for (j = 0xDF; j >= 0; j--) {
        rows[j] = D_L39_00374590[j];
    }
    selectedWorld = -1;
    selectedRow = screen->gameList->methods->getSelection(screen->gameList);
    if (selectedRow != -1) {
        selectedWorld = screen->worldIds[selectedRow];
    }
    found = 0;
    for (i = 0; i < screen->count; i++) {
        record = group->items[i];
        if (func_L39_006CCA88(screen->filters, record, screen->skill)) {
            func_L39_006CC120(&settings);
            func_L39_006CC648(&settings, record);
            screen->worldIds[D_001DCF24_sda] = record->worldId;
            screen->gameFields[D_001DCF24_sda] = record->gameField;
            screen->levels[D_001DCF24_sda] = func_L39_006CC350(&settings, 2);
            record->nameEnd = 0;
            func_00120048(D_L39_00374590[D_001DCF24_sda], D_L39_00248638, record->name);
            D_L39_00374590[D_001DCF24_sda][0x44] = 0;
            name = D_L39_00374590[D_001DCF24_sda];
            len = func_00120884(name) - 1;
            while (len > 0 && name[len] == ' ') {
                len--;
            }
            name[len + 1] = 0;
            if (selectedWorld == record->worldId) {
                found = D_001DCF24_sda;
            }
            D_001DCF24_sda++;
            func_L39_006CC158(&settings, 2);
        }
    }
    if (D_001DCF1F_sda == 1) {
        screen->count = D_001DCF24_sda;
        for (j = D_001DCF24_sda; j < 0xE0; j++) {
            screen->worldIds[j] = -1;
            screen->gameFields[j] = 0;
            screen->levels[j] = -1;
        }
        for (row = 0; row < screen->count; row++) {
            func_L39_005958F8(D_L39_003781F0 + row * 0x50, rows[row], func_00120884(rows[row]));
            rows[row] = D_L39_003781F0 + row * 0x50;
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
