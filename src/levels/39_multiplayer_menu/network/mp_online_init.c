#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006B1080 */
typedef struct OnlineItem {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} OnlineItem;
typedef struct OnlineLabel {
    OnlineItem base;
    u8 textMode;
    s32 imageIndex;
} OnlineLabel;
typedef struct OnlineChoice {
    OnlineItem base;
    s32 listMode;
    s32 firstRow;
    s32 rowText;
    s32 visibleRows;
    s32 rowCount;
    s32 scroll;
    s32 selection;
    s32 rowOffset;
    char _p0[0x8];
} OnlineChoice;
typedef struct OnlineLabel4 {
    OnlineItem base;
    u8 textMode;
    char _p0[0x407];
} OnlineLabel4;
typedef struct OnlinePage {
    OnlineItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} OnlinePage;

extern u8 mp_online_methods[];
extern char mp_online_empty_text[];
void mp_menu_init(void *);
void *mp_game_settings_create(void *);
void mp_menu_build_items(void *, void *);
void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern s32 text_get(s32);

/* item_006B1080: (item, text, x, y, width, height) Prepare the base item description and return
 * its address. */
static __inline__ void *item_006B1080(void *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    ((OnlineItem *)item)->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
    return item;
}
/* blank_006B1080: (item, x, y, width, height) Prepare the base item description and return its
 * address. */
static __inline__ void *blank_006B1080(void *item, f32 x, f32 y, f32 width, f32 height) {
    ((OnlineItem *)item)->type = 0;
    mp_menu_item_init((u8 *)item, (s32)mp_online_empty_text, x, y, width, height);
    return item;
}

/* mp_online_init: (screen) Screen 25 (Online Play). Build eight commands, the buddies panel and
 * the help display. Initialize the quick play filters. Return the initialized screen. */
void *mp_online_init(void *screen) {
    OnlineLabel quickPlay;
    OnlineLabel create;
    OnlineLabel find;
    OnlineLabel city;
    OnlineLabel buddies;
    OnlineLabel clan;
    OnlineLabel stats;
    OnlineLabel tips;
    OnlineLabel heading;
    OnlineLabel buddyHeading;
    OnlineChoice buddyList;
    OnlineLabel4 help;
    OnlinePage menu;
    OnlineLabel *quickPlayPtr, *createPtr, *findPtr, *cityPtr, *buddiesPtr, *clanPtr, *statsPtr, *tipsPtr, *headingPtr, *buddyHeadingPtr;
    OnlineChoice *buddyListPtr;
    OnlineLabel4 *helpPtr;
    OnlinePage *page;
    s32 name;

    mp_menu_init(screen);
    *(void **)((u8 *)screen + 0x60) = mp_online_methods;
    mp_game_settings_create((u8 *)screen + 0x2B8);
    *(void **)((u8 *)screen + 0x2A4) = (u8 *)screen + 0x2898;

    name = text_get(0x10DA);
    quickPlayPtr = &quickPlay;
    item_006B1080(quickPlayPtr, name, 0.272f, 0.17500001f, 0.33200002f, 0.05f);
    quickPlay.base.type = 1;
    name = text_get(0xF82);
    createPtr = &create;
    item_006B1080(createPtr, name, 0.272f, 0.23f, 0.33200002f, 0.05f);
    create.base.type = 1;
    name = text_get(0xF65);
    findPtr = &find;
    item_006B1080(findPtr, name, 0.272f, 0.285f, 0.33200002f, 0.05f);
    find.base.type = 1;
    name = text_get(0x10DB);
    cityPtr = &city;
    item_006B1080(cityPtr, name, 0.272f, 0.34f, 0.33200002f, 0.05f);
    city.base.type = 1;
    name = text_get(0xF66);
    buddiesPtr = &buddies;
    item_006B1080(buddiesPtr, name, 0.272f, 0.395f, 0.33200002f, 0.05f);
    buddies.base.type = 1;
    name = text_get(0xF67);
    clanPtr = &clan;
    item_006B1080(clanPtr, name, 0.272f, 0.45f, 0.33200002f, 0.05f);
    clan.base.type = 1;
    name = text_get(0xF68);
    statsPtr = &stats;
    item_006B1080(statsPtr, name, 0.272f, 0.505f, 0.33200002f, 0.05f);
    stats.base.type = 1;
    name = text_get(0x1655);
    tipsPtr = &tips;
    item_006B1080(tipsPtr, name, 0.272f, 0.56f, 0.33200002f, 0.05f);
    tips.base.type = 1;

    headingPtr = &heading;
    blank_006B1080(headingPtr, 0.688f, 0.34f, 0.42499998f, 0.385f);
    heading.base.type = 4;
    heading.imageIndex = 0;
    heading.textMode = 1;

    name = text_get(0x117E);
    buddyHeadingPtr = &buddyHeading;
    item_006B1080(buddyHeadingPtr, name, 0.728f, 0.58516663f, 0.32700002f, 0.05f);
    buddyHeading.base.type = 1;

    buddyListPtr = &buddyList;
    blank_006B1080(buddyListPtr, 0.728f, 0.7301666f, 0.32700002f, 0.24166667f);
    buddyList.base.type = 5;
    buddyList.listMode = 0;
    buddyList.firstRow = 0;
    buddyList.rowText = 0;
    buddyListPtr->visibleRows = 5;
    buddyList.rowCount = 0;
    buddyList.scroll = 0;
    buddyListPtr->selection = -1;
    buddyList.rowOffset = 0;

    helpPtr = &help;
    blank_006B1080(helpPtr, 0.312f, 0.706f, 0.42999998f, 0.29f);
    help.base.type = 9;
    help.textMode = 0;

    page = &menu;
    item_006B1080(page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    menu.itemCount = 0;
    menu.base.x = 0;
    menu.base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
    menu.itemCount = 0xC;
    menu.items[0] = quickPlayPtr;
    menu.items[1] = createPtr;
    menu.items[2] = findPtr;
    menu.items[3] = cityPtr;
    menu.items[4] = buddiesPtr;
    menu.items[5] = clanPtr;
    menu.items[6] = statsPtr;
    menu.items[7] = tipsPtr;
    menu.items[8] = headingPtr;
    menu.items[9] = buddyHeadingPtr;
    menu.items[10] = buddyListPtr;
    menu.items[11] = helpPtr;
    mp_menu_build_items(screen, page);
    return screen;
}
/* localdecomp:end func_L39_006B1080 */

LINKER_REMNANT("asm/levels", func_L39_006B15A0);
