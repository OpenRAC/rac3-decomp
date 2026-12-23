#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0069DE00 */
extern void mp_menu_close(void *);
extern void mp_controls_close(void *);

extern void mp_menu_slot_pop();
/* mp_controls_close: (screen) Pop the GUI slot and close the Controls and Camera widgets. */
void mp_controls_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_0069DE00 */

/* localdecomp:start func_L39_0069DE30 */
typedef struct ControlsWidget ControlsWidget;
typedef struct {
    u8 pad0[0x30];
    void (*getPosition)(ControlsWidget *, f32 *, f32 *);
    u8 pad34[0x50 - 0x34];
    void (*setColor)(ControlsWidget *, s32);
    u8 pad54[0x64 - 0x54];
    s32 (*isChecked)(ControlsWidget *);
    u8 pad68[0x88 - 0x68];
    void (*setSelection)(ControlsWidget *, s32);
    s32 (*getSelection)(ControlsWidget *);
    u8 pad90[0xA8 - 0x90];
    void (*setNumber)(ControlsWidget *, s32);
    s32 (*getNumber)(ControlsWidget *);
} ControlsWidgetMethods;
struct ControlsWidget {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x60 - 8];
    ControlsWidgetMethods *methods;
};
typedef struct {
    u8 axisTwo;
    u8 axisOne;
    s32 sensitivity;
} ControlsPreset;
typedef struct {
    u8 axisTwo;
    u8 axisOne;
    s32 sensitivity;
} ControlsSavedPreset;
typedef struct {
    u8 pad0[4];
    ControlsSavedPreset presets[3];
    u8 layout;
    u8 pad1D[0x171 - 0x1D];
    u8 toggle;
} ControlsProfile;
typedef struct {
    u8 pad0[0x110];
    ControlsWidget *items[6];
    u8 pad128[0];
    ControlsWidget *item6;
    u8 pad12C[0x290 - 0x12C];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 layout;
    u8 toggle;
    u8 pad2AD[3];
    ControlsPreset presets[3];
    ControlsProfile *profile;
} ControlsScreen;

extern s32 D_001DCC24_sda;
__asm__(".extern D_L39_00247914, 16");
extern s32 *mp_menu_manager;
s32 level_sound_play_now(s32, s32, s32);
s32 mp_menu_input(void *, s32);
void mp_controls_refresh_diagram(void *);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

/* mp_controls_input: (screen, event) Switch layouts and edit the axes and sensitivity. Back
 * writes the three presets to the bound profile. Return 1 for a handled event, 0 otherwise. */
s32 mp_controls_input(ControlsScreen *screen, s32 event) {
    screen->item6->methods->setColor(screen->item6, D_001DCC24_sda);
    /* Back commits all three layouts before popping the overlay. */
    if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
        if (screen->profile != 0) {
            s32 i;
            screen->profile->layout = screen->layout;
            screen->profile->toggle = screen->toggle;
            for (i = 0; i < 3; i++) {
                screen->profile->presets[i].sensitivity = screen->presets[i].sensitivity;
                screen->profile->presets[i].axisTwo = screen->presets[i].axisTwo;
                screen->profile->presets[i].axisOne = screen->presets[i].axisOne;
            }
        }
        mp_menu_manager[0x284 / 4] = 0x2C;
        return 1;
    }
    if (mp_menu_input(screen, event) != 0) {
        if (screen->focus == 0) {
            screen->layout = screen->items[0]->methods->getSelection(screen->items[0]);
            screen->items[1]->methods->setSelection(screen->items[1], screen->presets[screen->layout].axisOne);
            if (screen->layout == 0) {
                screen->items[2]->methods->setSelection(screen->items[2], screen->presets[0].axisTwo ^ 1);
            } else {
                screen->items[2]->methods->setSelection(screen->items[2], screen->presets[screen->layout].axisTwo);
            }
            screen->items[3]->methods->setNumber(screen->items[3], screen->presets[screen->layout].sensitivity);
            mp_controls_refresh_diagram(screen);
        }
        if (screen->focus == 1) {
            screen->presets[screen->layout].axisOne = screen->items[1]->methods->getSelection(screen->items[1]) != 0;
        }
        if (screen->focus == 2) {
            if (screen->layout == 0) {
                screen->presets[screen->layout].axisTwo = (screen->items[2]->methods->getSelection(screen->items[2]) ^ 1) != 0;
            } else {
                screen->presets[screen->layout].axisTwo = screen->items[2]->methods->getSelection(screen->items[2]) != 0;
            }
        }
        if (screen->focus == 3) {
            screen->presets[screen->layout].sensitivity = screen->items[3]->methods->getNumber(screen->items[3]);
        }
        if (screen->focus == 5) {
            screen->toggle = screen->items[5]->methods->isChecked(screen->items[5]);
        }
        return 1;
    }
    if (screen->focus != -1) {
        f32 x;
        f32 y;
        s32 first;
        s32 last;
        s32 i;
        s32 state;
        screen->items[screen->focus]->methods->getPosition(screen->items[screen->focus], &x, &y);
        first = -1;
        last = -1;
        for (i = 0; i < 6; i++) {
            if ((state = screen->items[i]->state) == 3 || state == 4 || state == 5) {
                if (first == -1) {
                    first = i;
                }
                last = i;
            }
        }
        mp_menu_highlight_move(screen, (screen->focus != first) | (screen->focus != last ? 2 : 0), 3, 3, 0.5f, y);
    }
    return 0;
}
/* localdecomp:end func_L39_0069DE30 */
