#include "common.h"

/* localdecomp:start func_L39_006A3AB0 */
typedef struct GameInfoWidget GameInfoWidget;
typedef struct GameInfoWidgetMethods {
    u8 pad0[0x20];
    void (*changeState)(GameInfoWidget *, s32, s32);
    void (*setText)(GameInfoWidget *, void *);
    u8 pad28[0x18];
    void (*setFont)(GameInfoWidget *, s32);
    u8 pad44[0x34];
    s32 (*choiceCount)(GameInfoWidget *);
    u8 pad7C[4];
    void (*listAction)(GameInfoWidget *, s32);
    void (*setListMode)(GameInfoWidget *, s32);
    void (*setSelection)(GameInfoWidget *, s32);
    s32 (*getSelection)(GameInfoWidget *);
    u8 pad90[0xC];
    s32 (*getRowPosition)(GameInfoWidget *, f32 *, f32 *);
    void (*getRowSize)(GameInfoWidget *, f32 *, f32 *);
    u8 padA4[4];
    void (*setNumber)(GameInfoWidget *, s32);
    s32 (*getNumber)(GameInfoWidget *);
} GameInfoWidgetMethods;
struct GameInfoWidget { u8 pad[0x60]; GameInfoWidgetMethods *methods; };
typedef struct GameInfoValidData { u8 pad[0x30]; s32 valid; } GameInfoValidData;
typedef struct GameInfoScreen {
    u8 pad0[0x110];
    GameInfoWidget *items[21];
    GameInfoWidget *roster;
    GameInfoWidget *localPlayers;
    GameInfoWidget *item23;
    u8 pad170[0x290 - 0x170];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 worldId;
    s32 needsPassword;
    s32 channelId;
    s32 joinOption;
    GameInfoValidData *listing;
    s32 playerCount;
    s32 capacity;
    u8 pad2C4[0xC];
    s32 accounts[8];
    u8 pad2F0[0x24];
    s32 lastAction;
    u8 weapons[8];
    s32 mode;
    s32 minutes;
    s32 killLimit;
    s32 captures;
    u8 vehicles;
    u8 pad331[3];
    s32 style;
    s32 teams;
    u8 option26;
    u8 option27;
    u8 option25;
    u8 option28;
} GameInfoScreen;
typedef struct GameInfoMenuStack { u8 pad[0xD0]; void *playerDetails; u8 padD4[0x284 - 0xD4]; s32 nextScreen; } GameInfoMenuStack;
typedef struct GameInfoIdRef { s32 id; } GameInfoIdRef;
typedef struct GameInfoSCtx { u8 data[0x1E0]; } GameInfoSCtx;
typedef struct GameInfoClanData { u8 pad[0x38]; GameInfoIdRef *clan; void *games; u8 pad40[0xC]; GameInfoIdRef *channels; } GameInfoClanData;

extern void *func_00381FF0(s32);
extern void *func_L39_006CC120(void *);
extern s32 func_L39_006CC350(GameInfoSCtx *, s32);
extern void func_L39_006CC158(GameInfoSCtx *, s32);
__asm__(".extern D_L39_0024D760, 16");
extern GameInfoClanData *D_L39_0024D760;
extern GameInfoMenuStack *D_001DC204_sda;
__asm__(".extern D_L39_00247914, 16");
extern GameInfoMenuStack *D_L39_00247914;
extern u8 D_001A5CD0[];
extern u8 D_L39_00248698[];
extern u8 D_L39_00248788[];
extern void func_L39_006A4510(GameInfoScreen *, s32);
extern s32 func_L39_0068AEF8(void *, s32);
extern void func_L39_00688340(s32, s32, s32);
extern void func_L39_0068B2F8(void *, s32, s32);
extern void func_L39_005F1718(void);
extern s32 func_L39_006DA680(GameInfoIdRef *, s32, s32);
extern void func_L39_006CC4F8(void *, void *);
extern s32 func_L39_00687450(void *, void *, u8 *, s32, s32, s32, s32);
extern s32 func_L39_006D34D8(void *, s32, u8 *, s32, s32, s32);
extern s32 func_L39_006872E8(void *, void *, void *, s32, s32, f32);
extern void func_L39_006B5288(void *, s32, s32);
extern void func_L39_00687640(void *, s32, s32, s32, u8, s32, s32, u8 *, u8, u8, u8, u8, s32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);
extern s32 func_L39_005C4350(void);
extern void func_L39_006A50F8(GameInfoScreen *);

/* isPlayer_006A3AB0: (ply, id) Return success if already in the channel, otherwise return the
 * join result. */
static __inline__ s32 isPlayer_006A3AB0(GameInfoIdRef *ply, s32 id) {
    return ply->id == id ? 1 : func_L39_006DA680(ply, id, 0);
}

/* mp_game_info_input: (screen, event) Browse players and rules or join the selected world. Ask
 * for a password when required and enter staging on success. Return 1 for a handled event, 0
 * otherwise. */
s32 func_L39_006A3AB0(GameInfoScreen *screen, s32 event) {
    u8 password[16];
    u8 prompt[16];
    GameInfoSCtx settings;
    f32 value[4];
    s32 focus;
    s32 forceRefresh = 0;

    if (event == 6 || (screen->focus == 0x17 && event == 7)) {
        forceRefresh = 1;
    }
    func_L39_006A4510(screen, forceRefresh);
    if (screen->listing == 0 || screen->listing->valid == 0) {
        if (*(s32 *)(D_001A5CD0 + 0x2E0) < 10) {
            GameInfoMenuStack *menuStack = D_001DC204_sda;
            func_L39_006872E8(menuStack, func_00381FF0(0x131F), D_L39_00248698, 4, 0, 0.6f);
        }
        D_L39_00247914->nextScreen = 0x2C;
        return 1;
    }
    if (func_L39_0068AEF8(screen, event) == 1) {
        return 1;
    }
    if (event == 2) {
        func_L39_00688340(3, 0, 0);
        focus = screen->focus;
        if (focus == 0x14) {
            func_L39_0068B2F8(screen, 0x16, 0);
        } else if (focus == 0x16) {
            func_L39_0068B2F8(screen, 0x17, 0);
        } else if (focus == 0x17) {
            func_L39_0068B2F8(screen, 0x14, 0);
        }
        return 1;
    }
    if (event == 1) {
        func_L39_00688340(3, 0, 0);
        focus = screen->focus;
        if (focus == 0x14) {
            func_L39_0068B2F8(screen, 0x17, 0);
        } else if (focus == 0x16) {
            func_L39_0068B2F8(screen, 0x14, 0);
        } else if (focus == 0x17) {
            func_L39_0068B2F8(screen, 0x16, 0);
        }
        return 1;
    }
    if (event == 3 || event == 4) {
        func_L39_00688340(3, 0, 0);
        if (screen->focus == 0x13) {
            func_L39_0068B2F8(screen, screen->lastAction, 0);
        } else {
            screen->lastAction = screen->focus;
            func_L39_0068B2F8(screen, 0x13, 0);
        }
        return 1;
    }
    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        func_L39_005F1718();
        focus = screen->focus;
        if (focus == 0x14 && screen->playerCount != 0) {
            screen->roster->methods->listAction(screen->roster, 1);
            screen->roster->methods->changeState(screen->roster, 3, 0);
            func_L39_0068B2F8(screen, 0x15, 0);
            screen->roster->methods->setListMode(screen->roster, 1);
            screen->roster->methods->setSelection(screen->roster, 0);
            return 1;
        }
        if (focus == 0x17) {
            GameInfoClanData *lobby = D_L39_0024D760;
            void *game = lobby->games;
            GameInfoIdRef *channels = lobby->channels;
            s32 localPlayers;
            s32 otherClan;
            GameInfoMenuStack *manager;

            screen->item23->methods->setText(screen->item23, func_00381FF0(0x1184));
            screen->item23->methods->setFont(screen->item23, 1);
            if (~screen->channelId == 0 || isPlayer_006A3AB0(channels, screen->channelId)) {
            otherClan = 0;
            localPlayers = screen->localPlayers->methods->getNumber(screen->localPlayers);
            prompt[0] = 0;
            password[0] = 0;
            if (screen->listing != 0) {
                func_L39_006CC120(&settings);
                func_L39_006CC4F8(&settings, screen->listing);
                if (func_L39_006CC350(&settings, 0xC) == 2) {
                    otherClan = lobby->clan->id != func_L39_006CC350(&settings, 0xD);
                }
                func_L39_006CC158(&settings, 2);
            }
            if (screen->needsPassword == 1) {
                manager = D_L39_00247914;
                func_L39_00687450(manager, func_00381FF0(0x1183), password, 0, 0x11, 1, 0);
            }
            D_001A5CD0[0xAA] = localPlayers >= 2;
            if (func_L39_006D34D8(game, screen->worldId, password, localPlayers, otherClan, screen->joinOption)) {
                D_001DC204_sda->nextScreen = 0x21;
            } else {
            if (*(s32 *)(D_001A5CD0 + 0x634) == 1 || screen->playerCount == screen->capacity) {
                manager = *(s32 *)(D_001A5CD0 + 0x634) == 1 ? D_001DC204_sda : D_L39_00247914;
                func_L39_006872E8(manager, func_00381FF0(0x12F5), D_L39_00248698, 4, 0, 0.6f);
            } else if (*(s32 *)(D_001A5CD0 + 0x634) == 3) {
                manager = D_L39_00247914;
                func_L39_006872E8(manager, func_00381FF0(0x12F6), D_L39_00248698, 4, 0, 0.6f);
            } else if (screen->needsPassword == 1) {
                manager = D_001DC204_sda;
                func_L39_006872E8(manager, func_00381FF0(0x18C3), D_L39_00248698, 4, 0, 0.6f);
            } else {
                manager = D_001DC204_sda;
                func_L39_006872E8(manager, func_00381FF0(0x1FCF), D_L39_00248788, 4, 0, 0.6f);
            }
            screen->item23->methods->setText(screen->item23, func_00381FF0(0xF8C));
            screen->item23->methods->setFont(screen->item23, 0);
            }
            } else {
                manager = D_001DC204_sda;
                func_L39_006872E8(manager, func_00381FF0(0x1326), D_L39_00248788, 4, 0, 0.6f);
                screen->item23->methods->setText(screen->item23, func_00381FF0(0xF8C));
                screen->item23->methods->setFont(screen->item23, 0);
            }
            return 1;
        } else if (focus == 0x15) {
            u32 selection = screen->roster->methods->getSelection(screen->roster);
            if (selection < 8 && D_001DC204_sda->playerDetails != 0) {
                func_L39_006B5288(D_001DC204_sda->playerDetails, screen->accounts[selection], 0);
                D_L39_00247914->nextScreen = 0x1B;
            }
            return 1;
        } else if (focus == 0x13) {
            func_L39_00687640(D_L39_00247914, screen->mode, screen->minutes, screen->killLimit, screen->vehicles,
                              screen->captures, screen->style, screen->weapons, screen->option26, screen->option27,
                              screen->option25, screen->option28, screen->teams != 0);
            return 1;
        }
    }
    if (event == 5 && screen->focus == 0x15) {
        screen->roster->methods->listAction(screen->roster, 0);
        screen->roster->methods->changeState(screen->roster, 2, 0);
        func_L39_0068B2F8(screen, 0x14, 0);
        return 1;
    }
    if (screen->focus == 0x15) {
        s32 arrows = 3;
        s32 playerIndex;
        s32 last;

        screen->roster->methods->getRowPosition(screen->roster, &value[0], &value[1]);
        screen->items[screen->focus]->methods->getRowSize(screen->items[screen->focus], &value[2], &value[3]);
        func_L39_00689F00(screen, 0, 3, 3, value[0] + value[2] * 0.5f, value[1], value[2] * 1.228f, value[3], 0.004f, 1.225f);
        playerIndex = screen->items[screen->focus]->methods->getSelection(screen->items[screen->focus]);
        last = screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1;
        if (playerIndex == 0) {
            arrows = last ? 2 : 0;
        } else if (playerIndex == screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1) {
            arrows = 1;
        }
        func_L39_0068A2D0(screen, arrows, 3, 3, value[0] + value[2] * 0.5f + 0.033f, value[1]);
    } else {
        focus = screen->focus;
        if (focus == 0x14) {
            value[0] = 0.489f; value[1] = 0.334f; value[2] = 0.37f; value[3] = 0.04f;
        } else if (focus == 0x16) {
            value[2] = 0.37f; value[3] = 0.0378f; value[0] = 0.49f; value[1] = 0.791f;
        } else if (focus == 0x17) {
            value[2] = 0.37f; value[3] = 0.035f; value[0] = 0.49f; value[1] = 0.837f;
        } else if (focus == 0x13) {
            value[2] = 0.37f; value[3] = 0.0425f; value[0] = 0.076f; value[1] = 0.831f;
        }
        func_L39_00689F00(screen, 0, 3, 3, value[0], value[1], value[2], value[3], 0.1f, 0.1f);
        func_L39_0068A2D0(screen, 0, 1, 3, value[0] + 0.033f, value[1]);
    }
    if (screen->localPlayers->methods->getNumber(screen->localPlayers) == 2 && func_L39_005C4350() == 1) {
        screen->localPlayers->methods->setNumber(screen->localPlayers, 1);
    }
    func_L39_006A50F8(screen);
    return 0;
}
/* localdecomp:end func_L39_006A3AB0 */
