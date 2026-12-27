#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0069C788 */
typedef struct RulesWidget RulesWidget;
typedef struct {
    u8 pad0[0x1C];
    s32 (*setState)(RulesWidget *, s32, s32);
    u8 pad20[0x20];
    void (*setFont)(RulesWidget *, s32);
    void (*setTextOffset)(RulesWidget *, s32, f32, f32);
    u8 pad48[0x4];
    void (*setFlags)(RulesWidget *, s32, s32);
    u8 pad50[0x10];
    s32 (*setChecked)(RulesWidget *, s32);
    u8 pad64[0x24];
    void (*setSelection)(RulesWidget *, s32);
    u8 pad8C[0x1C];
    void (*setNumber)(RulesWidget *, s32);
} RulesWidgetMethods;
struct RulesWidget {
    u8 pad0[0x60];
    RulesWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    RulesWidget *items[12];
    u8 pad140[0x2A8 - 0x140];
    s32 ruleSet;
    s32 gameMode;
    s32 noVehicles;
    s32 teams;
    s32 playerNames;
    s32 style;
    s32 baseDefenses;
    s32 unlimitedAmmo;
    s32 spawnWithWeapons;
    s32 chargeBoots;
    s32 mapIndex;
    s32 captureLimit;
    s32 killLimit;
    u8 nodes;
} RulesScreen;

extern s32 mp_menu_slot_push(s32);
extern void mp_menu_enter(void *);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);
extern void mp_menu_highlight_set(void *, f32, f32, f32, f32, f32, f32, s32, s32, s32);


/*
 * Screen 13 (extra game options). Show the controls for the game mode. Lock options that the map
 * or clan rules fix.
 */
void mp_rules_open(RulesScreen *screen)
{
    s32 i;
    RulesWidget **item;

    mp_menu_slot_push(0x2E0000);
    mp_menu_enter(screen);
    mp_menu_row_bars_set(screen, 0, 8, 0.602f, 0.41927778720855713f, 0.05277779698371887f, 0.45499998f, 0x332299DE);
    mp_menu_highlight_set(screen, 1.5f, 1.5f, 0.45499998f, 0.035f, 0.041f, 0.1f, 0, 3, 3);

    item = screen->items;
    for (i = 11; i >= 0; i--) {
        (*item)->methods->setFont(*item, 1);
        (*item)->methods->setFlags(*item, 0x40, 1);
        item++;
    }

    /* Mode 0 is Siege, 1 is CTF and 2 is Deathmatch. */
    if (screen->gameMode == 0) {
        screen->items[1]->methods->setState(screen->items[1], 3, 0);
        screen->items[3]->methods->setState(screen->items[3], 3, 0);
        screen->items[11]->methods->setState(screen->items[11], 3, 0);
        screen->items[8]->methods->setState(screen->items[8], 0, 0);
        screen->items[7]->methods->setState(screen->items[7], 0, 0);
        screen->items[9]->methods->setState(screen->items[9], 0, 0);
        screen->items[10]->methods->setState(screen->items[10], 0, 0);
    } else if (screen->gameMode == 1) {
        screen->items[1]->methods->setState(screen->items[1], 3, 0);
        screen->items[3]->methods->setState(screen->items[3], 3, 0);
        screen->items[9]->methods->setState(screen->items[9], 3, 0);
        screen->items[10]->methods->setState(screen->items[10], 3, 0);
        screen->items[8]->methods->setState(screen->items[8], 0, 0);
        screen->items[7]->methods->setState(screen->items[7], 0, 0);
        screen->items[11]->methods->setState(screen->items[11], 0, 0);
    } else {
        screen->items[8]->methods->setState(screen->items[8], 3, 0);
        screen->items[7]->methods->setState(screen->items[7], 3, 0);
        screen->items[1]->methods->setState(screen->items[1], 2, 0);
        screen->items[3]->methods->setState(screen->items[3], 2, 0);
        screen->items[9]->methods->setState(screen->items[9], 0, 0);
        screen->items[10]->methods->setState(screen->items[10], 0, 0);
        screen->items[11]->methods->setState(screen->items[11], 0, 0);
    }

    screen->items[3]->methods->setTextOffset(screen->items[3], 1, 0.32625002f, 0.0f);
    screen->items[4]->methods->setTextOffset(screen->items[4], 1, 0.32625002f, 0.0f);
    screen->items[5]->methods->setTextOffset(screen->items[5], 1, 0.32625002f, 0.0f);
    screen->items[6]->methods->setTextOffset(screen->items[6], 1, 0.32625002f, 0.0f);

    if (screen->ruleSet == 2 && screen->gameMode == 2) {
        screen->teams = 1;
        screen->items[8]->methods->setState(screen->items[8], 2, 0);
    }

    screen->items[0]->methods->setChecked(screen->items[0], screen->noVehicles == 0);
    screen->items[1]->methods->setChecked(screen->items[1], screen->nodes);
    screen->items[7]->methods->setNumber(screen->items[7], screen->killLimit);
    screen->items[8]->methods->setChecked(screen->items[8], screen->teams == 1);
    screen->items[2]->methods->setChecked(screen->items[2], screen->playerNames == 1);
    screen->items[9]->methods->setSelection(screen->items[9], screen->style);
    screen->items[11]->methods->setSelection(screen->items[11], screen->style);
    screen->items[10]->methods->setNumber(screen->items[10], screen->captureLimit);
    screen->items[3]->methods->setChecked(screen->items[3], screen->baseDefenses == 1);
    screen->items[4]->methods->setChecked(screen->items[4], screen->unlimitedAmmo == 1);
    screen->items[5]->methods->setChecked(screen->items[5], screen->spawnWithWeapons == 1);
    screen->items[6]->methods->setChecked(screen->items[6], screen->chargeBoots == 1);

    if (screen->mapIndex >= 5) {
        screen->noVehicles = 1;
        screen->items[0]->methods->setState(screen->items[0], 2, 0);
    } else {
        screen->items[0]->methods->setState(screen->items[0], 3, 0);
    }

    if (screen->mapIndex >= 6 || screen->gameMode == 2) {
        screen->nodes = 0;
        screen->items[1]->methods->setState(screen->items[1], 2, 0);
        screen->baseDefenses = 0;
        screen->items[3]->methods->setState(screen->items[3], 2, 0);
    } else {
        screen->items[1]->methods->setState(screen->items[1], 3, 0);
        screen->items[3]->methods->setState(screen->items[3], 3, 0);
    }

    if (screen->gameMode == 0) {
        if (screen->style == 1) {
            screen->nodes = 1;
            screen->items[1]->methods->setChecked(screen->items[1], 1);
            screen->items[1]->methods->setState(screen->items[1], 2, 0);
            screen->baseDefenses = 1;
            screen->items[3]->methods->setChecked(screen->items[3], 1);
            screen->items[3]->methods->setState(screen->items[3], 2, 0);
        } else {
            screen->items[1]->methods->setState(screen->items[1], 3, 0);
            screen->items[3]->methods->setState(screen->items[3], 3, 0);
        }
    }
}
/* localdecomp:end func_L39_0069C788 */
