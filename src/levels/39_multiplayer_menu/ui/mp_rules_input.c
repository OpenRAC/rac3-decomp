#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0069CE50 */
__asm__(".extern D_L39_00247914, 16");
extern s32 *mp_menu_manager;
void mp_profile_editor_set_preview_clip(s32, s32, s32, s32, s32);
s32 mp_menu_input(void *, s32);
s32 level_sound_play_now(s32, s32, s32);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

typedef struct RulesWidget RulesWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(RulesWidget *, s32, s32);
    u8 pad20[0x10];
    void (*getPosition)(RulesWidget *, f32 *, f32 *);
    u8 pad34[0x2C];
    void (*setChecked)(RulesWidget *, s32);
    s32 (*isChecked)(RulesWidget *);
    u8 pad68[0x24];
    s32 (*getSelection)(RulesWidget *);
    u8 pad90[0x1C];
    s32 (*getNumber)(RulesWidget *);
} RulesWidgetMethods;
struct RulesWidget {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x58];
    RulesWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    RulesWidget *items[12];
    u8 pad140[0x150];
    s32 focus;
    u8 pad294[0x18];
    s32 gameMode;
    s32 noVehicles;
    s32 teams;
    s32 playerNames;
    s32 style;
    s32 baseDefenses;
    s32 unlimitedAmmo;
    s32 spawnWithWeapons;
    s32 chargeBoots;
    u8 pad2D0[4];
    s32 captureLimit;
    s32 killLimit;
    u8 nodes;
} RulesScreen;

/*
 * Read back the active rule widgets and update the navigation arrows. Back returns to the calling
 * screen. Return 1 for a handled event, 0 otherwise.
 */
s32 mp_rules_input(RulesScreen *screen, s32 event) {
    f32 x;
    f32 y;
    s32 value;
    s32 i;
    s32 first;
    s32 last;
    s32 state;

    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    if (mp_menu_input(screen, event)) {
        switch (screen->focus) {
        case 0:
            screen->noVehicles = screen->items[0]->methods->isChecked(screen->items[0]) == 0;
            break;
        case 1:
            screen->nodes = screen->items[1]->methods->isChecked(screen->items[1]);
            break;
        case 7:
            screen->killLimit = screen->items[7]->methods->getNumber(screen->items[7]);
            break;
        case 8:
            screen->teams = screen->items[8]->methods->isChecked(screen->items[8]) != 0;
            break;
        case 2:
            screen->playerNames = screen->items[2]->methods->isChecked(screen->items[2]) != 0;
            break;
        case 9:
            screen->style = screen->items[9]->methods->getSelection(screen->items[9]);
            break;
        case 11:
            value = screen->items[11]->methods->getSelection(screen->items[11]);
            screen->style = value;
            if (screen->gameMode != 0) {
                break;
            }
            if (value == 1) {
                screen->nodes = value;
                screen->items[1]->methods->setChecked(screen->items[1], 1);
                screen->items[1]->methods->setState(screen->items[1], 2, 0);
                screen->baseDefenses = value;
                screen->items[3]->methods->setChecked(screen->items[3], 1);
                screen->items[3]->methods->setState(screen->items[3], 2, 0);
            } else {
                screen->items[1]->methods->setState(screen->items[1], 3, 0);
                screen->items[3]->methods->setState(screen->items[3], 3, 0);
            }
            break;
        case 10:
            screen->captureLimit = screen->items[10]->methods->getNumber(screen->items[10]);
            break;
        case 3:
            screen->baseDefenses = screen->items[3]->methods->isChecked(screen->items[3]) != 0;
            break;
        case 4:
            screen->unlimitedAmmo = screen->items[4]->methods->isChecked(screen->items[4]) != 0;
            break;
        case 5:
            screen->spawnWithWeapons = screen->items[5]->methods->isChecked(screen->items[5]) != 0;
            break;
        case 6:
            screen->chargeBoots = screen->items[6]->methods->isChecked(screen->items[6]) != 0;
            break;
        }
        return 1;
    }
    if ((u32)(event - 5) < 2) {
        level_sound_play_now(0x17, 0, 0);
        mp_menu_manager[0x284 / 4] = 0x2C;
        return 1;
    }
    screen->items[screen->focus]->methods->getPosition(screen->items[screen->focus], &x, &y);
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
    mp_menu_highlight_move(screen, (screen->focus != first) | ((screen->focus != last) ? 2 : 0), 3, 3, 0.602f, y + -0.0015f);
    return 0;
}
/* localdecomp:end func_L39_0069CE50 */
