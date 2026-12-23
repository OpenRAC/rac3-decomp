#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/options_screen_handle_input.h"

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
extern s32 level_sound_play(s32, s32, s32);
extern void *pause_menu_exit_screen(void);
extern void *pause_options_menu_get(void *);
extern void gui_screen_set_next(void *);
extern void buffer_pool_release(s32);
extern OptionsImageLoader *image_loader_get(s32);
extern void options_screen_images_free(void);

/* localdecomp:start func_L01_004908D8 */
extern OptionsImageLoader *image_loader_get(s32);
extern MissionDiscTableView disc_toc[];
extern void *options_screen_image_buffer;
extern void *options_screen_image_work_buffer;
extern void *buffer_pool_take(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
/* Takes two pool buffers and gives them to image loader 1 for the options screen. */
void options_screen_images_load(void) {
    options_screen_image_buffer = buffer_pool_take(0);
    options_screen_image_work_buffer = buffer_pool_take(0);
    image_loader_configure(((void * (*)(s32))image_loader_get)(1), (s32)options_screen_image_buffer, (s32)options_screen_image_work_buffer, disc_toc->f4954, (s32)disc_toc->f6F30);
}
/* localdecomp:end func_L01_004908D8 */

/* localdecomp:start func_L01_00490930 */
extern OptionsImageLoader *image_loader_get(s32);
extern void *options_screen_image_work_buffer;
extern void *options_screen_image_buffer;

extern void buffer_pool_release(s32);

/* Shuts down image loader 1 and returns its two buffers to the pool. */
void options_screen_images_free(void) {
    Obj *loader = ((Obj * (*)(s32))image_loader_get)(1);
    loader->vt->fn(loader);
    buffer_pool_release((*(s32 *)&options_screen_image_buffer));
    buffer_pool_release((*(s32 *)&options_screen_image_work_buffer));
}
/* localdecomp:end func_L01_00490930 */

/* localdecomp:start func_L01_00490970 */

extern s32 options_screen_selected_row;
extern u8 D_L01_001D672C;
extern OptionsScreenRow options_screen_rows[];
extern s32 level_sound_play(s32, s32, s32);
extern void *gui_context_index(void);
extern void *pause_options_menu_get(void *);
extern void *pause_menu_exit_screen(void);
extern void gui_screen_set_next(void *);
extern void gui_screen_set_stopped(void *);

/* Handles the options list's buttons: left, right or Cross run the row's handler, Triangle
   returns to the pause options menu, Start or Select closes the pause menu. */
void options_screen_handle_input(void *screen, u32 buttons) {
    if (buttons & 0xA040) {
        if (options_screen_rows[options_screen_selected_row].fn != 0) {
            (options_screen_selected_row)[options_screen_rows].fn(buttons);
        }
    } else if (buttons & 0x10) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_options_menu_get(gui_context_index()));
        gui_screen_set_stopped(screen);
    } else if (buttons & 0x900) {
        if (D_L01_001D672C == 0) {
            level_sound_play(4, 0, 0);
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped(screen);
        }
    }
}
/* localdecomp:end func_L01_00490970 */

/* localdecomp:start func_L01_00490A50 */
extern s32 options_screen_row_count;
extern s32 options_screen_selected_row_00490A50;
extern s32 options_screen_previous_row;
extern s32 D_L01_001D8DB4_00490A50;
extern OptionsScreenRow options_screen_rows_00490A50[];
extern char D_L01_001D8DB8_00490A50[];
extern char D_L01_001D8DC0_00490A50[];
extern char D_L01_001D8DC8_00490A50[];
extern char D_L01_001D8DD0_00490A50[];
typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad7;
    s32 w8;
    u8 padC[0xAD - 0xC];
    u8 bAD;
} OptionsSettingsRecord;
extern OptionsSettingsRecord display_is_50hz;
__asm__(".extern D_001D5520, 16");
extern s32 video_wide_buffer;
extern s32 *list_widget_get(s32);
extern char *list_widget_cell(s32 *, s32, s32);
extern char *text_get(s32 id);
extern void gui_element_set_sprite(s32 id, s32 v);
extern void gui_element_set_visible(s32 id, s32 v);
extern void libc_sprintf(char *dst, char *fmt, ...);

/* Writes the label and value text of each options row, and half a second (30 frames) after the
   selection changes shows the selected row's help picture. */
void options_screen_refresh_rows(void) {
    s32 i;

    for (i = 0; i < options_screen_row_count; i++) {
        switch (options_screen_rows_00490A50[i].w0) {
        case 0x146:
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), D_L01_001D8DB8_00490A50, text_get(0x146));
            libc_sprintf(list_widget_cell(list_widget_get(0), 1, i), D_L01_001D8DC0_00490A50, display_is_50hz.w8 ? text_get(0x237) : text_get(0x236));
            break;
        case 0x148:
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), D_L01_001D8DB8_00490A50, text_get(0x148));
            libc_sprintf(list_widget_cell(list_widget_get(0), 1, i), D_L01_001D8DC0_00490A50, display_is_50hz.b6 ? text_get(0x175) : text_get(0x176));
            break;
        case 0x234:
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), D_L01_001D8DB8_00490A50, text_get(0x234));
            libc_sprintf(list_widget_cell(list_widget_get(0), 1, i), D_L01_001D8DC8_00490A50);
            break;
        case 0x233:
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), D_L01_001D8DB8_00490A50, text_get(0x233));
            libc_sprintf(list_widget_cell(list_widget_get(0), 1, i), D_L01_001D8DC8_00490A50);
            break;
        case 0x508:
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), D_L01_001D8DB8_00490A50, text_get(0x508));
            libc_sprintf(list_widget_cell(list_widget_get(0), 1, i), D_L01_001D8DC0_00490A50, display_is_50hz.bAD ? text_get(0x175) : text_get(0x176));
            break;
        case 0x509:
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), D_L01_001D8DB8_00490A50, text_get(0x509));
            libc_sprintf(list_widget_cell(list_widget_get(0), 1, i), D_L01_001D8DC0_00490A50, video_wide_buffer ? text_get(0x175) : text_get(0x176));
            break;
        case 0x18E:
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), D_L01_001D8DD0_00490A50, text_get(0x142), text_get(0x18E));
            libc_sprintf(list_widget_cell(list_widget_get(0), 1, i), D_L01_001D8DC0_00490A50, display_is_50hz.b5 ? text_get(0x175) : text_get(0x176));
            break;
        case 0x18D:
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), D_L01_001D8DD0_00490A50, text_get(0x142), text_get(0x18D));
            libc_sprintf(list_widget_cell(list_widget_get(0), 1, i), D_L01_001D8DC0_00490A50, display_is_50hz.b4 ? text_get(0x175) : text_get(0x176));
            break;
        }
    }
    if (options_screen_selected_row_00490A50 >= 0) {
        if (options_screen_previous_row != options_screen_selected_row_00490A50) {
            D_L01_001D8DB4_00490A50 = 30;
        }
        if (D_L01_001D8DB4_00490A50 != 0 && --D_L01_001D8DB4_00490A50 == 0) {
            gui_element_set_sprite(0x1E0003, options_screen_rows_00490A50[options_screen_selected_row_00490A50].w8);
            gui_element_set_visible(0x1E0003, 1);
        }
        options_screen_previous_row = options_screen_selected_row_00490A50;
    }
}
/* localdecomp:end func_L01_00490A50 */
