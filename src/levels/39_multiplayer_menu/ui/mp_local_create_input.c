#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_local_create_input.h"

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
    s32 playerNames;
    s32 style;
    s32 baseDefenses;
    s32 unlimitedAmmo;
    s32 spawnWithWeapons;
    s32 chargeBoots;
    s32 weapons;
    char _p2D4[4];
    s32 timeLimit;
    s32 killLimit;
    s32 captureLimit;
    s32 nodes;
} LocalCreateScreen;

__asm__(".extern D_L39_00247A34, 16");
__asm__(".extern D_L39_00247A30, 16");
extern u8 mp_menu_transition_pending;
extern f32 mp_menu_transition_time;
__asm__(".extern D_L39_00247914, 16");
extern void *mp_menu_manager;
extern u8 D_L39_00248AA8[];
extern LocalCreateScreen *mp_menu_manager_sda;
extern u8 mp_menu_transition_pending_sda;
extern s32 mp_menu_input(void *, s32);
extern void mp_local_create_update_map(void *);
extern void mp_local_create_update_mode(void *);
extern void level_sound_play_now(s32, s32, s32);
extern void mp_menu_run_popup_40(void *, s32);
extern s32 mp_menu_run_game_options(void *, void *, s32, s32, s32, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
extern s32 mp_local_create_apply(void *);
extern void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

/*
 * Edit local match rules and prevent an unlimited game without a score target. Start opens the
 * player setup page. Return 1 for a handled event, 0 otherwise.
 */
s32 mp_local_create_input(LocalCreateScreen *screen, s32 event) {
    s32 result;
    s32 first;
    s32 last;
    s32 i;
    s32 arrows;
    LocalCreateWidget **items;
    f32 x;
    f32 y;

    if (mp_menu_transition_pending) {
        if (mp_menu_transition_time <= 0.0f) {
            mp_menu_manager_sda->nextScreen = 0x18;
        }
        return 1;
    }
    result = mp_menu_input(screen, event);
    if ((u32)(event - 3) < 2 || event == 7) {
        switch (screen->focus) {
        case 0:
            mp_local_create_update_map(screen);
            break;
        case 1: {
            s32 oldMode = screen->mode;
            mp_local_create_update_mode(screen);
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
        level_sound_play_now(0x17, 0, 0);
        mp_menu_transition_pending_sda = 1;
        return 1;
    }
    if (event == 7) {
        level_sound_play_now(4, 0, 0);
        if (screen->focus == 3) {
            mp_menu_run_popup_40(mp_menu_manager, (s32)&screen->weapons);
            return 1;
        }
        if (screen->focus == 4) {
            LocalCreateScreen *manager = mp_menu_manager_sda;
            result = screen->items[0]->methods->getSelection(screen->items[0]);
            mp_menu_run_game_options(manager, D_L39_00248AA8, 0, result, screen->mode, &screen->noVehicles, &screen->nodes, &screen->killLimit, &screen->teams, &screen->playerNames, &screen->style, &screen->captureLimit, &screen->baseDefenses, &screen->unlimitedAmmo, &screen->spawnWithWeapons, &screen->chargeBoots);
            return 1;
        }
    } else if (event == 6) {
        level_sound_play_now(4, 0, 0);
        if (mp_local_create_apply(screen)) {
            mp_menu_manager_sda->nextScreen = 0x17;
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
    mp_menu_highlight_move(screen, arrows, 3, 3, 0.293f, y + -0.0015f);
    return 0;
}
/* localdecomp:end func_L39_006AC468 */
