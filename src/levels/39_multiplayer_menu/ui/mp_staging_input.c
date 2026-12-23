#include "common.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void func_L39_00688400(void *, s32);
void func_L39_0067F168(void);
void func_L39_0068ADC8(void *);

/* localdecomp:start func_L39_006C1730 */
__asm__(".extern D_L39_00247914, 16");
__asm__(".extern D_L39_00241640, 16");
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_001DC204_sda, 4");

typedef struct StagingAccountIdData {
    u8 pad[0x1C];
    s32 accountId;
} StagingAccountIdData;

typedef struct StagingHeaderData {
    s32 header;
    s32 count;
    StagingAccountIdData **records;
} StagingHeaderData;

typedef struct StagingActiveData {
    u8 active;
    u8 pad1[3];
    s32 currentGroup;
    u8 pad8[0x20];
    StagingHeaderData items[1];
} StagingActiveData;

typedef struct StagingIgnoreListData {
    u8 pad[0x40];
    StagingActiveData *ignoreList;
} StagingIgnoreListData;

typedef struct StagingClientsData {
    char name[8][16];
    u8 pad80[0x60];
    s16 clients[8];
    s16 slotStates[8];
    u8 pad100[0x50];
    s32 accountIds[8];
    s32 matchField;
    s32 startTime;
} StagingClientsData;

typedef struct StagingOverlaysData {
    u8 pad0[0x110];
    s32 overlays[0x40];
    u8 pad210[0x64];
    s32 top;
} StagingOverlaysData;

typedef struct StagingClockData {
    u8 pad0[0x128];
    s32 clock;
    s32 matchState;
    s32 playerCount;
    s32 roomLimit;
    s32 reservedA;
    s32 reservedB;
    u8 pad140[0x28];
    u8 isHost;
    u8 hostChanged;
    u8 pad16A[0x182];
    s32 leaveFlag;
    u8 pad2F0[0x304];
    s32 options;
} StagingClockData;

typedef struct StagingWidgetMethods {
    u8 pad[0x30];
    void (*getPosition)(void *, s32 *, f32 *);
} StagingWidgetMethods;

typedef struct StagingWidget {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x58];
    StagingWidgetMethods *methods;
} StagingWidget;

typedef struct StagingScreen {
    u8 pad0[0x110];
    StagingWidget *items[0x37];
    u8 pad1EC[0xA4];
    s32 focus;
    u8 pad294[0x14];
    u8 canStart;
    u8 pad2A9[0xF];
    s32 pendingAction;
    s32 idleFrames;
    u8 pad2C0[0xC];
    s32 ruleSet;
    u8 pad2D0[4];
    s32 minutes;
    u8 weapons[8];
    s32 gameMode;
    u8 nodes;
    u8 teams;
    u8 pad2E6[2];
    s32 killLimit;
    s32 captures;
    s32 style;
    u8 pad2F4[0xC];
    u8 flag0;
    u8 flag1;
    u8 flag2;
    u8 flag3;
} StagingScreen;

extern StagingOverlaysData *D_L39_00247914;
extern StagingClientsData *D_L39_00241640;
extern StagingIgnoreListData *D_L39_0024D760;
extern StagingOverlaysData *D_001DC204_sda;
extern StagingClockData D_001A5CD0;
extern s32 D_001A5CD8[];
extern u8 D_L39_00249550[];

extern void func_L39_006C20B0(void *);
extern s32 func_L39_006C3778(void *, s32, s32, s32);
extern void func_L39_006C3AA8(void *);
extern void func_L39_006C2C40(void *);
extern void func_L39_006C3670(void *);
extern s32 func_L39_006C40A8(void *);
extern s32 func_L39_006C30A0(void *);
extern void func_L39_006C4448(void *);
extern s32 func_L39_00688340(s32, s32, s32);
extern s32 func_L39_006C45C8(void *, s32, s32 *);
extern s32 func_L39_006C46F0(void *, s32);
extern void func_L39_006C4360(void *, s32);
extern s32 func_00381FF0(s32);
extern s32 func_L39_006878A0(void *, s32, s32, s32);
extern s32 func_L39_006872E8(void *, s32, s32, s32, s32, f32);
extern void func_L39_006873F0(void *, void *, s32, s32);
extern void func_L39_0068B2F8(void *, s32, s32);
extern void func_L39_006C38E0(void *, s32, s32);
extern void func_L39_006C4308(void *, s32, s32);
extern s32 func_L39_006C4788(void *, s32);
extern s32 func_L39_006CC238(s32, s32);
extern void func_L39_006CC2A8(s32, void *, s32);
extern s32 func_L39_0068AEF8(void *, s32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L39_00687640(void *, s32, s32, s32, u8, s32, s32, u8 *, u8, u8, u8, u8, s32);
extern void func_L01_00448248(s32 *, s32, s32);
extern void func_0019CB10(s32, s32);
extern s32 func_00120048(char *, char *, ...);
extern void func_0019B5E8(s32);
extern void func_00199A20(void);


/* mp_staging_input: (screen, event) Update players, mute ignored accounts and process team,
 * invite, ready and host actions. Transition to the map at the scheduled time. Return 1 for a
 * handled event, 0 otherwise. */
s32 func_L39_006C1730(StagingScreen *screen, s32 event) {
    s32 overlay;
    StagingOverlaysData *menuStack;
    StagingOverlaysData *manager;
    StagingOverlaysData *dialog;
    StagingActiveData *ignoreList;
    StagingHeaderData *group;
    s32 i;
    s32 slot;
    s32 item;
    s32 localRow;
    s32 state;
    s32 skill;
    s32 request;
    s32 localSlot;
    s32 j;
    s32 clientId;
    s32 row;
    s32 slotIndex;
    s32 choice;
    s32 localIndex;
    s32 first;
    s32 last;
    s32 flags;
    s32 commandArrows;
    s32 offset;
    f32 highlightY;
    char notice[0x100];

    manager = D_L39_00247914;
    if (manager->top >= 0) {
        overlay = manager->overlays[manager->top];
    } else {
        overlay = 0;
    }
    if (overlay != 0) {
        func_L39_006C20B0(screen);
        return 1;
    }
    /* A host change invalidates the current staging room. */
    if (D_001A5CD0.hostChanged != 0 || D_001A5CD0.leaveFlag != 0) {
        func_L39_006C3778(screen, 1, 0, -1);
        D_001A5CD0.hostChanged = 0;
        return 1;
    }
    if (event != 0) {
        screen->idleFrames = 0;
    } else {
        screen->idleFrames = screen->idleFrames + 1;
    }
    func_L39_006C3AA8(screen);
    func_L39_006C2C40(screen);
    func_L39_006C20B0(screen);
    func_L39_006C3670(screen);
    if (func_L39_006C40A8(screen) != 0) {
        return 1;
    }
    if (D_L39_00241640 != 0) {
        if (D_L39_00241640->slotStates[0] < 7 && func_L39_006C30A0(screen) != 0) {
            return 1;
        }
        if (D_L39_00241640->slotStates[0] >= 7
            && (D_001A5CD0.clock + 0x1388 < D_L39_00241640->startTime
                || (D_L39_00241640->slotStates[0] >= 7 && D_001A5CD0.clock >= D_L39_00241640->startTime))) {
            func_L39_006C4448(screen);
            return 1;
        }
        for (slot = 0; slot < 8; slot++) {
            if (D_L39_00241640->clients[slot] == D_001A5CD8[0] && D_L39_00241640->slotStates[slot] == 5) {
                func_L39_006C3778(screen, 1, 0, 0x1600);
                return 1;
            }
        }
    }
    ignoreList = D_L39_0024D760->ignoreList;
    group = 0;
    if (ignoreList->active != 0 && ignoreList->currentGroup >= 0) {
        group = &ignoreList->items[ignoreList->currentGroup];
    }
    do {
        if (group != 0) {
            if (D_L39_00241640 != 0) {
                for (i = 0; i < 8; i++) {
                    clientId = D_L39_00241640->clients[i];
                    if (clientId >= 0) {
                        func_0019CB10(clientId, 0);
                        do {
                            for (j = 0; j < group->count; j++) {
                                if (D_L39_00241640->accountIds[i] == group->records[j]->accountId) {
                                    func_0019CB10(clientId, 1);
                                    break;
                                }
                            }
                        } while (0);
                    }
                }
            }
        }
    } while (0);
    if (D_L39_00241640 != 0) {
        if (D_L39_00241640->slotStates[0] >= 7) {
            return 1;
        }
    }
    if (event == 7 && D_L39_00241640 != 0) {
        func_L39_00688340(4, 0, 0);
        row = screen->focus - 15;
        if ((u32)row < 0x28 && screen->pendingAction == 0) {
            func_L39_006C45C8(screen, row, &localIndex);
            slotIndex = func_L39_006C46F0(screen, row);
            if (D_001A5CD0.isHost != 0 && slotIndex >= 0 && localIndex < 0) {
                menuStack = D_001DC204_sda;
                if (screen->gameMode == 2) {
                    if (screen->teams == 0) {
                        choice = 1;
                    } else {
                        menuStack = D_L39_00247914;
                        choice = func_L39_006878A0(menuStack, func_00381FF0(0x16CB), func_00381FF0(0x15FE), 0);
                    }
                } else {
                    choice = func_L39_006878A0(menuStack, func_00381FF0(0x16CB), func_00381FF0(0x15FE), 0);
                }
                if (choice == 0) {
                    func_L39_006C4360(screen, row);
                    dialog = D_L39_00247914;
                    func_L39_006872E8(dialog, func_00381FF0(0x1720), (s32)D_L39_00249550, 4, 0, 0.6f);
                    return 1;
                }
                if (choice == 1) {
                    func_00120048(notice, (char *)func_00381FF0(0x15FF), D_L39_00241640->name[slotIndex]);
                    dialog = D_L39_00247914;
                    if (func_L39_006872E8(dialog, (s32)notice, func_00381FF0(0x1031), 3, 0, 0.6f) == 1) {
                        D_L39_00241640->slotStates[slotIndex] = 5;
                    }
                }
                return 1;
            } else if (D_001A5CD0.isHost != 0 && slotIndex < 0) {
                if (row - D_001A5CD0.playerCount >= D_001A5CD0.reservedA) {
                    func_L01_00448248(&D_001A5CD0.reservedB, 0, 1);
                } else {
                    func_L01_00448248(&D_001A5CD0.reservedA, 0, 1);
                }
                if (row >= D_001A5CD0.playerCount + D_001A5CD0.reservedA + D_001A5CD0.reservedB) {
                    func_L39_0068B2F8(screen, screen->focus - 1, 0);
                }
            } else if (slotIndex >= 0 && localIndex >= 0 && D_L39_00241640->slotStates[0] < 7) {
                if (D_L39_00241640->slotStates[slotIndex] == 0) {
                    func_L39_006C38E0(screen, row, 1);
                    return 1;
                } else if (D_L39_00241640->slotStates[slotIndex] == 6) {
                    if (D_001A5CD0.isHost != 0) {
                        D_L39_00241640->slotStates[slotIndex] = 0;
                        func_L39_006C38E0(screen, row, 1);
                        return 1;
                    }
                    if (localIndex == 0) {
                        request = 1;
                    } else {
                        request = 3;
                    }
                    func_L39_006C4308(screen, request, localIndex);
                }
                return 1;
            }
        }
        if (screen->focus == 3 && screen->pendingAction == 0) {
            localRow = func_L39_006C4788(screen, 0);
            if (localRow >= 0) {
                localSlot = func_L39_006C46F0(screen, localRow);
                if (D_001A5CD0.isHost != 0 && localSlot >= 0) {
                    D_L39_00241640->slotStates[localSlot] = 0;
                }
                if (D_L39_00241640->slotStates[localSlot] == 0 && localSlot >= 0) {
                    func_L39_006873F0(D_L39_00247914, D_L39_00249550, 3, (u32)(screen->ruleSet - 1) < 2);
                    return 1;
                } else {
                    func_L39_006C4308(screen, 4, 0);
                    return 1;
                }
            }
        }
        if (screen->focus == 5) {
            StagingOverlaysData *stack = D_L39_00247914;
            func_L39_00687640(stack, screen->gameMode, screen->minutes, screen->killLimit, screen->nodes, screen->captures, screen->style, screen->weapons,
                              screen->flag0, screen->flag1, screen->flag2, screen->flag3, screen->teams);
            return 1;
        }
        if (screen->focus == 4 && D_001A5CD0.isHost != 0) {
            if (screen->canStart == 0) {
                return 1;
            }
            skill = func_L39_006CC238(3, D_001A5CD0.options);
            if (skill < 8) {
                func_L39_006CC2A8(3, &D_001A5CD0.options, skill + 8);
            }
            D_L39_00241640->slotStates[0] = 7;
            D_L39_00241640->startTime = D_001A5CD0.clock + 0xFA0;
            func_0019B5E8(2);
            func_00199A20();
            return 1;
        }
    }
    if (event == 8) {
        StagingOverlaysData *stack = D_L39_00247914;
        func_L39_00687640(stack, screen->gameMode, screen->minutes, screen->killLimit, screen->nodes, screen->captures, screen->style, screen->weapons,
                          screen->flag0, screen->flag1, screen->flag2, screen->flag3, screen->teams);
        return 1;
    }
    if (event == 5) {
        func_L39_00688340(0x17, 0, 0);
        func_L39_006C3778(screen, 0, 1, -1);
        return 1;
    }
    if (func_L39_0068AEF8(screen, event) != 0) {
        return 1;
    }
    if ((u32)(screen->focus - 15) < 0x28) {
        screen->items[screen->focus]->methods->getPosition(screen->items[screen->focus], &offset, &highlightY);
        first = -1;
        last = -1;
        for (item = 15; item < 0x37; item++) {
            if ((state = screen->items[item]->state) == 3 || state == 4 || state == 5) {
                if (first == -1) {
                    first = item;
                }
                last = item;
            }
        }
        flags = screen->focus != first;
        if (screen->focus != last) {
            flags |= 2;
        }
        func_L39_00689F00(screen, flags, 3, 3, 0.5f, highlightY, 0.805f, 0.035f, 0.041f, 1.0f);
    } else {
        screen->items[screen->focus]->methods->getPosition(screen->items[screen->focus], &offset, &highlightY);
        first = -1;
        last = -1;
        for (item = 3; item < 5; item++) {
            if ((state = screen->items[item]->state) == 3 || state == 4 || state == 5) {
                if (first == -1) {
                    first = item;
                }
                last = item;
            }
        }
        commandArrows = screen->focus != first;
        if (screen->focus != last) {
            commandArrows |= 2;
        }
        func_L39_00689F00(screen, commandArrows, 3, 3, 0.287f, highlightY, 0.38f, 0.035f, 0.041f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_006C1730 */
