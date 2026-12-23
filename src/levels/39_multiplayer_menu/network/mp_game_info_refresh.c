#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_game_info_refresh.h"

/* localdecomp:start func_L39_006A4510 */
typedef struct GameInfoWidget GameInfoWidget;
typedef struct GameInfoWidgetMethods {
    u8 pad0[0x6C];
    void (*setChoices)(GameInfoWidget *, s32, char **);
    u8 pad70[0x18];
    void (*setSelection)(GameInfoWidget *, s32);
    s32 (*getSelection)(GameInfoWidget *);
    u8 pad90[0x28];
    void (*setEditText)(GameInfoWidget *, char *);
} GameInfoWidgetMethods;
struct GameInfoWidget {
    u8 pad0[0x60];
    GameInfoWidgetMethods *methods;
};

typedef struct GameInfoNameData {
    s32 pad0[8];
    u8 pad20[2];
    u8 name;
    u8 pad23;
    s32 pad24[4];
} GameInfoNameData;

typedef struct GameInfoAccountIdData {
    char name[0x20];
    s32 accountId;
    GameInfoNameData account;
    u8 pad58[0x124 - 0x58];
} GameInfoAccountIdData;

typedef struct GameInfoPendingData {
    u8 pending;
    u8 pad1[0xC];
    u8 available;
    u8 padE[6];
    u8 list[1];
} GameInfoPendingData;

typedef struct GameInfoGamesData {
    u8 pad0[0x3C];
    void *games;
    u8 pad40[0x38];
    GameInfoPendingData *cities;
} GameInfoGamesData;

typedef struct GameInfoLabelRef {
    char *label[3];
} GameInfoLabelRef;

typedef struct GameInfoNameItemData {
    u8 pad0[0x144];
    GameInfoWidget *nameItem;
    GameInfoWidget *mapItem;
    GameInfoWidget *typeItem;
    GameInfoWidget *cityItem;
    u8 pad154[0xC];
    u8 *playerCountLabel;
    GameInfoWidget *roster;
    u8 pad168[0x2A8 - 0x168];
    s32 worldId;
    u8 pad2AC[0xC];
    u8 *buddyCount;
    s32 buddyIds;
    s32 capacity;
    GameInfoAccountIdData *players;
    s32 level;
    s32 lastRefresh;
    s32 accounts[16];
    s32 skill;
    u8 pad314[4];
    u8 weapons[8];
    s32 mode;
    s32 minutes;
    s32 killLimit;
    s32 captures;
    u8 vehicles;
    u8 option18;
    u8 pad332[2];
    s32 style;
    s32 teams;
    u8 option26;
    u8 option27;
    u8 option25;
    u8 option28;
} GameInfoNameItemData;

__asm__(".extern D_L39_0024D760_006A4510, 16");
extern void *mp_lobby_context_006A4510;
extern char mp_game_info_unknown_map_text[];
extern char mp_game_info_empty_text[];
extern char mp_game_info_pair_row_format[];
extern char mp_game_info_single_row_format[];
extern char mp_game_info_player_count_format[];
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void mp_net_pump(void);
extern s32 mp_strlen(void *);
extern s32 mp_sprintf(char *, char *, ...);
extern s32 text_get(s32);
extern void *mp_game_get_info(void *, s32);
extern void *mp_game_get_players(void *, s32, s32 *);
extern void *mp_game_settings_create(void *);
extern void mp_game_settings_unpack(void *, void *);
extern s32 mp_game_settings_get(s32 *, s32);
void mp_game_settings_dispose(void *, s32);
struct GameInfoPendingData17;
struct GameInfoChannelsData;
extern s32 mp_cities_request(struct GameInfoPendingData17 *);
extern void mp_lobby_update(struct GameInfoChannelsData *);
extern void text_from_utf8_n(u8 *, u8 *, s32);
u8 *mp_game_info_city_name(void);

/* mp_game_info_refresh: (screen, force) Refresh the game and its players on demand or after
 * five seconds. Keep the same account selected. */
void mp_game_info_refresh(GameInfoNameItemData *screen, s32 force) {
    void *gameService;
    s32 total;
    s32 i;
    s32 row;
    s32 selectedAccount;
    s32 selectedRow;
    GameInfoWidget *roster;

    /* Poll at most once every five seconds unless the player tries to join. */
    if (!force) {
        s32 now = func_00130760(timer_ticks(), 0x24000);
        if (screen->lastRefresh + 5000 >= now) {
            return;
        }
    }
    total = 0;
    screen->lastRefresh = func_00130760(timer_ticks(), 0x24000);
    gameService = ((GameInfoGamesData *)mp_lobby_context_006A4510)->games;
    screen->buddyCount = mp_game_get_info(gameService, screen->worldId);
    if (screen->buddyCount != 0) {
      {
        char label[0x50];
        s32 settings[0x78];
        u8 *source;
        u8 *cityName;

        mp_game_settings_create(settings);
        mp_game_settings_unpack(settings, screen->buddyCount);
        if (mp_game_settings_get(settings, 12) == 0) {
            GameInfoPendingData *cities = ((GameInfoGamesData *)mp_lobby_context_006A4510)->cities;
            void *cityList = cities->available ? cities->list : 0;
            while (cityList == 0) {
                mp_cities_request((struct GameInfoPendingData17 *)cities);
                while (cities->pending) {
                    mp_net_pump();
                    if (mp_lobby_context_006A4510 != 0) {
                        mp_lobby_update((struct GameInfoChannelsData *)mp_lobby_context_006A4510);
                    }
                }
                cityList = cities->available ? cities->list : 0;
            }
        }
        screen->level = mp_game_settings_get(settings, 16) + 0x27;
        screen->buddyCount[0x146] = 0;
        {
            u8 name[0x20];
            s32 j;

            {
                source = screen->buddyCount + 0x134;
                text_from_utf8_n(name, source, mp_strlen(source));
                for (j = 0x11; name[j] == ' '; j--) {
                }
                name[j + 1] = 0;
                screen->nameItem->methods->setEditText(screen->nameItem, (char *)name);
            }
        }
        switch (screen->level) {
        case 0x28:
            mp_sprintf(label, (char *)text_get(0xBB1));
            break;
        case 0x29:
            mp_sprintf(label, (char *)text_get(0xBB2));
            break;
        case 0x2A:
            mp_sprintf(label, (char *)text_get(0xDA));
            break;
        case 0x2B:
            mp_sprintf(label, (char *)text_get(0xBB4));
            break;
        case 0x2C:
            mp_sprintf(label, (char *)text_get(0xD8));
            break;
        case 0x2D:
            mp_sprintf(label, (char *)text_get(0xD4));
            break;
        case 0x2E:
            mp_sprintf(label, (char *)text_get(0x18C4));
            break;
        case 0x2F:
            mp_sprintf(label, (char *)text_get(0x18C5));
            break;
        case 0x30:
            mp_sprintf(label, (char *)text_get(0x18C6));
            break;
        case 0x31:
            mp_sprintf(label, (char *)text_get(0x18C7));
            break;
        default:
            mp_sprintf(label, mp_game_info_unknown_map_text);
            break;
        }
        screen->mapItem->methods->setEditText(screen->mapItem, label);
        cityName = ((u8 *(*)(GameInfoNameItemData *, s32))mp_game_info_city_name)(screen, mp_game_settings_get(settings, 2));
        if (cityName != 0) {
            screen->cityItem->methods->setEditText(screen->cityItem, (char *)cityName);
        } else {
            screen->cityItem->methods->setEditText(screen->cityItem, mp_game_info_empty_text);
        }
        screen->vehicles = mp_game_settings_get(settings, 0x13) == 0;
        screen->option18 = mp_game_settings_get(settings, 0x12) == 0;
        screen->minutes = mp_game_settings_get(settings, 0xF) * 5;
        screen->killLimit = mp_game_settings_get(settings, 0x15) * 5;
        screen->captures = mp_game_settings_get(settings, 0x17);
        screen->style = mp_game_settings_get(settings, 0x18);
        screen->option25 = mp_game_settings_get(settings, 0x19) == 1;
        screen->option26 = mp_game_settings_get(settings, 0x1A) == 1;
        screen->option27 = mp_game_settings_get(settings, 0x1B) == 1;
        screen->option28 = mp_game_settings_get(settings, 0x1C) == 1;
        screen->teams = mp_game_settings_get(settings, 0x14);
        {
            char *options[3] = { (char *)text_get(0x1024), (char *)text_get(0x10E2), (char *)text_get(0x1026) };
            screen->mode = mp_game_settings_get(settings, 0x11);
            if (screen->teams != 0 && screen->mode == 2) {
                screen->typeItem->methods->setEditText(screen->typeItem, (char *)text_get(0x162A));
            } else {
                screen->typeItem->methods->setEditText(screen->typeItem, options[screen->mode]);
            }
        }
        screen->capacity = mp_game_settings_get(settings, 1);
        screen->skill = mp_game_settings_get(settings, 3);
        if (screen->skill > 8) {
            screen->skill -= 8;
        }
        screen->weapons[0] = mp_game_settings_get(settings, 4) == 0;
        screen->weapons[1] = mp_game_settings_get(settings, 5) == 0;
        screen->weapons[2] = mp_game_settings_get(settings, 6) == 0;
        screen->weapons[3] = mp_game_settings_get(settings, 7) == 0;
        screen->weapons[4] = mp_game_settings_get(settings, 8) == 0;
        screen->weapons[5] = mp_game_settings_get(settings, 9) == 0;
        screen->weapons[6] = mp_game_settings_get(settings, 10) == 0;
        screen->weapons[7] = mp_game_settings_get(settings, 11) == 0;
        mp_game_settings_dispose(settings, 2);
      }
    }
    screen->players = mp_game_get_players(gameService, screen->worldId, &screen->buddyIds);
    if (screen->players != 0) {
        char names[8][15];
        char *rows[8];
        char **items;
        GameInfoNameData player;

        if (screen->buddyIds > 8) {
            screen->buddyIds = 8;
        }
        items = rows;
        for (i = 7; i >= 0; i--) {
            items[i] = names[i];
        }
        roster = screen->roster;
        selectedAccount = -1;
        row = roster->methods->getSelection(roster);
        if (row != -1) {
            selectedAccount = screen->accounts[row];
        }
        total = screen->buddyIds;
        selectedRow = 0;
        for (i = 0; i < screen->buddyIds; i++) {
            player = screen->players[i].account;
            if (player.name != 0) {
                total++;
                mp_sprintf(names[i], mp_game_info_pair_row_format, i + 1, screen->players[i].name);
            } else {
                mp_sprintf(names[i], mp_game_info_single_row_format, i + 1, screen->players[i].name);
            }
            screen->accounts[i] = screen->players[i].accountId;
            if (screen->accounts[i] == selectedAccount) {
                selectedRow = i;
            }
        }
        screen->roster->methods->setChoices(screen->roster, screen->buddyIds, items);
        screen->roster->methods->setSelection(screen->roster, selectedRow);
    }
    mp_sprintf((char *)(screen->playerCountLabel + 0x14), mp_game_info_player_count_format, text_get(0x1005), total, screen->capacity);
}
/* localdecomp:end func_L39_006A4510 */

/* localdecomp:start func_L39_006A4CB8 */
/* best: 13 diff with --mode S --as ps2as (190 with the file's default: default mode puts the
 * float literals in $gp, retail builds them with lui/ori, so this file likely wants S+ps2as).
 * Left: (1) retail keeps arg0+0x110 in $s3 from the prologue and starts loop 2 at $s3+0x34
 * (tried plain indexing, a sub-struct at 0x110: no change); (2) `mp_game_info_rows3_width` (=0.37f,
 * lit.data) is loaded `lui $at; lwc1 ($at)` (a ps2as macro, unsplit) while ours splits via $v0;
 * (3) final 0x17 store uses $v0 not $v1. */
typedef struct GameInfoWidgetMethods9 {
    u8 pad0[0x1C];
    void (*setState)(void *, s32, s32);
    void (*changeState)(void);
    void (*setText)(void *, s32);
    void (*setPosition)(void *, f32, f32);
    void (*setScale)(void *, f32, f32);
    u8 pad30[0x38 - 0x30];
    void (*fn38)(void *, f32, f32);
    u8 pad3C[0x40 - 0x3C];
    void (*setFont)(void *, s32);
    u8 pad44[0x4C - 0x44];
    void (*setFlags)(void *, s32, s32);
    u8 pad50[0x90 - 0x50];
    void (*fn90)(void *, f32);
    u8 pad94[0xE4 - 0x94];
    void (*setListWidth)(void *, f32);
} GameInfoWidgetMethods9;
typedef struct GameInfoWidget10 {
    u8 pad0[0x60];
    GameInfoWidgetMethods9 *methods;
} GameInfoWidget10;
typedef struct GameInfoScreen {
    u8 pad0[0x110];
    GameInfoWidget10 *items[24];
    u8 pad170[0x314 - 0x170];
    s32 lastAction;
} GameInfoScreen;
extern const f32 mp_game_info_field_layout[];
extern f32 mp_game_info_rows3_y[] __attribute__((section(".sdata")));
extern s32 text_get(s32);
s32 mp_menu_select_item(void *, s32, s32);

/* mp_game_info_layout: (screen) Initialize the rows and icon positions and select the Join
 * action at index 23. */
void mp_game_info_layout(GameInfoScreen *screen) {
    s32 i;
    GameInfoWidgetMethods9 *methods;

    for (i = 0; i < 8; i++) {
        screen->items[5 + i]->methods->setState(screen->items[5 + i], 1, 0);
    }
    for (i = 0; i < 7; i++) {
        screen->items[13 + i]->methods->setFlags(screen->items[13 + i], 0x40, 1);
        screen->items[13 + i]->methods->setState(screen->items[13 + i], 1, 0);
        screen->items[13 + i]->methods->setFont(screen->items[13 + i], 1);
        screen->items[13 + i]->methods->setPosition(screen->items[13 + i], mp_game_info_field_layout[0], i * mp_game_info_field_layout[5] + mp_game_info_field_layout[1]);
        screen->items[13 + i]->methods->setScale(screen->items[13 + i], mp_game_info_field_layout[2], mp_game_info_field_layout[3]);
    }
    screen->items[19]->methods->setState(screen->items[19], 3, 0);
    screen->items[19]->methods->setPosition(screen->items[19], 0.2925f, mp_game_info_field_layout[5] * 10.0f + mp_game_info_field_layout[1]);
    screen->items[20]->methods->setFont(screen->items[20], 1);
    screen->items[20]->methods->setState(screen->items[20], 3, 0);
    screen->items[20]->methods->setFlags(screen->items[20], 0x40, 1);
    screen->items[20]->methods->setPosition(screen->items[20], 0.645f, 0.335f);
    screen->items[20]->methods->fn38(screen->items[20], 1.0f, 1.0f);
    screen->items[21]->methods->setFont(screen->items[21], 1);
    screen->items[21]->methods->setPosition(screen->items[21], 0.69f, 0.86f);
    screen->items[21]->methods->fn38(screen->items[21], 0.335f, 1.0f);
    screen->items[21]->methods->fn90(screen->items[21], 0.0505f);
    screen->items[21]->methods->setState(screen->items[21], 2, 0);
    screen->items[21]->methods->setFlags(screen->items[21], 0x200, 1);
    screen->items[21]->methods->setFlags(screen->items[21], 0x800, 1);
    screen->items[21]->methods->setListWidth(screen->items[21], mp_game_info_rows3_y[2]);
    screen->items[22]->methods->setPosition(screen->items[22], 0.5225f, 0.795f);
    screen->items[22]->methods->fn38(screen->items[22], 1.0f, 1.0f);
    screen->items[22]->methods->setFont(screen->items[22], 1);
    screen->items[22]->methods->setState(screen->items[22], 3, 0);
    screen->items[22]->methods->setFlags(screen->items[22], 0x40, 1);
    screen->items[23]->methods->setPosition(screen->items[23], 0.695f, 0.834f);
    screen->items[23]->methods->fn38(screen->items[23], 1.0f, 1.0f);
    screen->items[23]->methods->setState(screen->items[23], 3, 0);
    screen->items[23]->methods->setFlags(screen->items[23], 0x40, 1);
    screen->items[23]->methods->setFont(screen->items[23], 0);
    methods = screen->items[23]->methods;
    methods->setText(screen->items[23], text_get(0xF8C));

    mp_menu_select_item(screen, 0x17, 0);
    screen->lastAction = 0x17;
}
/* localdecomp:end func_L39_006A4CB8 */

/* localdecomp:start func_L39_006A50F8 */
typedef struct GameInfoWidget13 GameInfoWidget13;
typedef struct GameInfoWidgetMethods12 {
    u8 pad00[0x1C];
    void (*setState)(GameInfoWidget13 *, s32, s32);   /* 0x1C */
    u8 pad20[0x8];
    void (*setPosition)(GameInfoWidget13 *, f32, f32);     /* 0x28 */
    void (*setSize)(GameInfoWidget13 *, f32, f32);    /* 0x2C */
    u8 pad30[0x8];
    void (*setScale)(GameInfoWidget13 *, f32, f32);   /* 0x38 */
    u8 pad3C[0x4];
    void (*setFont)(GameInfoWidget13 *, s32);           /* 0x40 */
    u8 pad44[0xC];
    s32 (*setColor)(GameInfoWidget13 *, u32);        /* 0x50 */
    u8 pad54[0x3C];
    void (*set90)(GameInfoWidget13 *, f32);           /* 0x90 */
    u8 pad94[0x48];
    void (*setImage)(GameInfoWidget13 *, s32);           /* 0xDC */
} GameInfoWidgetMethods12;
struct GameInfoWidget13 {
    u8 pad[0x60];
    GameInfoWidgetMethods12 *methods;
};
typedef struct GameInfoScreen14 {
    u8 pad000[0x110];
    GameInfoWidget13 *items[24];          /* 0x110 */
    u8 pad170[0x2C8 - 0x170];
    s32 level;                        /* 0x2C8 */
    u8 pad2CC[0x310 - 0x2CC];
    s32 skill;                      /* 0x310 */
    u8 pad314[0x4];
    u8 weapons[8];                       /* 0x318 */
} GameInfoScreen14;
extern const f32 mp_game_info_field_layout[];

/* mp_game_info_update_focus: (screen) Adjust marker positions and highlight size as the player
 * moves among the roster and commands. */
void mp_game_info_update_focus(GameInfoScreen14 *screen) {
    s32 i;
    f32 x;
    f32 y;

    screen->items[0]->methods->setSize(screen->items[0], 0.815f, 0.15f);
    screen->items[0]->methods->setPosition(screen->items[0], 0.50025f, 0.2175f);
    if (screen->level != -1) {
        screen->items[0]->methods->setImage(screen->items[0], screen->level + 7);
    }
    x = 0.4625f;
    for (i = 0; i < 4; i++) {
        screen->items[1 + i]->methods->setPosition(screen->items[1 + i], x, mp_game_info_field_layout[5] * 4.0f + mp_game_info_field_layout[1]);
        x -= 0.032f;
        screen->items[1 + i]->methods->setSize(screen->items[1 + i], 0.0275f, 0.035f);
        if (i >= screen->skill) {
            screen->items[1 + i]->methods->setState(screen->items[1 + i], 0, 0);
        } else {
            screen->items[1 + i]->methods->setState(screen->items[1 + i], 1, 0);
        }
    }
    x = 0.16f;
    y = 0.653f;
    for (i = 0; i < 8; i++) {
        screen->items[5 + i]->methods->setPosition(screen->items[5 + i], x + (i % 4) * 0.09f, y + (i / 4) * 0.095f);
        screen->items[5 + i]->methods->setSize(screen->items[5 + i], 0.05f, 0.067f);
        screen->items[5 + i]->methods->setColor(screen->items[5 + i], screen->weapons[i] ? 0x706EC8FF : 0x80404040);
    }
    for (i = 0; i < 7; i++) {
        screen->items[13 + i]->methods->setPosition(screen->items[13 + i], mp_game_info_field_layout[0], i * mp_game_info_field_layout[5] + mp_game_info_field_layout[1]);
        screen->items[13 + i]->methods->setSize(screen->items[13 + i], mp_game_info_field_layout[2], mp_game_info_field_layout[3]);
    }
    screen->items[19]->methods->setPosition(screen->items[19], 0.2925f, mp_game_info_field_layout[5] * 10.0f + mp_game_info_field_layout[1]);
    screen->items[20]->methods->setPosition(screen->items[20], 0.645f, 0.335f);
    screen->items[20]->methods->setScale(screen->items[20], 1.0f, 1.0f);
    screen->items[21]->methods->setPosition(screen->items[21], 0.69f, 0.86f);
    screen->items[21]->methods->setScale(screen->items[21], 0.335f, 1.0f);
    screen->items[21]->methods->set90(screen->items[21], 0.0505f);
    screen->items[22]->methods->setPosition(screen->items[22], 0.5225f, 0.795f);
    screen->items[22]->methods->setScale(screen->items[22], 1.0f, 1.0f);
    screen->items[22]->methods->setFont(screen->items[22], 1);
    screen->items[23]->methods->setPosition(screen->items[23], 0.695f, 0.834f);
    screen->items[23]->methods->setScale(screen->items[23], 1.0f, 1.0f);
}
/* localdecomp:end func_L39_006A50F8 */

/* localdecomp:start func_L39_006A55B0 */
typedef struct GameInfoLocationIdData {
    char pad0[0x18];
    s32 locationId;
    u8 cityName[4];
} GameInfoLocationIdData;

typedef struct GameInfoRevisionData {
    s32 revision;
    s32 count;
    GameInfoLocationIdData **entries;
} GameInfoRevisionData;

typedef struct GameInfoPendingData17 {
    u8 pending;
    char pad1[0xC];
    u8 available;
    char padE[6];
    GameInfoRevisionData list;
} GameInfoPendingData17;

typedef struct GameInfoChannelsData {
    char pad0[0x4C];
    void *channels;
    char pad50[0x28];
    GameInfoPendingData17 *cities;
} GameInfoChannelsData;

extern GameInfoChannelsData *mp_lobby_context;
extern u8 mp_city_code_detail_format[];
extern u8 mp_city_code_format[];
extern u8 *mp_channel_get_info(void *);
extern s32 mp_sscanf(void *, void *, ...);
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern s32 mp_cities_request(GameInfoPendingData17 *);
extern void mp_net_pump(void);
extern void mp_lobby_update(GameInfoChannelsData *);

/* mp_game_info_city_name: Decode the current channel prefix and look up its city. Return the
 * matching name or null. */
u8 *mp_game_info_city_name(void)
{
    s32 cityCode;
    s32 detail;
    GameInfoPendingData17 *lobby;
    GameInfoRevisionData *list;
    u8 *channel;
    u8 *name;
    s32 locationId;
    s32 start;
    s32 i;
    u8 prefix;
    s32 *codeOut;
    s32 *detailOut;

    lobby = mp_lobby_context->cities;
    list = lobby->available ? &lobby->list : 0;
    channel = mp_channel_get_info(mp_lobby_context->channels);
    if (channel == 0) {
        return 0;
    }
    name = channel + 0x1C;
    codeOut = &cityCode;
    detailOut = &detail;
    if (name[0] == 'C') {
        prefix = name[1];
        if (prefix == 'Y' || prefix == 'R') {
            mp_sscanf(channel + 0x1E, mp_city_code_detail_format, codeOut, detailOut);
        } else if (prefix == 'C') {
            mp_sscanf(channel + 0x1E, mp_city_code_format, codeOut);
        }
    } else if (name[0] == 'H') {
        mp_sscanf(channel + 0x1E, mp_city_code_detail_format, codeOut, detailOut);
    }
    locationId = cityCode + 0x28;
    start = func_00130760(timer_ticks(), 0x24000);
    while (list == 0) {
        mp_cities_request(lobby);
        prefix = lobby->pending;
        if (prefix) {
            do {
                mp_net_pump();
                if ((s32)func_00130760(timer_ticks(), 0x24000) - start > 15000) {
                    return 0;
                }
                if (mp_lobby_context != 0) {
                    mp_lobby_update(mp_lobby_context);
                }
            } while (lobby->pending);
        }
        list = lobby->available ? &lobby->list : 0;
    }
    for (i = 0; i < list->count; i++) {
        if (list->entries[i]->locationId == locationId) {
            return list->entries[i]->cityName;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006A55B0 */

LINKER_REMNANT("asm/levels", func_L39_006A57A0);

/* localdecomp:start func_L39_006A57B0 */
typedef struct InviteItem {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} InviteItem;
typedef struct InviteLabel {
    InviteItem base;
    s32 textMode;
    s32 imageIndex;
} InviteLabel;
typedef struct InvitePage {
    InviteItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} InvitePage;
typedef struct InviteData {
    char pad[0x20];
} InviteData;
typedef struct InviteData23 {
    InviteData elems[64];
    InviteData *ptrs[64];
    u8 pad[0x10C];
} InviteData23;
typedef struct InvitePage24 {
    char pad0[0x60];
    u8 *methods;
    char pad64[0x240];
    u8 *storage;
    char pad2A8[0x114];
    InviteData23 buddyNames;
    InviteData23 memberNames;
} InvitePage24;

extern u8 mp_invite_methods[];
void *mp_menu_init(void *);
void mp_menu_build_items(void *, void *);
void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern s32 text_get(s32);

/* item_006A57B0: (item, text, x, y, width, height) Prepare the base item description and return
 * its address. */
static __inline__ void *item_006A57B0(void *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    ((InviteItem *)item)->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
    return item;
}

/* mp_invite_init: (screen) Screen 17 (Game invitation). Build the four player sources and Back.
 * Prepare the name buffers for the pickers. Return the initialized screen. */
void *mp_invite_init(InvitePage24 *screen) {
    InviteLabel buddies;
    InviteLabel clan;
    InviteLabel recent;
    InviteLabel search;
    InviteLabel back;
    InvitePage menu;
    InviteLabel *buddyItem, *clanItem, *recentItem, *searchItem, *backItem;
    InvitePage *page;
    s32 name;
    s32 i;

    mp_menu_init(screen);
    screen->methods = mp_invite_methods;
    screen->storage = (u8 *)screen + 0x1728;

    name = text_get(0xFC1);
    buddyItem = &buddies;
    item_006A57B0(buddyItem, name, 0.502f, 0.3878f, 0.435f, 0.05f);
    buddies.base.type = 1;
    name = text_get(0xFCD);
    clanItem = &clan;
    item_006A57B0(clanItem, name, 0.502f, 0.4464f, 0.435f, 0.05f);
    clan.base.type = 1;
    name = text_get(0x10ED);
    recentItem = &recent;
    item_006A57B0(recentItem, name, 0.502f, 0.505f, 0.435f, 0.05f);
    recent.base.type = 1;
    name = text_get(0xFD0);
    searchItem = &search;
    item_006A57B0(searchItem, name, 0.502f, 0.5636f, 0.435f, 0.05f);
    search.base.type = 1;
    name = text_get(0x1030);
    backItem = &back;
    item_006A57B0(backItem, name, 0.502f, 0.6222f, 0.435f, 0.05f);
    back.base.type = 1;

    page = &menu;
    item_006A57B0(page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    menu.itemCount = 0;
    menu.base.x = 0;
    menu.base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
    menu.itemCount = 5;
    menu.items[1] = clanItem;
    menu.items[2] = recentItem;
    menu.items[3] = searchItem;
    menu.items[4] = backItem;
    menu.items[0] = buddyItem;
    mp_menu_build_items(screen, page);

    for (i = 63; i >= 0; i--) {
        screen->memberNames.ptrs[i] = &screen->memberNames.elems[i];
    }
    for (i = 63; i >= 0; i--) {
        screen->buddyNames.ptrs[i] = &screen->buddyNames.elems[i];
    }
    return screen;
}
/* localdecomp:end func_L39_006A57B0 */

LINKER_REMNANT("asm/levels", func_L39_006A5A70);
