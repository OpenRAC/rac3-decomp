#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_team_skin_input.h"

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

extern s32 mp_menu_pad_event(void *, s32);
extern void mp_team_skin_flush_updates(void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_next_selectable(void *, s32);
extern s32 mp_menu_prev_selectable(void *, s32);
extern s32 mp_menu_select_item(void *, s32, s32);
extern s32 mp_menu_input(void *, s32);
extern void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
extern u8 *mp_menu_manager_sda;
extern s32 mp_team_skin_preview;
extern s32 mp_preview_team;
extern TeamSkinClientsData *mp_match_settings_ptr;
extern s32 mp_team_skin_preview_006CBC70;
extern u8 *mp_menu_manager;
extern TeamSkinClientIdData mp_network_state;

/* mp_team_skin_input: (screen, event) Read the assigned controller, skip locked skins and write
 * selections through the caller's pointers. Return 1 for a handled event or secondary
 * controller, otherwise 0. */
s32 mp_team_skin_input(TeamSkinScreen *screen, s32 event)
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
        event = mp_menu_pad_event(mp_menu_manager_sda, screen->padIndex);
    }
    mp_team_skin_flush_updates(screen);
    if (screen->focus == 1) {
        skin = screen->items[1]->methods->getSelection(screen->items[1]);
        if (event == 3 || event == 4) {
            level_sound_play_now(3, 0, 0);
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
            mp_team_skin_preview = skin;
            return 1;
        }
    }
    if (screen->teamOut != 0) {
        *screen->teamOut = screen->items[0]->methods->getSelection(screen->items[0]);
    }
    if (screen->skinOut != 0) {
        *screen->skinOut = screen->items[1]->methods->getSelection(screen->items[1]);
    }
    mp_team_skin_preview_006CBC70 = *screen->skinOut;
    /* The preview uses the team number for its color bits. */
    mp_preview_team = *screen->teamOut;

    localSlot = -1;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr->clients[i] == mp_network_state.clientId) {
            localSlot = i;
            break;
        }
    }
    if (mp_match_settings_ptr != 0 && localSlot >= 0 && mp_match_settings_ptr->slotStates[localSlot] == 5) {
        goto use_sda;
    }
    if (screen->padIndex != 0) {
        if (event == 2) {
            mp_menu_select_item(screen, mp_menu_next_selectable(screen, -1), 0);
            return 1;
        }
        if (event == 1) {
            mp_menu_select_item(screen, mp_menu_prev_selectable(screen, -1), 0);
            return 1;
        }
        if (event == 5) {
            goto use_sda;
        }
    }
    if (event != 7) goto rest;
    manager = mp_menu_manager;
    goto tail;
use_sda:
    manager = mp_menu_manager_sda;
tail:
    *(s32 *)(manager + 0x284) = 0x2C;
    return 1;
rest:
    if (mp_menu_input(screen, event) != 0) {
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
    mp_menu_highlight_move(screen, arrows, 3, 3, 0.602f, position[1] + -0.0015f);
    handled = 0;
    if (screen->padIndex != 0) {
        handled = 1;
    }
    return handled;
}
/* localdecomp:end func_L39_006CBC70 */
