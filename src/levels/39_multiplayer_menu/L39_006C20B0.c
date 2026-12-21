#include "common.h"

/* localdecomp:start func_L39_006C20B0 */
typedef struct StagingWidget StagingWidget;
typedef struct {
    char pad0[0x1C];
    void (*setState)(StagingWidget *, s32, s32);
    s32 (*changeState)(StagingWidget *, s32, s32);
    void (*setText)(StagingWidget *, void *);
    void (*setPosition)(StagingWidget *, f32, f32);
    char pad2C[0x24];
    s32 (*setColor)(StagingWidget *, s32);
} StagingWidgetMethods;
struct StagingWidget {
    char pad0[0x60];
    StagingWidgetMethods *methods;
};

typedef struct {
    char name[8][16];
    char pad80[0x40];
    s16 skins[8];
    s16 teams[8];
    s16 clients[8];
    s16 slotStates[8];
    char pad100[0x10];
    f32 rating[8];
    f32 deviation[8];
    char pad150[0x4E];
    u8 voiceMask;
} StagingSkinsData;

typedef struct {
    char pad0[8];
    s32 clientId;
    char padC[0x124];
    s32 playerCount;
    char pad134[4];
    s32 reservedA;
    s32 reservedB;
    char pad140[0x28];
    u8 isHost;
} StagingClientIdData;

__asm__(".extern D_L39_00241640, 16");
extern u8 *D_L39_00241640;
extern StagingClientIdData D_001A5CD0_006C20B0 __attribute__((section(".data")));
extern u8 D_L39_00249560[];
extern u8 D_L39_00249550[];
extern f32 D_L39_00249578[] __attribute__((section(".sdata")));
extern s32 D_L39_004B1710[];
extern s32 D_001E0434_sda;

extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_00381FF0(s32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, u32, s32);
extern s32 func_0019CB38(s32);
extern s32 func_L39_006DF598(f32, f32);
extern void func_L39_0068B2F8(void *, s32, s32);
extern u32 func_L39_0066C788(s32);

typedef struct {
    char pad0[0x110];
    StagingWidget *items[0x50];
    char pad250[0x66];
    u8 firstUpdate;
    char pad2B7[0x11];
    u8 highlightLocal[2];
    char pad2CA[0x2E];
    s32 maxPlayers;
} StagingScreen;

/* mp_staging_fill_rows: (page) Compact occupied slots into rows with names, voice, skill, team
 * and readiness. Append host reservations and hide unused rows. */
void func_L39_006C20B0(void *page) {
    StagingScreen *screen = page;
    u8 buffer[32];
    s32 i;
    s32 row;
    s32 j;
    s32 k;
    s32 localIndex;
    s32 isLocal;
    s32 skill;
    f32 iconOffset;
    f32 y;
    StagingWidget *item;

    if (D_L39_00241640 == 0) {
        return;
    }
    func_00120048(buffer, D_L39_00249560, func_00381FF0(0x1332), D_001A5CD0_006C20B0.playerCount, screen->maxPlayers);
    row = 0;
    localIndex = -1;
    item = screen->items[7];
    item->methods->setText(item, buffer);
    item = screen->items[0xD];
    item->methods->setState(item, 0, 0);
    item = screen->items[0xE];
    item->methods->setState(item, 0, 0);
    for (i = 0; i < 8; i++) {
        isLocal = D_001A5CD0_006C20B0.clientId == ((StagingSkinsData *)D_L39_00241640)->clients[i];
        localIndex += isLocal;
        if (((StagingSkinsData *)D_L39_00241640)->clients[i] == -1) {
            continue;
        }
        screen->items[row + 0xF]->methods->setText(screen->items[row + 0xF], ((StagingSkinsData *)D_L39_00241640)->name[i]);
        screen->items[row + 0xF]->methods->changeState(screen->items[row + 0xF], (D_001A5CD0_006C20B0.isHost || isLocal) ? 3 : 1, 0);
        for (j = 0; j < 8; j++) {
            if (((StagingSkinsData *)D_L39_00241640)->clients[i] == ((StagingSkinsData *)D_L39_00241640)->clients[j]) {
                break;
            }
        }
        if (i == j && (((StagingSkinsData *)D_L39_00241640)->voiceMask >> ((StagingSkinsData *)D_L39_00241640)->clients[i]) & 1) {
            screen->items[row + 0x37]->methods->changeState(screen->items[row + 0x37], 1, 0);
            if (func_0019CB38(((StagingSkinsData *)D_L39_00241640)->clients[i])) {
                screen->items[row + 0x37]->methods->setColor(screen->items[row + 0x37], 0x706EC8FF);
            } else {
                screen->items[row + 0x37]->methods->setColor(screen->items[row + 0x37], 0x386EC8FF);
            }
        } else {
            screen->items[row + 0x37]->methods->changeState(screen->items[row + 0x37], 0, 0);
        }
        screen->items[row + 0x47]->methods->changeState(screen->items[row + 0x47], 1, 0);
        screen->items[row + 0x3F]->methods->changeState(screen->items[row + 0x3F], 1, 0);
        screen->items[row + 0x4F]->methods->changeState(screen->items[row + 0x4F], 1, 0);
        screen->items[row + 0x57]->methods->changeState(screen->items[row + 0x57], ((StagingSkinsData *)D_L39_00241640)->slotStates[i] >= 6, 0);
        skill = func_L39_006DF598(((StagingSkinsData *)D_L39_00241640)->rating[i], ((StagingSkinsData *)D_L39_00241640)->deviation[i]);
        if (skill & 1) {
            /* Shift by half a column to center an odd number of icons. */
            iconOffset = (D_L39_00249578[2] - D_L39_00249578[1]) * 0.5f;
        } else {
            iconOffset = 0.0f;
        }
        screen->items[row + 0x17]->methods->changeState(screen->items[row + 0x17], skill > 0, 0);
        screen->items[row + 0x1F]->methods->changeState(screen->items[row + 0x1F], skill >= 2, 0);
        screen->items[row + 0x27]->methods->changeState(screen->items[row + 0x27], skill >= 3, 0);
        screen->items[row + 0x2F]->methods->changeState(screen->items[row + 0x2F], skill >= 4, 0);
        y = ((f32)row + 1.0f - 4.0f) * 0.412f / 9.0f + 0.648f;
        screen->items[row + 0x17]->methods->setPosition(screen->items[row + 0x17], D_L39_00249578[1] + iconOffset, y);
        screen->items[row + 0x1F]->methods->setPosition(screen->items[row + 0x1F], D_L39_00249578[2] + iconOffset, y);
        screen->items[row + 0x27]->methods->setPosition(screen->items[row + 0x27], D_L39_00249578[3] + iconOffset, y);
        screen->items[row + 0x2F]->methods->setPosition(screen->items[row + 0x2F], D_L39_00249578[4] + iconOffset, y);
        if (isLocal) {
            screen->items[row + 0xF]->methods->setColor(screen->items[row + 0xF], func_0038DBD8(0.4f, 0x8066CCFF, 0x8000FF00));
            if (screen->firstUpdate) {
                func_L39_0068B2F8(screen, row + 0xF, 0);
                screen->firstUpdate = 0;
            }
            if (screen->highlightLocal[localIndex]) {
                f32 pulse = func_0038D0B0((f32)(D_001E0434_sda % 45) / 45.0f * 6.2831855f - 3.1415927f);
                s32 color = func_0038DBD8(pulse * 0.5f + 0.5f, 0x706EC8FF, -1);
                screen->items[localIndex + 0xD]->methods->setColor(screen->items[localIndex + 0xD], color);
                screen->items[localIndex + 0xD]->methods->setState(screen->items[localIndex + 0xD], 1, 0);
                screen->items[localIndex + 0xD]->methods->setPosition(screen->items[localIndex + 0xD], D_L39_00249578[9], y);
            }
        } else {
            screen->items[row + 0xF]->methods->setColor(screen->items[row + 0xF], 0x8066CCFF);
        }
        screen->items[row + 0x47]->methods->setColor(screen->items[row + 0x47], func_L39_0066C788(((StagingSkinsData *)D_L39_00241640)->teams[i]));
        screen->items[row + 0x3F]->methods->setColor(screen->items[row + 0x3F], 0x8066CCFF);
        screen->items[row + 0x4F]->methods->setText(screen->items[row + 0x4F], (void *)func_00381FF0(D_L39_004B1710[((StagingSkinsData *)D_L39_00241640)->skins[i]]));
        row++;
    }
    /* Occupied slots come first. Only the host appends reserved places. */
    if (row >= 8) {
        return;
    }
    if (D_001A5CD0_006C20B0.isHost == 1) {
        for (k = 0; k < D_001A5CD0_006C20B0.reservedA && row < 8; k++, row++) {
            screen->items[row + 0xF]->methods->changeState(screen->items[row + 0xF], 3, 0);
            screen->items[row + 0xF]->methods->setText(screen->items[row + 0xF], (void *)func_00381FF0(0x1668));
            screen->items[row + 0x37]->methods->changeState(screen->items[row + 0x37], 0, 0);
            screen->items[row + 0x47]->methods->changeState(screen->items[row + 0x47], 0, 0);
            screen->items[row + 0x3F]->methods->changeState(screen->items[row + 0x3F], 0, 0);
            screen->items[row + 0x4F]->methods->changeState(screen->items[row + 0x4F], 0, 0);
            screen->items[row + 0x57]->methods->changeState(screen->items[row + 0x57], 0, 0);
            screen->items[row + 0x17]->methods->changeState(screen->items[row + 0x17], 0, 0);
            screen->items[row + 0x1F]->methods->changeState(screen->items[row + 0x1F], 0, 0);
            screen->items[row + 0x27]->methods->changeState(screen->items[row + 0x27], 0, 0);
            screen->items[row + 0x2F]->methods->changeState(screen->items[row + 0x2F], 0, 0);
        }
        for (k = 0; k < D_001A5CD0_006C20B0.reservedB && row < 8; k++, row++) {
            screen->items[row + 0xF]->methods->changeState(screen->items[row + 0xF], 3, 0);
            screen->items[row + 0xF]->methods->setText(screen->items[row + 0xF], (void *)func_00381FF0(0x1667));
            screen->items[row + 0x37]->methods->changeState(screen->items[row + 0x37], 0, 0);
            screen->items[row + 0x47]->methods->changeState(screen->items[row + 0x47], 0, 0);
            screen->items[row + 0x3F]->methods->changeState(screen->items[row + 0x3F], 0, 0);
            screen->items[row + 0x4F]->methods->changeState(screen->items[row + 0x4F], 0, 0);
            screen->items[row + 0x57]->methods->changeState(screen->items[row + 0x57], 0, 0);
            screen->items[row + 0x17]->methods->changeState(screen->items[row + 0x17], 0, 0);
            screen->items[row + 0x1F]->methods->changeState(screen->items[row + 0x1F], 0, 0);
            screen->items[row + 0x27]->methods->changeState(screen->items[row + 0x27], 0, 0);
            screen->items[row + 0x2F]->methods->changeState(screen->items[row + 0x2F], 0, 0);
        }
    }
    for (; row < 8; row++) {
        screen->items[row + 0xF]->methods->setText(screen->items[row + 0xF], D_L39_00249550);
        screen->items[row + 0xF]->methods->changeState(screen->items[row + 0xF], 0, 0);
        screen->items[row + 0x37]->methods->changeState(screen->items[row + 0x37], 0, 0);
        screen->items[row + 0x47]->methods->changeState(screen->items[row + 0x47], 0, 0);
        screen->items[row + 0x3F]->methods->changeState(screen->items[row + 0x3F], 0, 0);
        screen->items[row + 0x4F]->methods->changeState(screen->items[row + 0x4F], 0, 0);
        screen->items[row + 0x57]->methods->changeState(screen->items[row + 0x57], 0, 0);
        screen->items[row + 0x17]->methods->changeState(screen->items[row + 0x17], 0, 0);
        screen->items[row + 0x1F]->methods->changeState(screen->items[row + 0x1F], 0, 0);
        screen->items[row + 0x27]->methods->changeState(screen->items[row + 0x27], 0, 0);
        screen->items[row + 0x2F]->methods->changeState(screen->items[row + 0x2F], 0, 0);
    }
}
/* localdecomp:end func_L39_006C20B0 */

/* localdecomp:start func_L39_006C2C40 */
__asm__(".extern D_L39_00241640, 16");
extern u8 *D_L39_00241640;
typedef struct {
    char pad0[0xE0];
    s16 clients[8];
    s16 slotStates[1];
} StagingClientsData;
extern StagingClientsData *D_001D5F30_sda;
extern s32 D_003D28BC __attribute__((section(".data")));

typedef struct {
    char pad0[0x128];
    s32 clock;
    char pad12C[4];
    s32 playerCount;
    char pad134[0x34];
    u8 isHost;
} StagingClockData;
extern StagingClockData D_001A5CD0 __attribute__((section(".data")));

typedef struct StagingWidget9 StagingWidget9;
typedef struct {
    void (*slots[32])(StagingWidget9 *, ...);
} StagingWidgetMethods8;
struct StagingWidget9 {
    char pad[0x60];
    StagingWidgetMethods8 *methods;
};

extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_00381FF0(s32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, u32, s32);
s32 func_L01_005170B8(s32, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689E58(void *, s32, u32, f32, f32);
extern s32 func_L39_006C4788(void *, s32);
extern s32 func_L39_006C46F0(void *, s32);


/* mp_staging_update_actions: (screen) Show the start countdown or the available host and player
 * commands. Pulse the reminder after 200 idle frames. */
void func_L39_006C2C40(u8 *screen) {
    u8 countdown[64];
    s32 row;
    s32 localSlot;
    s32 ready;

    if (D_L39_00241640 != 0 && *(s16 *)(D_L39_00241640 + 0xF0) >= 7) {
        s32 seconds;
        StagingWidget9 *item;
        item = *(StagingWidget9 **)(screen + 0x124);
        item->methods->slots[7](item, 0, 0);
        item = *(StagingWidget9 **)(screen + 0x11C);
        item->methods->slots[7](item, 2, 0);
        item = *(StagingWidget9 **)(screen + 0x11C);
        item->methods->slots[19](item, 0x40, 0);
        seconds = (*(s32 *)(D_L39_00241640 + 0x174) - D_001A5CD0.clock) / 1000 + 1;
        func_00120048(countdown, (u8 *)func_00381FF0(0x1876), seconds);
        item = *(StagingWidget9 **)(screen + 0x120);
        item->methods->slots[7](item, 1, 0);
        item = *(StagingWidget9 **)(screen + 0x120);
        item->methods->slots[16](item, 1);
        item = *(StagingWidget9 **)(screen + 0x120);
        item->methods->slots[19](item, 0x40, 1);
        item = *(StagingWidget9 **)(screen + 0x120);
        item->methods->slots[9](item, countdown);
    } else if (D_001A5CD0.isHost != 0) {
        StagingWidget9 *item;
        if (screen[0x2A8] != 0) {
            item = *(StagingWidget9 **)(screen + 0x120);
            item->methods->slots[8](item, 3, 0);
            item = *(StagingWidget9 **)(screen + 0x120);
            item->methods->slots[19](item, 0x40, 1);
        } else {
            item = *(StagingWidget9 **)(screen + 0x120);
            item->methods->slots[8](item, 2, 0);
            item = *(StagingWidget9 **)(screen + 0x120);
            item->methods->slots[19](item, 0x40, 0);
        }
        item = *(StagingWidget9 **)(screen + 0x124);
        item->methods->slots[7](item, 0, 0);
    } else {
        StagingWidget9 *item;
        item = *(StagingWidget9 **)(screen + 0x124);
        item->methods->slots[7](item, 3, 0);
        item = *(StagingWidget9 **)(screen + 0x124);
        item->methods->slots[19](item, 0x40, 1);
        item = *(StagingWidget9 **)(screen + 0x120);
        item->methods->slots[7](item, 0, 0);
    }

    if (D_001A5CD0.playerCount < *(s32 *)(screen + 0x2F8)) {
        StagingWidget9 *item;
        item = *(StagingWidget9 **)(screen + 0x11C);
        item->methods->slots[8](item, 3, 0);
        item = *(StagingWidget9 **)(screen + 0x11C);
        item->methods->slots[19](item, 0x40, 1);
    } else {
        StagingWidget9 *item;
        item = *(StagingWidget9 **)(screen + 0x11C);
        item->methods->slots[8](item, 2, 0);
        item = *(StagingWidget9 **)(screen + 0x11C);
        item->methods->slots[19](item, 0x40, 0);
    }

    row = *(s32 *)(screen + 0x290) - 0xF;
    if ((u32)row < 0x28) {
        StagingClientsData *settings;
        if (D_001A5CD0.isHost != 0 && (settings = D_001D5F30_sda) != 0 && settings->clients[row] == -1) {
            func_L39_00689D28(screen, func_00381FF0(0x1669));
        } else {
            func_L39_00689D28(screen, func_00381FF0(0x1254));
        }
    } else {
        func_L39_00689D28(screen, func_00381FF0(0x124));
    }

    ready = 0;
    localSlot = func_L39_006C4788(screen, 0);
    if (localSlot >= 0) {
        StagingClientsData *settings;
        s32 state;
        localSlot = func_L39_006C46F0(screen, localSlot);
        settings = (StagingClientsData *)D_L39_00241640;
        state = 0;
        if (settings != 0 && localSlot >= 0) {
            state = settings->slotStates[localSlot] == 6;
        }
        ready = state;
    }

    func_L39_00689E58(screen, ready ? func_00381FF0(0x16D9) : func_00381FF0(0x1102), 0x706EC8FF, 1.0f, 1.0f);

    if (*(s32 *)(screen + 0x2BC) > 0xC8 && !ready) {
        f32 pulse = func_0038D0B0((f32)((*(s32 *)(screen + 0x2BC) - 0xC8) % 45) / 45.0f * 6.2831855f - 3.1415927f);
        s32 color = func_0038DBD8(pulse * 0.5f + 0.5f, 0x706EC8FF, -1);
        func_L01_005170B8(D_003D28BC, color);
    } else if (*(s32 *)(screen + 0x2BC) == 0) {
        func_L01_005170B8(D_003D28BC, 0x706EC8FF);
    }
}
/* localdecomp:end func_L39_006C2C40 */

/* localdecomp:start func_L39_006C30A0 */
extern u8 *D_L39_0024D760;
__asm__(".extern D_L39_00240640, 16");
extern s32 D_L39_00240640;
__asm__(".extern D_L39_00241170, 16");
extern s32 D_L39_00241170[] __attribute__((section(".sdata")));
extern u8 D_00225780[];
extern u8 D_L39_00249550[];
extern u8 *D_L39_00247914;
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern s32 func_L39_00688340(s32, s32, s32);
extern void func_L39_006873F0(void *, void *, s32, s32);
extern void func_L39_006C38E0(u8 *, s32, s32);
extern void func_L39_006C4308(u8 *, s32, s32);
extern s32 func_L39_006C45C8(void *, s32, s32 *);
extern s32 func_L39_006C4788(void *, s32);
extern void func_L39_006D4ED8(void *, s32, void *, s32, s32, s32, void *);

/* the game-state block at D_001A5CD0 */
typedef struct {
    s32 network;
    s32 connection;
    u8 pad8[0x160];
    u8 isHost;
    u8 pad169[0x640 - 0x169];
    s32 msg[8];     /* 0x640: pending message target per slot, -1 = none */
    s32 msgArg[8];  /* 0x660 */
    s32 hasNotice;
    s32 noticeState;
    u32 noticePlayer;
} StagingNetworkData;

/* the lobby table at D_L39_00241640 */
typedef struct {
    u8 names[8][16];
    u8 clanTags[8][8];
    s16 skins[8];
    s16 teams[8];
    s16 clients[8];
    s16 slotStates[8];
    u8 pad100[0x78];
    s32 players;
} StagingClanTagsData;

typedef struct {
    s32 player;
    u8 localIndex;
    u8 flags;
    u8 state;
    char pad[0x11];
} StagingPlayerData;

/* game_006C30A0: Return the network state for the current match. */
static __inline__ StagingNetworkData *game_006C30A0(void) {
    return (StagingNetworkData *)&D_001A5CD0;
}

/* mp_staging_update_ready: (screen) Count ready slots for the host, service slot notices and
 * check local controllers. Return 1 when a change consumes the update, otherwise 0. */
s32 func_L39_006C30A0(u8 *screen) {
    void *game = *(void **)(D_L39_0024D760 + 0x3C);
    s32 i;
    s32 localIndex;
    s32 slot;
    u8 *pad;

    if (D_L39_00241640 == 0) {
        return 0;
    }
    if (game_006C30A0()->isHost != 0) {
            /* Slot zero belongs to the host. Other slots count only in state 6. */
            s32 readyCount = 1;
            s32 j;
            for (j = 1; j < 8; j++) {
                s32 *entry = &game_006C30A0()->msg[j];
                StagingClanTagsData *settings;
                if (*entry != -1) {
                    StagingPlayerData update;
                    update.state = game_006C30A0()->msgArg[j];
                    update.player = 0;
                    update.flags = 0;
                    update.localIndex = 0;
                    func_0014AD08(0x50, game_006C30A0()->connection, *entry, D_L39_00240640, 0x20, &update);
                    *entry = -1;
                }
                settings = (StagingClanTagsData *)D_L39_00241640;
                if (settings->clients[j] != -1 && settings->slotStates[j] == 6) {
                    readyCount++;
                }
            }
            screen[0x2A8] = readyCount == ((StagingClanTagsData *)D_L39_00241640)->players;
    }
    if (*(s32 *)(screen + 0x2B8) != 0) {
        if (game_006C30A0()->hasNotice != 0) {
            if (game_006C30A0()->noticeState == 2) {
                switch (*(s32 *)(screen + 0x2B8)) {
                case 1:
                    func_L39_006C38E0(screen, func_L39_006C4788(screen, 0), 0);
                    break;
                case 3:
                    func_L39_006C38E0(screen, func_L39_006C4788(screen, 1), 1);
                    break;
                case 2:
                    func_L39_006C38E0(screen, func_L39_006C4788(screen, 1), 0);
                    break;
                case 4:
                    func_L39_006873F0(D_L39_00247914, D_L39_00249550, 3, *(u32 *)(screen + 0x2CC) - 1 < 2);
                    break;
                case 5:
                    break;
                }
            }
            *(s32 *)(screen + 0x2B8) = 0;
            game_006C30A0()->hasNotice = 0;
        }
    } else {
        if (game_006C30A0()->hasNotice != 0 && game_006C30A0()->noticeState == 4) {
            u32 port = game_006C30A0()->noticePlayer;
            if (port < 2) {
                *(screen + port + 0x2C8) = 1;
            }
            game_006C30A0()->hasNotice = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        localIndex = -1;
        func_L39_006C45C8(screen, i, &localIndex);
        slot = func_L39_006C46F0(screen, i);
        if (localIndex < 0 || slot < 0) {
            continue;
        }
        if (localIndex == 0) {
            if (D_L39_00241170[0] == 0) {
                D_L39_00241170[0] = (s32)D_00225780;
            }
            pad = (u8 *)D_L39_00241170[localIndex];
        } else {
            if (D_L39_00241170[localIndex] != 0 && ((u8 *)D_L39_00241170[localIndex])[0x558] == 0) {
                StagingClanTagsData *settings = (StagingClanTagsData *)D_L39_00241640;
                s16 *states = settings->slotStates;
                s16 *entry = &states[slot];
                if (*entry == 6) {
                    if (game_006C30A0()->isHost != 0) {
                        *entry = 0;
                        func_L39_006D4ED8(game, localIndex, settings->names[slot], settings->skins[slot], settings->teams[slot], 0, settings->clanTags[slot]);
                    } else {
                        func_L39_006C4308(screen, 5, localIndex);
                    }
                }
                D_L39_00241170[localIndex] = 0;
            }
            if (D_L39_00241170[localIndex] == 0) {
                s32 port;
                for (port = 0; port < 8; port++) {
                    u8 *controller = D_00225780 + port * 0x5C0;
                    if ((controller[0x558] != 0 && (*(s32 *)(controller + 0x1C4) & 0x20)) || (*(s32 *)(controller + 0x1C4) & 0x40)) {
                        s32 found = 0;
                        s32 j;
                        for (j = 0; j < 4; j++) {
                            if (D_L39_00241170[j] == (s32)controller) {
                                found = 1;
                                break;
                            }
                        }
                        if (!found) {
                            D_L39_00241170[localIndex] = (s32)(D_00225780 + port * 0x5C0);
                            break;
                        }
                    }
                }
            }
            pad = (u8 *)D_L39_00241170[localIndex];
        }
        if (pad == 0) {
            continue;
        }
        if (*(s32 *)(pad + 0x1C4) & 0x20) {
            StagingClanTagsData *settings;
            s16 *entry;
            s16 *states;
            func_L39_00688340(4, 0, 0);
            settings = (StagingClanTagsData *)D_L39_00241640;
            states = settings->slotStates;
            entry = &states[slot];
            if (*entry == 6) {
                if (game_006C30A0()->isHost != 0) {
                    *entry = 0;
                    func_L39_006D4ED8(game, localIndex, settings->names[slot], settings->skins[slot], settings->teams[slot], 0, settings->clanTags[slot]);
                } else {
                    func_L39_006C4308(screen, 5, localIndex);
                }
            } else {
                *entry = 6;
                func_L39_006D4ED8(game, localIndex, settings->names[slot], settings->skins[slot], settings->teams[slot], 6, settings->clanTags[slot]);
            }
        }
        if (localIndex > 0 && (*(s32 *)(pad + 0x1C4) & 0x40)) {
            StagingClanTagsData *settings = (StagingClanTagsData *)D_L39_00241640;
            s16 *states = settings->slotStates;
            s16 *entry = &states[slot];
            if (*entry != 6) {
                func_L39_006C38E0(screen, i, 0);
            } else if (game_006C30A0()->isHost != 0) {
                *entry = 0;
                func_L39_006D4ED8(game, localIndex, settings->names[slot], settings->skins[slot], settings->teams[slot], 0, settings->clanTags[slot]);
                func_L39_006C38E0(screen, i, 0);
            } else {
                func_L39_006C4308(screen, 2, localIndex);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006C30A0 */

/* localdecomp:start func_L39_006C3670 */
/* DIVS: with --as ps2as the only difference is the two nops retail has before div.s (19 diff, all from that shift); the default assembler also turns the first D_001D5F30_sda load (lui in retail) into $gp (21). */
typedef struct {
    u8 name[8][16];
    u8 pad[0x60];
    s16 clients[8];
    u8 pad2[0x20];
    f32 rating[8];
    f32 deviation[8];
} StagingClientsData13;
extern u8 D_001A62C4[];
extern s32 func_L39_006CC238(s32, s32);
extern s32 func_L39_006DF598(f32, f32);
extern void func_L39_006CC2A8(s32, void *, s32);

/* mp_staging_update_skill: As host, average the occupied slots' skill icons and preserve the
 * upper flag in setting 3. */
void func_L39_006C3670(void) {
    u8 *network = (u8 *)&D_001A5CD0;
    s32 sum;
    s32 players;
    s32 i;
    s32 upperRange;
    s32 average;
    if (network[0x168] == 0 || D_001D5F30_sda == 0) {
        return;
    }
    sum = 0;
    players = 0;
    upperRange = func_L39_006CC238(3, *(s32 *)(network + 0x5F4)) >= 8;
    for (i = 0; i < 8; i++) {
        StagingClientsData13 *settings = (StagingClientsData13 *)D_001D5F30_sda;
        if (settings->clients[i] != -1) {
            players++;
            sum += func_L39_006DF598(settings->rating[i], settings->deviation[i]);
        }
    }
    if (players > 0) {
        average = (f32)sum / (f32)players;
        func_L39_006CC2A8(3, D_001A62C4, upperRange ? average + 8 : average);
    }
}
/* localdecomp:end func_L39_006C3670 */

/* localdecomp:start func_L39_006C3778 */
extern u8 *D_L39_0024D760;
extern u8 *D_L39_00247914;
extern u8 *D_001DC204_sda;
extern s32 *D_001D5A10_sda;
extern u8 D_L39_00249550[];
extern s32 func_00381FF0(s32);
extern s32 func_L39_006872E8(void *, void *, s32, s32, s32, f32);
extern s32 func_L39_006D40B0(void *);
extern void func_L39_006BD408(void *, s32);
extern void func_L39_005C1A60(s32, s32, s32);

/* mp_staging_leave: (screen, force, confirm, messageId) Optionally confirm departure and leave
 * for the hub or city. Return 0 for cancellation or an unforced failure, 1 on exit. */
s32 func_L39_006C3778(void *screen, s32 force, s32 confirm, s32 messageId) {
    void *game = *(void **)(D_L39_0024D760 + 0x3C);
    s32 channel;

    if (confirm != 0) {
        u8 *manager = D_L39_00247914;
        if (func_L39_006872E8(manager, D_L39_00249550, func_00381FF0(0x1643), 3, 0, 0.6f) != 1) {
            return 0;
        }
    }
    if (func_L39_006D40B0(game) == 0 && force == 0) {
        return 0;
    }
    *D_001D5A10_sda = 1;
    if (messageId >= 0) {
        u8 *manager = D_001DC204_sda;
        func_L39_006872E8(manager, D_L39_00249550, func_00381FF0(messageId), 4, 0, 0.6f);
    }
    channel = **(s32 **)(D_L39_0024D760 + 0x4C);
    if (channel == -1) {
        *(s32 *)(D_L39_00247914 + 0x284) = 0x19;
    } else {
        func_L39_006BD408(*(void **)(D_001DC204_sda + 0xE0), channel);
        *(s32 *)(D_L39_00247914 + 0x284) = 0x1F;
    }
    func_L39_005C1A60(0, 0, 0x400);
    func_L39_005C1A60(0, 0, 0x400);
    return 1;
}
/* localdecomp:end func_L39_006C3778 */

/* localdecomp:start func_L39_006C38E0 */
typedef struct StagingClanTagsData14 {
    u8 names[8][16];
    u8 clanTags[8][8];
    s16 skins[8];
    s16 teams[8];
    s16 clients[8];
    s16 slotStates[8];
    u8 pad100[0x80];
    s32 mode;
} StagingClanTagsData14;

extern u8 *D_L39_0024D760;
extern u8 *D_L39_00247914;
extern s32 D_L39_00241170[] __attribute__((section(".sdata")));
extern s32 D_L39_00240370[] __attribute__((section(".sdata")));
typedef struct { u8 pad0[0x50]; u8 unlocks; u8 pad51[0x1F0 - 0x51]; } StagingUnlocksData;
extern StagingUnlocksData D_001FC6B0[];
extern f32 D_L39_00249584;
extern s32 func_L39_006C45C8(void *, s32, s32 *);
extern s32 func_L39_006878F0(void *, s32 *, s32 *, s32, s32, s32, s32, s32, f32, f32);
extern void func_L39_006D4ED8(void *, s32, void *, s32, s32, s32, void *);

/* mp_staging_edit_player: (screen, row, useLocalPad) Open the team and skin picker for a local
 * row, respecting profile unlocks, and send the resulting slot update. */
void func_L39_006C38E0(u8 *screen, s32 row, s32 useLocalPad) {
    s32 localIndex;
    s32 newTeam;
    s32 newSkin;
    void *game;
    s32 matchSlot;
    s32 teamCount;
    s32 controller;
    s32 allowTeam;
    s32 player;
    StagingUnlocksData *profile;
    s32 team;
    s32 skin;

    if (D_L39_00241640 == 0) {
        return;
    }
    game = *(void **)(D_L39_0024D760 + 0x3C);
    matchSlot = func_L39_006C46F0(screen, row);
    func_L39_006C45C8(screen, row, &localIndex);
    team = ((StagingClanTagsData14 *)D_L39_00241640)->teams[matchSlot];
    skin = ((StagingClanTagsData14 *)D_L39_00241640)->skins[matchSlot];
    player = localIndex;
    *(screen + player + 0x2C8) = 0;
    newTeam = team;
    newSkin = skin;
    controller = 0;
    teamCount = 2;
    if (((StagingClanTagsData14 *)D_L39_00241640)->mode == 2) {
        teamCount = 8;
    }
    if (player > 0 && useLocalPad == 0) {
        controller = D_L39_00241170[player];
    }
    profile = &D_001FC6B0[D_L39_00240370[localIndex]];
    allowTeam = screen[0x2E5];
    if (*(s32 *)(screen + 0x2CC) == 2) {
        allowTeam = 0;
    }
    func_L39_006878F0(D_L39_00247914, &newTeam, &newSkin, controller, teamCount, allowTeam, profile->unlocks >> 7, (profile->unlocks >> 6) & 1,
                      D_L39_00249584, 0.6708889f);
    if (localIndex >= 0) {
        StagingClanTagsData14 *settings = (StagingClanTagsData14 *)D_L39_00241640;
        settings->teams[matchSlot] = newTeam;
        settings->skins[matchSlot] = newSkin;
        func_L39_006D4ED8(game, localIndex, settings->names[matchSlot], settings->skins[matchSlot], settings->teams[matchSlot], settings->slotStates[matchSlot], settings->clanTags[matchSlot]);
    }
}
/* localdecomp:end func_L39_006C38E0 */

/* localdecomp:start func_L39_006C3AA8 */
/* best: 112 diff with --mode N --as ps2as (file flags: ~320 diff, float consts come from $gp
 * literals instead of lui/ori/mtc1, so this function wants ps2as / other flags).
 * Frame layout, names-array copy, switch, vtable calls now match. Still differs:
 * e lives in $s3 not $s4; trim loop: retail keeps a second copy of e->name ($s3) and puts
 * (e->name < q) into $s0; the D_001FD630 loop (retail walks &f0 and loads 4($s0)).
 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00249570, 16");
__asm__(".extern D_L39_00249550, 16");

typedef struct StagingWidgetMethods16 {
    u8 pad0[0x24];
    void (*setText)(void *, void *);
    u8 pad28[0xDC - 0x28];
    void (*setImage)(void *, s32);
} StagingWidgetMethods16;

typedef struct StagingWidget17 {
    u8 pad0[0x60];
    StagingWidgetMethods16 *methods;
} StagingWidget17;

typedef struct StagingData {
    u8 pad0[0x134];
    u8 name[0x13];
} StagingData;

typedef struct StagingAccountIdData {
    s32 accountId;
    s32 age;
    u8 pad8[0x20];
} StagingAccountIdData;

extern u8 *D_001E2050_sda;
extern u8 *D_L39_0024D760;
extern u8 D_L39_00249570[];
extern u8 D_L39_00249550[];
extern u8 D_001A5D8E[];
extern StagingAccountIdData D_001FD630[];

extern s32 func_0019B5C8(void);
extern u8 *func_L39_006D4380(void *, s32);
extern void *func_L39_006CC120(void *object);
extern void func_L39_006CC4F8(void *, void *);
extern s32 func_L39_006CC350(s32 *a0, s32 a1);
extern void func_L39_006CC158(void *object, s32 flags);
extern void func_L39_0068A4A8(void *, s32, s32, u32, f32, f32, f32, f32);
extern s32 func_00120884(u8 *);
extern void func_L39_005958F8(u8 *, u8 *, s32);
extern void func_0038CBC8(void *, s32);
extern u8 *func_00120D28(void *, void *, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern void func_L39_006D9E68(void *, s32, u8 *, s32);

/* mp_staging_refresh_match: (screen) Fetch and display the current game title, map and mode.
 * Notify recent players about a rematch. */
void func_L39_006C3AA8(u8 *screen) {
    s32 settings[0x1E0 / 4];
    u8 *listing;
    u8 *end;
    void *modeName;
    s32 mapNumber;
    s32 i;
    void *game;

    if ((screen[0x2B5] || screen[0x2B4]) && D_001D5F30_sda != 0) {
        game = *(void **)(D_001E2050_sda + 0x3C);
        listing = func_L39_006D4380(game, func_0019B5C8());
        if (listing != 0 && *(s32 *)(listing + 0x18) == 0) {
            func_L39_006CC120(settings);
            func_L39_006CC4F8(settings, listing);
            screen[0x2B5] = 0;
            func_L39_0068A4A8(screen, 1, func_L39_006CC350(settings, 1), 0x332299DE, 0.5f, 0.48677778f, 0.045777798f, 0.805f);
            *(s32 *)(screen + 0x2CC) = func_L39_006CC350(settings, 0xC);
            *(s32 *)(screen + 0x2D0) = func_L39_006CC350(settings, 3);
            *(s32 *)(screen + 0x2D4) = func_L39_006CC350(settings, 0xF) * 5;
            *(s32 *)(screen + 0x2E0) = func_L39_006CC350(settings, 0x11);
            screen[0x2E4] = func_L39_006CC350(settings, 0x13) == 0;
            screen[0x2E5] = func_L39_006CC350(settings, 0x14) == 1;
            *(s32 *)(screen + 0x2E8) = func_L39_006CC350(settings, 0x15) * 5;
            *(s32 *)(screen + 0x2EC) = func_L39_006CC350(settings, 0x17);
            *(s32 *)(screen + 0x2F0) = func_L39_006CC350(settings, 0x18);
            screen[0x302] = func_L39_006CC350(settings, 0x19) == 1;
            screen[0x300] = func_L39_006CC350(settings, 0x1A) == 1;
            screen[0x301] = func_L39_006CC350(settings, 0x1B) == 1;
            screen[0x303] = func_L39_006CC350(settings, 0x1C) == 1;
            screen[0x2F4] = func_L39_006CC350(settings, 0x16) == 1;
            screen[0x2D8] = func_L39_006CC350(settings, 4) == 0;
            screen[0x2D9] = func_L39_006CC350(settings, 5) == 0;
            screen[0x2DA] = func_L39_006CC350(settings, 6) == 0;
            screen[0x2DB] = func_L39_006CC350(settings, 7) == 0;
            screen[0x2DC] = func_L39_006CC350(settings, 8) == 0;
            screen[0x2DD] = func_L39_006CC350(settings, 9) == 0;
            screen[0x2DE] = func_L39_006CC350(settings, 0xA) == 0;
            screen[0x2DF] = func_L39_006CC350(settings, 0xB) == 0;
            *(s32 *)(screen + 0x2F8) = func_L39_006CC350(settings, 1);
            mapNumber = func_L39_006CC350(settings, 0x10);
            {
                void *names[10] = {
                    (void *)func_00381FF0(0xBB1), (void *)func_00381FF0(0xBB2), (void *)func_00381FF0(0xDA),
                    (void *)func_00381FF0(0xBB4), (void *)func_00381FF0(0xD8), (void *)func_00381FF0(0xD4),
                    (void *)func_00381FF0(0x18C4), (void *)func_00381FF0(0x18C5), (void *)func_00381FF0(0x18C6),
                    (void *)func_00381FF0(0x18C7),
                };
                (*(StagingWidget17 **)(screen + 0x114))->methods->setText(*(StagingWidget17 **)(screen + 0x114), names[(mapNumber - 1) % 10]);
                {
                    u8 text[0x20];

                    modeName = (void *)func_00381FF0(0x1328);
                    switch (*(s32 *)(screen + 0x2E0)) {
                    case 0:
                        modeName = (void *)func_00381FF0(0x1024);
                        break;
                    case 1:
                        modeName = (void *)func_00381FF0(0x10E2);
                        break;
                    case 2:
                        if (((s8 *)D_001D5F30_sda)[0x19D]) {
                            modeName = (void *)func_00381FF0(0x162A);
                        } else {
                            modeName = (void *)func_00381FF0(0x1026);
                        }
                        break;
                    }
                    (*(StagingWidget17 **)(screen + 0x118))->methods->setText(*(StagingWidget17 **)(screen + 0x118), modeName);
                    listing[0x146] = 0;
                    end = &((StagingData *)listing)->name[func_00120884(((StagingData *)listing)->name) - 1];
                    while (((StagingData *)listing)->name < end && *end == ' ') {
                        end--;
                    }
                    end[1] = 0;
                    func_L39_005958F8(text, ((StagingData *)listing)->name, func_00120884(((StagingData *)listing)->name));
                    (*(StagingWidget17 **)(screen + 0x110))->methods->setText(*(StagingWidget17 **)(screen + 0x110), text);
                    func_0038CBC8(D_001A5D8E, 0x40);
                    func_00120D28(D_001A5D8E, ((StagingData *)listing)->name, 0x11);
                    *(s32 *)(D_001A5D8E + 0x546) = *(s32 *)(listing + 0x180);
                    (*(StagingWidget17 **)(screen + 0x128))->methods->setImage(*(StagingWidget17 **)(screen + 0x128), mapNumber + 0x24);
                    if (screen[0x2B4]) {
                        s32 worldId = func_0019B5C8();
                        s32 field = *(s32 *)(listing + 0x188);
                        u8 message[0x50];

                        for (i = 0; i < 11; i++) {
                            if (D_001FD630[i].age == 1) {
                                message[0] = 'N';
                                func_00120048(message + 1, D_L39_00249570, worldId);
                                func_00120048(message + 9, D_L39_00249570, field);
                                func_L39_006D9E68(*(void **)(D_L39_0024D760 + 0x48), D_001FD630[i].accountId, message, 1);
                            }
                        }
                        screen[0x2B4] = 0;
                    }
                }
            }
            func_L39_006CC158(settings, 2);
        } else {
            (*(StagingWidget17 **)(screen + 0x110))->methods->setText(*(StagingWidget17 **)(screen + 0x110), D_L39_00249550);
        }
    }
}
/* localdecomp:end func_L39_006C3AA8 */
