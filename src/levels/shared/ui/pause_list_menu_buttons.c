#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_list_menu_buttons.h"

typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 w0;
    u8 b4;
    u8 pad5[3];
    void (*fn)(void);
    s32 wC;
} PauseMenuRow;
typedef struct {
    u8 pad0[0x1C4];
    s32 w1C4;
} MenuPadButtons;
typedef struct O_490778 O_490778;
typedef struct {
    u8 pad0[12];
    void (*fn)(O_490778 *);
} V_490778;
struct O_490778 {
    u8 pad0[4];
    V_490778 *vt;
};

/* localdecomp:start func_L01_00492FE0 */
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F08 - 0x4958];
    u8 f6F08[1];
} PauseListTocView;

extern s32 func_L01_0047EF58(s32 a);
extern s32 func_L01_00494160(s32 a);
extern void func_L01_00494390(s32 a, s32 b, s32 c, s32 d, s32 e);
extern PauseListTocView disc_toc[];
extern s32 pause_list_menu_image_buffer;
extern s32 pause_list_menu_image_work_buffer;

/* Takes two buffers and configures the level's image loader 0 with them for the `pause_list_menu_rows`
   list menu. */
void pause_list_menu_images_load(void) {
    s32 loader;

    pause_list_menu_image_buffer = func_L01_0047EF58(0);
    pause_list_menu_image_work_buffer = func_L01_0047EF58(0);
    loader = func_L01_00494160(0);
    func_L01_00494390(loader, pause_list_menu_image_buffer, pause_list_menu_image_work_buffer, disc_toc->f4954, (s32)&disc_toc->f6F08);
}
/* localdecomp:end func_L01_00492FE0 */

/* localdecomp:start func_L01_00493038 */
extern void *pause_list_menu_image_buffer_00493038;
extern void *pause_list_menu_image_work_buffer_00493038;
extern void *func_L01_00494160_00493038(s32);
extern void func_L01_0047F018(s32);
/* Shuts down the level's image loader 0 and returns its two buffers. */
void pause_list_menu_images_free(void) {
    ImageLoader *loader = ((ImageLoader * (*)(s32))func_L01_00494160_00493038)(0);
    loader->vt->fn(loader);
    func_L01_0047F018((*(s32 *)&pause_list_menu_image_buffer_00493038));
    func_L01_0047F018((*(s32 *)&pause_list_menu_image_work_buffer_00493038));
}
/* localdecomp:end func_L01_00493038 */

/* localdecomp:start func_L01_00493078 */


extern s32 pause_list_menu_selection;
extern PauseMenuRow pause_list_menu_rows[];
extern MenuPadButtons *hero_pad;
extern void level_sound_play(s32 a0, s32 a1, s32 a2);
extern s32 pause_menu_main_screen(void);
extern s32 menu_106_get_screen(void);
extern void gui_screen_set_next(s32 a0);
extern void gui_screen_set_stopped(s32 a0);

/* Handles the `pause_list_menu_rows` menu's buttons: Cross runs the selected row's action if enabled,
   Triangle, Start or Select goes to the pause main screen, L2 to another screen. */
void pause_list_menu_buttons(s32 screen, s32 buttons) {
    PauseMenuRow *row;

    if (buttons & 0x40) {
        row = &pause_list_menu_rows[pause_list_menu_selection];
        if (row->b4 != 0 && pause_list_menu_rows[pause_list_menu_selection].fn != 0) {
            row->fn();
        } else {
            level_sound_play(5, 0, 0);
        }
    }
    if (buttons & 0x910) {
        gui_screen_set_next(pause_menu_main_screen());
        gui_screen_set_stopped(screen);
    } else if (hero_pad->w1C4 & 1) {
        gui_screen_set_next(menu_106_get_screen());
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_00493078 */

/* localdecomp:start func_L01_00493150 */
extern s32 pause_list_menu_previous_selection;
extern s32 pause_list_menu_help_delay;
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_visible(s32, s32);

/* Reads the `pause_list_menu_rows` menu's selected row and, 30 frames after it changes, shows that row's
   help picture. */
void pause_list_menu_help_update(void) {
    s32 row;

    row = list_widget_selected_row(list_widget_get(0));
    pause_list_menu_selection = row;
    if (row >= 0) {
        if (pause_list_menu_previous_selection != row) {
            pause_list_menu_help_delay = 30;
        }
        if (pause_list_menu_help_delay != 0) {
            if (--pause_list_menu_help_delay == 0) {
                gui_element_set_visible(0x1C0003, 1);
                gui_element_set_sprite(0x1C0003, pause_list_menu_rows[pause_list_menu_selection].wC);
            }
        }
        pause_list_menu_previous_selection = pause_list_menu_selection;
    }
}
/* localdecomp:end func_L01_00493150 */
