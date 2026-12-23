#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_create_input.h"

/* localdecomp:start func_L39_0069A630 */
typedef struct CreateWidget CreateWidget;
typedef struct {
    u8 pad0[0x20];
    void (*changeState)(CreateWidget *, s32, s32);
    void (*setText)(CreateWidget *, u8 *);
    u8 pad28[0x8];
    void (*getPosition)(CreateWidget *, f32 *, f32 *);
    u8 pad34[0x2C];
    void (*setChecked)(CreateWidget *, s32);
    s32 (*isChecked)(CreateWidget *);
    u8 pad68[0x24];
    s32 (*getSelection)(CreateWidget *);
    u8 pad90[0x18];
    void (*setNumber)(CreateWidget *, s32);
    s32 (*getNumber)(CreateWidget *);
    u8 padB0[0x8];
    void (*setEditText)(CreateWidget *, u8 *);
    u8 padBC[0x8];
    u8 *(*getEditText)(CreateWidget *);
} CreateWidgetMethods;
struct CreateWidget {
    u8 pad0[0x4];
    s32 state;
    u8 pad8[0x58];
    CreateWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    CreateWidget *items[12];
    u8 pad140[0x150];
    s32 focus;
    u8 pad294[0x14];
    s32 source;
    s32 mode;
    s32 savedMode;
    s32 noVehicles;
    s32 teams;
    s32 option22;
    s32 style;
    s32 option25;
    s32 option28;
    s32 option27;
    s32 names;
    s32 weapons;
    u8 pad2D8[0x4];
    s32 timeLimit;
    s32 killLimit;
    s32 captureLimit;
    s32 nodes;
    u8 pad2EC[0x18];
    u8 gameName[0x80];
    u8 settings[1];
} CreateScreen;
typedef struct {
    u8 pad0[0xE0];
    s32 city;
    u8 padE4[0x1A0];
    s32 nextScreen;
} CreateMenuStack;
typedef struct {
    u8 pad0[0x4C];
    s32 *channels;
} CreateChannelsData;

extern CreateMenuStack *mp_menu_manager_l39;
__asm__(".extern D_00247914, 16");
extern u8 D_00248138[];
extern CreateMenuStack *mp_menu_manager;
extern CreateChannelsData *mp_lobby_context;

s32 mp_menu_input(CreateScreen *, s32);
void fast_mem_zero(u8 *, s32);
void mp_strncpy(u8 *, u8 *, s32);
void mp_create_update_map(CreateScreen *);
void mp_create_update_mode(CreateScreen *);
s32 mp_active_player_count(void);
s32 level_sound_play_now(s32, s32, s32);
void mp_city_set_channel(s32, s32);
void mp_menu_run_popup_40(CreateMenuStack *, s32 *);
s32 mp_game_settings_get(u8 *, s32);
s32 mp_menu_run_game_options(CreateMenuStack *, u8 *, s32, s32, s32, s32 *, s32 *, s32 *,
                       s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
u8 *text_get(s32);
s32 mp_menu_text_input(CreateMenuStack *, u8 *, u8 *, s32, s32, s32, s32);
void mp_menu_select_item(CreateScreen *, s32, s32);
s32 mp_create_submit(CreateScreen *);
void mp_menu_highlight_move(CreateScreen *, s32, s32, s32, f32, f32);

/* mp_create_input: (screen, event) Keep reservations and local players within capacity. Open
 * the option dialogs or create the game on Start. Return 1 for a handled event, 0 otherwise. */
s32 mp_create_input(CreateScreen *screen, s32 event) {
    s32 handled;

    handled = mp_menu_input(screen, event);
    if ((u32)(event - 3) < 2 || event == 7) {
        switch (screen->focus) {
        case 0: {
            u8 *editedName = screen->items[0]->methods->getEditText(screen->items[0]);
            if (editedName != 0 && editedName[0] != 0) {
                fast_mem_zero(screen->gameName, 0x11);
                mp_strncpy(screen->gameName, editedName, 0x10);
            } else {
                screen->items[0]->methods->setEditText(screen->items[0], screen->gameName);
            }
            break;
        }
        case 1:
            mp_create_update_map(screen);
            break;
        case 2: {
            s32 oldMode = screen->mode;
            mp_create_update_mode(screen);
            if (oldMode != screen->mode) {
                screen->savedMode = screen->mode;
            }
            break;
        }
        case 3: {
            s32 reservedA, reservedB, localPlayers, capacity, excess;
            reservedA = screen->items[4]->methods->getNumber(screen->items[4]);
            reservedB = screen->items[5]->methods->getNumber(screen->items[5]);
            localPlayers = screen->items[6]->methods->getNumber(screen->items[6]);
            capacity = screen->items[3]->methods->getNumber(screen->items[3]);
            /* The two reserved groups and the local party share the player limit. */
            excess = localPlayers + reservedB + reservedA - capacity;
            if (excess > 0) {
                if (excess < reservedA) {
                    reservedA -= excess;
                    excess = 0;
                } else {
                    excess -= reservedA;
                    reservedA = 0;
                }
                if (excess < reservedB) {
                    reservedB -= excess;
                    excess = 0;
                } else {
                    excess -= reservedB;
                    reservedB = 0;
                }
                if (excess < localPlayers) {
                    localPlayers -= excess;
                    excess = 0;
                } else {
                    excess -= localPlayers;
                    localPlayers = 0;
                }
            }
            screen->items[4]->methods->setNumber(screen->items[4], reservedA);
            screen->items[5]->methods->setNumber(screen->items[5], reservedB);
            screen->items[6]->methods->setNumber(screen->items[6], localPlayers);
            break;
        }
        case 5: {
            s32 reservedA, reservedB, localPlayers, capacity;
            reservedA = screen->items[4]->methods->getNumber(screen->items[4]);
            reservedB = screen->items[5]->methods->getNumber(screen->items[5]);
            capacity = screen->items[3]->methods->getNumber(screen->items[3]);
            localPlayers = screen->items[6]->methods->getNumber(screen->items[6]);
            capacity -= localPlayers;
            if (capacity < reservedB) {
                reservedB = 0;
            }
            capacity -= reservedB;
            if (capacity < reservedA) {
                reservedA = capacity;
            }
            screen->items[4]->methods->setNumber(screen->items[4], reservedA);
            screen->items[5]->methods->setNumber(screen->items[5], reservedB);
            break;
        }
        case 4: {
            s32 reservedA, reservedB, localPlayers, capacity;
            reservedA = screen->items[4]->methods->getNumber(screen->items[4]);
            reservedB = screen->items[5]->methods->getNumber(screen->items[5]);
            capacity = screen->items[3]->methods->getNumber(screen->items[3]);
            localPlayers = screen->items[6]->methods->getNumber(screen->items[6]);
            capacity -= localPlayers;
            if (capacity < reservedA) {
                reservedA = 0;
            }
            capacity -= reservedA;
            if (capacity < reservedB) {
                reservedB = capacity;
            }
            screen->items[4]->methods->setNumber(screen->items[4], reservedA);
            screen->items[5]->methods->setNumber(screen->items[5], reservedB);
            break;
        }
        case 6: {
            s32 reservedA, reservedB, localPlayers, capacity;
            reservedA = screen->items[4]->methods->getNumber(screen->items[4]);
            reservedB = screen->items[5]->methods->getNumber(screen->items[5]);
            capacity = screen->items[3]->methods->getNumber(screen->items[3]);
            localPlayers = screen->items[6]->methods->getNumber(screen->items[6]);
            if (capacity < localPlayers + reservedB + reservedA) {
                screen->items[6]->methods->setNumber(screen->items[6], 1);
            }
            break;
        }
        case 7:
            screen->timeLimit = screen->items[7]->methods->getNumber(screen->items[7]);
            if (((screen->mode == 1 && screen->captureLimit == 0) || (screen->mode == 2 && screen->killLimit == 0)) &&
                screen->timeLimit == 0) {
                if (event == 3) {
                    screen->timeLimit = 0x23;
                } else {
                    screen->timeLimit = 5;
                }
                screen->items[7]->methods->setNumber(screen->items[7], screen->timeLimit);
            }
            break;
        case 8:
            if (screen->items[8]->methods->isChecked(screen->items[8])) {
                if (screen->source != 4) {
                    screen->items[9]->methods->changeState(screen->items[9], 3, 0);
                } else {
                    screen->items[9]->methods->changeState(screen->items[9], 2, 0);
                }
            } else {
                screen->items[9]->methods->changeState(screen->items[9], 0, 0);
            }
            break;
        }
    }

    if (screen->items[6]->methods->getNumber(screen->items[6]) == 2 && mp_active_player_count() < 2) {
        screen->items[6]->methods->setNumber(screen->items[6], 1);
    }
    if (((screen->mode == 1 && screen->captureLimit == 0) || (screen->mode == 2 && screen->killLimit == 0)) &&
        screen->timeLimit == 0) {
        screen->timeLimit = 5;
        screen->items[7]->methods->setNumber(screen->items[7], 5);
    }

    if (handled != 0) {
        return 1;
    }

    /* Back returns to Online Play or the city that opened this page. */
    if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
        if (screen->source == 0) {
            mp_menu_manager_l39->nextScreen = 0x19;
            return 1;
        }
        mp_city_set_channel(mp_menu_manager_l39->city, *mp_lobby_context->channels);
        mp_menu_manager_l39->nextScreen = 0x1F;
        return 1;
    }
    if (event == 7) {
        if (screen->focus == 10) {
            level_sound_play_now(4, 0, 0);
            mp_menu_run_popup_40(mp_menu_manager_l39, &screen->weapons);
            return 1;
        }
        if (screen->focus == 11) {
            s32 ruleSet;
            CreateMenuStack *manager;
            s32 mapIndex;
            level_sound_play_now(4, 0, 0);
            ruleSet = 0;
            if (screen->source == 3) {
                ruleSet = 2;
            } else if (screen->source == 2) {
                ruleSet = 1;
            } else if (screen->source == 0 || screen->source == 1) {
                ruleSet = 0;
            } else if (screen->source == 4) {
                ruleSet = mp_game_settings_get(screen->settings, 0xC);
            }
            manager = mp_menu_manager;
            mapIndex = screen->items[1]->methods->getSelection(screen->items[1]);
            mp_menu_run_game_options(manager, D_00248138, ruleSet, mapIndex, screen->mode, &screen->noVehicles,
                              &screen->nodes, &screen->killLimit, &screen->teams, &screen->option22, &screen->style,
                              &screen->captureLimit, &screen->option25, &screen->option28, &screen->option27, &screen->names);
            screen->teams = (screen->source == 3) ? 1 : screen->teams;
            return 1;
        }
        if (screen->focus == 9) {
            u8 password[0x20];
            CreateMenuStack *manager;
            u8 *prompt;
            level_sound_play_now(4, 0, 0);
            mp_strncpy(password, (u8 *)screen->items[9] + 0x14, 0x11);
            password[0x10] = 0;
            manager = mp_menu_manager;
            prompt = text_get(0x1183);
            mp_menu_text_input(manager, prompt, password, 0, 0x11, 1, 0);
            if (password[0] == 0) {
                screen->items[8]->methods->setChecked(screen->items[8], 0);
                screen->items[9]->methods->changeState(screen->items[9], 0, 0);
                mp_menu_select_item(screen, 8, 0);
            } else {
                screen->items[9]->methods->setText(screen->items[9], password);
            }
            return 1;
        }
    } else if (event == 6) {
        level_sound_play_now(4, 0, 0);
        if (mp_create_submit(screen)) {
            mp_menu_manager->nextScreen = 0x21;
            return 1;
        }
    }

    {
        CreateWidget *item;
        f32 x, y;
        s32 i, first, last, flags, state;

        item = screen->items[screen->focus];
        item->methods->getPosition(item, &x, &y);
        first = -1;
        last = -1;
        for (i = 0; i < 12; i++) {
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
        mp_menu_highlight_move(screen, flags, 3, 3, 0.293f, y + -0.0015f);
    }
    return 0;
}
/* localdecomp:end func_L39_0069A630 */
