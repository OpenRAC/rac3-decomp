#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_006BA5C0 */
__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;
extern char mp_recent_number_format[];
extern struct MpRecentPlayers mp_recent_players[];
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
s32 mp_ladder_read_stats(void *, s32, s32, void *);
u8 *mp_clan_find_by_id(void *, s32, s32);
u8 *mp_ladder_get_position(void *, s32, s32, s32);
u8 *mp_player_lookup_find_by_id(void *, s32);
extern s32 mp_player_lookup_account_info(void *, void *);
s32 mp_skill_icon_count(f32, f32);
s32 text_get(s32);
s32 mp_sprintf(void *, char *, ...);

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

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} MpRecentRefreshRank;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 state;
} MpRecentRefreshAccount;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 unk_40;
} MpRecentRefreshLocation;




/*
 * Read career, clan, presence and skill data only when the selected account changes. Hide details
 * for an empty row.
 */
void mp_recent_refresh(RecentScreen *screen) {
    RecentStatOneData info;
    char text[0x100];
    struct MpLobbyContext *lobby = mp_lobby_context;
    void *accounts = lobby->accounts;
    void *rankings = lobby->ladder;
    MpRecentRefreshLocation *location;
    u8 *account;
    s32 state;
    s32 count;
    s32 i;

    if (screen->focus < 12) {
        screen->targetAccount = mp_recent_players[screen->focus - 1].id;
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
    if (mp_ladder_read_stats(rankings, screen->displayedAccount, 0, &info)) {
        u8 *clan = 0;
        u8 *rank;

        if (info.clanId >= 0) {
            clan = mp_clan_find_by_id(lobby->clan, screen->displayedAccount, info.clanId);
        }
        if (clan) {
            ((SetText_006BA5C0)screen->items[2]->methods[0xB8 / 4])(screen->items[2], clan + 0x20);
        } else {
            ((SetText_006BA5C0)screen->items[2]->methods[0xB8 / 4])(screen->items[2], (void *)text_get(0x1328));
        }
        rank = mp_ladder_get_position(rankings, screen->displayedAccount, 1, 0);
        if (rank) {
            mp_sprintf(text, mp_recent_number_format, ((MpRecentRefreshRank *)rank)->unk_1C);
        } else {
            text[0] = 0;
        }
        ((SetText_006BA5C0)screen->items[3]->methods[0xB8 / 4])(screen->items[3], text);
        mp_sprintf(text, mp_recent_number_format, info.statOne);
        ((SetText_006BA5C0)screen->items[6]->methods[0xB8 / 4])(screen->items[6], text);
        mp_sprintf(text, mp_recent_number_format, info.statTwo);
        ((SetText_006BA5C0)screen->items[7]->methods[0xB8 / 4])(screen->items[7], text);
        mp_sprintf(text, mp_recent_number_format, info.statFour);
        ((SetText_006BA5C0)screen->items[8]->methods[0xB8 / 4])(screen->items[8], text);
        mp_sprintf(text, mp_recent_number_format, info.statFive);
        ((SetText_006BA5C0)screen->items[9]->methods[0xB8 / 4])(screen->items[9], text);
        mp_sprintf(text, mp_recent_number_format, info.statSix);
        ((SetText_006BA5C0)screen->items[10]->methods[0xB8 / 4])(screen->items[10], text);
        mp_sprintf(text, mp_recent_number_format, info.statSeven);
        ((SetText_006BA5C0)screen->items[5]->methods[0xB8 / 4])(screen->items[5], text);
    }
    state = 0;
    location = mp_player_lookup_find_by_id(accounts, screen->displayedAccount);
    account = (u8 *)mp_player_lookup_account_info(accounts, (void *)screen->displayedAccount);
    if (location) {
        if (location->unk_40 == 0) {
            state = 3;
        } else if (location->unk_40 == 1) {
            state = 2;
        }
    } else if (account) {
        state = ((MpRecentRefreshAccount *)account)->state;
    }
    if (account) {
        f32 *field = (f32 *)(account + 0x48);
        count = 1;
        for (i = 3; i >= 0; i--) {
            if (0.0f < field[0]) {
                count = count > mp_skill_icon_count(field[0], field[4]) ? count : mp_skill_icon_count(field[0], field[4]);
            }
            field++;
        }
        ((Show_006BA5C0)screen->items[11]->methods[0x1C / 4])(screen->items[11], 0 < count, 0);
        ((Show_006BA5C0)screen->items[12]->methods[0x1C / 4])(screen->items[12], count >= 2, 0);
        ((Show_006BA5C0)screen->items[13]->methods[0x1C / 4])(screen->items[13], count >= 3, 0);
        ((Show_006BA5C0)screen->items[14]->methods[0x1C / 4])(screen->items[14], count >= 4, 0);
    }
    if (*(s32 *)mp_lobby_context->account == screen->displayedAccount) {
        ((SetText_006BA5C0)screen->items[0]->methods[0xB8 / 4])(screen->items[0], (void *)text_get(0xFAE));
        ((SetText_006BA5C0)screen->items[1]->methods[0xB8 / 4])(screen->items[1], (void *)text_get(0xFAC));
    } else if (state == 0) {
        ((SetText_006BA5C0)screen->items[0]->methods[0xB8 / 4])(screen->items[0], (void *)text_get(0xFAD));
        ((SetText_006BA5C0)screen->items[1]->methods[0xB8 / 4])(screen->items[1], (void *)text_get(0xFAD));
    } else if (state == 1) {
        ((SetText_006BA5C0)screen->items[0]->methods[0xB8 / 4])(screen->items[0], (void *)text_get(0xFAE));
        ((SetText_006BA5C0)screen->items[1]->methods[0xB8 / 4])(screen->items[1], (void *)text_get(0xF76));
    } else if (state == 2) {
        ((SetText_006BA5C0)screen->items[0]->methods[0xB8 / 4])(screen->items[0], (void *)text_get(0xFAE));
        ((SetText_006BA5C0)screen->items[1]->methods[0xB8 / 4])(screen->items[1], (void *)text_get(0xFAF));
    } else if (state == 3) {
        ((SetText_006BA5C0)screen->items[0]->methods[0xB8 / 4])(screen->items[0], (void *)text_get(0xFAE));
        ((SetText_006BA5C0)screen->items[1]->methods[0xB8 / 4])(screen->items[1], (void *)text_get(0xFB1));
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

extern char mp_city_empty_text[];
extern char mp_city_previous_text[];
extern char mp_city_next_text[];
extern u8 mp_city_methods[];
extern char *mp_city_chat_lines[];
extern char mp_chat_log_lines[128][0x70];
extern void *mp_menu_init(void *);
extern void *mp_game_settings_create(void *);
extern void mp_menu_item_init(u8 *, s32, f32, f32, f32, f32);
extern void mp_menu_build_items(void *, void *);

/* The menu items are C++ objects built on the stack; their constructors are inlined here.
 * Base: type 0, then the shared init (`mp_menu_item_init`). */
/* Prepare the base item description. */
static __inline__ void base_006BAB00(CityItem *item, s32 label, f32 x, f32 y, f32 width, f32 height)
{
    item->type = 0;
    mp_menu_item_init((u8 *)item, label, x, y, width, height);
}

/* plain label item (type 1) */
/* Prepare the label description. */
static __inline__ void plain_006BAB00(CityPlain *item, s32 label, f32 x, f32 y, f32 width, f32 height)
{
    base_006BAB00(&item->base, label, x, y, width, height);
    item->base.type = 1;
}

/* list item with a text (type 5) */
/* Prepare the scrolling list description. */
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
/* Prepare the image cell description. */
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
/* Prepare the page description. */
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

/*
 * Screen 31 (city lobby). Build the game, player and chat lists with the city commands and prepare
 * the row buffers. Return the initialized screen.
 */
struct MpCityScreen *mp_city_init(struct MpCityScreen *screen)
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

    mp_menu_init(screen);
    screen->unk_60 = mp_city_methods;
    mp_game_settings_create((u8 *)screen + 0x8590);
    screen->unk_2A4 = (u8 *)screen + 0x8768;

    plain_006BAB00(&cityName, (s32)mp_city_empty_text, 0.31f, 0.18f, 0.42f, 0.04f);
    plain_006BAB00(&previous, (s32)mp_city_previous_text, 0.11f, 0.18f, 0.42f, 0.04f);
    plain_006BAB00(&next, (s32)mp_city_next_text, 0.51f, 0.18f, 0.42f, 0.04f);
    list_006BAB00(&players, (s32)mp_city_empty_text, 0.725f, 0.685f, 0.329f, 0.34f, (char *)text_get(0x1015), 7, 1);
    list_006BAB00(&games, (s32)mp_city_empty_text, 0.725f, 0.315f, 0.329f, 0.225f, (char *)text_get(0x1016), 4, 1);
    plain_006BAB00(&gamesTitle, text_get(0x1006), 0.5595f, 0.173f, 0.34f, 0.03f);
    plain_006BAB00(&playersTitle, text_get(0x1005), 0.5595f, 0.48f, 0.34f, 0.03f);
    plain_006BAB00(&chat, text_get(0xF85), 0.31f, 0.71f, 0.42f, 0.04f);
    plain_006BAB00(&findGame, text_get(0xF83), 0.31f, 0.772f, 0.42f, 0.04f);
    plain_006BAB00(&createGame, text_get(0xF82), 0.31f, 0.83f, 0.42f, 0.04f);
    list_006BAB00(&messages, (s32)mp_city_empty_text, 0.31f, 0.44f, 0.4f, 0.44f, (char *)text_get(0xF87), 10, -1);
    plain_006BAB00(&skillTitle, text_get(0x1607), 0.885f, 0.173f, 0.3f, 0.05f);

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
    mp_menu_build_items(screen, &page);

    for (i = 127; i >= 0; i--) {
        mp_city_chat_lines[i] = mp_chat_log_lines[i];
    }
    screen->unk_290 = 0;
    return screen;
}
/* localdecomp:end func_L39_006BAB00 */
