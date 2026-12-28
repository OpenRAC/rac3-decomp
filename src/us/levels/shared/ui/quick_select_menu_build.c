#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/moby.h"

extern s32 gui_element_set_sprite(s32, s32);
extern void gui_element_set_position(s32 a0, f32 a1, f32 a2);
extern void gui_element_set_flags(s32, s32, s32);
extern struct Moby *image_loader_get_us(s32);
extern void gui_element_set_position(s32, f32, f32);
extern s32 text_get_us(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 D_L01_001D8874_004849E8;
extern s32 quick_select_edit_ring0_items_us[2];
extern s32 quick_select_edit_ring1_items_us[2];

/* localdecomp:start func_L01_004849E8 */
typedef struct {
    u8 pad0[0x4954 + DISC_TOC_SHIFT];
    s32 unk_4954;
} S_160C40;
extern S_160C40 D_00160C40_004849E8;
extern QuickSelectMenuBuildUsageRecords usage_records_us;
extern s32 play_time_ticks_us;
extern s32 level_current_us;
extern s32 quick_select_rings_us;
extern s32 front_quick_select_items_second;
__asm__(".extern D_001D4C60, 32");
__asm__(".extern D_001D4C80, 32");
extern s32 D_L01_001D8870_004849E8;
extern s32 quick_select_image_buffer_us;
extern s32 quick_select_image_work_buffer_us;
extern s32 D_L01_001D8910_004849E8;
extern s32 D_L01_001D8914_004849E8;
extern s32 D_L01_001D8918_004849E8;
extern char quick_select_ammo_text_us[8];
extern char quick_select_hint_text_us[] __attribute__((section(".sdata")));
extern char D_L01_001D8848_004849E8[] __attribute__((section(".sdata")));
extern char D_L01_001D89E8[8];
extern char D_L01_001D89F0_004849E8[8];
extern char D_L01_001D89F8_004849E8[];
extern char quick_select_title_text_us[];
extern f32 D_L01_001D887C_004849E8, D_L01_001D8880_004849E8, D_L01_001D8884_004849E8, D_L01_001D8888_004849E8;
extern f32 D_L01_001D888C_004849E8, quick_select_weapon_row_step_us, quick_select_gadget_column_step_us, quick_select_gadget_row_step_us;
extern f32 quick_select_cursor_box_width_us, D_L01_001D88A0_004849E8, D_L01_001D88A4_004849E8, D_L01_001D88A8_004849E8;
extern f32 D_L01_001D88AC_004849E8, quick_select_weapon_cell_height_us, quick_select_weapon_grid_x_us, quick_select_weapon_grid_y_us;
extern f32 quick_select_weapon_icon_y_offset_us;
extern f32 D_L01_001D88D0_004849E8, D_L01_001D88D4_004849E8, D_L01_001D88D8_004849E8, D_L01_001D88DC_004849E8;
extern f32 D_L01_001D88F0_004849E8, quick_select_xp_bar_x_us, quick_select_xp_bar_width_us, quick_select_xp_bar_height_us;
extern f32 quick_select_weapon_icon_width_us, quick_select_weapon_icon_height_us;
extern f32 D_L01_001D8940_004849E8, D_L01_001D8944_004849E8, D_L01_001D8948_004849E8, D_L01_001D894C_004849E8;
extern f32 D_L01_001D8950_004849E8, D_L01_001D8954_004849E8, D_L01_001D8958_004849E8, D_L01_001D895C_004849E8;
extern f32 D_L01_001D8960_004849E8, D_L01_001D8964_004849E8, D_L01_001D8968_004849E8, D_L01_001D896C_004849E8;
extern f32 D_L01_001D8970_004849E8, D_L01_001D8974_004849E8, D_L01_001D8978_004849E8, D_L01_001D897C_004849E8;
extern f32 D_L01_001D8980_004849E8, D_L01_001D8984_004849E8, D_L01_001D8988_004849E8, D_L01_001D898C_004849E8;
extern f32 D_L01_001D8990_004849E8, D_L01_001D8994_004849E8, D_L01_001D8998_004849E8, D_L01_001D899C_004849E8;
extern f32 D_L01_001D89A0_004849E8, D_L01_001D89A4_004849E8, D_L01_001D89A8_004849E8, D_L01_001D89AC_004849E8;
extern f32 D_L01_001D89B0_004849E8, quick_select_preview_x_us, D_L01_001D89B8_004849E8, quick_select_preview_width_us;
extern f32 D_L01_001D89C0_004849E8, D_L01_001D89C4, D_L01_001D89C8_004849E8, D_L01_001D89CC;
extern f32 D_L01_001D89D0_004849E8, D_L01_001D89D4, D_L01_001D89D8, quick_select_ring_slot_center_x_us;
extern f32 D_L01_001D89E0_004849E8;

__asm__(".extern D_L01_001D87D0, 8");
__asm__(".extern D_L01_001D87F0, 8");
__asm__(".extern D_L01_001D8810, 8");
__asm__(".extern D_L01_001D8828, 8");
__asm__(".extern D_L01_001D8848_004849E8, 8");
__asm__(".extern D_L01_001D8870_004849E8, 4");
__asm__(".extern D_L01_001D8874_004849E8, 4");
__asm__(".extern D_L01_001D887C_004849E8, 4");
__asm__(".extern D_L01_001D8880_004849E8, 4");
__asm__(".extern D_L01_001D8884_004849E8, 4");
__asm__(".extern D_L01_001D8888_004849E8, 4");
__asm__(".extern D_L01_001D888C_004849E8, 4");
__asm__(".extern D_L01_001D8890, 4");
__asm__(".extern D_L01_001D8894, 4");
__asm__(".extern D_L01_001D8898, 4");
__asm__(".extern D_L01_001D889C, 4");
__asm__(".extern D_L01_001D88A0_004849E8, 4");
__asm__(".extern D_L01_001D88A4_004849E8, 4");
__asm__(".extern D_L01_001D88A8_004849E8, 4");
__asm__(".extern D_L01_001D88AC_004849E8, 4");
__asm__(".extern D_L01_001D88B0, 4");
__asm__(".extern D_L01_001D88B4, 4");
__asm__(".extern D_L01_001D88B8, 4");
__asm__(".extern D_L01_001D88BC, 4");
__asm__(".extern D_L01_001D88D0_004849E8, 4");
__asm__(".extern D_L01_001D88D4_004849E8, 4");
__asm__(".extern D_L01_001D88D8_004849E8, 4");
__asm__(".extern D_L01_001D88DC_004849E8, 4");
__asm__(".extern D_L01_001D88F0_004849E8, 4");
__asm__(".extern D_L01_001D88F4, 4");
__asm__(".extern D_L01_001D88F8, 4");
__asm__(".extern D_L01_001D88FC, 4");
__asm__(".extern D_L01_001D8900, 4");
__asm__(".extern D_L01_001D8904, 4");
__asm__(".extern D_L01_001D8908, 4");
__asm__(".extern D_L01_001D890C, 4");
__asm__(".extern D_L01_001D8910_004849E8, 4");
__asm__(".extern D_L01_001D8914_004849E8, 4");
__asm__(".extern D_L01_001D8918_004849E8, 4");
__asm__(".extern D_L01_001D8940_004849E8, 4");
__asm__(".extern D_L01_001D8944_004849E8, 4");
__asm__(".extern D_L01_001D8948_004849E8, 4");
__asm__(".extern D_L01_001D894C_004849E8, 4");
__asm__(".extern D_L01_001D8950_004849E8, 4");
__asm__(".extern D_L01_001D8954_004849E8, 4");
__asm__(".extern D_L01_001D8958_004849E8, 4");
__asm__(".extern D_L01_001D895C_004849E8, 4");
__asm__(".extern D_L01_001D8960_004849E8, 4");
__asm__(".extern D_L01_001D8964_004849E8, 4");
__asm__(".extern D_L01_001D8968_004849E8, 4");
__asm__(".extern D_L01_001D896C_004849E8, 4");
__asm__(".extern D_L01_001D8970_004849E8, 4");
__asm__(".extern D_L01_001D8974_004849E8, 4");
__asm__(".extern D_L01_001D8978_004849E8, 4");
__asm__(".extern D_L01_001D897C_004849E8, 4");
__asm__(".extern D_L01_001D8980_004849E8, 4");
__asm__(".extern D_L01_001D8984_004849E8, 4");
__asm__(".extern D_L01_001D8988_004849E8, 4");
__asm__(".extern D_L01_001D898C_004849E8, 4");
__asm__(".extern D_L01_001D8990_004849E8, 4");
__asm__(".extern D_L01_001D8994_004849E8, 4");
__asm__(".extern D_L01_001D8998_004849E8, 4");
__asm__(".extern D_L01_001D899C_004849E8, 4");
__asm__(".extern D_L01_001D89A0_004849E8, 4");
__asm__(".extern D_L01_001D89A4_004849E8, 4");
__asm__(".extern D_L01_001D89A8_004849E8, 4");
__asm__(".extern D_L01_001D89AC_004849E8, 4");
__asm__(".extern D_L01_001D89B0_004849E8, 4");
__asm__(".extern D_L01_001D89B4, 4");
__asm__(".extern D_L01_001D89B8_004849E8, 4");
__asm__(".extern D_L01_001D89BC, 4");
__asm__(".extern D_L01_001D89C0_004849E8, 4");
__asm__(".extern D_L01_001D89C4, 4");
__asm__(".extern D_L01_001D89C8_004849E8, 4");
__asm__(".extern D_L01_001D89CC, 4");
__asm__(".extern D_L01_001D89D0_004849E8, 4");
__asm__(".extern D_L01_001D89D4, 4");
__asm__(".extern D_L01_001D89D8, 4");
__asm__(".extern D_L01_001D89DC, 4");
__asm__(".extern D_L01_001D89E0_004849E8, 4");
__asm__(".extern D_L01_001D89E8, 8");
__asm__(".extern D_L01_001D89F0_004849E8, 8");

extern void gadget_page_empty_loops(void);
extern void quick_select_ring_copy(s32 *a, s32 *b);
extern u8 *grid_5x4_id(u8 *a0, s32 a1, s32 a2);
extern u8 *grid_4x2_id(u8 *a0, s32 a1, s32 a2);
extern void *buffer_pool_take_us(s32);
extern s32 image_loader_configure_us(void *, s32, s32, s32, s32);
extern void gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void movie_play_us(s32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_wrap_us(f32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern void gui_element_set_flags_level(s32, s32, s32);
extern s32 gui_element_set_font_us(s32, s32);
extern s32 gui_element_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_slot_assign_us(s32, s32);
extern s32 gui_container_add_us(s32, s32);
extern s32 gui_sprite_set_image_loader_by_id_us(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);
extern s32 gui_container_add_two_us(s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_container_add_five_us(s32, s32, s32, s32, s32, s32);
extern s32 func_L01_00514490_004849E8(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_model_create_us(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_text_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_sprite_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create_us(s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00514D50_004849E8(s32);
extern s32 gui_element_set_visible(s32, s32);

/* Also records in `usage_records` that the page was opened. */
void quick_select_menu_build_us(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    f32 dx, dy, dw, dh;
    f32 a;
    f32 x;
    f32 y;
    QuickSelectMenuBuildUsageRecords *p;
    u32 t;

    gadget_page_empty_loops();
    D_L01_001D8910_004849E8 = -1;
    D_L01_001D8914_004849E8 = -1;
    D_L01_001D8918_004849E8 = -1;
    quick_select_image_buffer_us = (s32)buffer_pool_take_us(0);
    quick_select_image_work_buffer_us = (s32)buffer_pool_take_us(0);
    image_loader_configure_us(image_loader_get_us(0), quick_select_image_buffer_us, quick_select_image_work_buffer_us, D_00160C40_004849E8.unk_4954, (s32)&D_00160C40_004849E8 + DISC_TOC_SHIFT + 0x6C70);
    func_L01_00514D50_004849E8(0x190014);
    gui_frame_build_us(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005,
        0xD0008, text_get_us(0x104), 0xD0006, ASIA_OR(0x1FE1, 0x124), 0xD0007, 0xCD5, 9.75f);
    gui_text_create_us(0xD0009, text_get_us(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xD0009, 1);
    gui_text_create_us(0xD000A, text_get_us(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xD000A, 1);
    gui_container_add_two_us(0xD000B, 0xD0009, 0xD000A);
    D_L01_001D8870_004849E8 = 0x190010;
    movie_play_us(0x190006);
    gui_sprite_create_us(0x190011, 0x332299DE, 0, D_L01_001D8948_004849E8, D_L01_001D894C_004849E8, D_L01_001D8950_004849E8, D_L01_001D8954_004849E8);
    gui_sprite_create_us(0x190013, 0x332299DE, 0, D_L01_001D8948_004849E8, D_L01_001D894C_004849E8 + 0.0480799973f, D_L01_001D8950_004849E8, D_L01_001D8954_004849E8);
    gui_outline_create_us(0x190010, 0x332299DE, D_L01_001D8958_004849E8, D_L01_001D895C_004849E8, D_L01_001D8960_004849E8, D_L01_001D8964_004849E8, D_L01_001D88A4_004849E8, D_L01_001D88A8_004849E8);
    gui_text_create_us(0x190007, (s32)quick_select_ammo_text_us, 0x8066CCFF, D_L01_001D8948_004849E8, D_L01_001D8944_004849E8, 1.0f, 1.0f);
    gui_text_create_us(0x190008, (s32)quick_select_hint_text_us, 0x8066CCFF, 0.5f, 0.93f, 0.9f, 0.9f);
    gui_text_create_us(0x190000, (s32)quick_select_title_text_us, 0x8066CCFF, D_L01_001D8948_004849E8, D_L01_001D8940_004849E8, 1.0f, 1.0f);
    gui_text_create_us(0x19000B, (s32)D_L01_001D8848_004849E8, 0x8066CCFF, D_L01_001D8948_004849E8, D_L01_001D8888_004849E8, 1.0f, 1.0f);
    gui_outline_create_us(0x19000A, 0x332299DE, D_L01_001D8948_004849E8, D_L01_001D8884_004849E8, D_L01_001D887C_004849E8, D_L01_001D8880_004849E8, D_L01_001D88A4_004849E8, D_L01_001D88A8_004849E8);
    gui_outline_create_us(0x19000C, 0x332299DE, D_L01_001D8968_004849E8, D_L01_001D896C_004849E8, D_L01_001D8970_004849E8, D_L01_001D8974_004849E8, D_L01_001D88A4_004849E8, D_L01_001D88A8_004849E8);
    gui_outline_create_us(0x19000D, 0x332299DE, D_L01_001D8978_004849E8, D_L01_001D897C_004849E8, D_L01_001D8980_004849E8, D_L01_001D8984_004849E8, D_L01_001D88A4_004849E8, D_L01_001D88A8_004849E8);
    gui_sprite_create_us(0x190009, 0x332299DE, 0, D_L01_001D8948_004849E8 - D_L01_001D887C_004849E8 * 0.5f + 0.0035f, D_L01_001D8884_004849E8, D_L01_001D887C_004849E8 - 0.007f, D_L01_001D8880_004849E8);
    gui_element_set_corner_colours(0x190009, 0x60336600, 0x6095C862, 0x60336600, 0x6095C862);
    gui_element_set_flags_level(0x190009, 1, 3);
    gui_model_create_us(0x19000E, 0x37, 0x332299DE, 0.5f, 0.5f, D_L01_001D88AC_004849E8, quick_select_weapon_cell_height_us, 0.0f);
    gui_outline_create_us(0x19000F, 0x332299DE, 0.5f, 0.5f, quick_select_cursor_box_width_us, D_L01_001D88A0_004849E8, D_L01_001D88A4_004849E8, D_L01_001D88A8_004849E8);
    gui_element_set_flags(0x190007, 0x40, 1);
    gui_element_set_flags(0x190008, 0x40, 1);
    gui_element_set_flags(0x190000, 0x40, 1);
    gui_container_add_five_us(0x190006, 0x190010, 0x190011, 0x190009, 0x19000A, 0x190013);
    func_L01_00514490_004849E8(0x190006, 0x190007, 0x190008, 0x190000, 0x19000E, 0x19000F, 0x19000B, 0x19000C, 0x19000D);
    gui_element_set_position(0x19000E, 0.1f, 0.1f);
    gui_slot_assign_us(0x13, 0x190006);

    for (i = 0; i < 4; i++) {
        func_L01_00514D50_004849E8(0x190015 + i);
        func_L01_00514D50_004849E8(0x190019 + i);
        func_L01_00514D50_004849E8(0x19001D + i);
        gui_container_add_three(0x190014, 0x190019 + i, 0x19001D + i, 0x190015 + i);
        for (j = 0; j < 5; j++) {
            s32 id1;
            s32 id2;
            s32 id3;

            id1 = ((s32 (*)(s32, s32, s32))grid_5x4_id)(0x190025, j, i);
            gui_model_create_us(id1, 0x37, 0x332299DE, quick_select_weapon_grid_x_us + (f32)j * D_L01_001D888C_004849E8, quick_select_weapon_grid_y_us + (f32)i * quick_select_weapon_row_step_us, D_L01_001D88AC_004849E8, quick_select_weapon_cell_height_us, 0.0f);
            gui_container_add_us(0x190019 + i, id1);
            id2 = ((s32 (*)(s32, s32, s32))grid_5x4_id)(0x190039, j, i);
            gui_sprite_create_us(id2, 0x706EC8FF, 0, quick_select_weapon_grid_x_us + (f32)j * D_L01_001D888C_004849E8 + 0.001953f, quick_select_weapon_grid_y_us + (f32)i * quick_select_weapon_row_step_us - quick_select_weapon_icon_y_offset_us, quick_select_weapon_icon_width_us, quick_select_weapon_icon_height_us);
            gui_container_add_us(0x190015 + i, id2);
            id3 = ((s32 (*)(s32, s32, s32))grid_5x4_id)(0x19004D, j, i);
            dx = 0.0f;
            dy = 0.0f;
            dw = 0.0f;
            dh = 0.0f;
            if (j > 0 && j < 4) {
                dx = -0.0009765f;
                dw = 0.001953f;
            }
            if (i == 1) {
                dy = 0.002404f;
            } else if (i == 3) {
                dy = 0.001202f;
                dh = -0.002404f;
            }
            gui_sprite_create_us(id3, 0x706EC8FF, 0, quick_select_xp_bar_x_us + (f32)j * D_L01_001D888C_004849E8 + dx, D_L01_001D88F0_004849E8 + (f32)i * quick_select_weapon_row_step_us + dy, quick_select_xp_bar_width_us + dw, quick_select_xp_bar_height_us + dh);
            gui_element_set_flags_level(id3, 1, 3);
            gui_element_set_corner_colours(id3, 0x60336600, 0x6095C862, 0x60336600, 0x6095C862);
            gui_container_add_us(0x19001D + i, id3);
        }
    }
    for (k = 0; k < 2; k++) {
        func_L01_00514D50_004849E8(0x190021 + k);
        gui_container_add_us(0x190014, 0x190021 + k);
        for (l = 0; l < 4; l++) {
            s32 box;
            s32 frame;

            box = ((s32 (*)(s32, s32, s32))grid_4x2_id)(0x190061, l, k);
            gui_outline_create_us(box, 0x332299DE, D_L01_001D88D8_004849E8 + (f32)l * quick_select_gadget_column_step_us, D_L01_001D88DC_004849E8 + (f32)k * quick_select_gadget_row_step_us, quick_select_cursor_box_width_us, D_L01_001D88A0_004849E8, D_L01_001D88A4_004849E8, D_L01_001D88A8_004849E8);
            frame = ((s32 (*)(s32, s32, s32))grid_4x2_id)(0x190069, l, k);
            gui_sprite_create_us(frame, 0x706EC8FF, 0, D_L01_001D88D8_004849E8 + (f32)l * quick_select_gadget_column_step_us, D_L01_001D88DC_004849E8 + (f32)k * quick_select_gadget_row_step_us, D_L01_001D88D0_004849E8, D_L01_001D88D4_004849E8);
            gui_container_add_two_us(0x190021 + k, box, frame);
        }
    }
    gui_slot_assign_us(0x11, 0x190014);
    func_L01_00514D50_004849E8(0x190023);
    gui_model_create_us(0x190001, 0x2A, 0x332299DE, D_L01_001D8994_004849E8 + D_L01_001D89AC_004849E8, D_L01_001D8998_004849E8 + D_L01_001D89B0_004849E8, D_L01_001D898C_004849E8, D_L01_001D8990_004849E8, 0.0f);
    gui_container_add_us(0x190023, 0x190001);
    func_L01_00514D50_004849E8(0x190024);
    gui_sprite_create_us(0x190083, 0x80FFFFFF, 0, D_L01_001D8994_004849E8 + D_L01_001D89AC_004849E8, D_L01_001D8998_004849E8 + D_L01_001D89B0_004849E8, D_L01_001D899C_004849E8 * 0.07f * D_L01_001D89A8_004849E8, D_L01_001D899C_004849E8 * 0.08615385f * D_L01_001D89A8_004849E8);
    gui_outline_create_us(0x190003, 0x332299DE, D_L01_001D89C4, D_L01_001D89C8_004849E8, D_L01_001D89CC, D_L01_001D89D0_004849E8, D_L01_001D89D4, D_L01_001D89D8);
    gui_sprite_create_us(0x190002, 0x80808080, 0, quick_select_preview_x_us, D_L01_001D89B8_004849E8, quick_select_preview_width_us, D_L01_001D89C0_004849E8);
    gui_sprite_set_image_loader_by_id_us(0x190002, (s32)image_loader_get_us(0));
    gui_sprite_set_fade_frames_by_id_us(0x190002, 1, 10);
    gui_element_set_sprite(0x190002, 0);
    gui_element_set_visible(0x190002, 0);
    gui_container_add_three(0x190024, 0x190002, 0x190003, 0x190083);
    D_L01_001D8874_004849E8 = 0;
    for (m = 0; m < 8; m++) {
        a = (f32)m * 0.785398f;
        x = quick_select_ring_slot_center_x_us + D_L01_001D899C_004849E8 * D_L01_001D89A0_004849E8 * D_L01_001D8988_004849E8 * fast_sin_us(angle_wrap_us(a));
        y = D_L01_001D89E0_004849E8 - D_L01_001D899C_004849E8 * D_L01_001D89A4_004849E8 * D_L01_001D8988_004849E8 * fast_cos_us(angle_wrap_us(a));
        gui_sprite_create_us(0x19007B + m, 0x706EC8FF, 0, D_L01_001D8994_004849E8 + x, D_L01_001D8998_004849E8 + y,
            D_L01_001D899C_004849E8 * 0.07f, D_L01_001D899C_004849E8 * 0.08615385f);
        gui_container_add_us(0x190024, 0x19007B + m);
    }
    gui_container_add_two_us(0x190014, 0x190023, 0x190024);
    quick_select_ring_copy(&quick_select_rings_us, quick_select_edit_ring0_items_us);
    quick_select_ring_copy(&front_quick_select_items_second, quick_select_edit_ring1_items_us);
    gui_text_create_us(0x190004, (s32)D_L01_001D89E8, 0x8066CCFF, 0.550376f, 0.178252f, 1.0f, 1.0f);
    gui_text_create_us(0x190005, (s32)D_L01_001D89F0_004849E8, 0x8066CCFF, 0.88269f, 0.178252f, 1.0f, 1.0f);
    gui_container_add_two_us(0x190006, 0x190004, 0x190005);
    gui_element_set_font_us(0x190007, 1);
    gui_element_set_font_us(0x190000, 1);
    gui_element_set_font_us(0x19000B, 1);
    gui_element_set_flags(0x19000B, 0x40, 1);
    gui_element_set_font_us(0x190008, 0);
    gui_element_set_flags(0x190004, 0x40, 1);
    gui_element_set_flags(0x190005, 0x40, 1);
    gui_element_set_shadow_offset(0x190007, 0.005f, 0.005f);
    gui_element_set_shadow_offset(0x190008, 0.005f, 0.005f);
    libc_sprintf(quick_select_hint_text_us, D_L01_001D89F8_004849E8, text_get_us(0x17E1));
    p = &usage_records_us;
    if (p->counter < 0xFFFF) {
        p->counter++;
    }
    t = play_time_ticks_us;
    if (p->unk_100 < t) {
        p->unk_100 = t;
    }
    p->unk_104 = p->unk_104 | (1 << level_current_us) | 0x80000000;
}
/* localdecomp:end func_L01_004849E8 */
