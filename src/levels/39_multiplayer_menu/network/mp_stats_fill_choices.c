#include "common.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C69C0 */
typedef struct { s32 statId, textId, flags, type; } StatsStatIdData;
extern StatsStatIdData D_L39_004B1768_006C69C0[][25];
extern char D_002497D0[];
extern f32 D_001DDFFC_sda;
extern f32 D_001DE000_sda;
extern f32 D_001DDF60_sda;
extern f32 D_001DDF58_sda;
extern f32 D_001DDF10_sda;
extern s32 func_00381FF0();
__asm__(".extern D_001DDFFC_sda, 4");
__asm__(".extern D_001DE000_sda, 4");
__asm__(".extern D_001DDF60_sda, 4");
__asm__(".extern D_001DDF58_sda, 4");
__asm__(".extern D_001DDF10_sda, 4");

void func_L39_0068A4A8(void *, s32, s32, u32, f32, f32, f32, f32);
typedef struct StatsWidget StatsWidget;
typedef struct {
    u8 pad[0x6C];
    void (*setChoices)(StatsWidget *, s32, char **);
    u8 pad2[0x94 - 0x70];
    void (*setScale)(StatsWidget *, f32);
} StatsWidgetMethods;
struct StatsWidget { u8 pad[0x60]; StatsWidgetMethods *methods; };

/* mp_stats_fill_choices: (screen, tab) List up to 25 stat labels and fit the bars to 13 visible
 * rows. A tab of -1 reuses the current category. */
void func_L39_006C69C0(u8 *screen, s32 tab) {
    char *names[25];
    s32 count;
    s32 i;
    s32 lastRow;

    if (tab == -1) {
        tab = *(s32 *)(screen + 0xD4C);
    }
    count = 0;
    for (i = 0; i < 25 && D_L39_004B1768_006C69C0[tab][i].statId != 0; i++) {
        if (D_L39_004B1768_006C69C0[tab][i].textId != 0) {
            names[i] = (char *)func_00381FF0(D_L39_004B1768_006C69C0[tab][i].textId);
        } else {
            names[i] = D_002497D0;
        }
        count++;
    }
    (*(StatsWidget **)(screen + 0x12C))->methods->setChoices(*(StatsWidget **)(screen + 0x12C), count, names);
    if (tab == 6) {
        (*(StatsWidget **)(screen + 0x12C))->methods->setScale(*(StatsWidget **)(screen + 0x12C), D_001DDFFC_sda);
    } else {
        (*(StatsWidget **)(screen + 0x12C))->methods->setScale(*(StatsWidget **)(screen + 0x12C), D_001DE000_sda);
    }
    lastRow = count - 1;
    if (lastRow >= 13) {
        lastRow = 12;
    }
    func_L39_0068A4A8(screen, 0, lastRow, 0x332299DE, D_001DDF58_sda, 0.265f, D_001DDF10_sda, D_001DDF60_sda - 0.035f);
}
/* localdecomp:end func_L39_006C69C0 */

/* localdecomp:start func_L39_006C6B30 */
/* best: 72 diff, all register allocation. Control flow, calls, args, float/$gp loads all line up.
 * Left: self in $s2 and i in $s1 (retail swaps them); in both item loops the vt/fn loads use
 * $v0/$v1 swapped vs retail. Tried: items pointer walk, items[i] index, it/vt/fn temps, i
 * scoped per branch, void *arg0 + local struct, `count >= i`. ee29: no match.
 * $gp floats need `.extern X, 4` hints; D_001DE008_sda array uses a size-8 hint (real size unknown). */
typedef struct StatsWidget5 StatsWidget5;
typedef struct {
    u8 pad0[0x1C];
    s32 (*setState)(StatsWidget5 *, s32, s32);
    u8 pad20[0x88 - 0x20];
    void (*setSelection)(StatsWidget5 *, s32);
    u8 pad8C[0xB8 - 0x8C];
    void (*setEditText)(StatsWidget5 *, u8 *);
} StatsWidgetMethods4;
struct StatsWidget5 {
    u8 pad0[0x60];
    StatsWidgetMethods4 *methods;
};

__asm__(".extern D_001DDF3C_sda, 4");
extern f32 D_001DDF3C_sda;
__asm__(".extern D_001DDF44_sda, 4");
extern f32 D_001DDF44_sda;
__asm__(".extern D_001DDF4C_sda, 4");
extern f32 D_001DDF4C_sda;
__asm__(".extern D_001DDF54_sda, 4");
extern f32 D_001DDF54_sda;
__asm__(".extern D_001DDF58_sda, 4");
extern f32 D_001DDF58_sda;
__asm__(".extern D_001DDF5C_sda, 4");
extern f32 D_001DDF5C_sda;
__asm__(".extern D_001DDF60_sda, 4");
extern f32 D_001DDF60_sda;
__asm__(".extern D_001DDF64_sda, 4");
extern f32 D_001DDF64_sda;
__asm__(".extern D_001DDF68_sda, 4");
extern f32 D_001DDF68_sda;
__asm__(".extern D_001DDF6C_sda, 4");
extern f32 D_001DDF6C_sda;
__asm__(".extern D_001DDF70_sda, 4");
extern f32 D_001DDF70_sda;
__asm__(".extern D_001DDF74_sda, 4");
extern f32 D_001DDF74_sda;
__asm__(".extern D_001DDFBC_sda, 4");
extern f32 D_001DDFBC_sda;
__asm__(".extern D_001DDFC0_sda, 4");
extern f32 D_001DDFC0_sda;
__asm__(".extern D_001DDFC8_sda, 4");
extern f32 D_001DDFC8_sda;
__asm__(".extern D_001DDFD0_sda, 4");
extern f32 D_001DDFD0_sda;
__asm__(".extern D_001DDFD4_sda, 4");
extern f32 D_001DDFD4_sda;
__asm__(".extern D_001DDFE0_sda, 4");
extern f32 D_001DDFE0_sda;
__asm__(".extern D_001DDFE4_sda, 4");
extern f32 D_001DDFE4_sda;
__asm__(".extern D_001DDFF0_sda, 4");
extern f32 D_001DDFF0_sda;
__asm__(".extern D_001DDFF4_sda, 4");
extern f32 D_001DDFF4_sda;
__asm__(".extern D_001DE008_sda, 8");
extern s32 D_001DE008_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DE054_sda, 4");
extern f32 D_001DE054_sda;
__asm__(".extern D_001DE058_sda, 4");
extern f32 D_001DE058_sda;
__asm__(".extern D_001DE05C_sda, 4");
extern f32 D_001DE05C_sda;
__asm__(".extern D_001DE060_sda, 4");
extern f32 D_001DE060_sda;

extern void func_L39_006C7E98(void *);
extern void func_L39_006C7F08(void *);
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, u32);
extern void func_L39_0068A7B8(void *, s32, u32, f32, f32, f32, f32);

typedef struct {
    u8 pad0[0x110];
    StatsWidget5 *items[7]; /* 0x110 */
    StatsWidget5 *statList, *statTitle, *label, *categoryTitle, *tabTitle, *rangeLabel, *scoreLabel, *rankLabel;
    u8 pad14C[0x19C - 0x14C];
    StatsWidget5 *categoryPanel, *listPanel;
    u8 pad1A4[0xB64 - 0x1A4];
    s32 statIndex; /* 0xB64 */
    u8 padB68[0xD4C - 0xB68];
    s32 tab; /* 0xD4C */
    s32 lastTab; /* 0xD50 */
} StatsScreen;


/* mp_stats_set_layout: (screen, mode, showRanks) Use mode 0 for category buttons and mode 1 for
 * the stat list. Show the results panel only when requested. */
void func_L39_006C6B30(StatsScreen *screen, s32 mode, s32 showRanks) {
    s32 i;

    if (mode == 0) {
        for (i = 0; i <= screen->lastTab; i++) {
            screen->items[i]->methods->setState(screen->items[i], 3, 0);
        }
        screen->categoryTitle->methods->setState(screen->categoryTitle, 1, 0);
        screen->categoryPanel->methods->setState(screen->categoryPanel, 1, 0);
        screen->listPanel->methods->setState(screen->listPanel, 1, 0);
        screen->statList->methods->setState(screen->statList, 0, 0);
        func_L39_006C7E98(screen);
        screen->statTitle->methods->setState(screen->statTitle, 0, 0);
        screen->rangeLabel->methods->setState(screen->rangeLabel, 0, 0);
        screen->rankLabel->methods->setState(screen->rankLabel, 0, 0);
        screen->scoreLabel->methods->setState(screen->scoreLabel, 0, 0);
        screen->tabTitle->methods->setState(screen->tabTitle, 0, 0);
        func_L39_0068A6D0(screen, 0, D_001DDF58_sda, D_001DDF3C_sda, D_001DDF60_sda, D_001DDF44_sda, 0x332299DE);
        func_L39_0068A4A8(screen, 0, 5, 0x332299DE, D_001DDF58_sda, D_001DDFBC_sda, D_001DDFC0_sda, D_001DDF60_sda - 0.035f);
        func_L39_0068A6D0(screen, 1, D_001DDF58_sda, D_001DDF4C_sda, D_001DDF60_sda, D_001DDF54_sda, 0x332299DE);
        func_L39_0068A6D0(screen, 2, D_001DDF68_sda, D_001DDF6C_sda, D_001DDF70_sda, D_001DDF74_sda, 0x332299DE);
        func_L39_0068A4A8(screen, 3, 0, 0x332299DE, D_001DE054_sda, D_001DE058_sda, D_001DE05C_sda, D_001DE060_sda);
        func_L39_0068A7B8(screen, 0, 0x331465B7, D_001DDF58_sda, D_001DDFF0_sda, D_001DDFF4_sda, D_001DDF60_sda - 0.02f);
        func_L39_0068A7B8(screen, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    } else if (mode == 1) {
        StatsWidgetMethods4 *methods;

        for (i = 0; i <= screen->lastTab; i++) {
            screen->items[i]->methods->setState(screen->items[i], 0, 0);
        }
        screen->categoryTitle->methods->setState(screen->categoryTitle, 0, 0);
        screen->categoryPanel->methods->setState(screen->categoryPanel, 0, 0);
        screen->statList->methods->setState(screen->statList, 3, 0);
        if (showRanks) {
            func_L39_006C7F08(screen);
            screen->listPanel->methods->setState(screen->listPanel, 0, 0);
            screen->statTitle->methods->setState(screen->statTitle, 1, 0);
            screen->rangeLabel->methods->setState(screen->rangeLabel, 1, 0);
            screen->rankLabel->methods->setState(screen->rankLabel, 1, 0);
            screen->scoreLabel->methods->setState(screen->scoreLabel, 1, 0);
        } else {
            func_L39_006C7E98(screen);
            screen->listPanel->methods->setState(screen->listPanel, 1, 0);
            screen->statTitle->methods->setState(screen->statTitle, 0, 0);
            screen->rangeLabel->methods->setState(screen->rangeLabel, 0, 0);
            screen->rankLabel->methods->setState(screen->rankLabel, 0, 0);
            screen->scoreLabel->methods->setState(screen->scoreLabel, 0, 0);
        }
        screen->tabTitle->methods->setState(screen->tabTitle, 1, 0);
        methods = screen->tabTitle->methods;
        methods->setEditText(screen->tabTitle, (u8 *)func_00381FF0(D_001DE008_sda[screen->tab]));
        func_L39_0068A6D0(screen, 0, D_001DDF58_sda, D_001DDF5C_sda, D_001DDF60_sda, D_001DDF64_sda, 0x332299DE);
        func_L39_0068A6D0(screen, 1, D_001DDF58_sda, D_001DDF5C_sda, D_001DDF60_sda, D_001DDF64_sda, 0x332299DE);
        func_L39_0068A6D0(screen, 2, D_001DDF68_sda, D_001DDF6C_sda, D_001DDF70_sda, D_001DDF74_sda, 0x332299DE);
        if (showRanks) {
            func_L39_0068A7B8(screen, 0, 0x331465B7, D_001DDF68_sda, D_001DDFD0_sda, D_001DDFD4_sda, D_001DDF70_sda - 0.02f);
            func_L39_0068A4A8(screen, 3, 9, 0x332299DE, D_001DDF68_sda, D_001DE058_sda, D_001DDFC8_sda, D_001DDF70_sda - 0.035f);
        } else {
            func_L39_0068A7B8(screen, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            func_L39_0068A4A8(screen, 3, 0, 0x332299DE, D_001DE054_sda, D_001DE058_sda, D_001DE05C_sda, D_001DE060_sda);
        }
        func_L39_0068A7B8(screen, 1, 0x331465B7, D_001DDF58_sda, D_001DDFE0_sda, D_001DDFE4_sda, D_001DDF60_sda - 0.02f);
        func_L39_006C69C0((u8 *)screen, -1);
        screen->statList->methods->setSelection(screen->statList, screen->statIndex);
    }
}
/* localdecomp:end func_L39_006C6B30 */

/* localdecomp:start func_L39_006C7128 */
typedef void (*FnP_006C7128)(void *, void *);
typedef void (*FnI_006C7128)(void *, s32);
typedef struct { s32 words[0x23]; } StatsWordsRef;
typedef struct { char *text; s32 count; } StatsTextData;
typedef struct StatsWidget10 StatsWidget10;
typedef struct { u8 pad[0x50]; void (*setColor)(StatsWidget10 *, s32); } StatsWidgetMethods9;
struct StatsWidget10 { u8 pad[0x60]; StatsWidgetMethods9 *methods; };
typedef struct { u8 pad[0x110]; StatsWidget10 *items[0x296]; } StatsTable;
extern void *D_0024D760[] __attribute__((section(".sdata")));
extern u8 D_001A5CD0[];
extern char D_003847C8[];
extern char D_0024D400[0x28] __attribute__((section(".sdata")));
extern char D_0024D428[0x28] __attribute__((section(".sdata")));
extern char D_0024D3E0[0x100] __attribute__((section(".sdata")));
extern char D_002497D8[];
extern char D_002497E0[];
extern char D_00249780[];
extern char D_00249788[];
extern s32 D_001DDF0C_sda;
extern StatsTextData D_001E1C50_sda;
__asm__(".extern D_001E1C50_sda, 8");
s32 func_00381FF0(s32);
s32 func_00120884(s32);
s32 func_00120048(char *, const char *, ...);
s32 func_L39_006D6750(u8 *, s32, s32, s32);
u8 *func_L39_006D6CF8(u8 *, s32, s32, s32);
s32 func_L39_006D6E50(u8 *, s32, s32, void *);
void func_L39_005958A0(StatsTextData *, s32, s32);
void func_L39_006C7D28(u8 *, s32, s32, void *);
void func_L39_006C7E10(u8 *, s32);
void func_L39_006C7FA0(u8 *, s32);
s32 func_L39_006C7CE8(u8 *);
void func_L39_006C7C40(u8 *, s32);
void func_L39_006C7B40(u8 *, char *, s32, s32);

/* mp_stats_refresh_players: (screen) Request a page and the local rank once, then wait for a
 * new revision. Display up to ten players and highlight the local account and buddies. */
void func_L39_006C7128(u8 *screen) {
    char score[0x20];
    char *names[12];
    char *scores[12];
    char *emptyLabel;
    u8 *stats = *(u8 **)((u8 *)D_0024D760[0] + 0x44);
    u8 *page;
    u8 *buddies;
    u8 *rank;
    s32 row;
    s32 i;
    s32 scoreIndex;
    s32 *values;
    u8 *session;

    if (screen[0x2AC] == 1) {
        if (stats[8]) {
            return;
        }
        if (!screen[0x2B4]) {
            /* Keep the query outstanding until the list revision changes. */
            screen[0x2B4] = 1;
            func_L39_006D6750(stats, *(s32 *)(screen + 0xBA4), 1, *(s32 *)(screen + 0xBA8));
            session = D_001A5CD0;
            *(s32 *)(screen + 0x2B0) = *(s32 *)(stats + 0x10);
            rank = func_L39_006D6CF8(stats, *(s32 *)(session + 0x34), *(s32 *)(screen + 0xBA4), 1);
            if (rank) {
                *(s32 *)(screen + 0xBAC) = *(s32 *)(rank + 0x20);
                *(s32 *)(screen + 0xD48) = *(s32 *)(rank + 0x1C);
            }
            screen[0x2AC] = 0;
        }
    }
    if (stats[8] || !screen[0x2B4] || *(s32 *)(stats + 0x10) == *(s32 *)(screen + 0x2B0)) {
        return;
    }
    page = 0;
    if (stats[0] && *(s32 *)(stats + 4) >= 0) {
        page = stats + (*(s32 *)(stats + 4) * 12 + 0x68);
    }
    screen[0x2B4] = 0;
    values = (s32 *)(screen + 0xBB8);
    if (*(s32 *)(screen + 0xBB4) == 0) {
        if (func_L39_006D6E50(stats, *(s32 *)(D_001A5CD0 + 0x34), 0, values)) {
            *(s32 *)(screen + 0xBB4) = 1;
        }
    }
    if (*(s32 *)(screen + 0xBB4)) {
        func_L39_006C7B40(screen, score, *(s32 *)((u8 *)values + (*(s32 *)(screen + 0xBA4) << 2)), *(s32 *)(screen + 0xD48));
        func_00120048(D_0024D400, D_002497D8, func_00381FF0(0x1940), score);
        func_00120048(D_0024D428, D_002497E0, func_00381FF0(0x1941), *(s32 *)(screen + 0xD48));
        ((FnP_006C7128)((void **)(*(StatsWidget10 **)(screen + 0x144))->methods)[0xB8 / 4])(*(void **)(screen + 0x144), D_0024D400);
        ((FnP_006C7128)((void **)(*(StatsWidget10 **)(screen + 0x148))->methods)[0xB8 / 4])(*(void **)(screen + 0x148), D_0024D428);
    }
    if (!page || *(s32 *)(stats + 0x10) == *(s32 *)(screen + 0x2B0)) {
        return;
    }
    *(s32 *)(screen + 0x2B0) = *(s32 *)(stats + 0x10);
    if ((*(s32 *)(screen + 0x2B8) = *(s32 *)(page + 4)) == 0 && *(s32 *)(screen + 0xBA8) == 1) {
        s32 emptyText;
        screen[0xB60] = 0;
        emptyLabel = (char *)func_00381FF0(0x1328);
        emptyText = func_00381FF0(0x1328);
        func_L39_005958A0(&D_001E1C50_sda, emptyText, func_00120884(func_00381FF0(0x1328)));
        emptyLabel = (char *)&D_001E1C50_sda;
        func_L39_006C7D28(screen, 0, 1, &emptyLabel);
        func_L39_006C7E10(screen, 1);
        func_L39_006C7FA0(screen, 2);
        return;
    }
    screen[0xB60] = 1;
    if (*(s32 *)(screen + 0x2B8) > 10) {
        *(s32 *)(screen + 0x2B8) = 10;
    }
    row = func_L39_006C7CE8(screen);
    buddies = *(u8 **)((u8 *)D_0024D760[0] + 0x34);
    if (*(s32 *)(screen + 0x2B8) - 1 < row) {
        row = 0;
    }
    for (i = 0; i < *(s32 *)(screen + 0x2B8); i++) {
        u8 *record = ((u8 **)*(u8 **)(page + 8))[i];
        s32 accountId;
        s32 found;
        s32 highlight;
        u8 *network;
        names[i] = (char *)(record + 0x28);
        *(s32 *)((screen + (i << 2)) + 0x2BC) = *(s32 *)(record + 0x24);
        *(StatsWordsRef *)(screen + i * 0x8C + 0x2F8) = *(StatsWordsRef *)(record + 0x148);
        func_L39_006C7B40(screen, D_003847C8 + i * 30, *(s32 *)(record + 0x20), *(s32 *)(screen + 0xBA8) + i);
        ((StatsTable *)screen)->items[i + 15]->methods->setColor(((StatsTable *)screen)->items[i + 15], 0x8066CCFF);
        ((StatsTable *)screen)->items[i + 25]->methods->setColor(((StatsTable *)screen)->items[i + 25], 0x8066CCFF);
        network = D_001A5CD0;
        accountId = *(s32 *)(record + 0x24);
        highlight = accountId == *(s32 *)(network + 0x34);
        if (!highlight) {
            u8 *buddyPage;
            found = 0;
            buddyPage = 0;
            if (buddies[0] && *(s32 *)(buddies + 4) >= 0) {
                buddyPage = buddies + (*(s32 *)(buddies + 4) * 12 + 0x28);
            }
            if (buddyPage) {
                s32 j;
                for (j = 0; j < *(s32 *)(buddyPage + 4); j++) {
                    if (*(s32 *)(((u8 **)*(u8 **)(buddyPage + 8))[j] + 0x1C) == accountId) {
                        found = 1;
                        break;
                    }
                }
            }
            highlight = found;
            if (!highlight || screen[0xBB0]) {
                continue;
            }
        }
        ((StatsTable *)screen)->items[i + 15]->methods->setColor(((StatsTable *)screen)->items[i + 15], D_001DDF0C_sda);
        ((StatsTable *)screen)->items[i + 25]->methods->setColor(((StatsTable *)screen)->items[i + 25], D_001DDF0C_sda);
    }
    func_L39_006C7D28(screen, 0, *(s32 *)(screen + 0x2B8), names);
    func_L39_006C7C40(screen, row);
    if (*(s32 *)(screen + 0x2B8) < 10) {
        *(s32 *)(screen + 0xBAC) = *(s32 *)(screen + 0xBA8) + *(s32 *)(screen + 0x2B8);
    }
    for (scoreIndex = 0; scoreIndex < *(s32 *)(screen + 0x2B8); scoreIndex++) {
        scores[scoreIndex] = D_003847C8 + scoreIndex * 30;
    }
    func_L39_006C7D28(screen, 1, *(s32 *)(screen + 0x2B8), scores);
    func_L39_006C7C40(screen, row);
    if (!screen[0xB61]) {
        func_L39_006C7E10(screen, 1);
    }
    if (*(s32 *)(screen + 0xBA8) == 1) {
        func_00120048(D_0024D3E0, D_00249780, func_00381FF0(0x190A));
    } else {
        func_00120048(D_0024D3E0, D_00249788, func_00381FF0(0x190B), *(s32 *)(screen + 0xBA8), *(s32 *)(screen + 0xBA8) + *(s32 *)(screen + 0x2B8) - 1);
    }
    ((FnP_006C7128)((void **)(*(StatsWidget10 **)(screen + 0x140))->methods)[0xB8 / 4])(*(void **)(screen + 0x140), D_0024D3E0);
}
/* localdecomp:end func_L39_006C7128 */

/* localdecomp:start func_L39_006C7800 */
typedef struct StatsWidget13 StatsWidget13;
typedef struct {
    u8 pad0[0xB8];
    void (*setEditText)(StatsWidget13 *, char *);
} StatsWidgetMethods12;
struct StatsWidget13 {
    u8 pad0[0x60];
    StatsWidgetMethods12 *methods;
};
typedef struct {
    u8 pad0[0x18];
    s32 clanId;
    char name[0x20];
    s32 score;
    u8 pad40[4];
    u8 endOfList;
} StatsClanIdData;
typedef struct {
    s32 header;
    s32 count;
    StatsClanIdData **records;
} StatsHeaderData;
typedef struct {
    u8 pad0[0x49C];
    u8 available;
    s32 currentGroup;
    u8 pending;
    s32 state;
    s32 revision;
    u8 pad4B0[4];
    StatsHeaderData groups[1];
} StatsClanList;
typedef struct {
    u8 pad0[0x38];
    StatsClanList *clans;
} StatsClansData;
typedef struct {
    u8 pad0[0x140];
    StatsWidget13 *rangeLabel;
    u8 pad144[0x2B8 - 0x144];
    s32 playerCount;
    u8 pad2BC[0xB2C - 0x2BC];
    u8 requestClans;
    s32 clanRevision;
    s32 clanCount;
    s32 clanIds[10];
    u8 hasRows;
    u8 showScores;
    u8 padB62[0xBA4 - 0xB62];
    s32 statId;
    s32 firstRank;
    s32 lastRank;
} StatsRangeLabelData;

extern char D_002497E8[];
extern StatsTextData D_001E1C90_sda;
__asm__(".extern D_001E1C90_sda, 8");

/* mp_stats_refresh_clans: (screen) Request clan standings and update names, scores and ids on a
 * new revision. Show a disabled placeholder for an empty result. */
void func_L39_006C7800(StatsRangeLabelData *screen) {
    char *names[10];
    char *scores[10];
    char *message[1];
    char *buffer;
    StatsClanList *clans = ((StatsClansData *)D_0024D760[0])->clans;
    StatsHeaderData *page = 0;

    if (clans->available != 0 && clans->currentGroup >= 0) {
        page = &clans->groups[clans->currentGroup];
    }
    if (screen->requestClans == 1 && clans->pending == 0) {
        func_L39_006D2030(clans, screen->statId, 1, screen->firstRank);
        screen->clanRevision = clans->revision;
        screen->requestClans = 0;
    }
    if (page != 0 && clans->revision != screen->clanRevision) {
        buffer = D_0024D3E0;
        screen->clanRevision = clans->revision;
        screen->clanCount = page->count;
        if (screen->clanCount == 0) {
            s32 emptyText;
            screen->hasRows = 0;
            message[0] = (char *)func_00381FF0(0x1328);
            emptyText = func_00381FF0(0x1328);
            func_L39_005958A0(&D_001E1C90_sda, emptyText, func_00120884(func_00381FF0(0x1328)));
            message[0] = (char *)&D_001E1C90_sda;
            func_L39_006C7D28((u8 *)screen, 0, 1, (s32 *)message);
            func_L39_006C7E10((u8 *)screen, 1);
            func_L39_006C7FA0((u8 *)screen, 2);
        } else {
            s32 i;
            s32 j;

            screen->hasRows = 1;
            if (screen->clanCount > 10) {
                screen->clanCount = 10;
            }
            do {
                ((void (*)(u8 *))func_L39_006C7CE8)((u8 *)screen);
            } while (0);
            for (i = 0; i < screen->clanCount; i++) {
                StatsClanIdData *record = page->records[i];
                names[i] = record->name;
                screen->clanIds[i] = record->clanId;
                func_00120048(D_003847C8 + i * 30, D_002497E8, record->score);
                if (record->endOfList != 0) {
                    break;
                }
            }
            func_L39_006C7D28((u8 *)screen, 0, screen->clanCount, (s32 *)names);
            func_L39_006C7C40((u8 *)screen, 0);
            if (screen->clanCount < 10) {
                screen->lastRank = screen->firstRank + screen->clanCount;
            }
            for (j = 0; j < screen->clanCount; j++) {
                scores[j] = D_003847C8 + j * 30;
            }
            func_L39_006C7D28((u8 *)screen, 1, screen->clanCount, (s32 *)scores);
            func_L39_006C7C40((u8 *)screen, 0);
            if (screen->showScores == 0) {
                func_L39_006C7E10((u8 *)screen, 1);
            }
            if (screen->firstRank == 1) {
                char *format = D_00249780;
                char *label = (char *)func_00381FF0(0x190A);
                func_00120048(buffer, format, label);
            } else {
                char *format = D_00249788;
                char *label = (char *)func_00381FF0(0x190B);
                func_00120048(buffer, format, label, screen->firstRank, screen->firstRank + screen->playerCount - 1);
            }
            screen->rangeLabel->methods->setEditText(screen->rangeLabel, buffer);
        }
    }
}
/* localdecomp:end func_L39_006C7800 */

/* localdecomp:start func_L39_006C7B40 */
typedef struct { s32 statId, textId, flags, type; } StatsStatIdData19;
extern StatsStatIdData19 D_L39_004B1768[][25];
extern f32 D_001A6A24 __attribute__((section(".data")));
extern char D_002497E8[];
extern char D_002497F0[];
extern char D_002497F8[];
s32 func_001321C8(f32);
s32 func_00120048(char *, const char *, ...);

/* mp_stats_format_value: (screen, text, value, rank) Format the selected stat as a scaled
 * number, rank or integer. Round large integers to thousands. */
void func_L39_006C7B40(u8 *screen, char *text, s32 value, s32 rank) {
    s32 format = D_L39_004B1768[*(s32 *)(screen + 0xD4C)][*(s32 *)(screen + 0xB64)].type;

    if (format == 1) {
        func_00120048(text, D_002497F0, func_001321C8(value / D_001A6A24));
    } else if (format == 2) {
        func_00120048(text, D_002497E8, rank);
    } else if (value > 99999) {
        value = (value + 500) / 1000;
        func_00120048(text, D_002497F8, value);
    } else {
        func_00120048(text, D_002497E8, value);
    }
}
/* localdecomp:end func_L39_006C7B40 */
