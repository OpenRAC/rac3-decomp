#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* declared by functions of L39_005E94F8.c, which this file was cut from */
extern void camera_options_screen_update(void *);

/* localdecomp:start func_L39_005E9B28 */
typedef struct {
    u8 pad0[0x1C4];
    s32 pressed;
    u8 pad1[0x1CC - 0x1C8];
    s32 f1CC;
    u8 pad2[0x5C0 - 0x1D0];
} CameraUpdatePad;

typedef struct {
    u8 pad0[0x2534];
    CameraUpdatePad *pad;
} CameraUpdateHero;

extern CameraUpdatePad mp_controllers_l39[];
extern s32 D_001D8584_sda;
__asm__(".extern D_L39_002429AC, 16");
extern u8 D_L39_002429AC;

extern s32 gui_context_index(void);
extern CameraUpdateHero *hero_local_get(s32);
extern void mp_request_slot_hold(s32, s32);
extern s32 list_widget_get(s32);
extern void list_widget_update_mp(s32, s32);
extern void camera_options_handle_input(void *);
extern void camera_options_refresh_values(void);
extern void camera_options_set_button_labels(void);
extern void options_menu_layout_button_labels(void);
extern void camera_options_update_slider(void);
extern s32 func_L01_00432F50(void);
extern void func_L01_0041A508(void);
extern void func_L01_00353C80(void *);
extern s32 gui_empty_screen_get(void);
extern void gui_screen_set_next(s32);

/* Update callback of the camera options screen: reads the player's pressed buttons, updates the
   list, handles input, refreshes the value texts, labels and slider, and closes the screen if a
   close was flagged. */
void camera_options_screen_update(void *screen) {
    s32 context = 0;
    CameraUpdateHero *ratchet;
    s32 pressed;

    switch (gui_context_index()) {
    case 0:
        break;
    case 1:
        context = 1;
        break;
    case 2:
        context = 2;
        break;
    case 3:
        context = 3;
        break;
    }
    ratchet = hero_local_get(gui_context_index());
    ratchet->pad->f1CC = 2;
    D_001D8584_sda = ratchet->pad - mp_controllers_l39;
    pressed = ratchet->pad->pressed;
    mp_request_slot_hold(gui_context_index(), 10);
    list_widget_update_mp(list_widget_get(context), pressed);
    camera_options_handle_input(screen);
    camera_options_refresh_values();
    camera_options_set_button_labels();
    options_menu_layout_button_labels();
    camera_options_update_slider();
    if (func_L01_00432F50() != 0) {
        func_L01_0041A508();
        func_L01_00353C80(screen);
        if (D_L39_002429AC == 0) {
            gui_screen_set_next(gui_empty_screen_get());
        }
    }
}
/* localdecomp:end func_L39_005E9B28 */
