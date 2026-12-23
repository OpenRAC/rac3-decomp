#include "common.h"

/* localdecomp:start func_L39_006CBC70 */
typedef struct TeamSkinWidgetMethods {
    u8 pad[0x30];
    void (*getPosition)(void *, f32 *, f32 *);
    u8 pad2[0x88 - 0x34];
    void (*setSelection)(void *, s32);
    s32 (*getSelection)(void *);
} TeamSkinWidgetMethods;
typedef struct TeamSkinWidget { u8 pad[4]; s32 state; u8 pad2[0x60 - 8]; TeamSkinWidgetMethods *methods; } TeamSkinWidget;
typedef struct TeamSkinScreen {
    u8 pad[0x110];
    TeamSkinWidget *items[2];
    u8 pad2[0x290 - 0x118];
    s32 focus;
    u8 pad3[0x2A8 - 0x294];
    s32 *teamOut;
    s32 *skinOut;
    s32 padIndex;
    u8 pad4[0x2B9 - 0x2B4];
    u8 unlockSkin21;
    u8 unlockSkin18;
} TeamSkinScreen;
typedef struct TeamSkinClientsData { u8 pad[0xE0]; s16 clients[8]; s16 slotStates[8]; } TeamSkinClientsData;
typedef struct TeamSkinClientIdData { u8 pad[8]; s32 clientId; u8 rest[0x700]; } TeamSkinClientIdData;

extern s32 func_L39_00686138(void *, s32);
extern void func_L39_006CC018(void *);
extern s32 func_L39_00688340(s32, s32, s32);
extern s32 func_L39_0068B1E0(void *, s32);
extern s32 func_L39_0068B260(void *, s32);
extern s32 func_L39_0068B2F8(void *, s32, s32);
extern s32 func_L39_0068AEF8(void *, s32);
extern void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);
extern u8 *D_001DC204_sda;
extern s32 D_001DDA50_sda;
extern s32 D_001DDA54_sda;
extern TeamSkinClientsData *D_L39_00241640;
extern s32 D_L39_00249160_006CBC70;
extern u8 *D_L39_00247914;
extern TeamSkinClientIdData D_001A5CD0;

/* mp_team_skin_input: (screen, event) Read the assigned controller, skip locked skins and write
 * selections through the caller's pointers. Return 1 for a handled event or secondary
 * controller, otherwise 0. */
s32 func_L39_006CBC70(TeamSkinScreen *screen, s32 event)
{
    s32 skin;
    s32 i;
    s32 j;
    s32 localSlot;
    s32 first;
    s32 last;
    s32 state;
    f32 position[2];
    u8 *manager;
    s32 arrows;
    s32 handled;

    if (screen->padIndex != 0) {
        event = func_L39_00686138(D_001DC204_sda, screen->padIndex);
    }
    func_L39_006CC018(screen);
    if (screen->focus == 1) {
        skin = screen->items[1]->methods->getSelection(screen->items[1]);
        if (event == 3 || event == 4) {
            func_L39_00688340(3, 0, 0);
            if (event == 3) {
                skin--;
                if (skin < 0) {
                    skin = screen->unlockSkin21 ? 0x15 : 0x14;
                }
                /* Skins 18 and 21 each require a separate unlock. */
                if (skin == 0x12 && screen->unlockSkin18 == 0) {
                    skin = 0x11;
                }
            } else if (event == 4) {
                skin++;
                if (skin == 0x12 && screen->unlockSkin18 == 0) {
                    skin = 0x13;
                }
                if (skin == 0x15 && screen->unlockSkin21 == 0) {
                    skin = 0x16;
                }
                if (skin >= 0x16) {
                    skin = 0;
                }
            }
            screen->items[1]->methods->setSelection(screen->items[1], skin);
            *screen->skinOut = skin;
            D_001DDA50_sda = skin;
            return 1;
        }
    }
    if (screen->teamOut != 0) {
        *screen->teamOut = screen->items[0]->methods->getSelection(screen->items[0]);
    }
    if (screen->skinOut != 0) {
        *screen->skinOut = screen->items[1]->methods->getSelection(screen->items[1]);
    }
    D_L39_00249160_006CBC70 = *screen->skinOut;
    /* The preview uses the team number for its color bits. */
    D_001DDA54_sda = *screen->teamOut;

    localSlot = -1;
    for (i = 0; i < 8; i++) {
        if (D_L39_00241640->clients[i] == D_001A5CD0.clientId) {
            localSlot = i;
            break;
        }
    }
    if (D_L39_00241640 != 0 && localSlot >= 0 && D_L39_00241640->slotStates[localSlot] == 5) {
        goto use_sda;
    }
    if (screen->padIndex != 0) {
        if (event == 2) {
            func_L39_0068B2F8(screen, func_L39_0068B1E0(screen, -1), 0);
            return 1;
        }
        if (event == 1) {
            func_L39_0068B2F8(screen, func_L39_0068B260(screen, -1), 0);
            return 1;
        }
        if (event == 5) {
            goto use_sda;
        }
    }
    if (event != 7) goto rest;
    manager = D_L39_00247914;
    goto tail;
use_sda:
    manager = D_001DC204_sda;
tail:
    *(s32 *)(manager + 0x284) = 0x2C;
    return 1;
rest:
    if (func_L39_0068AEF8(screen, event) != 0) {
        return 1;
    }
    screen->items[screen->focus]->methods->getPosition(screen->items[screen->focus], &position[0], &position[1]);
    first = -1;
    last = -1;
    for (j = 0; j < 2; j++) {
        if ((state = screen->items[j]->state) == 3 || state == 4 || state == 5) {
            if (first == -1) {
                first = j;
            }
            last = j;
        }
    }
    arrows = 0;
    if (screen->focus != first) {
        arrows |= 1;
    }
    if (screen->focus != last) {
        arrows |= 2;
    }
    func_L39_0068A2D0(screen, arrows, 3, 3, 0.602f, position[1] + -0.0015f);
    handled = 0;
    if (screen->padIndex != 0) {
        handled = 1;
    }
    return handled;
}
/* localdecomp:end func_L39_006CBC70 */
