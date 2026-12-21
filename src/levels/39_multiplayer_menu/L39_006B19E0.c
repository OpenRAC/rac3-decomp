#include "common.h"

/* declared by functions of L39_006B0720.c, which this file was cut from */
void func_L39_00688400(void *, s32);

/* localdecomp:start func_L39_006B19E0 */
typedef struct OnlineWidget OnlineWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(OnlineWidget *, s32, s32);
    u8 pad20[0x30 - 0x20];
    void (*getPosition)(OnlineWidget *, f32 *, f32 *);
    u8 pad34[0x8C - 0x34];
    s32 (*getSelection)(OnlineWidget *);
    u8 pad90[0x9C - 0x90];
    s32 (*getRowPosition)(OnlineWidget *, f32 *, f32 *);
    u8 padA0[0xB8 - 0xA0];
    void (*setEditText)(OnlineWidget *, char *);
    u8 padBC[0xDC - 0xBC];
    void (*setImage)(OnlineWidget *, s32);
} OnlineWidgetMethods;
struct OnlineWidget {
    u8 pad0[0x4];
    s32 state;
    u8 pad8[0x60 - 0x8];
    OnlineWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    OnlineWidget *items[8];
    OnlineWidget *item8;
    u8 pad134[0x138 - 0x134];
    OnlineWidget *buddyList;
    OnlineWidget *help;
    u8 pad140[0x290 - 0x140];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 searchTime;
    s32 searchState;
    s32 lastAction;
    u8 pad2B4[0x494 - 0x2B4];
    s32 buddyCount;
    s32 buddyIds[1];
} OnlineScreen;
typedef struct {
    u8 pad0[0x94];
    void *createPage;
    u8 pad98[0xA0 - 0x98];
    void *findGame;
    u8 padA4[0xD0 - 0xA4];
    void *details;
    u8 padD4[0xF0 - 0xD4];
    void *stats;
    u8 padF4[0x284 - 0xF4];
    s32 nextScreen;
} OnlineMenuStack;
typedef struct {
    s32 clanId;
    u8 pad4[0x34 - 0x4];
    u8 isLeader;
} OnlineClanIdData;
typedef struct {
    u8 pad0[0x28];
    s32 location;
} OnlineLocationData;
typedef struct {
    u8 pad0[0x30];
    OnlineLocationData *account;
    u8 pad34[0x38 - 0x34];
    OnlineClanIdData *clan;
} OnlineAccountData;
typedef struct {
    u8 pad0[0x7C];
    s32 cityId;
} OnlineCityIdData;

__asm__(".extern D_L39_00247914, 16");
extern OnlineMenuStack *D_L39_00247914;
__asm__(".extern D_L39_0024D760, 16");
extern OnlineAccountData *D_L39_0024D760;
__asm__(".extern D_001DC204_sda, 4");
extern OnlineMenuStack *D_001DC204_sda;
extern OnlineCityIdData D_001A5CD0;
extern s32 D_L39_00248EA0[];

void func_L39_006B29A8(OnlineScreen *);
s32 func_L39_006B2498(OnlineScreen *);
s32 func_L39_006B2120(OnlineScreen *, s32);
s32 func_L39_00688340(s32, s32, s32);
extern s32 func_L39_0068AEF8(void *, s32);
extern char *func_00381FF0(s32);
s32 func_L39_006872E8(OnlineMenuStack *, char *, char *, s32, s32, f32);
void func_L39_006B2CE0(OnlineScreen *);
void func_L39_006B2D18(OnlineScreen *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
s32 func_L39_006877B0(OnlineMenuStack *, s32);
s32 func_L39_006B22B0(OnlineScreen *, s32 *, s32 *, s32);
s32 func_L39_006B2450(OnlineScreen *, s32, s32);
void func_L39_0069B960(void *, s32, s32, s32, s32);
void func_L39_006A2138(u8 *, long, s32);
void func_L39_006C69B8(void *, s32);
s32 func_L39_006CEA18(OnlineClanIdData *, s32);
void func_L39_006B5288(void *, s32, s32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* getType_006B19E0: (widget) Return the current widget state. */
static __inline__ s32 getType_006B19E0(OnlineWidget *widget) {
    return widget->state;
}

/* mp_online_input: (screen, event) Route commands from the hub and its buddy list. Process
 * quick play while a search is active and confirm logout on Back. Return 1 for a handled event,
 * 0 otherwise. */
s32 func_L39_006B19E0(OnlineScreen *screen, s32 event) {
    s32 selection;
    OnlineWidget **itemPtr;
    OnlineWidget *widget;
    s32 i;
    s32 first;
    s32 last;
    s32 state;
    s32 text;
    OnlineMenuStack *manager;
    OnlineWidget **rows;
    OnlineClanIdData *lobby;
    s32 createChannel;
    s32 cityChannel;
    f32 left, right;
    f32 x, y;

    func_L39_006B29A8(screen);
    if (func_L39_006B2498(screen)) {
        return 1;
    }
    if (screen->focus != 10 && screen->focus >= 0) {
        screen->lastAction = screen->focus;
        selection = -1;
        switch (screen->focus) {
        case 0: selection = 0; break;
        case 1: selection = 1; break;
        case 2: selection = 2; break;
        case 3: selection = 3; break;
        case 4: selection = 4; break;
        case 5: selection = 5; break;
        case 6:
        case 7: selection = 6; break;
        }
        screen->item8->methods->setImage(screen->item8, selection);
    }
    if (func_L39_006B2120(screen, event)) {
        func_L39_00688340(3, 0, 0);
        return 1;
    }
    if (func_L39_0068AEF8(screen, event)) {
        return 1;
    }
    if (event == 5) {
        func_L39_00688340(0x17, 0, 0);
        manager = D_L39_00247914;
        if (func_L39_006872E8(manager, func_00381FF0(0xF64), func_00381FF0(0x1031), 3, 0, 0.6f) != 1) {
            return 1;
        }
        func_L39_006B2CE0(screen);
        func_L39_006B2D18(screen);
    }
    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        switch (screen->focus) {
        case 0:
            screen->searchTime = func_00130760(func_0012DCB0(), 0x24000);
            screen->searchState = 1;
            return 1;
        case 1: {
            s32 cityId;
            if ((u32)(D_001A5CD0.cityId - 40) >= 60) {
                cityId = D_L39_0024D760->account->location;
                D_001A5CD0.cityId = cityId;
            } else {
                cityId = D_001A5CD0.cityId;
            }
            while (!((u32)(cityId - 40) < 60)) {
                cityId = func_L39_006877B0(D_L39_00247914, 1);
                if (cityId < 0) {
                    return 1;
                }
                D_001A5CD0.cityId = cityId;
            }
            createChannel = -1;
            if (!func_L39_006B22B0(screen, D_L39_00248EA0, &createChannel, cityId != 99 ? cityId : 40)) {
                return 1;
            }
            if (func_L39_006B2450(screen, createChannel, 0)) {
                func_L39_0069B960(D_001DC204_sda->createPage, 0, -1, -1, -1);
                D_L39_00247914->nextScreen = 0xC;
            }
            return 1;
        }
        case 2: {
            s32 currentCity = D_001A5CD0.cityId;
            s32 cityId = currentCity;
            OnlineMenuStack *menu;
            if (currentCity == -1) {
                cityId = D_L39_0024D760->account->location;
            }
            if (currentCity != -1) {
                func_L39_006A2138(D_001DC204_sda->findGame, 0, cityId);
                menu = D_L39_00247914;
            } else {
                func_L39_006A2138(D_L39_00247914->findGame, 0, cityId);
                menu = D_L39_00247914;
            }
            menu->nextScreen = 0xF;
            return 1;
        }
        case 6:
            func_L39_006C69B8(D_L39_00247914->stats, 1);
            D_L39_00247914->nextScreen = 0x23;
            return 1;
        case 3: {
            s32 cityId;
            if (D_001A5CD0.cityId == -1) {
                cityId = D_L39_0024D760->account->location;
            } else {
                cityId = D_001A5CD0.cityId;
            }
            while (!((u32)(cityId - 40) < 60)) {
                cityId = func_L39_006877B0(D_L39_00247914, 1);
                if (cityId < 0) {
                    return 1;
                }
                D_001A5CD0.cityId = cityId;
            }
            cityChannel = -1;
            if (!func_L39_006B22B0(screen, D_L39_00248EA0, &cityChannel, cityId != 99 ? cityId : 40)) {
                return 1;
            }
            func_L39_006B2450(screen, cityChannel, 1);
            return 1;
        }
        case 4:
            D_L39_00247914->nextScreen = 4;
            return 1;
        case 5:
            lobby = D_L39_0024D760->clan;
            func_L39_006CEA18(lobby, 0);
            if (lobby->isLeader != 0) {
                D_001DC204_sda->nextScreen = 9;
                return 1;
            }
            if (lobby->clanId == -1) {
                D_L39_00247914->nextScreen = 8;
                return 1;
            }
            D_001DC204_sda->nextScreen = 6;
            return 1;
        case 7:
            D_L39_00247914->nextScreen = 0x26;
            return 1;
        case 10: {
            s32 buddyIndex = screen->buddyList->methods->getSelection(screen->buddyList);
            if (buddyIndex != -1) {
                func_L39_006B5288(D_L39_00247914->details, screen->buddyIds[buddyIndex], 1);
                D_L39_00247914->nextScreen = 0x1B;
            }
            return 1;
        }
        }
    }
    if (screen->focus == 10) {
        rows = screen->items;
        screen->buddyList->methods->getRowPosition(screen->buddyList, &left, &right);
        rows += screen->focus;
        {
            s32 currentCity = (*rows)->methods->getSelection(*rows);
            s32 arrows = currentCity > 0;
            if (currentCity < screen->buddyCount - 1) {
                arrows |= 2;
            }
            func_L39_00689F00(screen, arrows, 3, 3, 0.728f, right + 0.0035f, 0.32700002f, 0.032f, 0.041f, 1.0f);
        }
    } else {
        rows = screen->items;
        itemPtr = &rows[screen->focus]; widget = *itemPtr;
        widget->methods->getPosition(widget, &x, &y);
        first = -1;
        last = -1;
        for (i = 0; i < 8; i++, rows++) {
            if (getType_006B19E0(*rows) == 3 || getType_006B19E0(*rows) == 4 || getType_006B19E0(*rows) == 5) {
                if (first == -1) {
                    first = i;
                }
                last = i;
            }
        }
        state = screen->focus != first;
        if (screen->focus != last) {
            state |= 2;
        }
        func_L39_00689F00(screen, state, 3, 3, x, y + 0.0f, 0.33200002f, 0.034f, 0.041f, 1.0f);
    }
    text = -1;
    switch (screen->focus) {
    case 0: text = 0x10DC; break;
    case 2: text = 0x10DD; break;
    case 3: text = 0x10DE; break;
    case 4: text = 0x10DF; break;
    case 6: text = 0x10E1; break;
    case 5: text = 0x10E0; break;
    case 1: text = 0x11F0; break;
    }
    if (text >= 0) {
        screen->help->methods->setEditText(screen->help, func_00381FF0(text));
        screen->help->methods->setState(screen->help, 1, 0);
    } else {
        screen->help->methods->setState(screen->help, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L39_006B19E0 */
