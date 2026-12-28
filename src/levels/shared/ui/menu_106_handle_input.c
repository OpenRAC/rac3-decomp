#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_106_handle_input.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/ui_types.h"


/* declared by functions of L01_004A1910.c, which this file was cut from */
extern s32 menu_106_selected_row;
extern s32 gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);

/* localdecomp:start func_L01_004A1D40 */
extern struct Pad *hero_pad;
__asm__(".extern D_L01_001D9660, 4");
extern s32 pause_menu_main_screen(void);
extern void level_sound_play(s32, s32, s32);
extern s32 pause_options_menu_get(s32);
extern s32 pause_list_menu_get(void);

/* Input handling of the menu titled with text 0x106: cross activates the row; triangle, select
   or start goes to the pause menu's main screen; L2 and R2 switch to other menu screens. */
void menu_106_handle_input(s32 screen) {
    u32 pressed;

    if (menu_106_selected_row >= 0 && (hero_pad->menu_pressed & PAD_CONFIRM)) {
        menu_106_activate_row(screen);
    }
    pressed = hero_pad->menu_pressed;
    if (pressed & 0x910) {
        gui_screen_set_next(pause_menu_main_screen());
        gui_screen_set_stopped(screen);
    } else if (pressed & 1) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_options_menu_get(0));
        gui_screen_set_stopped(screen);
    } else if (pressed & 2) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_list_menu_get());
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_004A1D40 */
