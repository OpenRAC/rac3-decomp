#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_19e1_screen_start.h"

typedef struct ImageLoader ImageLoader;
typedef struct {
    s32 pad[3];
    void (*fn)(ImageLoader *);
} ImageLoaderVtable;
struct ImageLoader {
    s32 pad;
    ImageLoaderVtable *vt;
};
typedef struct S_492AF0 S_492AF0;
typedef struct { u8 pad[0xC]; void (*fC)(S_492AF0 *); } V_492AF0;
struct S_492AF0 { s32 f0; V_492AF0 *vt; };
typedef struct Obj_492EE8 Obj_492EE8;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_492EE8 *);
} Vt_492EE8;
struct Obj_492EE8 {
    s32 pad;
    Vt_492EE8 *vt;
};

/* localdecomp:start func_L01_00494540 */
typedef struct {
    char _p0[0xC];
    s32 fC;
    s32 f10;
} S_494540;

/* from rac4-decomp's func_L00_0062A688 */
s32 func_L01_00494540(S_494540 *record) {
    s32 value = record->f10;
    if (value != 0) {
        return value;
    }
    return record->fC;
}
/* localdecomp:end func_L01_00494540 */

/* localdecomp:start func_L01_00494560 */
/* Always returns 1. */
s32 func_L01_00494560(void) {
    return 1;
}
/* localdecomp:end func_L01_00494560 */

/* localdecomp:start func_L01_00494568 */
/* Always returns 2. */
s32 func_L01_00494568(void) {
    return 2;
}
/* localdecomp:end func_L01_00494568 */

/* localdecomp:start func_L01_00494570 */
/* Always returns 0. */
s32 func_L01_00494570(void) {
    return 0;
}
/* localdecomp:end func_L01_00494570 */

/* localdecomp:start func_L01_00494578 */
/* Always returns 1. */
s32 func_L01_00494578(void) {
    return 1;
}
/* localdecomp:end func_L01_00494578 */

/* localdecomp:start func_L01_00494588 */
/* Always returns 0. */
s32 func_L01_00494588(void) {
    return 0;
}
/* localdecomp:end func_L01_00494588 */

/* localdecomp:start func_L01_00494590 */
/* Always returns 1. */
s32 func_L01_00494590(void) {
    return 1;
}
/* localdecomp:end func_L01_00494590 */

/* localdecomp:start func_L01_00494598 */
/* Always returns 0. */
s32 func_L01_00494598(void) {
    return 0;
}
/* localdecomp:end func_L01_00494598 */

/* localdecomp:start func_L01_004945A0 */
/* Always returns 0. */
s32 func_L01_004945A0(void) {
    return 0;
}
/* localdecomp:end func_L01_004945A0 */

/* localdecomp:start func_L01_004945A8 */
/* Always returns 0. */
s32 func_L01_004945A8(void) {
    return 0;
}
/* localdecomp:end func_L01_004945A8 */

/* localdecomp:start func_L01_004945B0 */
/* Always returns 1. */
s32 func_L01_004945B0(void) {
    return 1;
}
/* localdecomp:end func_L01_004945B0 */

/* localdecomp:start func_L01_004945B8 */
/* localdecomp:start func_L01_004945B8 */
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags_004945B8(s32, s32, s32);
extern void func_L01_00516B90_004945B8(s32, s32, s32);
extern s32 text_get(s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);

/* Builds a footer row inside the rectangle (x, y, width, height): an icon at its right end, an
   empty text just left of the icon and the string 0xCA7 at the left edge, then adds all three to
   the menu container. */
void menu_19e1_footer_build(s32 container_id, f32 *rect)
{
    f32 icon_x = rect[0] + (rect[2] - rect[3]) * 0.5f + 0.0078125f;

    gui_sprite_create(0x1A0015, 0x706EC8FF, 0xED26, icon_x, rect[1],
                  rect[3] - 0.0234375f, rect[3] - 0.012019231f);
    gui_text_create(0x1A0016, 0, 0x8066CCFF, icon_x - rect[3] * 0.5f, rect[1], 1.0f, 1.0f);
    gui_element_set_flags_004945B8(0x1A0016, 0x40, 1);
    func_L01_00516B90_004945B8(0x1A0016, 2, 3);
    gui_text_create(0x1A0017, text_get(0xCA7), 0x8066CCFF, rect[0] - rect[2] * 0.5f,
                  rect[1], 1.0f, 1.0f);
    gui_element_set_flags_004945B8(0x1A0017, 0x40, 1);
    func_L01_00516B90_004945B8(0x1A0017, 1, 3);
    gui_container_add_three(container_id, 0x1A0015, 0x1A0016, 0x1A0017);
}
/* localdecomp:end func_L01_004945B8 */
/* localdecomp:end func_L01_004945B8 */

/* localdecomp:start func_L01_00494748 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} ListWidgetDesc;
typedef struct {
    u8 pad[0x58];
    s32 (*f58)(void);
    void (*f5C)(void);
    s32 (*f60)(void);
    void (*f64)(void);
} Menu19E1Methods;

extern void *class_vtable_get_kind0(s32, s32);
extern void pause_menu_text_buffers_clear(void);
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern s32 *list_widget_get(s32);
extern s32 list_widget_setup();
extern void list_widget_set_colors();
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_select_row(void *, s32);
extern ListWidgetDesc D_L01_002EB8E8_00494748;
extern s32 D_L01_001D8FC8_00494748;
extern f32 D_L01_001D8FA8_00494748;
extern f32 D_L01_001D8FB8_00494748[] __attribute__((section(".sdata")));
extern f32 D_L01_001D8FB0_00494748;
extern f32 D_L01_001D8FB4_00494748;
__asm__(".extern D_L01_001D8FC8_00494748, 4");
__asm__(".extern D_L01_001D8FA8_00494748, 4");
__asm__(".extern D_L01_001D8FB8_00494748, 4");

/* Fills the list widget of the class 0x19E1 screen: takes the row count from the class's method
   table (capping the visible rows), sets up colors, highlight and rectangle, and selects the row
   the class reports. */
void menu_19e1_list_fill(void) {
    Menu19E1Methods *methods;
    s32 row_count;
    s32 max_visible;
    f32 nudge;
    s32 *list;

    methods = class_vtable_get_kind0(0x19E1, 0x6C);
    row_count = methods->f58();
    D_L01_002EB8E8_00494748.fC = row_count;
    max_visible = D_L01_001D8FC8_00494748;
    D_L01_002EB8E8_00494748.f10 = max_visible;
    if (row_count < max_visible) {
        D_L01_002EB8E8_00494748.f10 = row_count;
    }
    pause_menu_text_buffers_clear();
    nudge = 0.0035f;
    D_L01_002EB8E8_00494748.f0 = pause_menu_list_buffer_size();
    D_L01_002EB8E8_00494748.f4 = save_screen_text_buffer(0);
    list_widget_setup(list_widget_get(0), &D_L01_002EB8E8_00494748);
    list_widget_set_colors(list_widget_get(0), 0x8066CCFF, 0x805F5F5F, 0x666690CC, 0x80FFFFFF);
    list_widget_set_highlight(list_widget_get(0), D_L01_001D8FA8_00494748, D_L01_001D8FB0_00494748 - nudge, D_L01_001D8FB4_00494748, 0.0425f, 0.35f, 0);
    list_widget_set_rect(list_widget_get(0), D_L01_001D8FB8_00494748[0], D_L01_001D8FB8_00494748[1], D_L01_001D8FB8_00494748[2] - nudge, D_L01_001D8FB8_00494748[3] - 0.006f);
    methods->f5C();
    list = list_widget_get(0);
    list_widget_select_row(list, methods->f60());
    methods->f64();
}
/* localdecomp:end func_L01_00494748 */

/* localdecomp:start func_L01_004948E8 */
/* localdecomp:start func_L01_004948E8 */
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_4948E8_004948E8;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_4948E8_004948E8;
typedef struct { u8 pad[8]; VT_4948E8_004948E8 *vt; u8 padC[0x44]; void *f50; } O_4948E8_004948E8;
extern f32 D_L01_001D8FD0_004948E8;
__asm__(".extern D_L01_001D8FD0_004948E8, 4");
extern f32 D_L01_001D8FE0_004948E8;
__asm__(".extern D_L01_001D8FE0_004948E8, 4");
extern f32 D_L01_001D8FF0_004948E8;
__asm__(".extern D_L01_001D8FF0_004948E8, 4");
extern f32 D_L01_001D9010_004948E8;
__asm__(".extern D_L01_001D9010_004948E8, 4");
extern f32 D_L01_001D9020_004948E8;
__asm__(".extern D_L01_001D9020_004948E8, 4");
extern f32 D_L01_001D8FD4_004948E8;
extern f32 D_L01_001D8FDC_004948E8;
extern f32 D_L01_001D8FE4_004948E8;
extern f32 D_L01_001D8FE8_004948E8;
extern f32 D_L01_001D8FEC_004948E8;
extern f32 D_L01_001D8FF4_004948E8;
extern f32 D_L01_001D8FF8_004948E8;
extern f32 D_L01_001D8FFC_004948E8;
extern f32 D_L01_001D9014_004948E8;
extern f32 D_L01_001D9018_004948E8;
extern f32 D_L01_001D901C_004948E8;
extern f32 D_L01_001D9000_004948E8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9000_004948E8, 8");
extern s32 menu_19e1_image_buffer;
__asm__(".extern D_L01_001D8F90_004948E8, 4");
extern s32 D_L01_001D8F94_004948E8;
__asm__(".extern D_L01_001D8F94_004948E8, 4");
extern s32 gui_sprite_type_id_l01;
__asm__(".extern D_L01_001DC1B0_004948E8, 4");
typedef struct { u8 pad[0x4954]; s32 f4954; u8 pad4958[0x6878 - 0x4958]; u8 f6878[1]; } S_160C40_4948E8_004948E8;
extern S_160C40_4948E8_004948E8 disc_toc;
extern S_4948E8_004948E8 gui_manager_l01;
extern s32 text_get(s32);
extern void gui_frame_build_default_footer(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags_004948E8(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern void gui_l01_container_create(s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern void menu_19e1_footer_build_004948E8(s32, f32 *);
extern s32 gui_slot_assign(s32, s32);
extern void menu_19e1_list_fill_004948E8(void);
extern s32 buffer_pool_take(s32);
extern s32 buffer_pool_size(s32);
extern void *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);

/* Start callback of the class 0x19E1 screen: builds its frame, title, model view, name texts,
   scrolling description box, picture and footer row, fills the list and gives the picture half
   of a pooled buffer to load into. */
void menu_19e1_screen_start(void)
{
    s32 buffer;
    s32 buffer_size;
    void *ready_manager;
    S_4948E8_004948E8 *manager;
    O_4948E8_004948E8 *picture;

    gui_frame_build_default_footer(0xD, 8.5f, 0x1A0000, 0x1A0001, 0x1A0002, 0x1A0003, 0x1A0004, 0x1A0005,
                      0x1A0006, 0xD0008, text_get(0x15E1), 0x1A0007, 0x1A0008);
    gui_text_create(0x1A0009, text_get(0xC96), 0x8066CCFF, 0.5f, 0.93f, 1.0f, 1.0f);
    gui_element_set_flags_004948E8(0x1A0009, 0x40, 1);
    gui_container_add(0x1A0000, 0x1A0009);
    gui_l01_container_create(0x1A000A);
    gui_l01_container_create(0x1A000B);
    gui_model_create(0x1A000D, 0x3B, 0x332299DE, D_L01_001D9010_004948E8, D_L01_001D9014_004948E8, D_L01_001D9018_004948E8,
                  D_L01_001D901C_004948E8, 0.0f);
    gui_container_add(0x1A000B, 0x1A000D);
    gui_container_add(0x1A000A, 0x1A000B);
    gui_text_create(0x1A000F, 0, 0x8066CCFF, D_L01_001D8FD0_004948E8, D_L01_001D8FD4_004948E8 - D_L01_001D8FDC_004948E8 * 0.25f,
                  1.0f, 1.0f);
    gui_element_set_flags_004948E8(0x1A000F, 0x40, 1);
    gui_text_create(0x1A0010, 0, 0x8066CCFF, D_L01_001D8FD0_004948E8, D_L01_001D8FD4_004948E8 + D_L01_001D8FDC_004948E8 * 0.25f,
                  1.0f, 1.0f);
    gui_element_set_flags_004948E8(0x1A0010, 0x40, 1);
    gui_text_set_fit(0x1A0010, 0.39f, 0.6f);
    gui_text_set_shrink_to_fit(0x1A0010, 1);
    gui_container_add_two(0x1A000A, 0x1A000F, 0x1A0010);
    gui_sprite_create(0x1A0012, 0x332299DE, 0, D_L01_001D8FE0_004948E8, D_L01_001D9020_004948E8,
                  D_L01_001D8FE8_004948E8 + 0.0234375f, 0.006667f);
    gui_text_box_create(0x1A0011, 0, 0x8066CCFF, D_L01_001D8FE0_004948E8, D_L01_001D8FE4_004948E8, D_L01_001D8FE8_004948E8,
                  D_L01_001D8FEC_004948E8, 1.0f);
    gui_element_set_font(0x1A0011, 1);
    gui_textbox_set_options(0x1A0011, 1, 1, 0, 0, 1);
    gui_textbox_set_scroll_timing(0x1A0011, 0x28, 0, 0.0005f);
    gui_element_set_flags_004948E8(0x1A0011, 0x40, 1);
    gui_container_add_two(0x1A000A, 0x1A0012, 0x1A0011);
    gui_sprite_create(0x1A0014, 0x80808080, 0, D_L01_001D8FF0_004948E8, D_L01_001D8FF4_004948E8, D_L01_001D8FF8_004948E8,
                  D_L01_001D8FFC_004948E8);
    gui_container_add(0x1A000A, 0x1A0014);
    gui_l01_container_create(0x1A0013);
    menu_19e1_footer_build_004948E8(0x1A0013, D_L01_001D9000_004948E8);
    gui_container_add(0x1A000A, 0x1A0013);
    gui_slot_assign(0xE, 0x1A000A);
    menu_19e1_list_fill_004948E8();
    buffer = buffer_pool_take(1);
    buffer_size = buffer_pool_size(buffer);
    menu_19e1_image_buffer = buffer;
    D_L01_001D8F94_004948E8 = (buffer + buffer_size / 2 + 0xF) & 0xFFFFFFF0;
    image_loader_configure(image_loader_get(0), D_L01_001D8F94_004948E8, menu_19e1_image_buffer,
                  disc_toc.f4954, (s32)disc_toc.f6878);
    manager = &gui_manager_l01;
    if (manager->f4 != 0) {
        ready_manager = manager;
    } else {
        ready_manager = gui_manager_init(manager);
    }
    picture = (O_4948E8_004948E8 *)gui_page_find_element(gui_manager_current_page(ready_manager), 0x1A0014);
    if (picture == 0 || picture->vt->isA(picture, gui_sprite_type_id_l01) == 0) {
        picture = 0;
    }
    picture->f50 = image_loader_get(0);
    gui_sprite_set_fade_frames_by_id(0x1A0014, 1, 8);
}
/* localdecomp:end func_L01_004948E8 */
/* localdecomp:end func_L01_004948E8 */
