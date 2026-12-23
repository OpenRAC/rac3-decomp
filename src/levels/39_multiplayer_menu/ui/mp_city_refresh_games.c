#include "common.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
extern u8 *D_L39_0024D760;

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

extern s32 func_L39_006D5AB8(u8 *);
extern char *func_00381FF0(s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_L39_006CCA88(u8 *, CityWorldIdData *, s32);
extern s32 func_00120884(char *);
extern void func_L39_005958F8(char *, char *, s32);
extern u8 D_L39_002494F0[];
extern char D_L39_00380FC8[][0x40];

/* mp_city_refresh_games: (screen) Filter up to 224 games from the latest group and keep focus
 * on the same world. Leave the list if empty. */
void func_L39_006BE260(CityScreen *screen)
{
    char *names[0xE0];
    CityCurrentGroupData *browser = *(CityCurrentGroupData **)(D_L39_0024D760 + 0x70);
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
        func_L39_006D5AB8((u8 *)browser);
        revision = browser->revision;
        screen->requestGames = 0;
        screen->gameRevision = revision;
    }
    screen->gameList->methods->setPosition(screen->gameList, 0.725f, 0.315f);
    screen->gameList->methods->setRowHeight(screen->gameList, 0.0575f);
    if (group && browser->revision != screen->gameRevision) {
        selectedWorld = -1;
        selectedRow = 0;
        func_00120048((u8 *)screen->heading + 0x14, D_L39_002494F0, func_00381FF0(0x1006), group->count);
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
            if (func_L39_006CCA88(screen->filters, item, 0)) {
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
            func_L39_005958F8(D_L39_00380FC8[j], names[j], func_00120884(names[j]));
            names[j] = D_L39_00380FC8[j];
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
