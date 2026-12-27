#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/items_screen_start.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L01_0048C4A0 */
__asm__(".extern D_L01_001D8BB8, 4");
__asm__(".extern D_L01_001D8BBC, 4");
__asm__(".extern D_L01_001D8BC0, 4");
__asm__(".extern D_L01_001DC0E8, 16");
__asm__(".extern D_L01_001DC0EC, 16");
extern struct DiscToc disc_toc;
extern s32 text_get(s32);
extern s32 collection_screen_image_buffer __attribute__((section(".sdata")));
extern s32 D_L01_001D8BBC __attribute__((section(".sdata")));
extern s32 items_screen_counter_texts __attribute__((section(".sdata")));
extern s32 D_L01_001D8BC4 __attribute__((section(".sdata")));
extern s32 D_L01_001D8BC8 __attribute__((section(".sdata")));
extern s32 D_L01_001D8BCC __attribute__((section(".sdata")));
extern s32 D_L01_001D8BD0 __attribute__((section(".sdata")));
extern s32 D_L01_001D8BD4 __attribute__((section(".sdata")));
extern s32 items_screen_bolts_text __attribute__((section(".sdata")));
extern s32 items_screen_name_text __attribute__((section(".sdata")));
extern u8 D_L01_001D8C00[];
extern f32 gui_screen_width_l01;
extern f32 gui_screen_height_l01;
extern s32 buffer_pool_take(s32);
extern s32 image_loader_get(s32);
extern void image_loader_configure(s32, s32, s32, s32, s32);
extern void pause_menu_text_buffers_clear(void);
extern s32 save_screen_text_buffer(s32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern void gui_element_set_font(s32, s32);
extern void gui_container_add_two(s32, s32, s32);
extern void gui_l01_container_create(s32);
extern void gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern void gui_element_set_flags_level(s32, s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern void gui_container_add_three(s32, s32, s32, s32);
extern void gui_slot_assign(s32, s32);
extern void gui_container_add_seven(s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_container_add_four(s32, s32, s32, s32, s32);
extern void gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern void gui_text_set_shrink_to_fit(s32, s32);
extern void gui_text_set_fit(s32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern void items_screen_fill(void);
extern void gui_sprite_set_image_loader_by_id(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_sprite_set_fade_frames_by_id(s32, s32, s32);

/* Builds the pause menu page with the collection counters and the ten item slots (two rows of
   five), then fills it. */
void items_screen_start(void) {
    s32 i;
    s32 row;
    s32 column;
    s32 buffer_size;
    s32 buffer;
    s32 temp;
    s32 *buffers;
    f32 x_offset;
    f32 y_offset;
    f32 column_x;
    s32 icon_base;
    s32 box_base;

    collection_screen_image_buffer = buffer_pool_take(0);
    D_L01_001D8BBC = collection_screen_image_buffer + 0x9600;
    temp = image_loader_get(0);
    image_loader_configure(temp, collection_screen_image_buffer, D_L01_001D8BBC, disc_toc.base_sector, (s32)&disc_toc + 0x67F0);
    pause_menu_text_buffers_clear();
    buffer_size = 16;
    buffers = &items_screen_counter_texts;
    for (i = 0; i < 8; i++) {
        buffer = save_screen_text_buffer(0) + i * buffer_size;
        *buffers = buffer;
        *(u8 *)buffer = 0x30;
        buffers++;
    }
    temp = text_get(0x105);
    gui_frame_build(0xf, 0xd000b, 0xd0002, 0xd0003, 0xd0004, 0xd0000, 0xd0001, 0xd0005, 0xd0008, temp, 0xd0006, 0x124, 0xd0007, 0xcd5, 8.16499996f);
    temp = text_get(0x1b80);
    gui_text_create(0xd0009, temp, 0x8066ccff, 0.0350000001f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xd0009, 1);
    temp = text_get(0x1b81);
    gui_text_create(0xd000a, temp, 0x8066ccff, 0.970000029f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xd000a, 1);
    gui_container_add_two(0xd000b, 0xd0009, 0xd000a);
    gui_l01_container_create(0);
    gui_outline_create(9, 0x332299de, 0.707952976f, 0.566191971f, 0.409435987f, 0.129615992f, 0.00350000011f, 0.00600000005f);
    gui_sprite_create(8, 0x332299de, 0.582019985f, 0.566191971f, 0.00400000019f, 0.109616004f, 0);
    temp = text_get(0x16a);
    gui_text_create(1, temp, 0x8066ccff, 0.592019975f, 0.530357957f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(1, 1, 3);
    gui_element_set_font(1, 1);
    gui_element_set_flags(1, 0x40, 1);
    gui_element_set_shadow_offset(1, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    gui_text_create(2, items_screen_counter_texts, 0x8066ccff, 0.89962399f, 0.530357957f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(2, 2, 3);
    gui_element_set_font(2, 1);
    gui_element_set_flags(2, 0x40, 1);
    gui_element_set_shadow_offset(2, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    temp = text_get(0x16c);
    gui_text_create(3, temp, 0x8066ccff, 0.592019975f, 0.566191971f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(3, 1, 3);
    gui_element_set_font(3, 1);
    gui_element_set_flags(3, 0x40, 1);
    gui_element_set_shadow_offset(3, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    gui_text_create(4, D_L01_001D8BC4, 0x8066ccff, 0.89962399f, 0.566191971f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(4, 2, 3);
    gui_element_set_font(4, 1);
    gui_element_set_flags(4, 0x40, 1);
    gui_element_set_shadow_offset(4, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    temp = text_get(0x16b);
    gui_text_create(5, temp, 0x8066ccff, 0.592019975f, 0.602025986f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(5, 1, 3);
    gui_element_set_font(5, 1);
    gui_element_set_flags(5, 0x40, 1);
    gui_element_set_shadow_offset(5, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    gui_text_create(6, D_L01_001D8BC8, 0x8066ccff, 0.89962399f, 0.602025986f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(6, 2, 3);
    gui_element_set_font(6, 1);
    gui_element_set_flags(6, 0x40, 1);
    gui_element_set_shadow_offset(6, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    gui_sprite_create(7, 0x706ec8ff, 0.540000021f, 0.566191971f, 0.0525000021f, 0.0646153837f, 0);
    gui_element_set_sprite(7, 0xeac7);
    gui_container_add_six(0, 1, 2, 3, 4, 5, 6);
    gui_container_add_three(0, 8, 9, 7);
    gui_slot_assign(0x10, 0);
    gui_l01_container_create(0xa);
    gui_outline_create(0x13, 0x332299de, 0.707952976f, 0.702393949f, 0.409435987f, 0.127212003f, 0.00350000011f, 0.00600000005f);
    gui_sprite_create(0x12, 0x332299de, 0.582019985f, 0.702393949f, 0.00400000019f, 0.107212f, 0);
    temp = text_get(0x16a);
    gui_text_create(0xb, temp, 0x8066ccff, 0.592019975f, 0.666559935f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0xb, 1, 3);
    gui_element_set_font(0xb, 1);
    gui_element_set_flags(0xb, 0x40, 1);
    gui_element_set_shadow_offset(0xb, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    gui_text_create(0xc, D_L01_001D8BCC, 0x8066ccff, 0.89962399f, 0.666559935f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0xc, 2, 3);
    gui_element_set_font(0xc, 1);
    gui_element_set_flags(0xc, 0x40, 1);
    gui_element_set_shadow_offset(0xc, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    temp = text_get(0x16c);
    gui_text_create(0xd, temp, 0x8066ccff, 0.592019975f, 0.702393949f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0xd, 1, 3);
    gui_element_set_font(0xd, 1);
    gui_element_set_flags(0xd, 0x40, 1);
    gui_element_set_shadow_offset(0xd, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    gui_text_create(0xe, D_L01_001D8BD0, 0x8066ccff, 0.89962399f, 0.702393949f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0xe, 2, 3);
    gui_element_set_font(0xe, 1);
    gui_element_set_flags(0xe, 0x40, 1);
    gui_element_set_shadow_offset(0xe, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    temp = text_get(0x16b);
    gui_text_create(0xf, temp, 0x8066ccff, 0.592019975f, 0.738227963f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0xf, 1, 3);
    gui_element_set_font(0xf, 1);
    gui_element_set_flags(0xf, 0x40, 1);
    gui_element_set_shadow_offset(0xf, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    gui_text_create(0x10, D_L01_001D8BD4, 0x8066ccff, 0.89962399f, 0.738227963f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0x10, 2, 3);
    gui_element_set_font(0x10, 1);
    gui_element_set_flags(0x10, 0x40, 1);
    gui_element_set_shadow_offset(0x10, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    gui_sprite_create(0x11, 0x706ec8ff, 0.540000021f, 0.702393949f, 0.0525000021f, 0.0646153837f, 0);
    gui_element_set_sprite(0x11, 0xeac5);
    gui_container_add_seven(0xa, 0xb, 0xc, 0xd, 0xe, 0xf, 0x10, 0x11);
    gui_container_add_two(0xa, 0x12, 0x13);
    gui_slot_assign(0x11, 0xa);
    gui_l01_container_create(0x14);
    gui_outline_create(0x18, 0x332299de, 0.707952976f, 0.816807985f, 0.409435987f, 0.0880400017f, 0.00350000011f, 0.00600000005f);
    gui_sprite_create(0x17, 0x332299de, 0.582019985f, 0.816807985f, 0.00400000019f, 0.0660399944f, 0);
    gui_sprite_create(0x15, 0x706ec8ff, 0.545859039f, 0.816807985f, 0.0525000021f, 0.0646153837f, 0);
    gui_element_set_sprite(0x15, 0xed26);
    gui_text_create(0x16, items_screen_bolts_text, 0x8066ccff, 0.89962399f, 0.816807985f, 1.0f, 1.0f);
    gui_element_set_flags_level(0x16, 2, 3);
    gui_element_set_font(0x16, 1);
    gui_element_set_flags(0x16, 0x40, 1);
    gui_element_set_shadow_offset(0x16, (1.0f / gui_screen_width_l01), (1.0f / gui_screen_height_l01));
    gui_container_add_four(0x14, 0x15, 0x16, 0x18, 0x17);
    gui_slot_assign(0x12, 0x14);
    gui_sprite_create(0x1c, 0x80808080, 0.709905982f, 0.319703996f, 0.405811995f, 0.347808003f, 0);
    gui_text_box_create(0x1d, (s32)D_L01_001D8C00, 0x8066ccff, 0.294999987f, 0.414437741f, 0.375999987f, 0.379932523f, 1.0f);
    gui_textbox_set_options(0x1d, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0x1d, 0x64, 0, 0.000500000024f);
    gui_element_set_flags(0x1d, 0x40, 1);
    gui_element_set_font(0x1d, 1);
    gui_text_create(0x19, items_screen_name_text, 0x8066ccff, 0.292070478f, 0.179251f, 1.0f, 1.0f);
    gui_element_set_font(0x19, 1);
    gui_text_set_shrink_to_fit(0x19, 1);
    gui_text_set_fit(0x19, 0.379999995f, 0.0f);
    gui_sprite_create(0x1a, 0x332299de, 0.292070478f, 0.210916996f, 0.395858973f, 0.00499999989f, 0);
    gui_sprite_create(0x1b, 0x332299de, 0.292070478f, 0.63280803f, 0.395858973f, 0.00499999989f, 0);
    gui_container_add_four(0x14, 0x19, 0x1d, 0x1a, 0x1b);
    gui_outline_create(0x1e, 0x332299de, 0.292070478f, 0.39400202f, 0.410858989f, 0.510807991f, 0.00350000011f, 0.00600000005f);
    gui_outline_create(0x22, 0x332299de, 0.707952976f, 0.316098005f, 0.408905983f, 0.357403994f, 0.00350000011f, 0.00600000005f);
    gui_container_add_three(0x14, 0x1e, 0x22, 0x1c);
    gui_l01_container_create(0x23);
    gui_l01_container_create(0x2f);
    gui_sprite_create(0x24, 0x332299de, 0.292070478f, 0.760807991f, 0.410858989f, 0.00722000003f, 0);
    gui_container_add(0x23, 0x24);

    for (row = 0; row < 2; row++) {
        y_offset = 0.0f;
        if (row > 0) {
            x_offset = y_offset;
            y_offset = 0.00240399991f;
        } else {
            x_offset = y_offset;
            y_offset = -0.00240399991f;
        }
        box_base = row * 5 + 0x25;
        icon_base = row * 5 + 0x30;
        for (column = 0; column < 5; column++) {
            column_x = (f32)column;
            gui_outline_create(column + box_base, 0x332299de, (column_x * 0.0829647481f + 0.126140997f) + x_offset, (f32)row * 0.112999998f + 0.702808022f, 0.0780000016f, 0.0900000036f, 0.00350000011f, 0.00600000005f);
            gui_container_add(0x23, column + box_base);
            gui_sprite_create(column + icon_base, 0x706ec8ff, (column_x * 0.0829765052f + 0.126140997f) + x_offset, ((f32)row * 0.109999999f + 0.704807997f) + y_offset, 0.0549999997f, 0.0649999976f, 0);
            gui_container_add(0x2f, column + icon_base);
        }
    }
    gui_slot_assign(0x13, 0x2f);
    gui_slot_assign(0x14, 0x23);
    gui_element_set_flags(0x19, 0x40, 1);
    items_screen_fill();
    temp = image_loader_get(0);
    gui_sprite_set_image_loader_by_id(0x1c, temp);
    gui_element_set_visible(0x1c, 0);
    gui_sprite_set_fade_frames_by_id(0x1c, 1, 8);
    gui_element_set_sprite(0x1c, 0);
}
/* localdecomp:end func_L01_0048C4A0 */
