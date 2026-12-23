#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/skill_points_screen_update.h"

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

/* declared by functions of L01_00492C80.c, which this file was cut from */
extern void gui_slot_release(s32);
extern void disc_read_update(s32);
extern void level_sound_play(s32 a0, s32 a1, s32 a2);
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern void level_sound_play(s32, s32, s32);
extern s32 skill_points_screen(void);

/* localdecomp:start func_L01_00493BC8 */
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; s32 w10; } SkillPointEntry;
typedef struct { s32 w0; s32 w4; } LevelNameTextPair;
extern MenuPadButtons *hero_pad[] __attribute__((section(".sdata")));
extern char skill_points_count_text[] __attribute__((section(".sdata")));
extern char D_L01_001D8F00_00493BC8[];
extern u8 D_L01_001D672C_00493BC8[] __attribute__((section(".sdata")));
extern SkillPointEntry D_L01_002EB638_00493BC8[];
extern LevelNameTextPair level_name_text_table[];
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern void list_widget_update(s32, s32);
extern s32 pause_list_menu_get(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);
extern void level_sound_play(s32, s32, s32);
extern char *text_get(s32);
extern s32 skill_points_earned_count(void);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 skill_point_earned_00493BC8(s32 i);
extern char *list_widget_cell(s32, s32, s32);
extern void list_widget_set_row_state(s32, s32, s32);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern s32 pause_menu_exit_screen(void);

/* Per-frame update of the skill points screen. Runs the list of 30 skill points and, for the
   selected one, shows the earned total, probably its planet name, its description and picture (a
   placeholder if not yet earned), and refreshes each row's label and state; triangle leaves the
   screen. */
void skill_points_screen_update(s32 screen) {
    s32 selected;
    s32 place;
    s32 place_text;
    u32 i;

    list_widget_update(list_widget_get(0), hero_pad[0]->w1C4);
    if (hero_pad[0]->w1C4 & 0x10) {
        gui_screen_set_next(pause_list_menu_get());
        gui_screen_set_stopped(screen);
        level_sound_play(4, 0, 0);
    }
    libc_sprintf(skill_points_count_text, text_get(0x253), skill_points_earned_count(), 0x1E);
    selected = list_widget_selected_row(list_widget_get(0));
    place = D_L01_002EB638_00493BC8[selected].w0;
    /* Some places take the second text of the table instead of the first. */
    if (place < 30) {
        s32 picked_text;
        s32 place_index = place;
        if (place == 1 || place == 2 || place == 4 || place == 8 || place == 27 || place == 28 || place == 9 || place == 29 ||
            place == 5 || place == 13 || place == 23 || place == 10 || place == 18 || place == 14) {
            picked_text = place_index > 0 ? level_name_text_table[place_index % 60].w4 : level_name_text_table[1].w4;
        } else {
            picked_text = place > 0 ? level_name_text_table[place % 60].w0 : level_name_text_table[1].w0;
        }
        place_text = picked_text;
    } else {
        place_text = place > 0 ? level_name_text_table[place % 60].w4 : level_name_text_table[1].w4;
    }
    gui_element_set_visible(0x530005, 0);
    if (place_text >= 0) {
        gui_element_set_visible(0x530005, 1);
        gui_element_set_text(0x530005, text_get(place_text));
    }
    if (skill_point_earned_00493BC8(D_L01_002EB638_00493BC8[selected].wC)) {
        gui_element_set_text(0x530007, text_get(D_L01_002EB638_00493BC8[selected].w8));
        gui_element_set_sprite(0x530003, D_L01_002EB638_00493BC8[selected].w10);
    } else {
        gui_element_set_text(0x530007, text_get(0x16CE));
        gui_element_set_sprite(0x530003, 0x1F);
    }
    for (i = 0; i < 30; i++) {
        libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), D_L01_001D8F00_00493BC8,
                      text_get(D_L01_002EB638_00493BC8[i].w4));
        if (skill_point_earned_00493BC8(D_L01_002EB638_00493BC8[i].wC)) {
            list_widget_set_row_state(list_widget_get(0), i, 0);
        } else {
            list_widget_set_row_state(list_widget_get(0), i, 1);
        }
    }
    if (pause_menu_close_requested()) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C_00493BC8[0] == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_00493BC8 */

/* localdecomp:start func_L01_00493F70 */
extern void *image_loader_get(s32);

extern void gui_slot_release(s32);
extern s32 list_widget_get(s32);
extern void list_widget_release(s32);
extern void disc_read_update(s32);
extern void buffer_pool_release(s32);
extern s32 skill_points_image_buffer;

/* Stop callback of the skill points screen: releases GUI slots 16, 17 and 20, the list widget
   and the image loader, waits for the disc and returns the pooled image buffer. */
void skill_points_screen_stop(void) {
    O_490778 *loader;
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(20);
    list_widget_release(list_widget_get(0));
    loader = ((O_490778 * (*)(s32))image_loader_get)(0);
    loader->vt->fn(loader);
    disc_read_update(1);
    buffer_pool_release(skill_points_image_buffer);
}
/* localdecomp:end func_L01_00493F70 */

/* localdecomp:start func_L01_00493FD8 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the skill points screen; the routine it calls is empty. */
void skill_points_screen_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00493FD8 */

/* localdecomp:start func_L01_00493FF8 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the skill points screen: runs the pause menu's shared post-draw
   (`pause_menu_screen_post_draw`). */
void skill_points_screen_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00493FF8 */

/* localdecomp:start func_L01_00494018 */
extern s32 skill_points_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 skill_points_screen_record_ready;
extern s32 skill_points_screen_record[2];
extern void skill_points_screen_start();
extern void skill_points_screen_stop();
extern void skill_points_screen_update();
extern void skill_points_screen_pre_draw_00494018(void);
extern void skill_points_screen_post_draw_00494018();
/* Returns the skill points screen record, setting it up with its five callbacks on first use. */
s32 skill_points_screen(void) {
    if (skill_points_screen_record_ready == 0) {
        gui_screen_init(skill_points_screen_record, (s32)skill_points_screen_start, (s32)skill_points_screen_stop, (s32)skill_points_screen_update, (s32)skill_points_screen_pre_draw_00494018, (s32)skill_points_screen_post_draw_00494018);
        skill_points_screen_record_ready = 1;
    }
    return (s32)skill_points_screen_record;
}
/* localdecomp:end func_L01_00494018 */

/* localdecomp:start func_L01_00494070 */
extern u8 skill_point_flags[];

/* Returns 1 if skill point i has been earned, else 0. */
s32 skill_point_earned(s32 index) {
    return skill_point_flags[index] != 0;
}
/* localdecomp:end func_L01_00494070 */
