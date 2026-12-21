#include "common.h"

/* localdecomp:start func_L39_006BA5C0 */
__asm__(".extern D_L39_0024D760, 16");
extern u8 *D_L39_0024D760;
extern char D_L39_002493A8[];
typedef struct { s32 accountId; u8 pad[0x24]; } RecentAccountIdData;
extern RecentAccountIdData D_001FD630[];
typedef struct { u8 pad[0x60]; void **methods; } RecentWidget;
typedef struct {
    u8 pad0[8];
    s32 statOne;
    s32 statTwo;
    s32 statThree;
    s32 statFour;
    s32 statFive;
    u8 pad1C[0xC];
    s32 statSix;
    s32 statSeven;
    s32 clanId;
    u8 pad34[0x190 - 0x34];
} RecentStatOneData;
s32 func_L39_006D6E50(void *, s32, s32, void *);
u8 *func_L39_006D31B8(void *, s32, s32);
u8 *func_L39_006D6CF8(void *, s32, s32, s32);
u8 *func_L39_006D98C8(void *, s32);
extern s32 func_L39_006D9328(void *, void *);
s32 func_L39_006DF598(f32, f32);
s32 func_00381FF0(s32);
s32 func_00120048(void *, char *, ...);

typedef void (*SetText_006BA5C0)(void *, void *);
typedef void (*Show_006BA5C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x140];
    RecentWidget *items[15];
    u8 pad17C[0x290 - 0x17C];
    u32 focus;
    u8 pad294[0x2AC - 0x294];
    s32 displayedAccount;
    s32 targetAccount;
} RecentScreen;

/* mp_recent_refresh: (screen) Read career, clan, presence and skill data only when the selected
 * account changes. Hide details for an empty row. */
void func_L39_006BA5C0(RecentScreen *screen) {
    RecentStatOneData info;
    char text[0x100];
    u8 *lobby = D_L39_0024D760;
    void *accounts = *(void **)(lobby + 0x48);
    void *rankings = *(void **)(lobby + 0x44);
    u8 *location;
    u8 *account;
    s32 state;
    s32 count;
    s32 i;

    if (screen->focus < 12) {
        screen->targetAccount = D_001FD630[screen->focus - 1].accountId;
    }
    if (screen->targetAccount < 0) {
        RecentWidget **rank = screen->items;
        s32 rating;
        for (rating = 10; rating >= 0; rating--) {
            ((void (*)(void *))(*rank)->methods[0xB4 / 4])(*rank);
            rank++;
        }
        ((Show_006BA5C0)screen->items[11]->methods[0x1C / 4])(screen->items[11], 0, 0);
        ((Show_006BA5C0)screen->items[12]->methods[0x1C / 4])(screen->items[12], 0, 0);
        ((Show_006BA5C0)screen->items[13]->methods[0x1C / 4])(screen->items[13], 0, 0);
        ((Show_006BA5C0)screen->items[14]->methods[0x1C / 4])(screen->items[14], 0, 0);
        return;
    }
    if (screen->targetAccount == screen->displayedAccount) {
        return;
    }
    screen->displayedAccount = screen->targetAccount;
    if (func_L39_006D6E50(rankings, screen->displayedAccount, 0, &info)) {
        u8 *clan = 0;
        u8 *rank;

        if (info.clanId >= 0) {
            clan = func_L39_006D31B8(*(void **)(lobby + 0x38), screen->displayedAccount, info.clanId);
        }
        if (clan) {
            ((SetText_006BA5C0)screen->items[2]->methods[0xB8 / 4])(screen->items[2], clan + 0x20);
        } else {
            ((SetText_006BA5C0)screen->items[2]->methods[0xB8 / 4])(screen->items[2], (void *)func_00381FF0(0x1328));
        }
        rank = func_L39_006D6CF8(rankings, screen->displayedAccount, 1, 0);
        if (rank) {
            func_00120048(text, D_L39_002493A8, *(s32 *)(rank + 0x1C));
        } else {
            text[0] = 0;
        }
        ((SetText_006BA5C0)screen->items[3]->methods[0xB8 / 4])(screen->items[3], text);
        func_00120048(text, D_L39_002493A8, info.statOne);
        ((SetText_006BA5C0)screen->items[6]->methods[0xB8 / 4])(screen->items[6], text);
        func_00120048(text, D_L39_002493A8, info.statTwo);
        ((SetText_006BA5C0)screen->items[7]->methods[0xB8 / 4])(screen->items[7], text);
        func_00120048(text, D_L39_002493A8, info.statFour);
        ((SetText_006BA5C0)screen->items[8]->methods[0xB8 / 4])(screen->items[8], text);
        func_00120048(text, D_L39_002493A8, info.statFive);
        ((SetText_006BA5C0)screen->items[9]->methods[0xB8 / 4])(screen->items[9], text);
        func_00120048(text, D_L39_002493A8, info.statSix);
        ((SetText_006BA5C0)screen->items[10]->methods[0xB8 / 4])(screen->items[10], text);
        func_00120048(text, D_L39_002493A8, info.statSeven);
        ((SetText_006BA5C0)screen->items[5]->methods[0xB8 / 4])(screen->items[5], text);
    }
    state = 0;
    location = func_L39_006D98C8(accounts, screen->displayedAccount);
    account = (u8 *)func_L39_006D9328(accounts, (void *)screen->displayedAccount);
    if (location) {
        if (*(s32 *)(location + 0x40) == 0) {
            state = 3;
        } else if (*(s32 *)(location + 0x40) == 1) {
            state = 2;
        }
    } else if (account) {
        state = *(s32 *)(account + 0x40);
    }
    if (account) {
        f32 *field = (f32 *)(account + 0x48);
        count = 1;
        for (i = 3; i >= 0; i--) {
            if (0.0f < field[0]) {
                count = count > func_L39_006DF598(field[0], field[4]) ? count : func_L39_006DF598(field[0], field[4]);
            }
            field++;
        }
        ((Show_006BA5C0)screen->items[11]->methods[0x1C / 4])(screen->items[11], 0 < count, 0);
        ((Show_006BA5C0)screen->items[12]->methods[0x1C / 4])(screen->items[12], count >= 2, 0);
        ((Show_006BA5C0)screen->items[13]->methods[0x1C / 4])(screen->items[13], count >= 3, 0);
        ((Show_006BA5C0)screen->items[14]->methods[0x1C / 4])(screen->items[14], count >= 4, 0);
    }
    if (**(s32 **)(D_L39_0024D760 + 0x30) == screen->displayedAccount) {
        ((SetText_006BA5C0)screen->items[0]->methods[0xB8 / 4])(screen->items[0], (void *)func_00381FF0(0xFAE));
        ((SetText_006BA5C0)screen->items[1]->methods[0xB8 / 4])(screen->items[1], (void *)func_00381FF0(0xFAC));
    } else if (state == 0) {
        ((SetText_006BA5C0)screen->items[0]->methods[0xB8 / 4])(screen->items[0], (void *)func_00381FF0(0xFAD));
        ((SetText_006BA5C0)screen->items[1]->methods[0xB8 / 4])(screen->items[1], (void *)func_00381FF0(0xFAD));
    } else if (state == 1) {
        ((SetText_006BA5C0)screen->items[0]->methods[0xB8 / 4])(screen->items[0], (void *)func_00381FF0(0xFAE));
        ((SetText_006BA5C0)screen->items[1]->methods[0xB8 / 4])(screen->items[1], (void *)func_00381FF0(0xF76));
    } else if (state == 2) {
        ((SetText_006BA5C0)screen->items[0]->methods[0xB8 / 4])(screen->items[0], (void *)func_00381FF0(0xFAE));
        ((SetText_006BA5C0)screen->items[1]->methods[0xB8 / 4])(screen->items[1], (void *)func_00381FF0(0xFAF));
    } else if (state == 3) {
        ((SetText_006BA5C0)screen->items[0]->methods[0xB8 / 4])(screen->items[0], (void *)func_00381FF0(0xFAE));
        ((SetText_006BA5C0)screen->items[1]->methods[0xB8 / 4])(screen->items[1], (void *)func_00381FF0(0xFB1));
    }
}
/* localdecomp:end func_L39_006BA5C0 */

LINKER_REMNANT("asm/levels", func_L39_006BAAF8);

/* localdecomp:start func_L39_006BAB00 */
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ char label[0x34];
    /* 0x38 */ f32 x;
    /* 0x3C */ f32 y;
    /* 0x40 */ f32 width;
    /* 0x44 */ f32 height;
} CityItem;

typedef struct {
    CityItem base;
    u8 pad48[8];
} CityPlain;

typedef struct {
    CityItem base;
    s32 listMode, firstRow;
    char *rowText;
    s32 visibleRows, rowCount, scroll, selection, rowOffset;
    u8 pad68[8];
} CityChoice;

typedef struct {
    CityItem base;
    s32 u0;
    f32 u1;
    s32 v0;
    f32 v1;
    s32 imageId;
    s32 color;
} CityChoice8;

typedef struct {
    CityItem base;
    s32 pageId;
    s32 itemCount;
    CityItem *items[28];
    u8 padC0[0x110];
} CityPage;

extern char D_L39_00249468[];
extern char D_L39_00249470[];
extern char D_L39_00249478[];
extern u8 D_L39_0047E880[];
extern char *D_L39_003D2680[];
extern char D_L39_003CE740[128][0x70];
extern void *func_L39_00688388(void *);
extern void *func_L39_006CC120(void *);
extern void func_L39_0068CD28(u8 *, s32, f32, f32, f32, f32);
extern void func_L39_00689670(void *, void *);

/* The menu items are C++ objects built on the stack; their constructors are inlined here.
 * Base: type 0, then the shared init (func_L39_0068CD28). */
/* base_006BAB00: (item, label, x, y, width, height) Prepare the base item description. */
static __inline__ void base_006BAB00(CityItem *item, s32 label, f32 x, f32 y, f32 width, f32 height)
{
    item->type = 0;
    func_L39_0068CD28((u8 *)item, label, x, y, width, height);
}

/* plain label item (type 1) */
/* plain_006BAB00: (item, label, x, y, width, height) Prepare the label description. */
static __inline__ void plain_006BAB00(CityPlain *item, s32 label, f32 x, f32 y, f32 width, f32 height)
{
    base_006BAB00(&item->base, label, x, y, width, height);
    item->base.type = 1;
}

/* list item with a text (type 5) */
/* list_006BAB00: (item, label, x, y, width, height, text, rows, selection) Prepare the
 * scrolling list description. */
static __inline__ void list_006BAB00(CityChoice *item, s32 label, f32 x, f32 y, f32 width, f32 height, char *text, s32 rows, s32 selection)
{
    base_006BAB00(&item->base, label, x, y, width, height);
    item->base.type = 5;
    item->listMode = 0;
    item->firstRow = 0;
    item->rowText = text;
    item->visibleRows = rows;
    item->rowCount = 0;
    item->scroll = 0;
    item->selection = selection;
    item->rowOffset = 0;
}

/* slot item (type 12) */
/* slot_006BAB00: (item) Prepare the image cell description. */
static __inline__ void slot_006BAB00(CityChoice8 *item)
{
    base_006BAB00(&item->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->base.type = 12;
    item->imageId = -1;
    item->v0 = 0;
    item->u0 = 0;
    item->v1 = 1.0f;
    item->u1 = 1.0f;
    item->color = 0x706EC8FF;
}

/* page: holds the items */
/* page_006BAB00: (page) Prepare the page description. */
static __inline__ void page_006BAB00(CityPage *page)
{
    base_006BAB00(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_city_init: (screen) Screen 31 (city lobby). Build the game, player and chat lists with the
 * city commands and prepare the row buffers. Return the initialized screen. */
void *func_L39_006BAB00(u8 *screen)
{
    CityPlain cityName;
    CityPlain previous;
    CityPlain next;
    CityChoice players;
    CityChoice games;
    CityPlain gamesTitle;
    CityPlain playersTitle;
    CityPlain chat;
    CityPlain findGame;
    CityPlain createGame;
    CityChoice messages;
    CityPlain skillTitle;
    CityChoice8 slots[16];
    CityPage page;
    s32 i;

    func_L39_00688388(screen);
    *(u8 **)(screen + 0x60) = D_L39_0047E880;
    func_L39_006CC120(screen + 0x8590);
    *(u8 **)(screen + 0x2A4) = screen + 0x8768;

    plain_006BAB00(&cityName, (s32)D_L39_00249468, 0.31f, 0.18f, 0.42f, 0.04f);
    plain_006BAB00(&previous, (s32)D_L39_00249470, 0.11f, 0.18f, 0.42f, 0.04f);
    plain_006BAB00(&next, (s32)D_L39_00249478, 0.51f, 0.18f, 0.42f, 0.04f);
    list_006BAB00(&players, (s32)D_L39_00249468, 0.725f, 0.685f, 0.329f, 0.34f, (char *)func_00381FF0(0x1015), 7, 1);
    list_006BAB00(&games, (s32)D_L39_00249468, 0.725f, 0.315f, 0.329f, 0.225f, (char *)func_00381FF0(0x1016), 4, 1);
    plain_006BAB00(&gamesTitle, func_00381FF0(0x1006), 0.5595f, 0.173f, 0.34f, 0.03f);
    plain_006BAB00(&playersTitle, func_00381FF0(0x1005), 0.5595f, 0.48f, 0.34f, 0.03f);
    plain_006BAB00(&chat, func_00381FF0(0xF85), 0.31f, 0.71f, 0.42f, 0.04f);
    plain_006BAB00(&findGame, func_00381FF0(0xF83), 0.31f, 0.772f, 0.42f, 0.04f);
    plain_006BAB00(&createGame, func_00381FF0(0xF82), 0.31f, 0.83f, 0.42f, 0.04f);
    list_006BAB00(&messages, (s32)D_L39_00249468, 0.31f, 0.44f, 0.4f, 0.44f, (char *)func_00381FF0(0xF87), 10, -1);
    plain_006BAB00(&skillTitle, func_00381FF0(0x1607), 0.885f, 0.173f, 0.3f, 0.05f);

    {
        CityChoice8 *cursor = slots;
        s32 count;
        for (count = 15; count != -1; count--) {
            slot_006BAB00(cursor);
            cursor++;
        }
    }

    page_006BAB00(&page);
    page.itemCount = 0x1C;
    page.items[0] = &cityName.base;
    page.items[1] = &previous.base;
    page.items[2] = &next.base;
    page.items[10] = &players.base;
    page.items[8] = &games.base;
    page.items[6] = &createGame.base;
    page.items[5] = &findGame.base;
    page.items[4] = &chat.base;
    page.items[3] = &messages.base;
    page.items[9] = &playersTitle.base;
    page.items[7] = &gamesTitle.base;
    page.items[11] = &skillTitle.base;
    for (i = 0; i < 16; i++) {
        slots[i].imageId = 0xED26;
        page.items[12 + i] = &slots[i].base;
    }
    func_L39_00689670(screen, &page);

    for (i = 127; i >= 0; i--) {
        D_L39_003D2680[i] = D_L39_003CE740[i];
    }
    *(s32 *)(screen + 0x290) = 0;
    return screen;
}
/* localdecomp:end func_L39_006BAB00 */
