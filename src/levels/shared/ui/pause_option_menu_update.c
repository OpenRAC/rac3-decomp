#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_option_menu_update.h"
#include "structs/pad.h"
#include "structs/ui_types.h"

typedef struct ImageLoaderObject ImageLoaderObject;

/* declared by functions of L01_004838A0.c, which this file was cut from */

/* localdecomp:start func_L01_00483DD8 */
typedef struct {
    s32 element_id;
    u8 pad4[4];
    u8 on;
    u8 pad9[7];
} PauseOptionRow;
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern u8 pause_option_menu_rows[8];
__asm__(".extern D_L01_001D84B0, 8");
extern s32 pause_option_menu_selection;
extern f32 pause_option_menu_highlight_step;
extern s32 pause_option_menu_row_actions[2];
__asm__(".extern D_L01_001D84BC, 16");
extern void pause_menu_call_empty_hooks(void);
extern void *pause_menu_exit_screen(void);
extern s32 gui_screen_set_next(s32);
extern void gui_screen_set_stopped(void *);
extern s32 level_sound_play(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, u32);

/* Update callback of the three-option menu: moves the selection past disabled options, runs the
   chosen one on Cross, leaves the menu on Triangle, Select or Start, and places the highlight. */
void pause_option_menu_update(void *screen) {
    s32 pressed;
    s32 found;
    s32 i;
    PauseOptionRow *option;
    pause_menu_call_empty_hooks();
    pressed = hero_pad->menu_pressed;
    if (pressed & 0x4000) {
        found = 0;
        do {
            pause_option_menu_selection++;
            if (pause_option_menu_selection >= 3) {
                pause_option_menu_selection = 0;
            }
            if (((PauseOptionRow *)pause_option_menu_rows)[pause_option_menu_selection].on) {
                found = 1;
            }
        } while (!found);
        level_sound_play(3, 0, 0);
    } else if (pressed & 0x1000) {
        found = 0;
        do {
            pause_option_menu_selection--;
            if (pause_option_menu_selection < 0) {
                pause_option_menu_selection = 2;
            }
            if (((PauseOptionRow *)pause_option_menu_rows)[pause_option_menu_selection].on) {
                found = 1;
            }
        } while (!found);
        level_sound_play(3, 0, 0);
    } else if (pressed & PAD_CONFIRM) {
        if (((PauseOptionRow *)pause_option_menu_rows)[pause_option_menu_selection].on) {
            void (*action)(void) = (void (*)(void))pause_option_menu_row_actions[pause_option_menu_selection * 4];
            if (action != 0) {
                action();
                gui_screen_set_stopped(screen);
                level_sound_play(4, 0, 0);
            }
        }
    } else if (pressed & 0x910) {
        gui_screen_set_next(pause_menu_exit_screen());
        gui_screen_set_stopped(screen);
    }
    gui_element_set_position(0xD0028, 0.5f, 0.5f - pause_option_menu_highlight_step + (f32)pause_option_menu_selection * pause_option_menu_highlight_step);
    option = (PauseOptionRow *)pause_option_menu_rows;
    for (i = 2; i >= 0; i--) {
        if (option->on) {
            gui_element_set_colour(option->element_id, 0x80808080);
        } else {
            gui_element_set_colour(option->element_id, 0x80303030);
        }
        option++;
    }
}
/* localdecomp:end func_L01_00483DD8 */
