#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_three_row_panel_start.h"

typedef struct {
    int f0;
    char pad[64];
} WeaponMenuCell;
typedef struct {
    s32 idx;
    u8 pad[0x40];
} S_482AE0;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    u8 pad0[56];
    u16 x38;
    u8 pad3A[182];
} WeaponIconRow;
typedef struct Obj_484598 Obj_484598;
typedef struct {
    u8 pad[12];
    void (*fn)(Obj_484598 *);
} Vt_484598;
struct Obj_484598 {
    u8 pad[4];
    Vt_484598 *vt;
};
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } QuickSelectIconRow;
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x82];
    u16 x8A;
    u8 pad8C[0x64];
} QuickSelectWeaponRow;
typedef struct {
    u8 pad[56];
    u16 unk38;
    u8 pad2[182];
} VendorPricedRow;
typedef struct {
    u8 pad0[56];
    u16 f56;
    u8 pad58[182];
} Entry_00485FF8;
typedef struct {
    s32 id;
    u8 flag;
    u8 pad[0xAB];
} GalaxyMapEntry;
typedef struct {
    s32 obj;
    u8 pad[81];
    char name[91];
} Slot_00487740;
typedef struct ImageLoaderObject ImageLoaderObject;
typedef struct {
    u8 pad[12];
    void (*fn)(ImageLoaderObject *self);
} ImageLoaderVtable;
struct ImageLoaderObject {
    s32 pad;
    ImageLoaderVtable *vtbl;
};

/* localdecomp:start func_L01_00483FC0 */
extern s32 gui_slot_release();

/* Stop callback of the three-option menu: releases GUI slots 0x10 and 0x11. */
void pause_option_menu_stop(void) {
    gui_slot_release(0x10);
    gui_slot_release(0x11);
}
/* localdecomp:end func_L01_00483FC0 */

/* localdecomp:start func_L01_00483FE8 */
extern void pause_menu_screen_draw_empty();

/* First draw callback of the three-option menu; only calls an empty function. */
void pause_option_menu_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00483FE8 */

/* localdecomp:start func_L01_00484008 */
extern void pause_menu_screen_post_draw();

/* Second draw callback of the three-option menu: draws the open popup. */
void pause_option_menu_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00484008 */

/* localdecomp:start func_L01_00484028 */
extern s32 pause_option_menu_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 pause_option_menu_screen_record_ready;
extern s32 pause_option_menu_screen_record[2];
extern void pause_option_menu_start();
extern void pause_option_menu_stop();
extern void pause_option_menu_update();
extern void pause_option_menu_draw_00484028(void);
extern void pause_option_menu_post_draw_00484028();
/* Returns the three-option menu's screen record, setting up its callbacks on the first call. */
s32 pause_option_menu_screen(void) {
    if (pause_option_menu_screen_record_ready == 0) {
        gui_screen_init(pause_option_menu_screen_record, (s32)pause_option_menu_start, (s32)pause_option_menu_stop, (s32)pause_option_menu_update, (s32)pause_option_menu_draw_00484028, (s32)pause_option_menu_post_draw_00484028);
        pause_option_menu_screen_record_ready = 1;
    }
    return (s32)pause_option_menu_screen_record;
}
/* localdecomp:end func_L01_00484028 */

/* localdecomp:start func_L01_00484080 */
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_container_create(s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 text_get(s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 pause_three_row_panel_colour;
extern f32 pause_three_row_panel_height;
extern f32 pause_three_row_panel_x;
extern f32 pause_three_row_panel_y;
extern f32 pause_three_row_panel_width;
extern f32 pause_three_row_panel_bar_height;
extern char pause_three_row_panel_initial_text[];
extern f32 pause_three_row_panel_row_step;
extern s32 pause_three_row_panel_row_step_is_set;
extern f32 pause_three_row_panel_top_margin;
extern s32 pause_three_row_panel_top_margin_is_set;
extern f32 pause_three_row_panel_icon_size;
extern s32 pause_three_row_panel_icon_size_is_set;
extern s32 pause_three_row_panel_animation_step[] __attribute__((section(".sdata")));
extern s32 pause_three_row_panel_frames_left[] __attribute__((section(".sdata")));

/* Start callback of a panel with three label and value rows: computes the row layout on first
   use, builds the icons and texts and resets the panel's animation step. */
void pause_three_row_panel_start(void) {
    if (pause_three_row_panel_row_step_is_set == 0) {
        pause_three_row_panel_row_step_is_set = 1;
        pause_three_row_panel_row_step = pause_three_row_panel_height * 0.25f;
    }
    if (pause_three_row_panel_top_margin_is_set == 0) {
        pause_three_row_panel_top_margin_is_set = 1;
        pause_three_row_panel_top_margin = pause_three_row_panel_height * 0.125f;
    }
    if (pause_three_row_panel_icon_size_is_set == 0) {
        pause_three_row_panel_icon_size_is_set = 1;
        pause_three_row_panel_icon_size = pause_three_row_panel_width / 15.0f;
    }
    gui_sprite_create(0x100005, 0x80808080, pause_three_row_panel_x + pause_three_row_panel_width, pause_three_row_panel_y + pause_three_row_panel_row_step + pause_three_row_panel_top_margin, pause_three_row_panel_icon_size, pause_three_row_panel_icon_size, 0);
    func_L01_00516B90(0x100005, 2, 3);
    gui_element_set_sprite(0x100005, 0xED81);
    gui_sprite_create(0x100008, 0x80808080, pause_three_row_panel_x + pause_three_row_panel_width, pause_three_row_panel_y + pause_three_row_panel_row_step * 3.0f + pause_three_row_panel_top_margin, pause_three_row_panel_icon_size, pause_three_row_panel_icon_size, 0);
    func_L01_00516B90(0x100008, 2, 3);
    gui_element_set_sprite(0x100008, 0xED81);
    gui_sprite_create(0x100009, 0x80808080, pause_three_row_panel_x, pause_three_row_panel_y + (pause_three_row_panel_row_step + pause_three_row_panel_row_step) + pause_three_row_panel_top_margin, pause_three_row_panel_width - pause_three_row_panel_icon_size * 0.5f, pause_three_row_panel_bar_height, 0);
    func_L01_00516B90(0x100009, 1, 3);
    gui_container_create(0xD000B);
    gui_container_add_three(0xD000B, 0x100005, 0x100008, 0x100009);
    gui_slot_assign(0x10, 0xD000B);
    gui_text_create(0x100006, (s32)pause_three_row_panel_initial_text, pause_three_row_panel_colour, 0.0f, 0.0f, 1.0f, 1.0f);
    gui_text_create(0x100007, text_get(0x1645), pause_three_row_panel_colour, 0.0f, 0.0f, 1.0f, 1.0f);
    gui_text_create(0x10000A, (s32)pause_three_row_panel_initial_text, pause_three_row_panel_colour, 0.0f, 0.0f, 1.0f, 1.0f);
    gui_text_create(0x10000B, text_get(0x1646), pause_three_row_panel_colour, 0.0f, 0.0f, 1.0f, 1.0f);
    gui_text_create(0x10000C, (s32)pause_three_row_panel_initial_text, pause_three_row_panel_colour, 0.0f, 0.0f, 1.0f, 1.0f);
    gui_text_create(0x10000D, text_get(0xF07), pause_three_row_panel_colour, 0.0f, 0.0f, 1.0f, 1.0f);
    gui_element_set_flags(0x100006, 0x40, 1);
    gui_element_set_flags(0x100007, 0x40, 1);
    gui_element_set_flags(0x10000A, 0x40, 1);
    gui_element_set_flags(0x10000B, 0x40, 1);
    gui_element_set_flags(0x10000C, 0x40, 1);
    gui_element_set_flags(0x10000D, 0x40, 1);
    gui_element_set_position(0x100006, pause_three_row_panel_x + pause_three_row_panel_width, pause_three_row_panel_y + pause_three_row_panel_row_step + pause_three_row_panel_top_margin);
    gui_element_set_position(0x100007, pause_three_row_panel_x, pause_three_row_panel_y + pause_three_row_panel_row_step + pause_three_row_panel_top_margin);
    gui_element_set_position(0x10000A, pause_three_row_panel_x + pause_three_row_panel_width, pause_three_row_panel_y + pause_three_row_panel_row_step * 3.0f + pause_three_row_panel_top_margin);
    gui_element_set_position(0x10000B, pause_three_row_panel_x, pause_three_row_panel_y + pause_three_row_panel_row_step * 3.0f + pause_three_row_panel_top_margin);
    gui_element_set_position(0x10000C, pause_three_row_panel_x + pause_three_row_panel_width, pause_three_row_panel_y + pause_three_row_panel_top_margin);
    gui_element_set_position(0x10000D, pause_three_row_panel_x, pause_three_row_panel_y + pause_three_row_panel_top_margin);
    func_L01_00516B90(0x100006, 2, 3);
    func_L01_00516B90(0x100007, 1, 3);
    func_L01_00516B90(0x10000A, 2, 3);
    func_L01_00516B90(0x10000B, 1, 3);
    func_L01_00516B90(0x10000C, 2, 3);
    func_L01_00516B90(0x10000D, 1, 3);
    gui_container_create(0xD0025);
    gui_container_add_six(0xD0025, 0x100006, 0x100007, 0x10000A, 0x10000B, 0x10000C, 0x10000D);
    gui_slot_assign(0x11, 0xD0025);
    pause_three_row_panel_animation_step[0] = 0;
    pause_three_row_panel_frames_left[0] = 0;
}
/* localdecomp:end func_L01_00484080 */
