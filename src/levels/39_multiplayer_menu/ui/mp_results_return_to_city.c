#include "common.h"

/* localdecomp:start func_L39_006A7928 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00247914, 16");
extern s32 **D_L39_0024D760;
extern s32 *D_L39_00247914;
extern s32 D_001A5CD0[];
extern s32 *D_001DC204_sda;
extern void func_00199050(void);
extern void func_L39_006D40B0(s32);
extern void func_L39_006DA680(s32, s32, s32);
extern void func_L39_006BD408(s32, s32);

/* mp_results_return_to_city: Leave the game and rejoin the saved channel before opening the
 * city lobby. */
void func_L39_006A7928(void)
{
    s32 city;

    func_00199050();
    if (D_001A5CD0[0x174 / 4] != 0) {
        D_001DC204_sda[0x284 / 4] = 0x15;
    } else {
        func_L39_006D40B0(((s32 *)D_L39_0024D760)[0x3C / 4]);
        city = D_L39_00247914[0xE0 / 4];
        func_L39_006DA680(((s32 *)D_L39_0024D760)[0x4C / 4], D_001A5CD0[0x78 / 4], 0);
        func_L39_006BD408(city, D_001A5CD0[0x78 / 4]);
        D_L39_00247914[0x284 / 4] = 0x1F;
    }
}
/* localdecomp:end func_L39_006A7928 */

/* localdecomp:start func_L39_006A79C0 */
typedef struct ResultsWidget ResultsWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(ResultsWidget *, s32, s32);
    u8 pad20[0x8];
    void (*setPosition)(ResultsWidget *, f32, f32);
    void (*setScale)(ResultsWidget *, f32, f32);
    u8 pad30[0x10];
    void (*setFont)(ResultsWidget *, s32);
    void (*setTextOffset)(ResultsWidget *, s32, f32, f32);
    void (*setAlignment)(ResultsWidget *, s32, s32);
    void (*setFlags)(ResultsWidget *, s32, s32);
    u8 pad50[0xC];
    void (*setWidth)(ResultsWidget *, f32);
} ResultsWidgetMethods;
struct ResultsWidget {
    u8 pad0[0x60];
    ResultsWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    ResultsWidget *items[0x42];
} ResultsScreen;
typedef struct {
    f32 x, y, width, height;
    u32 color;
} ResultsPanel;
typedef struct {
    s32 count;
    f32 x, y, height, width;
    u32 color;
} ResultsBars;
extern u8 D_001A5810[];
extern ResultsPanel D_L39_004B0478, D_L39_004B04A8, D_L39_004B0508, D_L39_004B0550, D_L39_004B0580;
extern ResultsBars D_L39_004B04C0, D_L39_004B0598, D_L39_004B05B0;
extern f32 D_L39_004B0490[], D_L39_004B04D8[], D_L39_004B04F0[], D_L39_004B0520[], D_L39_004B0568[];
typedef struct {
    f32 x, y;
    f32 xs[5];
    f32 ys[5];
    f32 dy;
} ResultsLayout;
extern ResultsLayout D_L39_004B05C8, D_L39_004B0600;
extern const ResultsLayout D_L39_004B0638;
extern f32 D_L39_004B0670[];
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, u32);
extern void func_L39_0068A4A8(void *, s32, s32, f32, f32, f32, f32, u32);

/* mp_results_layout: (page) Position headings, team bars and the five cells in each results
 * row. */
void func_L39_006A79C0(void *page)
{
    ResultsScreen *screen = page;
    s32 i, j, column;
    f32 y;

    func_L39_0068A6D0(screen, 0, D_L39_004B0478.x, D_L39_004B0478.y, D_L39_004B0478.width, D_L39_004B0478.height, D_L39_004B0478.color);
    screen->items[0]->methods->setPosition(screen->items[0], D_L39_004B0490[0], D_L39_004B0490[1]);
    screen->items[0]->methods->setScale(screen->items[0], D_L39_004B0490[2], D_L39_004B0490[3]);
    screen->items[0]->methods->setFlags(screen->items[0], 0x40, 1);
    screen->items[0]->methods->setAlignment(screen->items[0], 3, 3);
    screen->items[0]->methods->setState(screen->items[0], 1, 0);
    func_L39_0068A6D0(screen, 1, D_L39_004B04A8.x, D_L39_004B04A8.y, D_L39_004B04A8.width, D_L39_004B04A8.height, D_L39_004B04A8.color);
    func_L39_0068A4A8(screen, 0, D_L39_004B04C0.count, D_L39_004B04C0.x, D_L39_004B04C0.y, D_L39_004B04C0.height, D_L39_004B04C0.width, D_L39_004B04C0.color);
    screen->items[1]->methods->setPosition(screen->items[1], D_L39_004B04D8[0], D_L39_004B04D8[1]);
    screen->items[1]->methods->setScale(screen->items[1], D_L39_004B04D8[2], D_L39_004B04D8[3]);
    screen->items[1]->methods->setFont(screen->items[1], 1);
    screen->items[1]->methods->setFlags(screen->items[1], 0x40, 1);
    screen->items[1]->methods->setAlignment(screen->items[1], 3, 3);
    screen->items[1]->methods->setState(screen->items[1], 1, 0);
    screen->items[1]->methods->setTextOffset(screen->items[1], 1, D_L39_004B04D8[2], 0.0f);
    screen->items[2]->methods->setPosition(screen->items[2], D_L39_004B04F0[0], D_L39_004B04F0[1]);
    screen->items[2]->methods->setScale(screen->items[2], D_L39_004B04F0[2], D_L39_004B04F0[3]);
    screen->items[2]->methods->setFont(screen->items[2], 1);
    screen->items[2]->methods->setFlags(screen->items[2], 0x40, 1);
    screen->items[2]->methods->setAlignment(screen->items[2], 3, 3);
    screen->items[2]->methods->setState(screen->items[2], 1, 0);
    func_L39_0068A6D0(screen, 2, D_L39_004B0508.x, D_L39_004B0508.y, D_L39_004B0508.width, D_L39_004B0508.height, D_L39_004B0508.color);
    screen->items[3]->methods->setPosition(screen->items[3], D_L39_004B0520[0], D_L39_004B0520[1]);
    screen->items[3]->methods->setScale(screen->items[3], D_L39_004B0520[2], D_L39_004B0520[3]);
    screen->items[3]->methods->setFlags(screen->items[3], 0x40, 1);
    func_L39_0068A6D0(screen, 3, D_L39_004B0550.x, D_L39_004B0550.y, D_L39_004B0550.width, D_L39_004B0550.height, D_L39_004B0550.color);
    screen->items[4]->methods->setPosition(screen->items[4], D_L39_004B0568[0], D_L39_004B0568[1]);
    screen->items[4]->methods->setScale(screen->items[4], D_L39_004B0568[2], D_L39_004B0568[3]);
    screen->items[4]->methods->setState(screen->items[4], 1, 0);
    func_L39_0068A6D0(screen, 4, D_L39_004B0580.x, D_L39_004B0580.y, D_L39_004B0580.width, D_L39_004B0580.height, D_L39_004B0580.color);
    func_L39_0068A4A8(screen, 1, D_L39_004B0598.count, D_L39_004B0598.x, D_L39_004B0598.y, D_L39_004B0598.height, D_L39_004B0598.width, D_L39_004B0598.color);
    func_L39_0068A4A8(screen, 2, D_L39_004B05B0.count, D_L39_004B05B0.x, D_L39_004B05B0.y, D_L39_004B05B0.height, D_L39_004B05B0.width, D_L39_004B05B0.color);

    for (i = 0; i < 5; i++) {
        /* Language 3 has separate coordinates for the two header lines. */
        if (D_001A5810[0xB7] == 3) {
            {
                ResultsWidget *item = screen->items[0x15 + i];
                f32 x = D_L39_004B0600.xs[i];
                f32 y = D_L39_004B0600.x;
                item->methods->setPosition(item, x, y);
            }
            {
                ResultsWidget *item = screen->items[0x15 + i];
                f32 x = D_L39_004B0600.ys[i];
                f32 y = D_L39_004B0600.y;
                item->methods->setScale(item, x, y);
            }
        } else {
            {
                ResultsWidget *item = screen->items[0x15 + i];
                f32 x = D_L39_004B05C8.xs[i];
                f32 y = D_L39_004B05C8.x;
                item->methods->setPosition(item, x, y);
            }
            {
                ResultsWidget *item = screen->items[0x15 + i];
                f32 x = D_L39_004B05C8.ys[i];
                f32 y = D_L39_004B05C8.y;
                item->methods->setScale(item, x, y);
            }
        }
        screen->items[0x15 + i]->methods->setFont(screen->items[0x15 + i], 1);
        screen->items[0x15 + i]->methods->setFlags(screen->items[0x15 + i], 0x40, 1);
        screen->items[0x15 + i]->methods->setAlignment(screen->items[0x15 + i], 1, 3);
        screen->items[0x15 + i]->methods->setState(screen->items[0x15 + i], 1, 0);
    }

    y = D_L39_004B0670[1];
    for (i = 0; i < 8; i++) {
        screen->items[5 + i]->methods->setPosition(screen->items[5 + i], D_L39_004B0670[0], y);
        screen->items[5 + i]->methods->setScale(screen->items[5 + i], D_L39_004B0670[2], D_L39_004B0670[3]);
        screen->items[5 + i]->methods->setState(screen->items[5 + i], 0, 0);
        screen->items[13 + i]->methods->setPosition(screen->items[13 + i], D_L39_004B0670[0], y);
        screen->items[13 + i]->methods->setScale(screen->items[13 + i], D_L39_004B0670[2] * 0.7f, D_L39_004B0670[3] * 0.7f);
        screen->items[13 + i]->methods->setState(screen->items[13 + i], 0, 0);
        y += D_L39_004B0670[5];
    }

    for (j = 0; j < 8; j++) {
        for (i = 0; i < 5; i++) {
            if (i == 0) {
                screen->items[0x1A + j * 5]->methods->setWidth(screen->items[0x1A + j * 5], 0.2f);
                screen->items[0x1A + j * 5]->methods->setTextOffset(screen->items[0x1A + j * 5], 1, 0.2f, 0.0f);
            }
            screen->items[0x1A + j * 5 + i]->methods->setPosition(screen->items[0x1A + j * 5 + i], D_L39_004B0638.xs[i], D_L39_004B0638.x + D_L39_004B0638.dy * (f32)j);
            screen->items[0x1A + j * 5 + i]->methods->setScale(screen->items[0x1A + j * 5 + i], D_L39_004B0638.ys[i], D_L39_004B0638.y);
            screen->items[0x1A + j * 5 + i]->methods->setFont(screen->items[0x1A + j * 5 + i], 1);
            screen->items[0x1A + j * 5 + i]->methods->setFlags(screen->items[0x1A + j * 5 + i], 0x40, 1);
            screen->items[0x1A + j * 5 + i]->methods->setAlignment(screen->items[0x1A + j * 5 + i], 1, 3);
            screen->items[0x1A + j * 5 + i]->methods->setState(screen->items[0x1A + j * 5 + i], 1, 0);
        }
    }
}
/* localdecomp:end func_L39_006A79C0 */

/* localdecomp:start func_L39_006A8138 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct ResultsWidget8 ResultsWidget8;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(ResultsWidget8 *, s32, s32);
    u8 pad20[0x4];
    void (*setText)(ResultsWidget8 *, s32);
} ResultsWidgetMethods7;
struct ResultsWidget8 {
    u8 pad0[0x60];
    ResultsWidgetMethods7 *methods;
};
typedef struct {
    u8 pad0[0x11C];
    ResultsWidget8 *rematchButton;
    u8 pad120[0x470 - 0x120];
    s32 inviter;
    u8 canOfferRematch;
    u8 pad475[3];
    s32 rematchWorld;
} ResultsRematchButtonData;
extern s32 D_001A5CD0[];
extern s32 **D_L39_0024D760;
extern f32 D_L39_004B0538[];
extern u8 D_L39_002488C0[];
extern void func_L39_00689D28(void *, void *);
extern void *func_00381FF0(s32);
extern void func_L39_0068B2F8(void *, s32, s32);
extern void func_L39_00689F00(void *, s32, f32, f32, s32, s32, f32, f32, f32, f32);

/* mp_results_rematch_prompt: (page) Update the footer and highlight according to host status
 * and pending rematch offers. */
void func_L39_006A8138(void *page)
{
    ResultsRematchButtonData *screen = page;
    ResultsWidgetMethods7 *methods;
    s32 accountId;

    if (D_001A5CD0[0x174 / 4] == 0 &&
        (D_001A5CD0[0x170 / 4] != 0 || ((u8 *)D_001A5CD0)[0x168] != 0)) {
        screen->canOfferRematch = 1;
    } else {
        screen->canOfferRematch = 0;
        func_L39_00689D28(screen, D_L39_002488C0);
    }
    if (D_001A5CD0[0x174 / 4] != 0) {
        return;
    }
    accountId = *D_L39_0024D760[0x30 / 4];
    if (((u8 *)D_001A5CD0)[0x168] != 0 && screen->rematchWorld < 0) {
        methods = screen->rematchButton->methods;
        methods->setText(screen->rematchButton, (s32)func_00381FF0(0x1297));
        if (screen->inviter == -1 || accountId == screen->inviter) {
            screen->rematchButton->methods->setState(screen->rematchButton, 3, 0);
            func_L39_0068B2F8(screen, 3, 0);
            func_L39_00689F00(screen, 0, D_L39_004B0538[0], D_L39_004B0538[1], 3, 3, D_L39_004B0538[2], D_L39_004B0538[3], 0.026f, 0.25f);
            func_L39_00689D28(screen, func_00381FF0(0x124));
        } else {
            screen->rematchButton->methods->setState(screen->rematchButton, 2, 0);
        }
    } else {
        methods = screen->rematchButton->methods;
        methods->setText(screen->rematchButton, (s32)func_00381FF0(0xF8C));
        if (screen->rematchWorld != -1) {
            screen->rematchButton->methods->setState(screen->rematchButton, 3, 0);
            func_L39_0068B2F8(screen, 3, 0);
            func_L39_00689F00(screen, 0, D_L39_004B0538[0], D_L39_004B0538[1], 3, 3, D_L39_004B0538[2], D_L39_004B0538[3], 0.026f, 0.25f);
        } else {
            screen->rematchButton->methods->setState(screen->rematchButton, 2, 0);
            func_L39_00689F00(screen, 0, 2.0f, 2.0f, 3, 3, D_L39_004B0538[2], D_L39_004B0538[3], 0.026f, 0.25f);
            func_L39_00689D28(screen, D_L39_002488C0);
        }
    }
}
/* localdecomp:end func_L39_006A8138 */

/* localdecomp:start func_L39_006A83B8 */
__asm__(".extern D_L39_00241640_006A83B8, 16");
typedef struct ResultsWidget11 ResultsWidget11;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(ResultsWidget11 *, s32, s32);
    u8 pad20[0x4];
    void (*setText)(ResultsWidget11 *, char *);
    u8 pad28[0x10];
    void (*setScale)(ResultsWidget11 *, f32, f32);
    u8 pad3C[0x14];
    void (*setColor)(ResultsWidget11 *, u32);
    u8 pad54[0x64];
    void (*setEditText)(ResultsWidget11 *, char *);
    u8 padBC[0x20];
    s32 (*setImage)(ResultsWidget11 *, s32);
} ResultsWidgetMethods10;
struct ResultsWidget11 {
    u8 pad0[0x60];
    ResultsWidgetMethods10 *methods;
};
typedef struct {
    u8 pad0[0x24];
    s32 clanId;
} ResultsClanIdData;
typedef struct {
    u8 pad0[0x110];
    ResultsWidget11 *items[0x42];
    u8 pad218[0x2A8 - 0x218];
    char names[8][0x10];
    u8 pad328[0x450 - 0x328];
    s32 order[8];
    u8 pad470[0x484 - 0x470];
    s32 mode;
    s32 displayState;
} ResultsScreen13;
typedef struct {
    s16 kills;
    s16 deaths;
} ResultsCombat;
typedef struct {
    u8 pad0[0x120];
    s32 teams[8];
    ResultsCombat stats[8];
    u8 modeStat[8];
    u8 pad168[8];
    u8 captures[8];
    u8 returns[8];
    f32 contributions[8];
    f32 teamTotals[2];
    s32 winningTeam;
    u8 pad1AC[0xC];
    s16 suicides[8];
    u8 pad1C8[0x808 - 0x1C8];
    s32 ruleSet;
    s32 mode;
    u8 pad810[4];
    s32 elapsedMs;
    s32 resultType;
    u8 pad81C[0x828 - 0x81C];
    s32 teamFlag;
} ResultsTeamsData;
extern ResultsTeamsData D_001FD7E8;
extern u8 D_001A58C7[];
__asm__(".extern D_L39_00240400, 16");
extern s32 D_L39_00240400;
typedef struct {
    u8 pad0[0xE0];
    s16 clientIds[8];
    u8 padF0[0x150 - 0xF0];
    s32 accountIds[8];
} ResultsClientIdsData;
extern ResultsClientIdsData *D_L39_00241640;
extern ResultsClientIdsData *D_L39_00241640_006A83B8;
extern s32 **D_L39_0024D760_006A83B8;
__asm__(".extern D_L39_002488C0_006A83B8, 4");
extern char D_L39_002488C0_006A83B8[] __attribute__((section(".sdata")));
extern char D_L39_002488D8[];
extern char D_L39_002488E0[];
extern char D_L39_002488F0[];
extern char D_L39_002488F8[];
extern char D_L39_00248900[];
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_006A7178(void *);
extern void func_L39_005C1A60(s32, s32, s32);
extern s32 func_L39_006CEA18(void *, s32);
extern void *func_001206F4(void *, void *);
extern s32 func_00120048(char *, char *, ...);
extern s32 func_00120884(char *);
extern s32 func_L39_006A8E38(s32, s32);
extern s32 func_L39_0066C7D8(s32);
extern u32 func_L39_0066C788(s32);
extern u8 *func_L39_006D31B8(void *, s32, s32);
extern s32 func_001321C8(f32);

/* mp_results_populate: (page) Sort the players and display the winner, elapsed time, team
 * colors and mode-specific scores. */
void func_L39_006A83B8(void *page)
{
    ResultsScreen13 *screen = page;
    u8 label[0x20];
    char summary[0x40];
    s32 i;
    s32 slot;
    s32 player;
    s32 localSlot;
    s32 ruleSet;
    s32 j;
    s32 elapsedMs, mins, secs;
    s32 mapId;
    char *title;
    f32 total;
    f32 unit;
    f32 percent;

    func_L39_00689BD8(screen, (s32)func_00381FF0(0x11F5));
    func_L39_00689DB8(screen, (s32)func_00381FF0(0xCD5));
    func_L39_006A7178(screen);
    screen->displayState = 0;
    screen->mode = D_001FD7E8.mode;
    ruleSet = D_001FD7E8.ruleSet;
    localSlot = -1;
    for (slot = 0; slot < 8; slot++) {
        if (D_L39_00241640->clientIds[slot] == D_001A5CD0[2]) {
            localSlot = slot;
            break;
        }
    }
    if (D_001FD7E8.winningTeam == -1) {
        func_L39_005C1A60(0, 0, 0x400);
    } else if (localSlot >= 0 && D_001FD7E8.teams[localSlot] == D_001FD7E8.winningTeam) {
        func_L39_005C1A60(2, 2, 0x400);
    } else {
        func_L39_005C1A60(3, 3, 0x400);
    }

    if (D_001A5CD0[0x174 / 4] == 0) {
        func_L39_006CEA18((void *)D_L39_0024D760[0x38 / 4], 0);
        func_001206F4(label, (u8 *)D_001A5CD0 + 0xBE);
        j = 0x11;
        while (label[j] == ' ') {
            j--;
        }
        label[j + 1] = 0;
        screen->items[0]->methods->setEditText(screen->items[0], label);
    }

    if (D_001FD7E8.winningTeam == -1) {
        func_001206F4(summary, func_00381FF0(0xF3A));
    } else {
        if (screen->mode == 2 && D_001FD7E8.teamFlag == 0) {
            func_001206F4(label, screen->names[D_001FD7E8.winningTeam]);
        } else if (ruleSet == 2) {
            ResultsClanIdData *account = 0;
            for (player = 0; player < 8; player++) {
                if (D_001FD7E8.teams[player] == D_001FD7E8.winningTeam) {
                    account = (ResultsClanIdData *)func_L39_006A8E38((s32)screen, player);
                    break;
                }
            }
            if (account == 0 || account->clanId < 0) {
                title = (char *)func_L39_0066C7D8(D_001FD7E8.winningTeam);
            } else {
                u8 *clan = func_L39_006D31B8((void *)D_L39_0024D760_006A83B8[0x38 / 4],
                                          D_L39_00241640_006A83B8->accountIds[player], account->clanId);
                if (clan != 0) {
                    func_001206F4(label, clan + 0x20);
                    goto done;
                }
                title = (char *)func_L39_0066C7D8(D_001FD7E8.winningTeam);
            }
            func_001206F4(label, title);
          done:;
        } else {
            func_001206F4(label, (char *)func_L39_0066C7D8(D_001FD7E8.winningTeam));
        }
        func_00120048(summary, D_L39_002488D8, label, func_00381FF0(0x1334));
    }
    screen->items[1]->methods->setText(screen->items[1], summary);

    elapsedMs = D_001FD7E8.elapsedMs;
    mins = elapsedMs / 60000;
    secs = elapsedMs % 60000 / 1000;
    func_00120048(summary, D_L39_002488E0, func_00381FF0(0x1100), mins, secs < 10 ? D_L39_002488F0 : (char *)D_L39_002488C0, secs);
    total = 0.0f;
    screen->items[2]->methods->setEditText(screen->items[2], summary);

    mapId = D_L39_00240400;
    if (mapId >= 0x32) {
        mapId -= 10;
    }
    if (mapId >= 0x32) {
        mapId = 0x31;
    }
    if (mapId < 0x28) {
        mapId = 0x28;
    }
    screen->items[4]->methods->setImage(screen->items[4], mapId + 7);

    if (screen->mode == 0) {
        for (j = 0; j < 8; j++) {
            if (D_001FD7E8.teams[j] == D_001FD7E8.winningTeam) {
                total += D_001FD7E8.contributions[j];
            }
        }
        if (total <= 0.0f) {
            total = 1.0f;
        }
        if (D_001FD7E8.resultType == 1) {
            f32 teamTotal = total + 5.0f;
            if (teamTotal < D_001FD7E8.teamTotals[D_001FD7E8.winningTeam]) {
                teamTotal = D_001FD7E8.teamTotals[D_001FD7E8.winningTeam];
            }
            total = teamTotal;
        }
    }

    unit = 1.0f;
    screen->items[0x15]->methods->setEditText(screen->items[0x15], func_00381FF0(0x1332));
    screen->items[0x16]->methods->setEditText(screen->items[0x16], func_00381FF0(0x1336));
    screen->items[0x17]->methods->setEditText(screen->items[0x17], func_00381FF0(0x1337));
    screen->items[0x19]->methods->setScale(screen->items[0x19], unit, unit);
    if (screen->mode == 1) {
        screen->items[0x18]->methods->setEditText(screen->items[0x18], func_00381FF0(0x1B73));
        title = func_00381FF0(0x1765);
        screen->items[0x19]->methods->setEditText(screen->items[0x19], title);
    } else if (screen->mode == 2) {
        screen->items[0x18]->methods->setEditText(screen->items[0x18], (char *)D_L39_002488C0);
        screen->items[0x19]->methods->setEditText(screen->items[0x19], (char *)D_L39_002488C0);
    } else if (screen->mode == 0) {
        screen->items[0x18]->methods->setEditText(screen->items[0x18], func_00381FF0(0xF37));
        screen->items[0x19]->methods->setEditText(screen->items[0x19], func_00381FF0(0x133D));
        if (D_001A58C7[0] == 2) {
            screen->items[0x19]->methods->setScale(screen->items[0x19], 0.725f, unit);
        } else if (D_001A58C7[0] == 5) {
            screen->items[0x19]->methods->setScale(screen->items[0x19], 0.7f, 0.9f);
        }
    }

    for (i = 0; i < 8; i++) {
        s32 index = screen->order[i];
        char *name = screen->names[index];
        if (func_00120884(name) == 0) {
            continue;
        }
        screen->items[5 + i]->methods->setState(screen->items[5 + i], 1, 0);
        screen->items[13 + i]->methods->setState(screen->items[13 + i], 1, 0);
        screen->items[13 + i]->methods->setColor(screen->items[13 + i], func_L39_0066C788(D_001FD7E8.teams[index]));
        screen->items[0x1A + i * 5]->methods->setEditText(screen->items[0x1A + i * 5], name);
        func_00120048(label, D_L39_002488F8, D_001FD7E8.stats[index].kills - D_001FD7E8.suicides[index]);
        screen->items[0x1B + i * 5]->methods->setEditText(screen->items[0x1B + i * 5], label);
        func_00120048(label, D_L39_002488F8, D_001FD7E8.stats[index].deaths);
        screen->items[0x1C + i * 5]->methods->setEditText(screen->items[0x1C + i * 5], label);
        if (screen->mode == 1) {
            func_00120048(label, D_L39_002488F8, D_001FD7E8.captures[index]);
            screen->items[0x1D + i * 5]->methods->setEditText(screen->items[0x1D + i * 5], label);
            func_00120048(label, D_L39_002488F8, D_001FD7E8.returns[index]);
            screen->items[0x1E + i * 5]->methods->setEditText(screen->items[0x1E + i * 5], label);
        } else if (screen->mode == 2) {
            screen->items[0x1D + i * 5]->methods->setEditText(screen->items[0x1D + i * 5], D_L39_002488C0_006A83B8);
            screen->items[0x1E + i * 5]->methods->setEditText(screen->items[0x1E + i * 5], D_L39_002488C0_006A83B8);
        } else if (screen->mode == 0) {
            func_00120048(label, D_L39_002488F8, D_001FD7E8.modeStat[index]);
            screen->items[0x1D + i * 5]->methods->setEditText(screen->items[0x1D + i * 5], label);
            if (D_001FD7E8.teams[index] == D_001FD7E8.winningTeam) {
                percent = D_001FD7E8.contributions[index] / total;
                percent *= 100.0f;
            } else {
                percent = D_001FD7E8.contributions[index] / D_001FD7E8.teamTotals[D_001FD7E8.teams[index]];
                percent *= 100.0f;
            }
            if (percent > 100.0f) {
                percent = 100.0f;
            }
            if (percent < 0.0f) {
                percent = 0.0f;
            }
            func_00120048(label, D_L39_00248900, func_001321C8(percent));
            screen->items[0x1E + i * 5]->methods->setEditText(screen->items[0x1E + i * 5], label);
        }
    }
}
/* localdecomp:end func_L39_006A83B8 */
