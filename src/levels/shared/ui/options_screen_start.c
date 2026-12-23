#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/options_screen_start.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} CollectionItemText;
typedef struct OptionsImageLoaderVtable { u8 p0[12]; void (*f12)(void *); } OptionsImageLoaderVtable;
typedef struct OptionsImageLoader { u8 p0[4]; OptionsImageLoaderVtable *vt; } OptionsImageLoader;
typedef struct MissionImageLoader MissionImageLoader;
typedef struct {
    void *pad0[3];
    void (*fn)(MissionImageLoader *);
} MissionImageLoaderVtable;
struct MissionImageLoader {
    s32 pad0;
    MissionImageLoaderVtable *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} MissionDiscTableView;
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
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} OptionsScreenRow;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern char *text_get(s32 id);
extern s32 gui_element_set_sprite(s32 id, s32 v);
extern s32 gui_element_set_visible(s32 id, s32 v);
extern u8 *hero_pad[] __attribute__((section(".sdata")));
extern void *pause_menu_exit_screen(void);
extern s32 gui_screen_set_next(void *);
extern s32 gui_element_set_colour(s32, s32);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern s32 gui_element_set_size(s32, f32, f32);

/* localdecomp:start func_L01_0048FBF0 */
__asm__(".extern D_L01_001D8D68, 4");
__asm__(".extern D_L01_001D8D7C, 4");
__asm__(".extern D_L01_001D8D84, 4");
__asm__(".extern D_L01_001D8D88, 4");
__asm__(".extern D_L01_001D8D8C, 4");
__asm__(".extern D_L01_001D8D90, 4");
__asm__(".extern D_L01_001D8D94, 4");
extern s32 options_screen_previous_row;
extern f32 options_screen_menu_top_y;
extern f32 options_screen_row_spacing;
extern f32 options_screen_list_left_x;
extern f32 options_screen_list_right_x;
extern f32 options_screen_label_column_width;
extern f32 options_screen_slider_height;
extern u8 options_screen_elements[];
extern void options_screen_images_load(void);
extern void options_screen_create_elements(void *);
extern void gui_title_fit_by_text_id(s32, s32, s32);
extern s32 func_L01_0041A878(s32);
extern s32 func_L01_00497C90(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 func_L01_005176C8(s32, s32);
extern void options_screen_setup_list(void);
extern void gui_l01_container_create(s32);
extern s32 func_L01_00518B60(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_L01_00518A28(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 func_L01_005182C0(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_005180C0(s32, s32, s32);
extern void options_screen_place_sliders(void);
extern s32 func_L01_00494160(s32);
extern s32 func_L01_00517A80(s32, s32);
extern s32 func_L01_00517B28(s32, s32, s32);

/* Start callback of the options screen: creates the image loader buffers and elements, the
   titled frame, the option list and the two slider bars with their knobs. */
void options_screen_start(void) {
    f32 title_scale;
    f32 title_angle;

    title_scale = 1.0f;
    title_angle = 0.0f;
    options_screen_previous_row = -1;
    options_screen_images_load();
    options_screen_create_elements(options_screen_elements);
    gui_title_fit_by_text_id(0xCBD, (s32)&title_scale, (s32)&title_angle);
    func_L01_00497C90(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008,
                      func_L01_0041A878(0xCBD), 0xD0006, 0xFF, 0xD0007, 0xCD5, title_angle);
    gui_element_set_size(0xD0005, title_scale, title_scale);
    func_L01_005176C8(0x11, 0x1E0000);
    options_screen_setup_list();
    gui_l01_container_create(0x1E0006);

    func_L01_00518B60(0x1E0009, 0x706EC8FF, options_screen_list_left_x + options_screen_label_column_width,
                      options_screen_menu_top_y + options_screen_row_spacing * 2.0f, 0.01953f, 0.040868f, 0.004f, 0.005f);
    func_L01_00518B60(0x1E0008, 0x332299DE,
                      (options_screen_list_left_x + options_screen_label_column_width + options_screen_list_right_x) * 0.5f,
                      options_screen_menu_top_y + options_screen_row_spacing * 2.0f,
                      options_screen_list_right_x - (options_screen_list_left_x + options_screen_label_column_width), options_screen_slider_height, 0.004f, 0.005f);
    func_L01_00518A28(0x1E0007, 0x332299DE, 0, options_screen_list_left_x + options_screen_label_column_width + 0.004f,
                      options_screen_menu_top_y + options_screen_row_spacing * 2.0f,
                      options_screen_list_right_x - (options_screen_list_left_x + options_screen_label_column_width) - 0.008f, options_screen_slider_height - 0.01f);
    func_L01_00516B90(0x1E0007, 1, 3);

    func_L01_00518B60(0x1E000C, 0x706EC8FF, options_screen_list_left_x + options_screen_label_column_width,
                      options_screen_menu_top_y + options_screen_row_spacing * 3.0f, 0.01953f, 0.040868f, 0.004f, 0.005f);
    func_L01_00518B60(0x1E000B, 0x332299DE,
                      (options_screen_list_left_x + options_screen_label_column_width + options_screen_list_right_x) * 0.5f,
                      options_screen_menu_top_y + options_screen_row_spacing * 3.0f,
                      options_screen_list_right_x - (options_screen_list_left_x + options_screen_label_column_width), options_screen_slider_height, 0.004f, 0.005f);
    func_L01_00518A28(0x1E000A, 0x332299DE, 0, options_screen_list_left_x + options_screen_label_column_width + 0.004f,
                      options_screen_menu_top_y + options_screen_row_spacing * 3.0f,
                      options_screen_list_right_x - (options_screen_list_left_x + options_screen_label_column_width) - 0.008f, options_screen_slider_height - 0.01f);

    gui_element_set_colour(0x1E0008, 0x331465B7);
    gui_element_set_colour(0x1E0007, 0x60000000);
    gui_element_set_colour(0x1E000B, 0x331465B7);
    gui_element_set_colour(0x1E000A, 0x60000000);
    func_L01_00516B90(0x1E000A, 1, 3);
    func_L01_005182C0(0x1E0006, 0x1E0007, 0x1E0008, 0x1E000A, 0x1E0009, 0x1E000B, 0x1E000C);
    func_L01_005180C0(0x1E0000, 0x1E0006, 0x1E000D);
    options_screen_place_sliders();
    func_L01_00517A80(0x1E0003, func_L01_00494160(1));
    gui_element_set_sprite(0x1E0003, 0);
    gui_element_set_visible(0x1E0003, 0);
    func_L01_00517B28(0x1E0003, 1, 8);
}
/* localdecomp:end func_L01_0048FBF0 */


/* localdecomp:start func_L01_00490050 */
extern s32 D_L01_001D8D98_00490050;
__asm__(".extern D_L01_001D8D98_00490050, 4");
extern s32 options_screen_confirm_frames_per_second;
__asm__(".extern D_L01_001D8D70, 4");
extern s32 options_screen_confirm_seconds;
__asm__(".extern D_L01_001D8D6C, 4");
extern s32 D_L01_001D8D9C_00490050;
__asm__(".extern D_L01_001D8D9C_00490050, 4");
extern s32 options_screen_confirm_seconds_left;
__asm__(".extern D_L01_001D8DA0, 4");
extern s32 options_screen_selected_row;
__asm__(".extern D_L01_001D8D64, 4");
extern s32 video_wide_buffer;
__asm__(".extern D_001D5520, 16");
extern s32 video_wide_buffer_00490050;
extern u8 *hero_pad_00490050;
extern u8 D_L01_001D672C;
__asm__(".extern D_L01_001D672C, 16");
extern char options_screen_confirm_text[];
extern char options_screen_confirm_format[];
extern s32 popup_update_input(void);
extern s32 popup_answer_get(void);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 popup_open(s32, s32, s32, s32, s32);
extern void popup_set_buttons(s32, s32);
extern void options_apply_display_mode(void);
extern void popup_reset(void);
extern s32 list_widget_get(s32);
extern void list_widget_update(s32, s32);
extern s32 list_widget_selected_row(s32);
extern void options_screen_handle_input(void *, u32);
extern void options_screen_refresh_rows(void);
extern void display_position_adjust(s32, s32, s32);
extern void gui_screen_set_stopped(void *);

static inline s32 pad_axis(u8 *q, u32 neg, u32 pos) {
    u32 w = *(u32 *)(q + 0x1C4);
    if (w & neg) {
        return -1;
    }
    return (w & pos) != 0;
}

/* Update callback of the options screen. State 0 runs the list; states 1 to 4 run the
   progressive scan confirmation, with a countdown that switches the mode back unless confirmed;
   state 5 moves the picture on screen with the d-pad until the popup closes. */
void options_screen_update(u8 *screen) {
    char *body;
    char *format;
    char *text_before;
    char *text_middle;
    char *text_after;
    u32 buttons;
    s32 result;
    u8 *p;
    s32 dx;
    s32 dy;

    switch (D_L01_001D8D98_00490050) {
    case 1:
        if (popup_update_input() == 0) {
            result = popup_answer_get();
            switch (result) {
            case 1:

                options_screen_confirm_seconds_left = options_screen_confirm_seconds;
                D_L01_001D8D9C_00490050 = options_screen_confirm_frames_per_second;
                body = options_screen_confirm_text;
                format = options_screen_confirm_format;
                text_before = text_get(0x511);
                text_middle = text_get(0x512);
                text_after = (char *)text_get(0x513);
                libc_sprintf(body, format, text_before, text_middle, options_screen_confirm_seconds_left, text_after);
                popup_open(0, (s32)text_get(0x8E3), (s32)text_get(0x8DF), (s32)body, 0);
                popup_set_buttons(0x20, 0x10);
                D_L01_001D8D98_00490050 = 2;
                break;
            case 2:
                D_L01_001D8D98_00490050 = 0;
                break;
            }
        }
        break;
    case 2:
        video_wide_buffer_00490050 = video_wide_buffer == 0;
        options_apply_display_mode();
        D_L01_001D8D98_00490050 = 3;
        break;
    case 3:
        {
        char *countdown_body = options_screen_confirm_text;
        char *countdown_format = options_screen_confirm_format;
        text_before = text_get(0x511);
        text_middle = text_get(0x512);
        text_after = text_get(0x513);
        libc_sprintf(countdown_body, countdown_format, text_before, text_middle, options_screen_confirm_seconds_left, text_after);
        }
        if (popup_update_input() == 0) {
            result = popup_answer_get();
            if (result == 1) {
                D_L01_001D8D98_00490050 = 0;
            } else if (result == 2) {
                D_L01_001D8D98_00490050 = 4;
            }
        } else {
            D_L01_001D8D9C_00490050 = D_L01_001D8D9C_00490050 - 1;
            if (D_L01_001D8D9C_00490050 <= 0) {
                options_screen_confirm_seconds_left = options_screen_confirm_seconds_left - 1;
                if (options_screen_confirm_seconds_left <= 0) {
                    popup_reset();
                    result = 4;
                    D_L01_001D8D98_00490050 = result;
                }
                D_L01_001D8D9C_00490050 = options_screen_confirm_frames_per_second;
            }
        }
        break;
    case 4:
        video_wide_buffer_00490050 = video_wide_buffer == 0;
        options_apply_display_mode();
        D_L01_001D8D98_00490050 = 0;
        break;
    case 5:
        if (popup_update_input() == 0) {
            D_L01_001D8D98_00490050 = 0;
        } else {
            dx = pad_axis(hero_pad_00490050, 0x8000, 0x2000);
            dy = pad_axis(hero_pad_00490050, 0x1000, 0x4000);
            display_position_adjust(dx, dy, 1);
        }
        break;
    case 0:
        buttons = *(u32 *)(hero_pad[0] + 0x1C4);
        list_widget_update(list_widget_get(0), buttons);
        options_screen_selected_row = list_widget_selected_row(list_widget_get(0));
        options_screen_handle_input(screen, buttons);
        options_screen_refresh_rows();
        options_screen_place_sliders();
        break;
    }
    if (pause_menu_close_requested() != 0) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_00490050 */
