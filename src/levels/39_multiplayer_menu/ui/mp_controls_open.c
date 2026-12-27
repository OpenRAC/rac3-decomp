#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L39_0069DA60 */
typedef struct ControlsWidgetMethods ControlsWidgetMethods;
typedef struct ControlsWidget {
    u8 pad[0x60];
    ControlsWidgetMethods *methods;
} ControlsWidget;
struct ControlsWidgetMethods {
    u8 pad0[0x1C];
    void (*setState)(ControlsWidget *, s32, s32);
    u8 pad20[0x40 - 0x20];
    void (*setFont)(ControlsWidget *, s32);
    u8 pad44[0x48 - 0x44];
    void (*setAlignment)(ControlsWidget *, s32, s32);
    void (*setFlags)(ControlsWidget *, s32, s32);
    void (*setColor)(ControlsWidget *, s32);
    u8 pad54[0x60 - 0x54];
    void (*setChecked)(ControlsWidget *, s32);
    u8 pad64[0x88 - 0x64];
    void (*setSelection)(ControlsWidget *, s32);
    u8 pad8C[0xA8 - 0x8C];
    void (*setNumber)(ControlsWidget *, s32);
};
typedef struct ControlsPreset {
    u8 axisTwo;
    u8 axisOne;
    u8 pad[2];
    s32 sensitivity;
} ControlsPreset;
typedef struct ControlsProfile {
    s32 layout;
    ControlsPreset presets[4];
    u8 pad24[0x171 - 0x24];
    u8 toggle;
} ControlsProfile;
typedef struct ControlsChanges {
    s32 layout;
    u8 toggle;
    u8 pad5[3];
    ControlsPreset presets[3];
} ControlsChanges;
typedef struct ControlsScreen {
    u8 pad0[0x110];
    ControlsWidget *items[7];
    u8 pad12C[0x2A8 - 0x12C];
    ControlsChanges controls;
    ControlsProfile *profile;
} ControlsScreen;
extern s32 D_001DCC24_sda;
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);
extern void mp_controls_refresh_diagram(void *);

/*
 * Screen 42 (Controls and struct CameraTransform). Load the three controller presets and show the selected scheme
 * on the pad diagram.
 */
void mp_controls_open(ControlsScreen *screen)
{
    s32 i;
    ControlsProfile *profile;
    s32 scheme;


    mp_menu_slot_push(0x1D0000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0x18C8));
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    mp_menu_scroll_arrow_set(screen, 0, 0.5f, 0.346f, 0.82f, 0.41f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 1, 0.5f, 0.71f, 0.82f, 0.3f, 0x332299DE);
    mp_menu_row_bars_set(screen, 0, 4, 0x331465B7, 0.5f, 0.626f, 0.055999994f, 0.78f);
    mp_menu_highlight_set(screen, 0, 3, 3, 2.0f, 2.0f, 0.8f, 0.04f, 0.045f, 0.0f);
    mp_menu_enter(screen);

    for (i = 0; i < 6; i++) {
        if (i != 3) {
            screen->items[i]->methods->setFont(screen->items[i], 1);
            screen->items[i]->methods->setFlags(screen->items[i], 0x40, 1);
            screen->items[i]->methods->setState(screen->items[i], 3, 0);
        }
    }
    screen->items[6]->methods->setColor(screen->items[6], D_001DCC24_sda);
    screen->items[4]->methods->setState(screen->items[4], 1, 0);
    screen->items[3]->methods->setState(screen->items[3], 3, 0);
    screen->items[4]->methods->setAlignment(screen->items[4], 1, 3);

    profile = screen->profile;
    if (profile != 0) {
        screen->controls.layout = profile->presets[3].axisTwo;
        screen->controls.toggle = profile->toggle != 0;
        for (scheme = 0; scheme < 3; scheme++) {
            screen->controls.presets[scheme].sensitivity = screen->profile->presets[scheme].sensitivity;
            screen->controls.presets[scheme].axisTwo = screen->profile->presets[scheme].axisTwo;
            screen->controls.presets[scheme].axisOne = screen->profile->presets[scheme].axisOne;
        }
        screen->items[0]->methods->setSelection(screen->items[0], screen->profile->presets[3].axisTwo);
        screen->items[1]->methods->setSelection(screen->items[1], screen->profile->presets[screen->profile->presets[3].axisTwo].axisOne);
        if (screen->profile->presets[3].axisTwo == 0) {
            screen->items[2]->methods->setSelection(screen->items[2], screen->profile->presets[screen->profile->presets[3].axisTwo].axisTwo ^ 1);
        } else {
            screen->items[2]->methods->setSelection(screen->items[2], screen->profile->presets[screen->profile->presets[3].axisTwo].axisTwo);
        }
        screen->items[3]->methods->setNumber(screen->items[3], screen->profile->presets[screen->profile->presets[3].axisTwo].sensitivity);
        screen->items[5]->methods->setChecked(screen->items[5], screen->controls.toggle);
    }
    mp_controls_refresh_diagram(screen);
}
/* localdecomp:end func_L39_0069DA60 */
