#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/quick_select_menu_build.h"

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
} E_4858E8;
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

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern s32 gui_element_set_sprite(s32, s32);
extern void gui_element_set_position(s32 a0, f32 a1, f32 a2);
extern void gui_element_set_flags(s32, s32, s32);
extern Obj *image_loader_get(s32);
extern void gui_element_set_position(s32, f32, f32);
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 quick_select_edit_cursor;
extern s32 quick_select_edit_ring0_items[2];
extern s32 quick_select_edit_ring1_items[2];

/* localdecomp:start func_L01_00488248 */
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
} S_160C40_00488248;
typedef struct {
    u8 pad0[0xFC];
    u16 hFC;
    u8 padFE[2];
    u32 w100;
    u32 w104;
} UsageRecords;
extern S_160C40_00488248 disc_toc;
extern UsageRecords usage_records;
extern s32 play_time_ticks;
extern s32 level_current;
extern s32 quick_select_rings;
extern s32 front_quick_select_items_second;
__asm__(".extern D_001D4C60, 32");
__asm__(".extern D_001D4C80, 32");
extern s32 D_L01_001D8840;
extern s32 quick_select_edit_cursor;
extern s32 quick_select_image_buffer;
extern s32 quick_select_image_work_buffer;
extern s32 quick_select_highlight_column;
extern s32 quick_select_highlight_row;
extern s32 quick_select_highlight_grid;
extern s32 quick_select_edit_ring0_items[2];
extern s32 quick_select_edit_ring1_items[2];
extern char quick_select_ammo_text[8];
extern char quick_select_hint_text[] __attribute__((section(".sdata")));
extern char quick_select_stat_text[] __attribute__((section(".sdata")));
extern char D_L01_001D89B8[8];
extern char D_L01_001D89C0[8];
extern char quick_select_hint_format[];
extern char quick_select_title_text[];
extern f32 quick_select_info_box_width, quick_select_info_box_height, quick_select_info_box_y, quick_select_info_text_y;
extern f32 quick_select_weapon_column_step, quick_select_weapon_row_step, quick_select_gadget_column_step, quick_select_gadget_row_step;
extern f32 quick_select_cursor_box_width, quick_select_cursor_box_height, quick_select_box_corner_width, quick_select_box_corner_height;
extern f32 quick_select_weapon_cell_width, quick_select_weapon_cell_height, quick_select_weapon_grid_x, quick_select_weapon_grid_y;
extern f32 quick_select_weapon_icon_y_offset;
extern f32 quick_select_gadget_icon_width, quick_select_gadget_icon_height, quick_select_gadget_grid_x, quick_select_gadget_grid_y;
extern f32 quick_select_xp_bar_y, quick_select_xp_bar_x, quick_select_xp_bar_width, quick_select_xp_bar_height;
extern f32 quick_select_weapon_icon_width, quick_select_weapon_icon_height;
extern f32 quick_select_name_text_y, quick_select_title_text_y, quick_select_panel_x, D_L01_001D891C;
extern f32 D_L01_001D8920, D_L01_001D8924, D_L01_001D8928, D_L01_001D892C;
extern f32 D_L01_001D8930, D_L01_001D8934, D_L01_001D8938, D_L01_001D893C;
extern f32 D_L01_001D8940, D_L01_001D8944, D_L01_001D8948, D_L01_001D894C;
extern f32 D_L01_001D8950, D_L01_001D8954, quick_select_ring_radius, quick_select_ring_width;
extern f32 quick_select_ring_height, quick_select_ring_panel_x, quick_select_ring_panel_y, quick_select_ring_scale;
extern f32 quick_select_ring_scale_horizontal, quick_select_ring_scale_vertical, D_L01_001D8978, D_L01_001D897C;
extern f32 D_L01_001D8980, quick_select_preview_x, quick_select_preview_y, quick_select_preview_width;
extern f32 quick_select_preview_height, D_L01_001D8994, D_L01_001D8998, D_L01_001D899C;
extern f32 D_L01_001D89A0, D_L01_001D89A4, D_L01_001D89A8, quick_select_ring_slot_center_x;
extern f32 quick_select_ring_slot_center_y;

__asm__(".extern D_L01_001D87A0, 8");
__asm__(".extern D_L01_001D87C0, 8");
__asm__(".extern D_L01_001D87E0, 8");
__asm__(".extern D_L01_001D87F8, 8");
__asm__(".extern D_L01_001D8818, 8");
__asm__(".extern D_L01_001D8840, 4");
__asm__(".extern D_L01_001D8844, 4");
__asm__(".extern D_L01_001D884C, 4");
__asm__(".extern D_L01_001D8850, 4");
__asm__(".extern D_L01_001D8854, 4");
__asm__(".extern D_L01_001D8858, 4");
__asm__(".extern D_L01_001D885C, 4");
__asm__(".extern D_L01_001D8860, 4");
__asm__(".extern D_L01_001D8864, 4");
__asm__(".extern D_L01_001D8868, 4");
__asm__(".extern D_L01_001D886C, 4");
__asm__(".extern D_L01_001D8870, 4");
__asm__(".extern D_L01_001D8874, 4");
__asm__(".extern D_L01_001D8878, 4");
__asm__(".extern D_L01_001D887C, 4");
__asm__(".extern D_L01_001D8880, 4");
__asm__(".extern D_L01_001D8884, 4");
__asm__(".extern D_L01_001D8888, 4");
__asm__(".extern D_L01_001D888C, 4");
__asm__(".extern D_L01_001D88A0, 4");
__asm__(".extern D_L01_001D88A4, 4");
__asm__(".extern D_L01_001D88A8, 4");
__asm__(".extern D_L01_001D88AC, 4");
__asm__(".extern D_L01_001D88C0, 4");
__asm__(".extern D_L01_001D88C4, 4");
__asm__(".extern D_L01_001D88C8, 4");
__asm__(".extern D_L01_001D88CC, 4");
__asm__(".extern D_L01_001D88D0, 4");
__asm__(".extern D_L01_001D88D4, 4");
__asm__(".extern D_L01_001D88D8, 4");
__asm__(".extern D_L01_001D88DC, 4");
__asm__(".extern D_L01_001D88E0, 4");
__asm__(".extern D_L01_001D88E4, 4");
__asm__(".extern D_L01_001D88E8, 4");
__asm__(".extern D_L01_001D8910, 4");
__asm__(".extern D_L01_001D8914, 4");
__asm__(".extern D_L01_001D8918, 4");
__asm__(".extern D_L01_001D891C, 4");
__asm__(".extern D_L01_001D8920, 4");
__asm__(".extern D_L01_001D8924, 4");
__asm__(".extern D_L01_001D8928, 4");
__asm__(".extern D_L01_001D892C, 4");
__asm__(".extern D_L01_001D8930, 4");
__asm__(".extern D_L01_001D8934, 4");
__asm__(".extern D_L01_001D8938, 4");
__asm__(".extern D_L01_001D893C, 4");
__asm__(".extern D_L01_001D8940, 4");
__asm__(".extern D_L01_001D8944, 4");
__asm__(".extern D_L01_001D8948, 4");
__asm__(".extern D_L01_001D894C, 4");
__asm__(".extern D_L01_001D8950, 4");
__asm__(".extern D_L01_001D8954, 4");
__asm__(".extern D_L01_001D8958, 4");
__asm__(".extern D_L01_001D895C, 4");
__asm__(".extern D_L01_001D8960, 4");
__asm__(".extern D_L01_001D8964, 4");
__asm__(".extern D_L01_001D8968, 4");
__asm__(".extern D_L01_001D896C, 4");
__asm__(".extern D_L01_001D8970, 4");
__asm__(".extern D_L01_001D8974, 4");
__asm__(".extern D_L01_001D8978, 4");
__asm__(".extern D_L01_001D897C, 4");
__asm__(".extern D_L01_001D8980, 4");
__asm__(".extern D_L01_001D8984, 4");
__asm__(".extern D_L01_001D8988, 4");
__asm__(".extern D_L01_001D898C, 4");
__asm__(".extern D_L01_001D8990, 4");
__asm__(".extern D_L01_001D8994, 4");
__asm__(".extern D_L01_001D8998, 4");
__asm__(".extern D_L01_001D899C, 4");
__asm__(".extern D_L01_001D89A0, 4");
__asm__(".extern D_L01_001D89A4, 4");
__asm__(".extern D_L01_001D89A8, 4");
__asm__(".extern D_L01_001D89AC, 4");
__asm__(".extern D_L01_001D89B0, 4");
__asm__(".extern D_L01_001D89B8, 8");
__asm__(".extern D_L01_001D89C0, 8");

extern void func_L01_00487F08(void);
extern void quick_select_ring_copy(s32 *a, s32 *b);
extern u8 *grid_5x4_id(u8 *a0, s32 a1, s32 a2);
extern u8 *grid_4x2_id(u8 *a0, s32 a1, s32 a2);
extern void *buffer_pool_take(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void gui_container_create(s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_wrap_front(f32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern void func_L01_00516B90(s32, s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_container_add_five(s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_eight(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_l01_container_create(s32);
extern s32 gui_element_set_visible(s32, s32);

/* Builds the pause menu's quick select page: the 5 by 4 weapon grid, the 4 by 2 gadget grid, the
   description panel and the eight-slot ring, which starts as a copy of the player's two quick
   select rings. Also records in `usage_records` that the page was opened. */
void quick_select_menu_build(void) {
    s32 row;
    s32 column;
    s32 gadget_row;
    s32 gadget_column;
    s32 slot;
    f32 x_adjust, y_adjust, width_adjust, height_adjust;
    f32 angle;
    f32 x;
    f32 y;
    UsageRecords *record;
    u32 now;

    func_L01_00487F08();
    quick_select_highlight_column = -1;
    quick_select_highlight_row = -1;
    quick_select_highlight_grid = -1;
    quick_select_image_buffer = (s32)buffer_pool_take(0);
    quick_select_image_work_buffer = (s32)buffer_pool_take(0);
    image_loader_configure(image_loader_get(0), quick_select_image_buffer, quick_select_image_work_buffer, disc_toc.f4954, (s32)&disc_toc + 0x6C70);
    gui_l01_container_create(0x190014);
    gui_frame_build(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005,
        0xD0008, text_get(0x104), 0xD0006, 0x124, 0xD0007, 0xCD5, 9.75f);
    gui_text_create(0xD0009, text_get(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD0009, 1);
    gui_text_create(0xD000A, text_get(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD000A, 1);
    gui_container_add_two(0xD000B, 0xD0009, 0xD000A);
    D_L01_001D8840 = 0x190010;
    gui_container_create(0x190006);
    gui_sprite_create(0x190011, 0x332299DE, 0, quick_select_panel_x, D_L01_001D891C, D_L01_001D8920, D_L01_001D8924);
    gui_sprite_create(0x190013, 0x332299DE, 0, quick_select_panel_x, D_L01_001D891C + 0.0480799973f, D_L01_001D8920, D_L01_001D8924);
    gui_outline_create(0x190010, 0x332299DE, D_L01_001D8928, D_L01_001D892C, D_L01_001D8930, D_L01_001D8934, quick_select_box_corner_width, quick_select_box_corner_height);
    gui_text_create(0x190007, (s32)quick_select_ammo_text, 0x8066CCFF, quick_select_panel_x, quick_select_title_text_y, 1.0f, 1.0f);
    gui_text_create(0x190008, (s32)quick_select_hint_text, 0x8066CCFF, 0.5f, 0.93f, 0.9f, 0.9f);
    gui_text_create(0x190000, (s32)quick_select_title_text, 0x8066CCFF, quick_select_panel_x, quick_select_name_text_y, 1.0f, 1.0f);
    gui_text_create(0x19000B, (s32)quick_select_stat_text, 0x8066CCFF, quick_select_panel_x, quick_select_info_text_y, 1.0f, 1.0f);
    gui_outline_create(0x19000A, 0x332299DE, quick_select_panel_x, quick_select_info_box_y, quick_select_info_box_width, quick_select_info_box_height, quick_select_box_corner_width, quick_select_box_corner_height);
    gui_outline_create(0x19000C, 0x332299DE, D_L01_001D8938, D_L01_001D893C, D_L01_001D8940, D_L01_001D8944, quick_select_box_corner_width, quick_select_box_corner_height);
    gui_outline_create(0x19000D, 0x332299DE, D_L01_001D8948, D_L01_001D894C, D_L01_001D8950, D_L01_001D8954, quick_select_box_corner_width, quick_select_box_corner_height);
    gui_sprite_create(0x190009, 0x332299DE, 0, quick_select_panel_x - quick_select_info_box_width * 0.5f + 0.0035f, quick_select_info_box_y, quick_select_info_box_width - 0.007f, quick_select_info_box_height);
    gui_element_set_corner_colours(0x190009, 0x60336600, 0x6095C862, 0x60336600, 0x6095C862);
    func_L01_00516B90(0x190009, 1, 3);
    gui_model_create(0x19000E, 0x37, 0x332299DE, 0.5f, 0.5f, quick_select_weapon_cell_width, quick_select_weapon_cell_height, 0.0f);
    gui_outline_create(0x19000F, 0x332299DE, 0.5f, 0.5f, quick_select_cursor_box_width, quick_select_cursor_box_height, quick_select_box_corner_width, quick_select_box_corner_height);
    gui_element_set_flags(0x190007, 0x40, 1);
    gui_element_set_flags(0x190008, 0x40, 1);
    gui_element_set_flags(0x190000, 0x40, 1);
    gui_container_add_five(0x190006, 0x190010, 0x190011, 0x190009, 0x19000A, 0x190013);
    gui_container_add_eight(0x190006, 0x190007, 0x190008, 0x190000, 0x19000E, 0x19000F, 0x19000B, 0x19000C, 0x19000D);
    gui_element_set_position(0x19000E, 0.1f, 0.1f);
    gui_slot_assign(0x13, 0x190006);

    for (row = 0; row < 4; row++) {
        gui_l01_container_create(0x190015 + row);
        gui_l01_container_create(0x190019 + row);
        gui_l01_container_create(0x19001D + row);
        gui_container_add_three(0x190014, 0x190019 + row, 0x19001D + row, 0x190015 + row);
        for (column = 0; column < 5; column++) {
            s32 icon_id;
            s32 plate_id;
            s32 bar_id;

            icon_id = ((s32 (*)(s32, s32, s32))grid_5x4_id)(0x190025, column, row);
            gui_model_create(icon_id, 0x37, 0x332299DE, quick_select_weapon_grid_x + (f32)column * quick_select_weapon_column_step, quick_select_weapon_grid_y + (f32)row * quick_select_weapon_row_step, quick_select_weapon_cell_width, quick_select_weapon_cell_height, 0.0f);
            gui_container_add(0x190019 + row, icon_id);
            plate_id = ((s32 (*)(s32, s32, s32))grid_5x4_id)(0x190039, column, row);
            gui_sprite_create(plate_id, 0x706EC8FF, 0, quick_select_weapon_grid_x + (f32)column * quick_select_weapon_column_step + 0.001953f, quick_select_weapon_grid_y + (f32)row * quick_select_weapon_row_step - quick_select_weapon_icon_y_offset, quick_select_weapon_icon_width, quick_select_weapon_icon_height);
            gui_container_add(0x190015 + row, plate_id);
            bar_id = ((s32 (*)(s32, s32, s32))grid_5x4_id)(0x19004D, column, row);
            x_adjust = 0.0f;
            y_adjust = 0.0f;
            width_adjust = 0.0f;
            height_adjust = 0.0f;
            if (column > 0 && column < 4) {
                x_adjust = -0.0009765f;
                width_adjust = 0.001953f;
            }
            if (row == 1) {
                y_adjust = 0.002404f;
            } else if (row == 3) {
                y_adjust = 0.001202f;
                height_adjust = -0.002404f;
            }
            gui_sprite_create(bar_id, 0x706EC8FF, 0, quick_select_xp_bar_x + (f32)column * quick_select_weapon_column_step + x_adjust, quick_select_xp_bar_y + (f32)row * quick_select_weapon_row_step + y_adjust, quick_select_xp_bar_width + width_adjust, quick_select_xp_bar_height + height_adjust);
            func_L01_00516B90(bar_id, 1, 3);
            gui_element_set_corner_colours(bar_id, 0x60336600, 0x6095C862, 0x60336600, 0x6095C862);
            gui_container_add(0x19001D + row, bar_id);
        }
    }
    for (gadget_row = 0; gadget_row < 2; gadget_row++) {
        gui_l01_container_create(0x190021 + gadget_row);
        gui_container_add(0x190014, 0x190021 + gadget_row);
        for (gadget_column = 0; gadget_column < 4; gadget_column++) {
            s32 box;
            s32 frame;

            box = ((s32 (*)(s32, s32, s32))grid_4x2_id)(0x190061, gadget_column, gadget_row);
            gui_outline_create(box, 0x332299DE, quick_select_gadget_grid_x + (f32)gadget_column * quick_select_gadget_column_step, quick_select_gadget_grid_y + (f32)gadget_row * quick_select_gadget_row_step, quick_select_cursor_box_width, quick_select_cursor_box_height, quick_select_box_corner_width, quick_select_box_corner_height);
            frame = ((s32 (*)(s32, s32, s32))grid_4x2_id)(0x190069, gadget_column, gadget_row);
            gui_sprite_create(frame, 0x706EC8FF, 0, quick_select_gadget_grid_x + (f32)gadget_column * quick_select_gadget_column_step, quick_select_gadget_grid_y + (f32)gadget_row * quick_select_gadget_row_step, quick_select_gadget_icon_width, quick_select_gadget_icon_height);
            gui_container_add_two(0x190021 + gadget_row, box, frame);
        }
    }
    gui_slot_assign(0x11, 0x190014);
    gui_l01_container_create(0x190023);
    gui_model_create(0x190001, 0x2A, 0x332299DE, quick_select_ring_panel_x + D_L01_001D897C, quick_select_ring_panel_y + D_L01_001D8980, quick_select_ring_width, quick_select_ring_height, 0.0f);
    gui_container_add(0x190023, 0x190001);
    gui_l01_container_create(0x190024);
    gui_sprite_create(0x190083, 0x80FFFFFF, 0, quick_select_ring_panel_x + D_L01_001D897C, quick_select_ring_panel_y + D_L01_001D8980, quick_select_ring_scale * 0.07f * D_L01_001D8978, quick_select_ring_scale * 0.08615385f * D_L01_001D8978);
    gui_outline_create(0x190003, 0x332299DE, D_L01_001D8994, D_L01_001D8998, D_L01_001D899C, D_L01_001D89A0, D_L01_001D89A4, D_L01_001D89A8);
    gui_sprite_create(0x190002, 0x80808080, 0, quick_select_preview_x, quick_select_preview_y, quick_select_preview_width, quick_select_preview_height);
    gui_sprite_set_image_loader_by_id(0x190002, (s32)image_loader_get(0));
    gui_sprite_set_fade_frames_by_id(0x190002, 1, 8);
    gui_element_set_sprite(0x190002, 0);
    gui_element_set_visible(0x190002, 0);
    gui_container_add_three(0x190024, 0x190002, 0x190003, 0x190083);
    quick_select_edit_cursor = 0;
    for (slot = 0; slot < 8; slot++) {
        angle = (f32)slot * 0.785398f;
        x = quick_select_ring_slot_center_x + quick_select_ring_scale * quick_select_ring_scale_horizontal * quick_select_ring_radius * fast_sin(angle_wrap_front(angle));
        y = quick_select_ring_slot_center_y - quick_select_ring_scale * quick_select_ring_scale_vertical * quick_select_ring_radius * fast_cos(angle_wrap_front(angle));
        gui_sprite_create(0x19007B + slot, 0x706EC8FF, 0, quick_select_ring_panel_x + x, quick_select_ring_panel_y + y,
            quick_select_ring_scale * 0.07f, quick_select_ring_scale * 0.08615385f);
        gui_container_add(0x190024, 0x19007B + slot);
    }
    gui_container_add_two(0x190014, 0x190023, 0x190024);
    quick_select_ring_copy(&quick_select_rings, quick_select_edit_ring0_items);
    quick_select_ring_copy(&front_quick_select_items_second, quick_select_edit_ring1_items);
    gui_text_create(0x190004, (s32)D_L01_001D89B8, 0x8066CCFF, 0.550376f, 0.178252f, 1.0f, 1.0f);
    gui_text_create(0x190005, (s32)D_L01_001D89C0, 0x8066CCFF, 0.88269f, 0.178252f, 1.0f, 1.0f);
    gui_container_add_two(0x190006, 0x190004, 0x190005);
    gui_element_set_font(0x190007, 1);
    gui_element_set_font(0x190000, 1);
    gui_element_set_font(0x19000B, 1);
    gui_element_set_flags(0x19000B, 0x40, 1);
    gui_element_set_font(0x190008, 0);
    gui_element_set_flags(0x190004, 0x40, 1);
    gui_element_set_flags(0x190005, 0x40, 1);
    gui_element_set_shadow_offset(0x190007, 0.005f, 0.005f);
    gui_element_set_shadow_offset(0x190008, 0.005f, 0.005f);
    libc_sprintf(quick_select_hint_text, quick_select_hint_format, text_get(0x17E1));
    record = &usage_records;
    if (record->hFC < 0xFFFF) {
        record->hFC++;
    }
    now = (play_time_ticks * 5 + 2) / 6;
    if (record->w100 < now) {
        record->w100 = now;
    }
    record->w104 = record->w104 | (1 << level_current) | 0x80000000;
}
/* localdecomp:end func_L01_00488248 */
