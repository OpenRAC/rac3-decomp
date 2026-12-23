#include "common.h"

/* localdecomp:start func_L39_006AC468 */
typedef struct LocalCreateWidgetMethods {
    char _p0[0x30];
    void (*getPosition)(void *, f32 *, f32 *);
    char _p34[0x8C - 0x34];
    s32 (*getSelection)(void *);
    char _p90[0xA8 - 0x90];
    void (*setNumber)(void *, s32);
    s32 (*getNumber)(void *);
} LocalCreateWidgetMethods;
typedef struct LocalCreateWidget {
    char _p0[4];
    s32 state;
    char _p8[0x60 - 8];
    LocalCreateWidgetMethods *methods;
} LocalCreateWidget;
typedef struct LocalCreateScreen {
    char _p0[0x110];
    LocalCreateWidget *items[5];
    char _p124[0x284 - 0x124];
    s32 nextScreen;
    char _p288[0x290 - 0x288];
    s32 focus;
    char _p294[0x2A8 - 0x294];
    s32 mode;
    s32 savedMode;
    s32 noVehicles;
    s32 teams;
    s32 toggle;
    s32 style;
    s32 nodeRule;
    s32 option27;
    s32 option28;
    s32 names;
    s32 weapons;
    char _p2D4[4];
    s32 timeLimit;
    s32 killLimit;
    s32 captureLimit;
    s32 nodes;
} LocalCreateScreen;

__asm__(".extern D_L39_00247A34, 16");
__asm__(".extern D_L39_00247A30, 16");
extern u8 D_L39_00247A34;
extern f32 D_L39_00247A30;
__asm__(".extern D_L39_00247914, 16");
extern void *D_L39_00247914;
extern u8 D_L39_00248AA8[];
extern LocalCreateScreen *D_001DC204_sda;
extern u8 D_001DC324_sda;
extern s32 func_L39_0068AEF8(void *, s32);
extern void func_L39_006ACC60(void *);
extern void func_L39_006ACE10(void *);
extern void func_L39_00688340(s32, s32, s32);
extern void func_L39_00687750(void *, s32);
extern s32 func_L39_00687508(void *, void *, s32, s32, s32, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
extern s32 func_L39_006AC860(void *);
extern void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);

/* mp_local_create_input: (screen, event) Edit local match rules and prevent an unlimited game
 * without a score target. Start opens the player setup page. Return 1 for a handled event, 0
 * otherwise. */
s32 func_L39_006AC468(LocalCreateScreen *screen, s32 event) {
    s32 result;
    s32 first;
    s32 last;
    s32 i;
    s32 arrows;
    LocalCreateWidget **items;
    f32 x;
    f32 y;

    if (D_L39_00247A34) {
        if (D_L39_00247A30 <= 0.0f) {
            D_001DC204_sda->nextScreen = 0x18;
        }
        return 1;
    }
    result = func_L39_0068AEF8(screen, event);
    if ((u32)(event - 3) < 2 || event == 7) {
        switch (screen->focus) {
        case 0:
            func_L39_006ACC60(screen);
            break;
        case 1: {
            s32 oldMode = screen->mode;
            func_L39_006ACE10(screen);
            if (oldMode != screen->mode) {
                screen->savedMode = screen->mode;
            }
            break;
        }
        case 2:
            screen->timeLimit = screen->items[2]->methods->getNumber(screen->items[2]);
            if (((screen->mode == 1 && screen->captureLimit == 0) || (screen->mode == 2 && screen->killLimit == 0)) && screen->timeLimit == 0) {
                /* Skip zero when both the time and score limits would be off. */
                if (event == 3) {
                    screen->timeLimit = 0x23;
                } else {
                    screen->timeLimit = 5;
                }
                screen->items[2]->methods->setNumber(screen->items[2], screen->timeLimit);
            }
            break;
        }
    }
    if (((screen->mode == 1 && screen->captureLimit == 0) || (screen->mode == 2 && screen->killLimit == 0)) && screen->timeLimit == 0) {
        screen->timeLimit = 5;
        screen->items[2]->methods->setNumber(screen->items[2], 5);
    }
    if (result) {
        return 1;
    }
    if (event == 5) {
        func_L39_00688340(0x17, 0, 0);
        D_001DC324_sda = 1;
        return 1;
    }
    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        if (screen->focus == 3) {
            func_L39_00687750(D_L39_00247914, (s32)&screen->weapons);
            return 1;
        }
        if (screen->focus == 4) {
            LocalCreateScreen *manager = D_001DC204_sda;
            result = screen->items[0]->methods->getSelection(screen->items[0]);
            func_L39_00687508(manager, D_L39_00248AA8, 0, result, screen->mode, &screen->noVehicles, &screen->nodes, &screen->killLimit, &screen->teams, &screen->toggle, &screen->style, &screen->captureLimit, &screen->nodeRule, &screen->option27, &screen->option28, &screen->names);
            return 1;
        }
    } else if (event == 6) {
        func_L39_00688340(4, 0, 0);
        if (func_L39_006AC860(screen)) {
            D_001DC204_sda->nextScreen = 0x17;
            return 1;
        }
    }
    items = screen->items;
    screen->items[screen->focus]->methods->getPosition(screen->items[screen->focus], &x, &y);
    first = -1;
    last = -1;
    for (i = 0; i < 5; i++) {
        s32 state = items[i]->state;
        if (state == 3 ? 1 : (state == 4 ? 1 : state == 5)) {
            if (first == -1) {
                first = i;
            }
            last = i;
        }
    }
    arrows = screen->focus != first;
    if (screen->focus != last) {
        arrows |= 2;
    }
    func_L39_0068A2D0(screen, arrows, 3, 3, 0.293f, y + -0.0015f);
    return 0;
}
/* localdecomp:end func_L39_006AC468 */
