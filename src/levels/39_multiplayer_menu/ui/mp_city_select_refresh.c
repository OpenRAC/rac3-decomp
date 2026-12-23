#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_city_select_refresh.h"

/* localdecomp:start func_L39_006C87E8 */
typedef struct {
    u8 pad[0x18];
    s32 id;
    char name[1];
} CitySelectData;
typedef struct {
    s32 header;
    s32 count;
    CitySelectData **items;
} CitySelectHeaderData;
typedef struct {
    u8 pending;
    u8 pad0[7];
    s32 revision;
    u8 pad1;
    u8 available;
    u8 pad2[6];
    CitySelectHeaderData locations;
} CitySelectPendingData;
typedef struct CitySelectWidget CitySelectWidget;
typedef struct {
    u8 pad0[0x20];
    void (*changeState)(CitySelectWidget *, s32, s32);
    u8 pad1[0x6C - 0x24];
    void (*setChoices)(CitySelectWidget *, s32, char **);
    u8 pad2[0x88 - 0x70];
    void (*setSelection)(CitySelectWidget *, s32);
    s32 (*getSelection)(CitySelectWidget *);
} CitySelectWidgetMethods;
struct CitySelectWidget {
    u8 pad[0x60];
    CitySelectWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x114];
    CitySelectWidget *list;
    u8 pad1[0x2AC - 0x118];
    u8 requestCities;
    u8 pad2[3];
    s32 revision;
    s32 count;
    s32 cityIds[50];
} CitySelectListData;
typedef struct {
    u8 pad[0x78];
    CitySelectPendingData *cities;
} CitySelectCitiesData;
__asm__(".extern D_L39_0024D760, 16");
extern CitySelectCitiesData *mp_lobby_context;
extern f32 mp_city_select_row_y;
extern f32 mp_city_select_row_step;
extern f32 mp_city_select_row_x[];
extern f32 mp_city_select_row_width __attribute__((section(".data")));
extern s32 mp_cities_request(void *);
extern void mp_menu_row_bars_set(CitySelectListData *, s32, s32, s32, f32, f32, f32, f32);

/* mp_city_select_refresh: (screen) Request locations and rebuild the list on a new revision.
 * Keep up to 50 valid ids and preserve selection by id. */
void mp_city_select_refresh(CitySelectListData *screen)
{
    CitySelectPendingData *cities = mp_lobby_context->cities;
    CitySelectHeaderData *page = 0;
    s32 selectedId;
    s32 i;
    s32 sourceRow;
    s32 visibleCount;
    s32 selectedRow;
    char *names[50];

    if (cities->available) {
        page = &cities->locations;
    }
    if (screen->requestCities == 1 && cities->pending == 0) {
        mp_cities_request(cities);
        screen->revision = cities->revision;
        screen->requestCities = 0;
    }
    if (page == 0) {
        return;
    }
    if (cities->revision == screen->revision) {
        return;
    }
    screen->revision = cities->revision;
    screen->count = page->count;
    if (screen->count > 50) {
        screen->count = 50;
    }
    selectedRow = 0;
    i = screen->list->methods->getSelection(screen->list);
    selectedId = -1;
    if (i != -1) {
        selectedId = screen->cityIds[i];
    }
    visibleCount = 0;
    for (sourceRow = 0; sourceRow < screen->count; sourceRow++) {
        CitySelectData *city = page->items[sourceRow];
        if (city->id >= 0) {
            names[visibleCount] = city->name;
            if (selectedId == city->id) {
                selectedRow = visibleCount;
            }
            screen->cityIds[visibleCount] = city->id;
            visibleCount++;
        }
    }
    screen->count = visibleCount;
    screen->list->methods->setChoices(screen->list, visibleCount, names);
    screen->list->methods->setSelection(screen->list, selectedRow);
    if (screen->count > 0) {
        screen->list->methods->changeState(screen->list, 3, 0);
    } else {
        screen->list->methods->changeState(screen->list, 2, 0);
    }
    mp_menu_row_bars_set(screen, 0, visibleCount < 8 ? visibleCount : 7, 0x332299DE, mp_city_select_row_x[0], mp_city_select_row_y,
                      mp_city_select_row_step, mp_city_select_row_width);
}
/* localdecomp:end func_L39_006C87E8 */

/* localdecomp:start func_L39_006C89D8 */
typedef struct CitySelectWidgetMethods8 {
    u8 pad0[0x20];
    void (*changeState)(void *, s32, s32);
    u8 pad24[0x6C - 0x24];
    void (*setChoices)(void *, s32, void *);
    u8 pad70[0x88 - 0x70];
    void (*setSelection)(void *, s32);
    s32 (*getSelection)(void *);
} CitySelectWidgetMethods8;
typedef struct CitySelectWidget9 {
    u8 pad0[0x60];
    CitySelectWidgetMethods8 *methods;
} CitySelectWidget9;
typedef struct CitySelectEnt {
    u8 pad0[0x18];
    s32 id;
    u8 name[1];
} CitySelectEnt;
typedef struct CitySelectScreen {
    u8 pad0[0x114];
    CitySelectWidget9 *list;
    u8 pad118[0x2B0 - 0x118];
    s32 revision;
    s32 count;
    s32 cityIds[60];
    s32 mode;
} CitySelectScreen;
typedef struct CitySelectCachedList {
    u8 pad0[4];
    s32 count;
    CitySelectEnt **items;
} CitySelectCachedList;
__asm__(".extern D_L39_0024D760, 16");
extern f32 mp_city_select_row_y_sda;
extern f32 mp_city_select_row_step_sda;
extern s32 text_get(s32);

/* mp_city_select_filter: (screen) Add an id-zero choice before the cached cities. Mode 3 skips
 * the current location. */
void mp_city_select_filter(CitySelectScreen *screen)
{
    void *names[52];
    u8 *cities;
    CitySelectCachedList *page;
    CitySelectEnt *city;
    s32 cityCount, id, i, visibleCount, selectedRow, oldRow, oldId, homeId, revision;

    cities = (u8 *)((s32 *)mp_lobby_context)[0x78 / 4];
    page = 0;
    if (cities[0xD] != 0) {
        page = (CitySelectCachedList *)(cities + 0x14);
    }
    if (page == 0) {
        return;
    }
    revision = *(s32 *)(cities + 8);
    if (revision == screen->revision) {
        return;
    }
    screen->revision = revision;
    names[0] = (void *)text_get(0xFBF);
    /* Reserve row zero for the special choice. */
    screen->cityIds[0] = 0;
    cityCount = page->count;
    screen->count = cityCount;
    if (cityCount > 50) {
        screen->count = 50;
    }
    selectedRow = 0;
    oldRow = screen->list->methods->getSelection(screen->list);
    oldId = -1;
    if (oldRow != -1) {
        oldId = screen->cityIds[oldRow];
    }
    homeId = *(s32 *)((u8 *)((s32 *)mp_lobby_context)[0x30 / 4] + 0x28);
    visibleCount = 1;
    for (i = 0; i < screen->count; i++) {
        city = page->items[i];
        if (screen->mode == 3 && city->id == homeId) {
            continue;
        }
        names[visibleCount] = city->name;
        id = city->id;
        screen->cityIds[visibleCount] = id;
        if (oldId == id) {
            selectedRow = visibleCount;
        }
        visibleCount++;
    }
    screen->count = visibleCount;
    screen->list->methods->setChoices(screen->list, visibleCount, names);
    screen->list->methods->setSelection(screen->list, selectedRow);
    if (screen->count > 0) {
        screen->list->methods->changeState(screen->list, 3, 0);
    } else {
        screen->list->methods->changeState(screen->list, 2, 0);
    }
    mp_menu_row_bars_set((CitySelectListData *)screen, 0, visibleCount < 8 ? visibleCount : 7, 0x332299DE,
                      mp_city_select_row_x[0], mp_city_select_row_y_sda, mp_city_select_row_step_sda, mp_city_select_row_width);
}
/* localdecomp:end func_L39_006C89D8 */

LINKER_REMNANT("asm/levels", func_L39_006C8BD0);
