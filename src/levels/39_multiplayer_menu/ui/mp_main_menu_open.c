#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006B09C0 */
typedef struct MainMenuWidget MainMenuWidget;
typedef struct MainMenuWidgetMethods {
    u8 pad0[0x1C];
    void (*setState)(MainMenuWidget *, s32, s32);
    u8 pad20[0x44 - 0x20];
    void (*setTextOffset)(MainMenuWidget *, s32, f32, f32);
    void (*setAlignment)(MainMenuWidget *, s32, s32);
    void (*setFlags)(MainMenuWidget *, s32, s32);
    u8 pad50[0xB8 - 0x50];
    void (*setEditText)(MainMenuWidget *, s32);
} MainMenuWidgetMethods;
struct MainMenuWidget {
    u8 pad[0x60];
    MainMenuWidgetMethods *methods;
};

typedef struct MainMenuScreen {
    u8 pad0[0x110];
    MainMenuWidget *items[4];
    MainMenuWidget *description;
    u8 pad124[0x2A8 - 0x124];
    u8 savedFlag;
    u8 pad2A9[3];
    s32 displayState;
} MainMenuScreen;

typedef struct { u8 pad0[0x280]; u8 displayFlag; } MainMenuDisplayFlagData;
__asm__(".extern D_L39_00247914, 16");
extern MainMenuDisplayFlagData *mp_menu_manager;
typedef struct {
    u8 pad0[0x120];
    s32 mode;
    s32 pad124;
    s32 clock;
    u8 pad12C[0x2C9 - 0x12C];
    u8 networkFlag;
    u8 pad2CA[0x63C - 0x2CA];
    s32 flags;
} MainMenuModeData;
extern MainMenuModeData mp_network_state;
extern s32 mp_menu_frame_elements[];
s32 mp_menu_slot_push(s32);
void mp_menu_frame_reset(s32);
void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void mp_menu_status_line_hide(void *);
void mp_menu_enter(void *);
s32 gui_model_set_frame(s32, f32);
s32 text_get(s32);
s32 mp_menu_select_item(void *, s32, s32);

/* mp_main_menu_open: (screen) Screen 24 (multiplayer main menu). Restore the menu appearance
 * and reset network state before choosing a play mode. */
void mp_main_menu_open(MainMenuScreen *screen)
{
    s32 i;
    MainMenuDisplayFlagData *manager = mp_menu_manager;
    u8 previous = manager->displayFlag;

    manager->displayFlag = 1;
    screen->displayState = 0;
    screen->savedFlag = previous;
    mp_menu_slot_push(0x380000);
    mp_menu_frame_reset(1);
    mp_menu_row_bars_set(screen, 0, 3, 0.501f, 0.4257500171661377f, 0.07825002074241638f, 0.432f, 0x332299DE);
    mp_menu_highlight_set(screen, 0, 3, 3, 1.5f, 1.5f, 0.432f, 0.057f, 0.057f, 0.1f);
    mp_menu_status_line_hide(screen);
    mp_menu_enter(screen);
    gui_model_set_frame(mp_menu_frame_elements[0], 0.5f);
    gui_model_set_frame(mp_menu_frame_elements[1], 0.5f);
    gui_model_set_frame(mp_menu_frame_elements[2], 0.5f);
    gui_model_set_frame(mp_menu_frame_elements[3], 0.5f);
    for (i = 0; i < 4; i++) {
        screen->items[i]->methods->setFlags(screen->items[i], 0x40, 1);
        screen->items[i]->methods->setTextOffset(screen->items[i], 1, 0.432f, 0.0f);
    }
    if (mp_network_state.networkFlag != 0) {
        screen->description->methods->setState(screen->description, 0, 0);
    } else {
        screen->description->methods->setState(screen->description, 1, 0);
        screen->description->methods->setEditText(screen->description, text_get(0x1A5F));
        screen->description->methods->setAlignment(screen->description, 3, 3);
    }
    if (mp_network_state.networkFlag == 0) {
        screen->items[0]->methods->setState(screen->items[0], 2, 0);
        mp_menu_select_item(screen, 1, 0);
    } else {
        mp_menu_select_item(screen, 0, 0);
    }
    mp_network_state.mode = 2;
    mp_network_state.clock = 0;
    mp_network_state.flags = 0;
}
/* localdecomp:end func_L39_006B09C0 */
