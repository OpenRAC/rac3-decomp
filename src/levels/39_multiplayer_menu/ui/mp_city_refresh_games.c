#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;

/* localdecomp:start func_L39_006BE260 */
__asm__(".extern D_L39_0024D760, 16");

typedef struct CityWorldIdData {
    char pad0[0x1C];
    s32 worldId;
    char pad20[0x2C];
    char name[0x12];
    u8 nameEnd;
} CityWorldIdData;

typedef struct CityHeaderData {
    s32 header;
    s32 count;
    CityWorldIdData **records;
} CityHeaderData;

typedef struct CityCurrentGroupData {
    char pad0[0x18];
    s32 currentGroup;
    u8 pending;
    s32 state;
    s32 revision;
    s32 timer;
    CityHeaderData groups[1];
} CityCurrentGroupData;

typedef struct CityWidget CityWidget;

typedef struct CityWidgetMethods {
    char pad0[0x28];
    void (*setPosition)(CityWidget *, f32, f32);
    char pad2C[0x40];
    void (*setChoices)(CityWidget *, s32, char **);
    char pad70[0x18];
    void (*setSelection)(CityWidget *, s32);
    s32 (*getSelection)(CityWidget *);
    void (*setRowHeight)(CityWidget *, f32);
    char pad94[0x50];
    void (*setListWidth)(CityWidget *, f32);
} CityWidgetMethods;

struct CityWidget {
    char pad0[0x60];
    CityWidgetMethods *methods;
};

typedef struct CityScreen {
    char pad0[0x12C];
    char *heading;
    CityWidget *gameList;
    char pad134[0x15C];
    s32 focus;
    char pad294[0x84];
    s32 changingCity;
    char pad31C[0x7EE8];
    u8 requestGames;
    s32 gameRevision;
    s32 gameCount;
    CityWorldIdData *games[0xE0];
    u8 filters[4];
} CityScreen;

extern s32 mp_game_list_refresh(u8 *);
extern char *text_get(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 mp_game_settings_matches(u8 *, CityWorldIdData *, s32);
extern s32 mp_strlen(char *);
extern void text_from_utf8_n(char *, char *, s32);
extern u8 mp_city_heading_count_format[];
extern char mp_city_game_names[][0x40];

/*
 * Filter up to 224 games from the latest group and keep focus on the same world. Leave the list if
 * empty.
 */
void mp_city_refresh_games(CityScreen *screen)
{
    char *names[0xE0];
    CityCurrentGroupData *browser = mp_lobby_context->browser;
    CityHeaderData *group;
    s32 selectedWorld;
    s32 selectedRow;
    s32 count;
    s32 i;
    s32 j;
    s32 oldRow;
    s32 revision;
    s32 currentRevision;

    group = 0;
    if (browser->currentGroup >= 0) {
        group = &browser->groups[browser->currentGroup];
    }
    if (screen->requestGames == 1 && !browser->pending && !screen->changingCity) {
        mp_game_list_refresh((u8 *)browser);
        revision = browser->revision;
        screen->requestGames = 0;
        screen->gameRevision = revision;
    }
    screen->gameList->methods->setPosition(screen->gameList, 0.725f, 0.315f);
    screen->gameList->methods->setRowHeight(screen->gameList, 0.0575f);
    if (group && browser->revision != screen->gameRevision) {
        selectedWorld = -1;
        selectedRow = 0;
        mp_sprintf((u8 *)screen->heading + 0x14, mp_city_heading_count_format, text_get(0x1006), group->count);
        currentRevision = browser->revision;
        screen->gameCount = 0;
        screen->gameRevision = currentRevision;
        count = group->count;
        oldRow = screen->gameList->methods->getSelection(screen->gameList);
        if (oldRow != -1) {
            CityWorldIdData *previous = screen->games[oldRow];
            if (previous) {
                selectedWorld = previous->worldId;
            }
        }
        for (i = 0; i < count && screen->gameCount < 0xE0; i++) {
            CityWorldIdData *item = group->records[i];
            if (mp_game_settings_matches(screen->filters, item, 0)) {
                screen->games[screen->gameCount] = item;
                item->nameEnd = 0;
                names[screen->gameCount] = item->name;
                if (selectedWorld == item->worldId) {
                    selectedRow = screen->gameCount;
                }
                screen->gameCount++;
            }
        }
        for (j = 0; j < screen->gameCount; j++) {
            text_from_utf8_n(mp_city_game_names[j], names[j], mp_strlen(names[j]));
            names[j] = mp_city_game_names[j];
        }
        screen->gameList->methods->setChoices(screen->gameList, screen->gameCount, names);
        screen->gameList->methods->setSelection(screen->gameList, selectedRow);
        screen->gameList->methods->setListWidth(screen->gameList, 0.23f);
        if (screen->focus == 8 && screen->gameCount == 0) {
            screen->focus = 7;
        }
    }
}
/* localdecomp:end func_L39_006BE260 */
