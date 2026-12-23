#include "common.h"

/* declared by functions of L39_006C5B30.c, which this file was cut from */
typedef struct {
    s32 f0;
    s32 f4;
    s32 pad[2];
} S_006C5B60;
extern S_006C5B60 D_L39_004B1768[][25];
extern u8 D_L39_00249758[];
extern void *func_00381FF0(s32);
extern s32 func_00120048(char *, char *, ...);

/* localdecomp:start func_L39_006C5CC8 */
typedef struct StatsWidget StatsWidget;
typedef struct StatsWidgetMethods {
    u8 pad0[0x1C];
    s32 (*setState)(StatsWidget *, s32, s32);
    u8 pad20[0x30 - 0x20];
    void (*getPosition)(StatsWidget *, f32 *, f32 *);
    u8 pad34[0x50 - 0x34];
    void (*setColor)(StatsWidget *, u32);
    u8 pad54[0x78 - 0x54];
    s32 (*choiceCount)(StatsWidget *);
    u8 pad7C[0x88 - 0x7C];
    void (*setSelection)(StatsWidget *, s32);
    s32 (*getSelection)(StatsWidget *);
    u8 pad90[0x9C - 0x90];
    s32 (*getRowPosition)(StatsWidget *, f32 *, f32 *);
    s32 (*getRowSize)(StatsWidget *, f32 *, f32 *);
    u8 padA4[0xC4 - 0xA4];
    s32 (*getEditText)(StatsWidget *);
} StatsWidgetMethods;
struct StatsWidget {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x60 - 8];
    StatsWidgetMethods *methods;
};
typedef struct StatsScreen {
    u8 pad0[0x110];
    StatsWidget *items[35];
    u8 pad19C[0x290 - 0x19C];
    s32 focus;
    u8 pad294[0x2AC - 0x294];
    u8 requestPlayers;
    u8 pad2AD[0x2BC - 0x2AD];
    s32 accountIds[10];
    u8 pad2E4[0xB2C - 0x2E4];
    u8 requestClans;
    u8 padB2D[0xB38 - 0xB2D];
    s32 clanIds[10];
    u8 hasRows;
    u8 showScores;
    u8 padB62[0xB64 - 0xB62];
    s32 statIndex;
    u8 padB68[0xBA4 - 0xB68];
    s32 statId;
    s32 firstRank;
    s32 lastRank;
    u8 clanMode;
    u8 padBB1[0xD4C - 0xBB1];
    s32 tab;
    s32 lastTab;
} StatsScreen;
typedef struct { s32 sequence[6]; } StatsSequenceRef;
typedef struct {
    s32 clanId;
    u8 clanName[0x34 - 4];
    u8 isLeader;
} StatsClanIdData;
typedef struct {
    u8 pad0[0x1C];
    s32 clanId;
    s32 leaderId;
} StatsClanIdData7;
typedef struct {
    u8 pad0[0x40];
    s32 online;
} StatsOnlineData;
typedef struct {
    u8 pad0[0xE0];
    void *challengeScreen;
    u8 padE4[0x284 - 0xE4];
    s32 nextScreen;
} StatsMenuStack;
typedef struct {
    u8 pad0[0xD0];
    void *playerDetails;
} StatsPlayerDetailsData;
/* a one-byte truth value, kept in a byte register (not widened like a u8 local) */
typedef struct {
    u8 on;
} StatsData;
typedef struct {
    u8 pad0[0x38];
    StatsClanIdData *clans;
    u8 pad3C[0x48 - 0x3C];
    void *players;
    void *challenges;
} StatsClansData;

extern StatsSequenceRef D_L39_00249798;
extern u8 D_L39_00249778[];
extern u8 D_L39_002497B8[];
extern u8 D_L39_002497C0[];
extern StatsMenuStack *D_L39_00247914;
__asm__(".extern D_L39_00247914, 16");
extern StatsClansData *D_L39_0024D760;
__asm__(".extern D_L39_0024D760, 16");
extern s32 D_001DE0A0_sda;
__asm__(".extern D_001DE0A0_sda, 4");
extern StatsPlayerDetailsData *D_001DC204_sda;
extern StatsClansData *D_001E2050_sda;
extern u8 D_001E1B90_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1B90_sda, 8");
extern u8 D_001E1BD0_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1BD0_sda, 8");
extern u8 D_001E1C10_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1C10_sda, 8");
extern f32 D_001DDF58_sda;
__asm__(".extern D_001DDF58_sda, 4");
extern f32 D_001DDF60_sda;
__asm__(".extern D_001DDF60_sda, 4");
extern f32 D_001DDF68_sda;
__asm__(".extern D_001DDF68_sda, 4");
extern f32 D_001DDF78_sda;
__asm__(".extern D_001DDF78_sda, 4");
extern f32 D_001DDF7C_sda;
__asm__(".extern D_001DDF7C_sda, 4");
extern f32 D_001DDF80_sda;
__asm__(".extern D_001DDF80_sda, 4");
extern f32 D_001DDF84_sda;
__asm__(".extern D_001DDF84_sda, 4");
extern f32 D_001DDF88_sda;
__asm__(".extern D_001DDF88_sda, 4");
extern f32 D_001DDF8C_sda;
__asm__(".extern D_001DDF8C_sda, 4");
extern f32 D_001DE04C_sda;
__asm__(".extern D_001DE04C_sda, 4");
extern f32 D_001DE050_sda;
__asm__(".extern D_001DE050_sda, 4");

extern s32 func_00120884(void *);
extern void func_0011D534(void *, s32, s32);
extern void func_L39_005958A0(void *, void *, s32);
extern void func_L39_006C7800(void *);
extern void func_L39_006C7128(void *);
extern s32 func_L39_00688340(s32, s32, s32);
extern s32 func_L39_006C8020(void *);
extern void func_L39_00689E58(void *, u8 *, u32, f32, f32);
extern s32 func_L39_006C7CE8(void *);
extern s32 func_L39_0068AEF8(void *, s32);
extern void func_L39_006B5288(void *, s32, s32);
extern s32 func_L39_006872E8(void *, void *, u8 *, s32, f32, s32);
extern StatsClanIdData7 *func_L39_006D2FA0(void *, s32);
extern StatsOnlineData *func_L39_006D9328(void *, s32);
extern s32 func_L39_006D9E68(void *, s32, u8 *, s32);
extern s32 func_L39_006DC228(void *, s32, s32, s32 *);
extern void func_L39_006D2EF0(void *, s32, s32);
extern void func_L39_006BD408(void *, s32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L39_006C7F08(void *);
extern void func_L39_006C6B30(void *, s32, s32);
extern void func_L39_006C69C0(void *, s32);
extern void func_L39_006C7D28(void *, s32, s32, u8 **);
extern void func_L39_006C7E10(void *, s32);
extern void func_L39_006C7C40(void *, s32);
extern void func_L39_0068B2F8(void *, s32, s32);
extern void func_L39_006C7F78(void *);

/* the child widget at index i */
/* item_006C5CC8: (screen, index) Return the child at the supplied index. */
static __inline__ StatsWidget *item_006C5CC8(StatsScreen *screen, s32 index)
{
    return screen->items[index];
}

/* the cheat-code check: input against the sequence D_L39_00249798, ended by -1 */
/* cheat_006C5CC8: (screen, event) Advance the hidden input sequence and unlock the extra tab on
 * completion. */
static __inline__ void cheat_006C5CC8(StatsScreen *screen, s32 event)
{
    StatsSequenceRef code = D_L39_00249798;
    StatsWidget *extraTab;

    if (event == code.sequence[D_001DE0A0_sda]) {
        D_001DE0A0_sda++;
        if (code.sequence[D_001DE0A0_sda] == -1) {
            D_001DE0A0_sda = 0;
            extraTab = item_006C5CC8(screen, 6);
            extraTab->methods->setState(extraTab, 3, 0);
            screen->lastTab = 6;
        }
    } else {
        D_001DE0A0_sda = 0;
    }
}

/* mp_stats_input: (screen, event) Poll both leaderboards. Switch between categories, stats and
 * ranked rows, page by ten or a hundred and handle player details and challenges. Return 1 for
 * a handled event, 0 otherwise. */
s32 func_L39_006C5CC8(StatsScreen *screen, s32 event)
{
    StatsWidget *item;

    func_L39_006C7800(screen);
    func_L39_006C7128(screen);

    if (event != 0 && item_006C5CC8(screen, 6)->state == 0) {
        if (item_006C5CC8(screen, 5)->state != 0) {
            cheat_006C5CC8(screen, event);
        }
    }

    if (event == 3 || event == 4 || event == 1 || event == 2) {
        if (screen->focus >= 0 && screen->focus <= screen->lastTab) {
            if (screen->focus == screen->lastTab && event == 2) {
                func_L39_00688340(3, 0, 0);
                func_L39_0068B2F8(screen, 0, 0);
                return 1;
            }
            if (screen->focus == 0 && event == 1) {
                func_L39_00688340(3, 0, 0);
                func_L39_0068B2F8(screen, screen->lastTab, 0);
                return 1;
            }
        }
    }

    {
        u8 empty[32];

        if (func_L39_006C8020(screen)) {
            u8 prompt[32];

            func_00120048(prompt, D_L39_00249778, func_00381FF0(0x1340));
            func_L39_00689E58(screen, prompt, 0x706EC8FF, 0.8f, 0.9f);
        } else {
            empty[0] = D_L39_002497B8[0];
            func_0011D534(empty + 1, 0, 31);
            func_L39_00689E58(screen, empty, 0x706EC8FF, 1.0f, 1.0f);
        }
    }

    if (event == 7 && screen->focus >= 0 && screen->focus <= screen->lastTab) {
        func_L39_00688340(4, 0, 0);
        func_L39_00688340(0x15, 0, 0);
        screen->tab = screen->focus;
        func_L39_006C6B30(screen, 1, 0);
        screen->showScores = 1;
        func_L39_006C69C0(screen, -1);
        func_L39_006C5B60((u8 *)screen);
        item = item_006C5CC8(screen, 7);
        item->methods->setSelection(item, 0);
        func_L39_0068B2F8(screen, 7, 0);
        return 1;
    }

    if (event == 5 && screen->focus == 7) {
        func_L39_00688340(0x17, 0, 0);
        func_L39_00688340(0x14, 0, 0);
        func_L39_006C6B30(screen, 0, 0);
        screen->statIndex = 0;
        screen->showScores = 0;
        func_L39_0068B2F8(screen, screen->tab, 0);
        return 1;
    }

    if ((event == 3 || event == 4 || event == 1 || event == 2) && screen->focus == 7) {
        s32 selection;
        s32 count;

        item = item_006C5CC8(screen, 7);
        selection = item->methods->getSelection(item);
        item = item_006C5CC8(screen, screen->focus);
        count = item->methods->choiceCount(item);

        if (event == 1 && selection == 0) {
            return 1;
        }
        if (event == 2 && selection == count - 1) {
            return 1;
        }
        func_L39_00688340(3, 0, 0);
    }

    if ((event == 7 || event == 4) && screen->focus == 7) {
        u8 *loading;
        s32 selection;
        s32 statId;
        s32 i;

        func_L39_00688340(0x15, 0, 0);
        func_L39_00688340(4, 0, 0);
        item = item_006C5CC8(screen, screen->focus);
        selection = item->methods->getSelection(item);
        screen->statIndex = selection;
        func_L39_006C6B30(screen, 1, 1);
        /* The displayed row selects a server stat id within the active tab. */
        statId = D_L39_004B1768[screen->tab][selection].f0;
        screen->lastRank = 0x7FFFFFFF;
        screen->statId = statId;
        screen->firstRank = 1;
        if (statId != -1) {
            if (screen->clanMode) {
                screen->requestClans = 1;
            } else {
                screen->requestPlayers = 1;
            }
        }
        loading = func_00381FF0(0x1341);
        func_L39_005958A0(D_001E1B90_sda, func_00381FF0(0x1341), func_00120884(func_00381FF0(0x1341)));
        loading = D_001E1B90_sda;
        func_L39_006C5B60((u8 *)screen);
        for (i = 0; i < 10; i++) {
            item = item_006C5CC8(screen, i + 15);
            item->methods->setColor(item, 0x8066CCFF);
            item = item_006C5CC8(screen, i + 25);
            item->methods->setColor(item, 0x8066CCFF);
        }
        func_L39_006C7D28(screen, 0, 1, &loading);
        func_L39_006C7E10(screen, 1);
        func_L39_006C7C40(screen, 0);
        func_L39_006C7F08(screen);
        if (screen->hasRows) {
            func_L39_006C7F78(screen);
        }
        return 1;
    }

    if ((event == 3 || event == 4 || (event == 5 && func_L39_006C8020(screen))) && func_L39_006C8020(screen)) {
        if (screen->showScores) {
            func_L39_00688340(0x17, 0, 0);
            func_L39_00688340(0x14, 0, 0);
            func_L39_006C6B30(screen, 1, 0);
            item = item_006C5CC8(screen, 7);
            item->methods->setSelection(item, screen->statIndex);
            func_L39_0068B2F8(screen, 7, 0);
        }
        return 1;
    }

    if (func_L39_006C8020(screen)) {
        if (event == 1) {
            func_L39_00688340(3, 0, 0);
            func_L39_006C7C40(screen, (func_L39_006C7CE8(screen) + 9) % 10);
            return 1;
        }
        if (event == 2) {
            func_L39_00688340(3, 0, 0);
            func_L39_006C7C40(screen, (func_L39_006C7CE8(screen) + 1) % 10);
            return 1;
        }
        /* Events 14 and 15 move forward by one or ten pages. */
        if (event == 14 || event == 15) {
            u8 *loading;
            s32 step;

            loading = func_00381FF0(0x1341);
            func_L39_005958A0(D_001E1BD0_sda, func_00381FF0(0x1341), func_00120884(func_00381FF0(0x1341)));
            loading = D_001E1BD0_sda;
            func_L39_00688340(3, 0, 0);
            func_L39_006C7D28(screen, 0, 1, &loading);
            func_L39_006C7E10(screen, 1);
            if (event == 15) {
                step = 100;
            } else {
                step = 10;
            }
            screen->firstRank += step;
            if (screen->firstRank > screen->lastRank - 10) {
                screen->firstRank = screen->lastRank - 10;
            }
            if (screen->firstRank <= 0) {
                screen->firstRank = 1;
            }
            if (screen->clanMode == 1) {
                screen->requestClans = 1;
            } else {
                screen->requestPlayers = 1;
            }
            return 1;
        }
        /* Events 11 and 12 move back. Ranks start at one. */
        if (event == 11 || event == 12) {
            u8 *loading;
            s32 step;

            func_L39_00688340(3, 0, 0);
            if (screen->firstRank < 2) {
                return 1;
            }
            loading = func_00381FF0(0x1341);
            func_L39_005958A0(D_001E1C10_sda, func_00381FF0(0x1341), func_00120884(func_00381FF0(0x1341)));
            loading = D_001E1C10_sda;
            if (event == 12) {
                step = -100;
            } else {
                step = -10;
            }
            screen->firstRank += step;
            if (screen->firstRank <= 0) {
                screen->firstRank = 1;
            }
            func_L39_006C7D28(screen, 0, 1, &loading);
            func_L39_006C7E10(screen, 1);
            if (screen->clanMode == 1) {
                screen->requestClans = 1;
            } else {
                screen->requestPlayers = 1;
            }
            return 1;
        }
    }

    if (func_L39_0068AEF8(screen, event) == 1) {
        return 1;
    }

    if (event == 7 && func_L39_006C8020(screen)) {
        func_L39_00688340(4, 0, 0);
        if (!screen->clanMode) {
            s32 row = func_L39_006C7CE8(screen);

            if (row != -1) {
                void *playerDetails = D_001DC204_sda->playerDetails;

                if (playerDetails != 0) {
                    func_L39_006B5288(playerDetails, screen->accountIds[row], 1);
                    D_L39_00247914->nextScreen = 0x1B;
                }
                return 1;
            } else {
                StatsClanIdData *clan = D_L39_0024D760->clans;
                s32 name;
                s32 clanId;

                item = item_006C5CC8(screen, func_L39_006C7CE8(screen) + 15);
                name = item->methods->getEditText(item);
                clanId = screen->clanIds[func_L39_006C7CE8(screen)];

                if (clanId >= 0 && name != 0 && clan->isLeader) {
                    u8 message[80];
                    u8 prompt[128];
                    StatsClanIdData7 *entry;
                    StatsOnlineData *player;
                    s32 leaderId;
                    s32 challengeId;
                    StatsData online;
                    StatsMenuStack *manager;

                    if (clanId == clan->clanId) {
                        manager = D_L39_00247914;
                        func_L39_006872E8(manager, func_00381FF0(0x1693), D_L39_00249758, 4, 0.6f, 0);
                        return 1;
                    }
                    func_00120048(message, func_00381FF0(0x1735), name);
                    if (func_L39_006872E8(D_L39_00247914, message, D_L39_00249758, 3, 0.6f, 0) != 1) {
                        return 1;
                    }
                    entry = func_L39_006D2FA0(D_L39_0024D760->clans, name);
                    if (entry == 0) {
                        func_00120048(prompt, func_00381FF0(0x1694), name);
                        func_L39_006872E8(D_L39_00247914, prompt, D_L39_00249758, 4, 0.6f, 0);
                        return 1;
                    }
                    leaderId = entry->leaderId;
                    player = func_L39_006D9328(D_001E2050_sda->players, leaderId);
                    online.on = 0;
                    if (player != 0) {
                        online.on = player->online != 0;
                    }
                    if (!online.on) {
                        func_00120048(prompt, func_00381FF0(0x1695), name);
                        func_L39_006872E8(D_L39_00247914, prompt, D_L39_00249758, 4, 0.6f, 0);
                        return 1;
                    }
                    func_00120048(prompt, D_L39_002497C0, 0x43, clan->clanId, clan->clanName);
                    if (func_L39_006D9E68(D_L39_0024D760->players, leaderId, prompt, 0)) {
                        if (func_L39_006DC228(D_001E2050_sda->challenges, clan->clanId, entry->clanId, &challengeId)) {
                            func_L39_006D2EF0(clan, entry->clanId, leaderId);
                            manager = D_L39_00247914;
                            func_L39_006872E8(manager, func_00381FF0(0x1698), D_L39_00249758, 4, 0.6f, 0);
                            func_L39_006BD408(D_L39_00247914->challengeScreen, challengeId);
                            D_L39_00247914->nextScreen = 0x1F;
                        }
                    }
                    return 1;
                }
            }
        }
    }

    if (func_L39_006C8020(screen) && event != 0) {
        return 1;
    }

    {
        f32 x, y, width, height;

        if (func_L39_006C8020(screen)) {
            item = item_006C5CC8(screen, screen->focus);
            item->methods->getPosition(item, &x, &y);
            func_L39_00689F00(screen, 0, 3, 3, D_001DDF68_sda, y, D_001DDF60_sda - 0.025f, 0.0483f,
                              D_001DE04C_sda, D_001DE050_sda);
        } else if (screen->focus == 7 && (item = item_006C5CC8(screen, 7))->methods->getRowPosition(item, &x, &y) &&
                   (item = item_006C5CC8(screen, screen->focus))->methods->getRowSize(item, &width, &height)) {
            func_L39_00689F00(screen, 0, 3, 3, D_001DDF58_sda, y + 0.003f, D_001DDF60_sda - 0.025f, height,
                              D_001DE04C_sda, D_001DE050_sda);
        } else {
            item = item_006C5CC8(screen, screen->focus);
            item->methods->getPosition(item, &x, &y);
            func_L39_00689F00(screen, 0, 3, 3, D_001DDF78_sda + x, D_001DDF7C_sda + y, D_001DDF80_sda, D_001DDF84_sda,
                              D_001DDF88_sda, D_001DDF8C_sda);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006C5CC8 */
