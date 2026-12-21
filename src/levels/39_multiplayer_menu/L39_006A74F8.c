#include "common.h"

typedef struct S_006A5FE0 {
    u8 pad0[0x2B1];
    u8 f2B1;
    u8 pad1[6];
    s32 f2B8;
    s32 f2BC[576];
    s32 fBBC[1];
} S_006A5FE0;

typedef struct S_006A6108 {
    u8 pad0[0xCBC];
    u8 f_CBC;
    u8 pad1[7];
    s32 f_CC4;
    s32 f_CC8[1];
    u8 pad2[0x8FC];
    s32 f_15C8[1];
} S_006A6108;

typedef struct S_L39_006A6078 {
    u8 pad0[0x16CC];
    s32 f16CC;
    s32 f16D0[11];
    s32 f16FC[1];
} S_L39_006A6078;

/* localdecomp:start func_L39_006A74F8 */
typedef struct ResultsWidgetMethods {
    u8 pad0[0x44];
    void (*setTextOffset)(void *, s32, f32, f32);
} ResultsWidgetMethods;

typedef struct ResultsWidget {
    u8 pad0[0x60];
    ResultsWidgetMethods *methods;
} ResultsWidget;

typedef struct ResultsBytesRef {
    u8 bytes[0x16];
} ResultsBytesRef;

typedef struct ResultsAccountIdsData {
    u8 pad0[0x150];
    s32 accountIds[8];
    u8 pad1[0x17C - 0x170];
    s16 level;
    u8 pad2[0x188 - 0x17E];
    ResultsBytesRef options;
} ResultsAccountIdsData;

typedef struct ResultsMenuStack {
    u8 pad0[0x94];
    s32 createPage;
    u8 pad1[0xE0 - 0x98];
    s32 cityPage;
    u8 pad2[0x284 - 0xE4];
    s32 nextScreen;
} ResultsMenuStack;

typedef struct ResultsAccountData {
    u8 pad0[0x30];
    s32 *account;
    u8 pad1[8];
    s32 games;
    u8 pad2[8];
    s32 accounts;
    s32 channels;
} ResultsAccountData;

typedef struct ResultsLocalPlayersData {
    u8 pad0[0xC];
    s32 localPlayers;
    u8 pad1[8];
    s32 team;
    u8 pad2[0x18];
    s32 accountId;
    u8 pad3[0x40];
    s32 channelId;
    u8 pad4[0x82];
    u8 password[0x72];
    s32 offline;
    s32 gameType;
    u8 pad5[0x634 - 0x178];
    s32 joinError;
} ResultsLocalPlayersData;

typedef struct ResultsPromptData {
    u8 pad0[0x114];
    ResultsWidget *prompt;
    u8 pad1[0x470 - 0x118];
    s32 inviter;
    u8 canOfferRematch;
    u8 pad2[3];
    s32 rematchWorld;
    u8 pad3[4];
    s32 joinOption;
    u8 pad4[8];
    s32 rematchDelay;
    u8 leaving;
} ResultsPromptData;

extern ResultsAccountData *D_L39_0024D760;
extern ResultsMenuStack *D_L39_00247914;
extern ResultsAccountIdsData *D_L39_00241640;
extern s32 *D_L39_00241120;
extern ResultsBytesRef D_L39_00241648 __attribute__((section(".sdata")));
extern ResultsLocalPlayersData D_001A5CD0;
extern f32 D_L39_004B04E0[];
extern u8 D_L39_002488C0[];
extern u8 D_L39_002488C8[];
extern u8 D_L39_002488D0[];

extern void func_L39_006A8138(void *, s32);
extern s32 func_L39_0068AEF8(void *, s32);
extern void func_00199050(void);
extern s32 func_L39_006D40B0(s32);
extern s32 func_L39_006DA680(s32, s32, s32);
extern void func_L39_006BD408(s32, s32);
extern void func_L39_00688340(s32, s32, s32);
extern void func_L39_0069B960(s32, s32, s32, s32, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern void func_L39_006D9E68(s32, s32, u8 *, s32);
extern s32 func_L39_006D34D8(s32, s32, u8 *, s32, s32, s32);
extern s32 func_00381FF0(s32);
extern void func_L39_006872E8(ResultsMenuStack *, void *, void *, s32, s32, f32);
extern void func_L39_0059A578(s32, s32);
extern void func_L39_006A7928(void);

/* mp_results_input: (screen, event) Send rematch invitations, follow the new host or return to
 * the lobby. Count down 30 frames before recreating a game. Return 1 for a handled event, 0
 * otherwise. */
s32 func_L39_006A74F8(ResultsPromptData *screen, s32 event) {
    u8 invitation[0x10];
    s32 i;
    s32 accountId;
    s32 mapId;
    ResultsLocalPlayersData *network;
    ResultsLocalPlayersData *hostNet;
    ResultsLocalPlayersData *joinNet;
    ResultsMenuStack *manager;
    ResultsAccountData *lobby;
    s32 choice;
    ResultsMenuStack *errorMenu;
    s32 hostCity;
    s32 joinCity;

    func_L39_006A8138(screen, 0);
    screen->prompt->methods->setTextOffset(screen->prompt, 1, D_L39_004B04E0[0], 0.0f);
    if (func_L39_0068AEF8(screen, event) != 1) {
        /* Give the invitation time to reach the other consoles before leaving. */
        if (screen->rematchDelay) {
            if (--screen->rematchDelay == 0) {
                /* A rematch reuses the 0x16 option bytes from the previous match. */
                D_L39_00241648 = D_L39_00241640->options;
                func_00199050();
                func_L39_006D40B0(D_L39_0024D760->games);
                hostCity = D_L39_00247914->cityPage;
                hostNet = &D_001A5CD0;
                func_L39_006DA680(D_L39_0024D760->channels, hostNet->channelId, 0);
                func_L39_006BD408(hostCity, hostNet->channelId);
                D_L39_00247914->nextScreen = 0xC;
            }
        } else {
            network = &D_001A5CD0;
            if (network->offline == 0) {
                manager = D_L39_00247914;
                lobby = D_L39_0024D760;
                if (event == 7) {
                    if (network->gameType == 0) {
                        if (screen->canOfferRematch && screen->inviter == -1) {
                            func_L39_00688340(4, 0, 0);
                            func_L39_0069B960(manager->createPage, 4, -1, -1, -1);
                            func_00120048(invitation, D_L39_002488C8, 0x52, *D_L39_0024D760->account);
                            for (i = 0; i < 8; i++) {
                                accountId = D_L39_00241640->accountIds[i];
                                if (accountId != -1 && D_001A5CD0.accountId != accountId) {
                                    func_L39_006D9E68(D_L39_0024D760->accounts, accountId, invitation, 1);
                                }
                            }
                            screen->rematchDelay = 0x1E;
                        } else if (screen->rematchWorld >= 0) {
                            func_L39_00688340(4, 0, 0);
                            func_00199050();
                            func_L39_006D40B0(lobby->games);
                            joinCity = D_L39_00247914->cityPage;
                            joinNet = &D_001A5CD0;
                            func_L39_006DA680(D_L39_0024D760->channels, joinNet->channelId, 0);
                            func_L39_006BD408(joinCity, joinNet->channelId);
                            if (func_L39_006D34D8(lobby->games, screen->rematchWorld, joinNet->password, joinNet->localPlayers, joinNet->team, screen->joinOption)) {
                                D_L39_00247914->nextScreen = 0x21;
                            } else if (joinNet->joinError == 1) {
                                errorMenu = D_L39_00247914;
                                func_L39_006872E8(errorMenu, (void *)func_00381FF0(0x12F5), D_L39_002488C0, 4, 0, 0.6f);
                            } else if (errorMenu = D_L39_00247914, joinNet->joinError == 3) {
                                func_L39_006872E8(errorMenu, (void *)func_00381FF0(0x12F6), D_L39_002488C0, 4, 0, 0.6f);
                            } else {
                                func_L39_006872E8(errorMenu, (void *)func_00381FF0(0x1FCF), D_L39_002488D0, 4, 0, 0.6f);
                            }
                        }
                    } else {
                        mapId = D_L39_00241640->level;
                        if (*D_L39_00241120 >= 2 && mapId <= 0x2D) {
                            mapId += 10;
                        }
                        func_L39_0059A578(mapId, 0);
                    }
                    return 1;
                }
            }
            if (screen->leaving) {
                choice = func_00381FF0(0x173A);
                func_L39_006872E8(D_L39_00247914, D_L39_002488C0, (void *)choice, 4, 0, 0.6f);
                screen->leaving = 0;
            } else {
                if (event != 5) {
                    return 0;
                }
                func_L39_006A7928();
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L39_006A74F8 */
