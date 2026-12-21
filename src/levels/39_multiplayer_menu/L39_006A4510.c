#include "common.h"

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
extern void *D_L39_0024D760_006A4510;
extern char D_L39_00248790[];
extern char D_L39_00248698[];
extern char D_L39_00248798[];
extern char D_L39_002487A8[];
extern char D_L39_002487B0[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_00195410(void);
extern s32 func_00120884(void *);
extern s32 func_00120048(char *, char *, ...);
extern s32 func_00381FF0(s32);
extern void *func_L39_006D4380(void *, s32);
extern void *func_L39_006D48C8(void *, s32, s32 *);
extern void *func_L39_006CC120(void *);
extern void func_L39_006CC4F8(void *, void *);
extern s32 func_L39_006CC350(s32 *, s32);
void func_L39_006CC158(void *, s32);
struct GameInfoPendingData17;
struct GameInfoChannelsData;
extern s32 func_L39_006D7018(struct GameInfoPendingData17 *);
extern void func_L39_006D8B88(struct GameInfoChannelsData *);
extern void func_L39_005958F8(u8 *, u8 *, s32);
u8 *func_L39_006A55B0(void);

/* mp_game_info_refresh: (screen, force) Refresh the game and its players on demand or after
 * five seconds. Keep the same account selected. */
void func_L39_006A4510(GameInfoNameItemData *screen, s32 force) {
    void *gameService;
    s32 total;
    s32 i;
    s32 row;
    s32 selectedAccount;
    s32 selectedRow;
    GameInfoWidget *roster;

    /* Poll at most once every five seconds unless the player tries to join. */
    if (!force) {
        s32 now = func_00130760(func_0012DCB0(), 0x24000);
        if (screen->lastRefresh + 5000 >= now) {
            return;
        }
    }
    total = 0;
    screen->lastRefresh = func_00130760(func_0012DCB0(), 0x24000);
    gameService = ((GameInfoGamesData *)D_L39_0024D760_006A4510)->games;
    screen->buddyCount = func_L39_006D4380(gameService, screen->worldId);
    if (screen->buddyCount != 0) {
      {
        char label[0x50];
        s32 settings[0x78];
        u8 *source;
        u8 *cityName;

        func_L39_006CC120(settings);
        func_L39_006CC4F8(settings, screen->buddyCount);
        if (func_L39_006CC350(settings, 12) == 0) {
            GameInfoPendingData *cities = ((GameInfoGamesData *)D_L39_0024D760_006A4510)->cities;
            void *cityList = cities->available ? cities->list : 0;
            while (cityList == 0) {
                func_L39_006D7018((struct GameInfoPendingData17 *)cities);
                while (cities->pending) {
                    func_00195410();
                    if (D_L39_0024D760_006A4510 != 0) {
                        func_L39_006D8B88((struct GameInfoChannelsData *)D_L39_0024D760_006A4510);
                    }
                }
                cityList = cities->available ? cities->list : 0;
            }
        }
        screen->level = func_L39_006CC350(settings, 16) + 0x27;
        screen->buddyCount[0x146] = 0;
        {
            u8 name[0x20];
            s32 j;

            {
                source = screen->buddyCount + 0x134;
                func_L39_005958F8(name, source, func_00120884(source));
                for (j = 0x11; name[j] == ' '; j--) {
                }
                name[j + 1] = 0;
                screen->nameItem->methods->setEditText(screen->nameItem, (char *)name);
            }
        }
        switch (screen->level) {
        case 0x28:
            func_00120048(label, (char *)func_00381FF0(0xBB1));
            break;
        case 0x29:
            func_00120048(label, (char *)func_00381FF0(0xBB2));
            break;
        case 0x2A:
            func_00120048(label, (char *)func_00381FF0(0xDA));
            break;
        case 0x2B:
            func_00120048(label, (char *)func_00381FF0(0xBB4));
            break;
        case 0x2C:
            func_00120048(label, (char *)func_00381FF0(0xD8));
            break;
        case 0x2D:
            func_00120048(label, (char *)func_00381FF0(0xD4));
            break;
        case 0x2E:
            func_00120048(label, (char *)func_00381FF0(0x18C4));
            break;
        case 0x2F:
            func_00120048(label, (char *)func_00381FF0(0x18C5));
            break;
        case 0x30:
            func_00120048(label, (char *)func_00381FF0(0x18C6));
            break;
        case 0x31:
            func_00120048(label, (char *)func_00381FF0(0x18C7));
            break;
        default:
            func_00120048(label, D_L39_00248790);
            break;
        }
        screen->mapItem->methods->setEditText(screen->mapItem, label);
        cityName = ((u8 *(*)(GameInfoNameItemData *, s32))func_L39_006A55B0)(screen, func_L39_006CC350(settings, 2));
        if (cityName != 0) {
            screen->cityItem->methods->setEditText(screen->cityItem, (char *)cityName);
        } else {
            screen->cityItem->methods->setEditText(screen->cityItem, D_L39_00248698);
        }
        screen->vehicles = func_L39_006CC350(settings, 0x13) == 0;
        screen->option18 = func_L39_006CC350(settings, 0x12) == 0;
        screen->minutes = func_L39_006CC350(settings, 0xF) * 5;
        screen->killLimit = func_L39_006CC350(settings, 0x15) * 5;
        screen->captures = func_L39_006CC350(settings, 0x17);
        screen->style = func_L39_006CC350(settings, 0x18);
        screen->option25 = func_L39_006CC350(settings, 0x19) == 1;
        screen->option26 = func_L39_006CC350(settings, 0x1A) == 1;
        screen->option27 = func_L39_006CC350(settings, 0x1B) == 1;
        screen->option28 = func_L39_006CC350(settings, 0x1C) == 1;
        screen->teams = func_L39_006CC350(settings, 0x14);
        {
            char *options[3] = { (char *)func_00381FF0(0x1024), (char *)func_00381FF0(0x10E2), (char *)func_00381FF0(0x1026) };
            screen->mode = func_L39_006CC350(settings, 0x11);
            if (screen->teams != 0 && screen->mode == 2) {
                screen->typeItem->methods->setEditText(screen->typeItem, (char *)func_00381FF0(0x162A));
            } else {
                screen->typeItem->methods->setEditText(screen->typeItem, options[screen->mode]);
            }
        }
        screen->capacity = func_L39_006CC350(settings, 1);
        screen->skill = func_L39_006CC350(settings, 3);
        if (screen->skill > 8) {
            screen->skill -= 8;
        }
        screen->weapons[0] = func_L39_006CC350(settings, 4) == 0;
        screen->weapons[1] = func_L39_006CC350(settings, 5) == 0;
        screen->weapons[2] = func_L39_006CC350(settings, 6) == 0;
        screen->weapons[3] = func_L39_006CC350(settings, 7) == 0;
        screen->weapons[4] = func_L39_006CC350(settings, 8) == 0;
        screen->weapons[5] = func_L39_006CC350(settings, 9) == 0;
        screen->weapons[6] = func_L39_006CC350(settings, 10) == 0;
        screen->weapons[7] = func_L39_006CC350(settings, 11) == 0;
        func_L39_006CC158(settings, 2);
      }
    }
    screen->players = func_L39_006D48C8(gameService, screen->worldId, &screen->buddyIds);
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
                func_00120048(names[i], D_L39_00248798, i + 1, screen->players[i].name);
            } else {
                func_00120048(names[i], D_L39_002487A8, i + 1, screen->players[i].name);
            }
            screen->accounts[i] = screen->players[i].accountId;
            if (screen->accounts[i] == selectedAccount) {
                selectedRow = i;
            }
        }
        screen->roster->methods->setChoices(screen->roster, screen->buddyIds, items);
        screen->roster->methods->setSelection(screen->roster, selectedRow);
    }
    func_00120048((char *)(screen->playerCountLabel + 0x14), D_L39_002487B0, func_00381FF0(0x1005), total, screen->capacity);
}
/* localdecomp:end func_L39_006A4510 */

/* localdecomp:start func_L39_006A4CB8 */
/* best: 13 diff with --mode S --as ps2as (190 with the file's default: default mode puts the
 * float literals in $gp, retail builds them with lui/ori, so this file likely wants S+ps2as).
 * Left: (1) retail keeps arg0+0x110 in $s3 from the prologue and starts loop 2 at $s3+0x34
 * (tried plain indexing, a sub-struct at 0x110: no change); (2) D_L39_00248730 (=0.37f,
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
extern const f32 D_L39_004B0430[];
extern f32 D_L39_00248728[] __attribute__((section(".sdata")));
extern s32 func_00381FF0(s32);
s32 func_L39_0068B2F8(void *, s32, s32);

/* mp_game_info_layout: (screen) Initialize the rows and icon positions and select the Join
 * action at index 23. */
void func_L39_006A4CB8(GameInfoScreen *screen) {
    s32 i;
    GameInfoWidgetMethods9 *methods;

    for (i = 0; i < 8; i++) {
        screen->items[5 + i]->methods->setState(screen->items[5 + i], 1, 0);
    }
    for (i = 0; i < 7; i++) {
        screen->items[13 + i]->methods->setFlags(screen->items[13 + i], 0x40, 1);
        screen->items[13 + i]->methods->setState(screen->items[13 + i], 1, 0);
        screen->items[13 + i]->methods->setFont(screen->items[13 + i], 1);
        screen->items[13 + i]->methods->setPosition(screen->items[13 + i], D_L39_004B0430[0], i * D_L39_004B0430[5] + D_L39_004B0430[1]);
        screen->items[13 + i]->methods->setScale(screen->items[13 + i], D_L39_004B0430[2], D_L39_004B0430[3]);
    }
    screen->items[19]->methods->setState(screen->items[19], 3, 0);
    screen->items[19]->methods->setPosition(screen->items[19], 0.2925f, D_L39_004B0430[5] * 10.0f + D_L39_004B0430[1]);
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
    screen->items[21]->methods->setListWidth(screen->items[21], D_L39_00248728[2]);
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
    methods->setText(screen->items[23], func_00381FF0(0xF8C));

    func_L39_0068B2F8(screen, 0x17, 0);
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
extern const f32 D_L39_004B0430[];

/* mp_game_info_update_focus: (screen) Adjust marker positions and highlight size as the player
 * moves among the roster and commands. */
void func_L39_006A50F8(GameInfoScreen14 *screen) {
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
        screen->items[1 + i]->methods->setPosition(screen->items[1 + i], x, D_L39_004B0430[5] * 4.0f + D_L39_004B0430[1]);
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
        screen->items[13 + i]->methods->setPosition(screen->items[13 + i], D_L39_004B0430[0], i * D_L39_004B0430[5] + D_L39_004B0430[1]);
        screen->items[13 + i]->methods->setSize(screen->items[13 + i], D_L39_004B0430[2], D_L39_004B0430[3]);
    }
    screen->items[19]->methods->setPosition(screen->items[19], 0.2925f, D_L39_004B0430[5] * 10.0f + D_L39_004B0430[1]);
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

extern GameInfoChannelsData *D_L39_0024D760;
extern u8 D_L39_00248640[];
extern u8 D_L39_00248648[];
extern u8 *func_L39_006DB750(void *);
extern s32 func_001200E0(void *, void *, ...);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_L39_006D7018(GameInfoPendingData17 *);
extern void func_00195410(void);
extern void func_L39_006D8B88(GameInfoChannelsData *);

/* mp_game_info_city_name: Decode the current channel prefix and look up its city. Return the
 * matching name or null. */
u8 *func_L39_006A55B0(void)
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

    lobby = D_L39_0024D760->cities;
    list = lobby->available ? &lobby->list : 0;
    channel = func_L39_006DB750(D_L39_0024D760->channels);
    if (channel == 0) {
        return 0;
    }
    name = channel + 0x1C;
    codeOut = &cityCode;
    detailOut = &detail;
    if (name[0] == 'C') {
        prefix = name[1];
        if (prefix == 'Y' || prefix == 'R') {
            func_001200E0(channel + 0x1E, D_L39_00248640, codeOut, detailOut);
        } else if (prefix == 'C') {
            func_001200E0(channel + 0x1E, D_L39_00248648, codeOut);
        }
    } else if (name[0] == 'H') {
        func_001200E0(channel + 0x1E, D_L39_00248640, codeOut, detailOut);
    }
    locationId = cityCode + 0x28;
    start = func_00130760(func_0012DCB0(), 0x24000);
    while (list == 0) {
        func_L39_006D7018(lobby);
        prefix = lobby->pending;
        if (prefix) {
            do {
                func_00195410();
                if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start > 15000) {
                    return 0;
                }
                if (D_L39_0024D760 != 0) {
                    func_L39_006D8B88(D_L39_0024D760);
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

extern u8 D_L39_0047D978[];
void *func_L39_00688388(void *);
void func_L39_00689670(void *, void *);
void func_L39_0068CD28(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern s32 func_00381FF0(s32);

/* item_006A57B0: (item, text, x, y, width, height) Prepare the base item description and return
 * its address. */
static __inline__ void *item_006A57B0(void *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    ((InviteItem *)item)->type = 0;
    func_L39_0068CD28((u8 *)item, text, x, y, width, height);
    return item;
}

/* mp_invite_init: (screen) Screen 17 (Game invitation). Build the four player sources and Back.
 * Prepare the name buffers for the pickers. Return the initialized screen. */
void *func_L39_006A57B0(InvitePage24 *screen) {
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

    func_L39_00688388(screen);
    screen->methods = D_L39_0047D978;
    screen->storage = (u8 *)screen + 0x1728;

    name = func_00381FF0(0xFC1);
    buddyItem = &buddies;
    item_006A57B0(buddyItem, name, 0.502f, 0.3878f, 0.435f, 0.05f);
    buddies.base.type = 1;
    name = func_00381FF0(0xFCD);
    clanItem = &clan;
    item_006A57B0(clanItem, name, 0.502f, 0.4464f, 0.435f, 0.05f);
    clan.base.type = 1;
    name = func_00381FF0(0x10ED);
    recentItem = &recent;
    item_006A57B0(recentItem, name, 0.502f, 0.505f, 0.435f, 0.05f);
    recent.base.type = 1;
    name = func_00381FF0(0xFD0);
    searchItem = &search;
    item_006A57B0(searchItem, name, 0.502f, 0.5636f, 0.435f, 0.05f);
    search.base.type = 1;
    name = func_00381FF0(0x1030);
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
    func_L39_00689670(screen, page);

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
