#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    s32 pad[3];
    s32 val;
} MusicVolumeSettings;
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
typedef struct O_490778 O_490778;
typedef struct {
    u8 pad0[12];
    void (*fn)(O_490778 *);
} V_490778;
struct O_490778 {
    u8 pad0[4];
    V_490778 *vt;
};

/* declared by functions of L01_00491290.c, which this file was cut from */
extern void pause_options_start(void);

/* localdecomp:start func_L01_00491630 */
extern s32 pause_options_popup_state;
__asm__(".extern D_L01_001D8E20, 4");
extern s32 pause_options_previous_row[4] __attribute__((section(".sdata")));
extern s32 pause_options_selected_row[2];
__asm__(".extern D_L01_001D8DE8, 8");
extern f32 gui_screen_width_l01;
extern u8 pause_options_gui_table[];
extern void pause_options_image_loader_start(void);
extern void font_select(s32);
extern s32 text_get(s32);
extern s32 font_string_width(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern void gui_table_create_pause(void *);
extern s32 gui_slot_assign(s32, s32);
extern void *image_loader_get(s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern void pause_options_menu_list_create(void);
extern void pause_options_refresh_toggle_labels(void);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern s32 gui_context_index(void);
extern s32 list_widget_get(s32);
extern void list_widget_select_row(void *, s32);

/* Start callback of the pause options menu: creates its image loader, fits the title, builds the
   frame, elements and list, and restores this context's selected row. */
void pause_options_start(void) {
    s32 i;
    s32 list;
    f32 title_fraction;
    f32 title_angle;
    f32 min_width, max_width;
    f32 min_angle, max_angle;

    pause_options_popup_state = 0;
    min_width = 0.0f;
    max_width = 0.49f;
    min_angle = 6.0f;
    max_angle = 11.0f;
    for (i = 0; i < 4; i++) {
        pause_options_previous_row[i] = -1;
    }
    pause_options_image_loader_start();
    font_select(0);
    title_fraction = (f32)font_string_width(text_get(0x107), -1, 1.2f) / gui_screen_width_l01;
    if (max_width < title_fraction) title_fraction = max_width;
    title_fraction = (title_fraction - min_width) / (max_width - min_width);
    title_angle = lerp(min_angle, max_angle, title_fraction);
    if (max_angle < title_angle) title_angle = max_angle;
    else if (title_angle < min_angle) title_angle = min_angle;
    gui_frame_build(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, text_get(0x107), 0xD0006, 0x124, 0xD0007, 0xCD5, title_angle);
    gui_text_create(0xD0009, text_get(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD0009, 1);
    gui_text_create(0xD000A, text_get(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD000A, 1);
    gui_container_add_two(0xD000B, 0xD0009, 0xD000A);
    gui_table_create_pause(pause_options_gui_table);
    gui_slot_assign(0x11, 0x1C0000);
    gui_sprite_set_image_loader_by_id(0x1C0003, (s32)image_loader_get(0));
    pause_options_menu_list_create();
    pause_options_refresh_toggle_labels();
    gui_element_set_visible(0x1C0003, 0);
    gui_sprite_set_fade_frames_by_id(0x1C0003, 1, 8);
    list = list_widget_get(gui_context_index());
    list_widget_select_row((void *)list, pause_options_selected_row[gui_context_index()]);
}
/* localdecomp:end func_L01_00491630 */
