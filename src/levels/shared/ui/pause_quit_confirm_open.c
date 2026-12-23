#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_quit_confirm_open.h"

typedef struct {
    s32 pad[3];
    s32 val;
} S_48DA70;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6EC0 - 0x4958];
    u8 fX[1];
} PauseImageToc;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} E_002EB338;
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

/* declared by functions of L01_00491A30.c, which this file was cut from */
extern s32 gui_context_index(void);
extern s32 list_widget_get(s32);
extern void level_sound_play(s32, s32, s32);
extern s32 pause_options_menu_get(s32);
extern void gui_screen_set_next(s32);

/* localdecomp:start func_L01_00492458 */
extern s32 list_widget_get(s32);
extern char *list_widget_cell(s32, s32, s32);
extern s32 text_get(s32);
extern int libc_sprintf(char *, char *, ...);
extern s32 D_L01_001D8E10;
extern s32 D_L01_001D8E14;
extern s32 D_L01_001D8E08;
extern s32 D_L01_001D8E0C;
extern char D_L01_001D8E50[];
extern char D_L01_001D8E58[];
extern u8 quick_select_pause[];
extern u8 D_00143954[];
extern u8 D_00143955[];
extern u8 D_00143956[];

/* Rewrites the labels of the on/off rows of the pause options menu (those present in the list)
   with their current On or Off. */
void pause_options_refresh_toggle_labels(void) {
    if (D_L01_001D8E10 >= 0) {
        libc_sprintf(list_widget_cell(list_widget_get(0), 0, D_L01_001D8E10), D_L01_001D8E50, text_get(1287), quick_select_pause[0] ? text_get(373) : text_get(374));
    }
    if (D_L01_001D8E14 >= 0) {
        libc_sprintf(list_widget_cell(list_widget_get(0), 0, D_L01_001D8E14), D_L01_001D8E58, text_get(322), text_get(397), D_00143954[0] ? text_get(373) : text_get(374));
    }
    if (D_L01_001D8E08 >= 0) {
        libc_sprintf(list_widget_cell(list_widget_get(0), 0, D_L01_001D8E08), D_L01_001D8E58, text_get(322), text_get(398), D_00143955[0] ? text_get(373) : text_get(374));
    }
    if (D_L01_001D8E0C >= 0) {
        libc_sprintf(list_widget_cell(list_widget_get(0), 0, D_L01_001D8E0C), D_L01_001D8E50, text_get(328), D_00143956[0] ? text_get(373) : text_get(374));
    }
}
/* localdecomp:end func_L01_00492458 */

/* localdecomp:start func_L01_00492688 */
extern void level_sound_play(s32, s32, s32);
extern void save_slot_screen_set_mode(s32);
extern s32 save_slot_screen(void);
extern void gui_screen_set_next(s32);
extern s32 gui_context_index(void);
extern s32 pause_options_menu_get(s32);
extern void gui_screen_set_stopped_00492688(s32);

/* Menu row action: plays a sound and switches to the save slot screen in mode 0. */
void pause_options_open_save_slots_mode_0(void) {
    level_sound_play(4, 0, 0);
    save_slot_screen_set_mode(0);
    gui_screen_set_next(save_slot_screen());
    gui_screen_set_stopped_00492688(pause_options_menu_get(gui_context_index()));
}
/* localdecomp:end func_L01_00492688 */

/* localdecomp:start func_L01_004926E0 */
extern void level_sound_play(s32, s32, s32);
extern void save_slot_screen_set_mode(s32);
extern s32 save_slot_screen(void);
extern void gui_screen_set_next(s32);
extern s32 gui_context_index(void);
extern s32 pause_options_menu_get(s32);
extern void gui_screen_set_stopped_004926E0(s32);

/* Menu row action: plays a sound and switches to the save slot screen in mode 1. */
void pause_options_open_save_slots_mode_1(void) {
    level_sound_play(4, 0, 0);
    save_slot_screen_set_mode(1);
    gui_screen_set_next(save_slot_screen());
    gui_screen_set_stopped_004926E0(pause_options_menu_get(gui_context_index()));
}
/* localdecomp:end func_L01_004926E0 */

/* localdecomp:start func_L01_00492738 */
extern void level_sound_play(s32 a0, s32 a1, s32 a2);
extern s32 options_menu_get_screen(s32 a0);
extern void gui_screen_set_next(s32 a0);
extern s32 gui_context_index(void);
extern s32 pause_options_menu_get(s32 a0);
extern void gui_screen_set_stopped_00492738(s32 a0);
/* Menu row action: plays a sound and switches to the screen of `options_menu_get_screen` for context 0. */
void pause_options_open_options_menu(void) {
    level_sound_play(4, 0, 0);
    gui_screen_set_next(options_menu_get_screen(0));
    gui_screen_set_stopped_00492738(pause_options_menu_get(gui_context_index()));
}
/* localdecomp:end func_L01_00492738 */

/* localdecomp:start func_L01_00492788 */
extern void level_sound_play(s32, s32, s32);
extern s32 options_screen_get(s32);
extern void gui_screen_set_next(s32);
extern s32 gui_context_index(void);
extern s32 pause_options_menu_get_00492788(s32);
extern void gui_screen_set_stopped_00492788(s32);

/* Menu row action: plays a sound and switches to this context's options screen. */
void pause_options_open_options_screen(void) {
    level_sound_play(4, 0, 0);
    gui_screen_set_next(options_screen_get(gui_context_index()));
    gui_screen_set_stopped_00492788(pause_options_menu_get_00492788(gui_context_index()));
}
/* localdecomp:end func_L01_00492788 */

/* localdecomp:start func_L01_004927E0 */
extern s32 pause_options_popup_state;
extern char pause_quit_confirm_text[];
extern s32 popup_open(s32, s32, s32, s32, s32);
extern void popup_set_buttons(s32, s32);

/* Menu row action: opens the confirm popup whose acceptance leaves the game (probably quit), and
   puts the menu in its waiting state. */
void pause_quit_confirm_open(void) {
    s32 left_label;
    s32 right_label;

    pause_options_popup_state = 1;
    libc_sprintf(pause_quit_confirm_text, (char *)text_get(0x17C));
    left_label = text_get(0x1926);
    right_label = text_get(0x8DF);
    popup_open(0, left_label, right_label, (s32)pause_quit_confirm_text, 0);
    popup_set_buttons(0x80, 0x10);
    level_sound_play(4, 0, 0);
}
/* localdecomp:end func_L01_004927E0 */

/* localdecomp:start func_L01_00492870 */
extern s32 pause_list_menu_get(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 pause_list_menu_screen_ready;
extern s32 pause_list_menu_screen[2];
extern void pause_list_menu_start();
extern void pause_list_menu_stop();
extern void pause_list_menu_update();
extern void pause_list_menu_pre_draw(void);
extern void pause_list_menu_post_draw();
/* Returns the screen record of another pause list menu (rows from `pause_list_menu_rows`), constructing
   it on first use. */
s32 pause_list_menu_get(void) {
    if (pause_list_menu_screen_ready == 0) {
        gui_screen_init(pause_list_menu_screen, (s32)pause_list_menu_start, (s32)pause_list_menu_stop, (s32)pause_list_menu_update, (s32)pause_list_menu_pre_draw, (s32)pause_list_menu_post_draw);
        pause_list_menu_screen_ready = 1;
    }
    return (s32)pause_list_menu_screen;
}
/* localdecomp:end func_L01_00492870 */
