#include "common.h"

/* localdecomp:start func_L39_006B48C8 */
typedef struct PlayerDetailsWidgetMethods {
    u8 pad0[0x20];
    void (*changeState)(void *, s32, s32);
    u8 pad24[0xC];
    void (*getPosition)(void *, f32 *, f32 *);
} PlayerDetailsWidgetMethods;

typedef struct PlayerDetailsWidget {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x58];
    PlayerDetailsWidgetMethods *methods;
} PlayerDetailsWidget;

typedef struct PlayerDetailsListPage {
    s32 header;
    s32 count;
    s32 records;
} PlayerDetailsListPage;

typedef struct PlayerDetailsList {
    u8 active;
    s32 currentGroup;
    u8 pad8[0x20];
    PlayerDetailsListPage entries[1];
} PlayerDetailsList;

typedef struct PlayerDetailsClanIdData {
    s32 clanId;
    u8 clanName[0x30];
    u8 isLeader;
} PlayerDetailsClanIdData;

typedef struct PlayerDetailsAccountData {
    u8 pad0[0x30];
    s32 *account;
    PlayerDetailsList *buddies;
    PlayerDetailsClanIdData *clan;
    void *games;
    PlayerDetailsList *ignored;
    u8 pad44[4];
    void *accounts;
    void *channels;
    u8 pad50[4];
    void *messages;
} PlayerDetailsAccountData;

typedef struct PlayerDetailsScreen {
    u8 pad0[0x2A8];
    s32 worldId;
    s32 needsPassword;
    s32 channelId;
    s32 joinOption;
} PlayerDetailsScreen;

typedef struct PlayerDetailsMenuStack {
    u8 pad0[0xA4];
    PlayerDetailsScreen *gameInfo;
    u8 padA8[0x284 - 0xA8];
    s32 nextScreen;
} PlayerDetailsMenuStack;

typedef struct PlayerDetailsRulesData {
    u8 pad0[0x184];
    s32 rules;
    s32 options;
} PlayerDetailsRulesData;

typedef struct PlayerDetailsActiveRef {
    u8 active[64];
} PlayerDetailsActiveRef;

typedef struct PlayerDetailsScreen11 {
    u8 pad0[0x110];
    PlayerDetailsWidget *items[11];
    u8 pad13C[0x290 - 0x13C];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 accountId;
    s32 presence;
    s32 worldId;
    u8 pad2B4;
    u8 requestStats;
    u8 requestAccount;
    u8 flag[0x2D8 - 0x2B7];
    u8 clanPending;
    u8 requestBuddies;
    u8 pad2DA[6];
    u8 requestIgnore;
    u8 pad2E1[7];
    u8 requestClan;
    u8 clanFlag;
    u8 isMember;
    u8 invited;
} PlayerDetailsScreen11;

__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_001DD8C4_sda, 4");
__asm__(".extern D_001DC204_sda, 4");
__asm__(".extern D_001E2050_sda, 4");
extern PlayerDetailsAccountData *D_L39_0024D760;
extern PlayerDetailsMenuStack *D_L39_00247914;
extern s32 D_001DD8C4_sda;
extern u8 *D_001DC204_sda;
extern PlayerDetailsAccountData *D_001E2050_sda;
extern PlayerDetailsActiveRef D_L39_00248FD8;
extern u8 D_L39_00248FD0[];
extern u8 D_L39_00249018[];
extern char D_L39_00249020[];
extern char D_L39_00249028[];
extern char D_L39_00249030[];

extern s32 func_L39_0068AEF8(void *, s32);
extern void func_L39_006B5D00(void *);
extern void func_L39_006B5F20(void *);
extern void func_L39_006B6158(void *);
extern void func_L39_006B5498(void *);
extern void func_L39_006CEA18(void *, s32);
extern s32 func_L39_00688340(s32, s32, s32);
extern PlayerDetailsRulesData *func_L39_006D4380(void *);
extern u8 *func_L39_006DE380(void *, s32, s32);
extern void func_L39_006CC120(void *);
extern void func_L39_006CC4F8(void *, void *);
extern s32 func_L39_006CC350(void *, s32);
extern s32 func_L39_006DA680(void *, s32, u8 *);
extern void func_L39_006BD408(void *, s32);
extern void func_L39_006CC158(void *, s32);
extern s32 func_L39_00687450(void *, u8 *, u8 *, s32, s32, s32, s32);
extern s32 func_L39_006D9E68(void *, s32, void *, s32);
extern void *func_00381FF0(s32);
extern s32 func_L39_006872E8(void *, void *, void *, s32, f32, s32);
extern void func_L39_006CDC30(void *, s32);
extern void func_L39_006CDDB0(void *, s32);
extern void func_L39_006D6210(void *, s32);
extern void func_L39_006D6398(void *, s32);
extern void func_L39_006CFEA8(void *, s32, void *);
extern void func_L39_006D0078(void *, s32);
extern void func_L39_006D0228(void *, s32);
extern s32 func_00120048(void *, char *, ...);
extern void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);

/* mp_player_details_input: (screen, event) Refresh presence and relationships. Follow or
 * message the player and handle buddy, ignore and clan commands. Return 1 for a handled event,
 * 0 otherwise. */
s32 func_L39_006B48C8(PlayerDetailsScreen11 *screen, s32 event)
{
    PlayerDetailsAccountData *lobby = D_L39_0024D760;
    PlayerDetailsClanIdData *clan = lobby->clan;
    PlayerDetailsWidget *widget;
    PlayerDetailsList *buddies;
    PlayerDetailsClanIdData *clanService;
    PlayerDetailsListPage *entry;
    void *messages;
    PlayerDetailsList *ignored;
    s32 i;
    s32 first;
    s32 last;
    s32 flags;
    s32 state;
    u8 settings[0x50];
    u8 message[0x190];
    f32 fx;
    f32 fy;

    if (func_L39_0068AEF8(screen, event)) {
        return 1;
    }

    /* Stagger the relationship and presence requests over multiple frames. */
    if ((D_001DD8C4_sda++ & 0x3F) == 0) {
        func_L39_006B5D00(screen);
        func_L39_006B5F20(screen);
        func_L39_006B6158(screen);
        func_L39_006B5498(screen);
    }

    if (screen->clanPending == 0) {
        if (clan->clanId < 0 || clan->isLeader == 0 || *lobby->account == screen->accountId) {
            screen->items[8]->methods->changeState(screen->items[8], 2, 0);
            screen->items[9]->methods->changeState(screen->items[9], 0, 0);
            screen->items[10]->methods->changeState(screen->items[10], 0, 0);
        } else {
            if (screen->isMember) {
                screen->items[8]->methods->changeState(screen->items[8], 0, 0);
                screen->items[9]->methods->changeState(screen->items[9], 0, 0);
                screen->items[10]->methods->changeState(screen->items[10], 3, 0);
            } else if (screen->clanFlag) {
                screen->items[8]->methods->changeState(screen->items[8], 2, 0);
                screen->items[9]->methods->changeState(screen->items[9], 0, 0);
                screen->items[10]->methods->changeState(screen->items[10], 0, 0);
            } else if (screen->invited) {
                screen->items[8]->methods->changeState(screen->items[8], 0, 0);
                screen->items[9]->methods->changeState(screen->items[9], 3, 0);
                screen->items[10]->methods->changeState(screen->items[10], 0, 0);
            } else {
                screen->items[8]->methods->changeState(screen->items[8], 3, 0);
                screen->items[9]->methods->changeState(screen->items[9], 0, 0);
                screen->items[10]->methods->changeState(screen->items[10], 0, 0);
            }
        }
    }

    if ((D_001DD8C4_sda & 0x1FF) == 0) {
        screen->requestAccount = 1;
        screen->requestClan = 1;
    }

    if (event == 6) {
        func_L39_006CEA18(D_L39_0024D760->clan, 0);
        func_L39_00688340(4, 0, 0);
        screen->requestBuddies = 1;
        screen->requestIgnore = 1;
        screen->requestClan = 1;
        screen->requestAccount = 1;
        screen->requestStats = 1;
    } else if (event == 7) {
        func_L39_00688340(4, 0, 0);
        buddies = D_L39_0024D760->buddies;
        ignored = D_L39_0024D760->ignored;
        clanService = D_L39_0024D760->clan;
        messages = D_L39_0024D760->messages;
        switch (screen->focus) {
        case 2:
            if (screen->worldId < 0) {
                return 1;
            }
            if (screen->presence == 3) {
                PlayerDetailsRulesData *game;
                u8 *invite;
                s32 team;
                s32 channelId;

                game = func_L39_006D4380(D_L39_0024D760->games);
                if (game == 0) {
                    return 1;
                }
                team = 0;
                invite = func_L39_006DE380(messages, 0, screen->worldId);
                if (invite) {
                    team = *(s32 *)(invite + 0x24);
                }
                func_L39_006CC120(settings);
                func_L39_006CC4F8(settings, game);
                channelId = func_L39_006CC350(settings, 2);
                if (func_L39_006DA680(D_L39_0024D760->channels, channelId, 0)) {
                    if (game->rules == 1) {
                        PlayerDetailsMenuStack *target = D_L39_00247914;
                        s32 selection = screen->worldId;
                        s32 value = game->options;
                        PlayerDetailsScreen *details = target->gameInfo;
                        details->worldId = selection;
                        details->needsPassword = team;
                        details->channelId = channelId;
                        details->joinOption = value;
                        target->nextScreen = 0x10;
                    } else {
                        func_L39_006BD408(*(void **)(D_001DC204_sda + 0xE0), channelId);
                        D_L39_00247914->nextScreen = 0x1F;
                    }
                }
                func_L39_006CC158(settings, 2);
            } else if (screen->presence == 2) {
                if (func_L39_006DA680(D_L39_0024D760->channels, screen->worldId, D_L39_00248FD0)) {
                    func_L39_006BD408(*(void **)(D_001DC204_sda + 0xE0), screen->worldId);
                    D_L39_00247914->nextScreen = 0x1F;
                }
            }
            return 1;
        case 3: {
            *(PlayerDetailsActiveRef *)settings = D_L39_00248FD8;
            func_L39_00687450(D_L39_00247914, D_L39_00248FD0, &settings[1], 0, 0x3E, 0, 0);
            if (settings[1] != 0) {
                if (func_L39_006D9E68(D_001E2050_sda->accounts, screen->accountId, settings, 0) != 0) {
                    u8 *manager = D_001DC204_sda;
                    func_L39_006872E8(manager, func_00381FF0(0x184E), D_L39_00249018, 4, 0.6f, 0);
                }
            }
            return 1;
        }
        case 4: {
            PlayerDetailsMenuStack *target;

            entry = 0;
            if (buddies->active && buddies->currentGroup >= 0) {
                entry = &buddies->entries[buddies->currentGroup];
            }
            if (entry->count < 0x40) {
                screen->items[4]->methods->changeState(screen->items[4], 2, 0);
                screen->items[6]->methods->changeState(screen->items[6], 2, 0);
                func_L39_006CDC30(buddies, screen->accountId);
                screen->requestIgnore = 1;
                screen->requestBuddies = 1;
                return 1;
            }
            func_00120048(settings, D_L39_00249020);
            target = D_L39_00247914;
            func_L39_006872E8(target, func_00381FF0(0x184D), settings, 4, 0.6f, 0);
            return 0;
        }
        case 5:
            screen->items[5]->methods->changeState(screen->items[5], 2, 0);
            func_L39_006CDDB0(buddies, screen->accountId);
            screen->requestIgnore = 1;
            screen->requestBuddies = 1;
            return 1;
        case 6:
            entry = 0;
            if (ignored->active && ignored->currentGroup >= 0) {
                entry = &ignored->entries[ignored->currentGroup];
            }
            if (entry->count < 0x1A) {
                screen->items[6]->methods->changeState(screen->items[6], 2, 0);
                screen->items[4]->methods->changeState(screen->items[4], 2, 0);
                func_L39_006D6210(ignored, screen->accountId);
            } else {
                PlayerDetailsMenuStack *target = D_L39_00247914;
                func_L39_006872E8(target, func_00381FF0(0x18D3), D_L39_00248FD0, 4, 0.6f, 0);
            }
            screen->requestIgnore = 1;
            screen->requestBuddies = 1;
            return 1;
        case 7:
            screen->items[7]->methods->changeState(screen->items[7], 2, 0);
            func_L39_006D6398(ignored, screen->accountId);
            screen->requestIgnore = 1;
            screen->requestBuddies = 1;
            return 1;
        case 8: {
            if (clanService->clanId < 0 || clanService->isLeader == 0) {
                return 1;
            }
            screen->items[8]->methods->changeState(screen->items[8], 0, 0);
            screen->items[9]->methods->changeState(screen->items[9], 2, 0);
            func_00120048(settings, D_L39_00249028, clanService->clanName);
            func_L39_006CFEA8(clanService, screen->accountId, settings);
            screen->clanPending = 1;
            screen->requestClan = 1;
            return 1;
        }
        case 9:
            if (clanService->clanId < 0 || clanService->isLeader == 0) {
                return 1;
            }
            screen->items[8]->methods->changeState(screen->items[8], 2, 0);
            screen->items[9]->methods->changeState(screen->items[9], 0, 0);
            func_L39_006D0078(clanService, screen->accountId);
            screen->clanPending = 1;
            screen->requestClan = 1;
            return 1;
        case 10: {
            PlayerDetailsMenuStack *target;
            s32 game;

            if (clanService->clanId < 0 || clanService->isLeader == 0) {
                return 1;
            }
            func_00120048(settings, func_00381FF0(0x1038), screen->flag);
            target = D_L39_00247914;
            game = func_L39_006872E8(target, settings, func_00381FF0(0x1031), 3, 0.6f, 0);
            if (game == 1) {
                func_00120048(message, D_L39_00249030, 0x4D, func_00381FF0(0x1732));
                func_L39_006D9E68(D_L39_0024D760->accounts, screen->accountId, message, 1);
                screen->items[10]->methods->changeState(screen->items[10], 0, 0);
                screen->items[8]->methods->changeState(screen->items[8], 2, 0);
                func_L39_006D0228(clanService, screen->accountId);
                screen->clanPending = game;
                screen->requestClan = game;
            }
            return 1;
        }
        }
    }
    if (event == 5) {
        func_L39_00688340(0x17, 0, 0);
    }
    if (screen->focus != -1) {
        widget = screen->items[screen->focus];
        widget->methods->getPosition(widget, &fx, &fy);
        first = -1;
        last = -1;
        for (i = 2; i < 11; i++) {
            if ((state = screen->items[i]->state) == 3 || state == 4 || state == 5) {
                if (first == -1) {
                    first = i;
                }
                last = i;
            }
        }
        flags = screen->focus != first;
        if (screen->focus != last) {
            flags |= 2;
        }
        func_L39_0068A2D0(screen, flags, 3, 3, fx, fy);
    }
    return 0;
}
/* localdecomp:end func_L39_006B48C8 */
