#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"
/* localdecomp:start func_L01_00488C28 */
__asm__(".extern D_L01_001D8BE8_00488C28, 4");
__asm__(".extern D_L01_001D8BEC, 4");
__asm__(".extern D_L01_001D8BF0_00488C28, 4");
__asm__(".extern D_L01_001DC128, 16");
__asm__(".extern D_L01_001DC12C, 16");
extern struct DiscToc disc_toc_us;
extern s32 text_get_us(s32);
extern s32 D_L01_001D8BE8_00488C28 __attribute__((section(".sdata")));
extern s32 D_L01_001D8BEC __attribute__((section(".sdata")));
extern s32 D_L01_001D8BF0_00488C28 __attribute__((section(".sdata")));
extern s32 D_L01_001D8BF4 __attribute__((section(".sdata")));
extern s32 D_L01_001D8BF8_00488C28 __attribute__((section(".sdata")));
extern s32 D_L01_001D8BFC __attribute__((section(".sdata")));
extern s32 D_L01_001D8C00 __attribute__((section(".sdata")));
extern s32 D_L01_001D8C04 __attribute__((section(".sdata")));
extern s32 items_screen_bolts_text_us __attribute__((section(".sdata")));
extern s32 items_screen_name_text_us __attribute__((section(".sdata")));
extern u8 D_L01_001D8C30_00488C28[];
extern f32 gui_screen_width_l01_us;
extern f32 gui_screen_height_l01_us;
extern s32 buffer_pool_take_us(s32);
extern s32 image_loader_get_us(s32);
extern void image_loader_configure_us(s32, s32, s32, s32, s32);
extern void pause_menu_text_buffers_clear(void);
extern s32 save_screen_text_buffer_us(s32);
extern void gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_text_create_us(s32, s32, s32, f32, f32, f32, f32);
extern void gui_element_set_font_us(s32, s32);
extern void gui_container_add_two_us(s32, s32, s32);
extern void gui_l01_container_create(s32);
extern void gui_outline_create_us(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create_us(s32, s32, f32, f32, f32, f32, s32);
extern void gui_element_set_flags_level(s32, s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_container_add_six_us(s32, s32, s32, s32, s32, s32, s32);
extern void gui_container_add_three(s32, s32, s32, s32);
extern void gui_slot_assign_us(s32, s32);
extern void gui_container_add_seven_us(s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_container_add_four_us(s32, s32, s32, s32, s32);
extern void gui_text_box_create_us(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern void gui_text_set_shrink_to_fit(s32, s32);
extern void gui_text_set_fit_us(s32, f32, f32);
extern s32 gui_container_add_us(s32, s32);
extern void items_screen_fill(void);
extern void gui_sprite_set_image_loader_by_id_us(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);

/* Builds the pause menu page with the collection counters and the ten item slots (two rows of
   five), then fills it. */
void items_screen_start_us(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 step;
    s32 p;
    s32 t;
    s32 *pp;
    f32 zero;
    f32 yoff;
    f32 fk;
    s32 b0;
    s32 b1;

    D_L01_001D8BE8_00488C28 = buffer_pool_take_us(0);
    D_L01_001D8BEC = D_L01_001D8BE8_00488C28 + 0x9600;
    t = image_loader_get_us(0);
    image_loader_configure_us(t, D_L01_001D8BE8_00488C28, D_L01_001D8BEC, disc_toc_us.base_sector, (s32)&disc_toc_us + ASIA_OR(0x6800, 0x67F0));
    pause_menu_text_buffers_clear();
    step = 16;
    pp = &D_L01_001D8BF0_00488C28;
    for (i = 0; i < 8; i++) {
        p = save_screen_text_buffer_us(0) + i * step;
        *pp = p;
        *(u8 *)p = 0x30;
        pp++;
    }
    t = text_get_us(0x105);
    gui_frame_build_us(0xf, 0xd000b, 0xd0002, 0xd0003, 0xd0004, 0xd0000, 0xd0001, 0xd0005, 0xd0008, t, 0xd0006, ASIA_OR(0, 0x124), 0xd0007, 0xcd5, 8.16499996f);
    t = text_get_us(0x1b80);
    gui_text_create_us(0xd0009, t, 0x8066ccff, 0.0350000001f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xd0009, 1);
    t = text_get_us(0x1b81);
    gui_text_create_us(0xd000a, t, 0x8066ccff, 0.970000029f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xd000a, 1);
    gui_container_add_two_us(0xd000b, 0xd0009, 0xd000a);
    gui_l01_container_create(0);
    gui_outline_create_us(9, 0x332299de, 0.707952976f, 0.566191971f, 0.409435987f, 0.129615992f, 0.00350000011f, 0.00600000005f);
    gui_sprite_create_us(8, 0x332299de, 0.582019985f, 0.566191971f, 0.00400000019f, 0.109616004f, 0);
    t = text_get_us(0x16a);
    gui_text_create_us(1, t, 0x8066ccff, 0.592019975f, 0.530357957f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(1, 1, 3);
    gui_element_set_font_us(1, 1);
    gui_element_set_flags(1, 0x40, 1);
    gui_element_set_shadow_offset(1, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    gui_text_create_us(2, D_L01_001D8BF0_00488C28, 0x8066ccff, 0.89962399f, 0.530357957f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(2, 2, 3);
    gui_element_set_font_us(2, 1);
    gui_element_set_flags(2, 0x40, 1);
    gui_element_set_shadow_offset(2, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    t = text_get_us(0x16c);
    gui_text_create_us(3, t, 0x8066ccff, 0.592019975f, 0.566191971f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(3, 1, 3);
    gui_element_set_font_us(3, 1);
    gui_element_set_flags(3, 0x40, 1);
    gui_element_set_shadow_offset(3, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    gui_text_create_us(4, D_L01_001D8BF4, 0x8066ccff, 0.89962399f, 0.566191971f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(4, 2, 3);
    gui_element_set_font_us(4, 1);
    gui_element_set_flags(4, 0x40, 1);
    gui_element_set_shadow_offset(4, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    t = text_get_us(0x16b);
    gui_text_create_us(5, t, 0x8066ccff, 0.592019975f, 0.602025986f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(5, 1, 3);
    gui_element_set_font_us(5, 1);
    gui_element_set_flags(5, 0x40, 1);
    gui_element_set_shadow_offset(5, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    gui_text_create_us(6, D_L01_001D8BF8_00488C28, 0x8066ccff, 0.89962399f, 0.602025986f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(6, 2, 3);
    gui_element_set_font_us(6, 1);
    gui_element_set_flags(6, 0x40, 1);
    gui_element_set_shadow_offset(6, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    gui_sprite_create_us(7, 0x706ec8ff, 0.540000021f, 0.566191971f, 0.0525000021f, 0.0646153837f, 0);
    gui_element_set_sprite(7, 0xeac7);
    gui_container_add_six_us(0, 1, 2, 3, 4, 5, 6);
    gui_container_add_three(0, 8, 9, 7);
    gui_slot_assign_us(0x10, 0);
    gui_l01_container_create(0xa);
    gui_outline_create_us(0x13, 0x332299de, 0.707952976f, 0.702393949f, 0.409435987f, 0.127212003f, 0.00350000011f, 0.00600000005f);
    gui_sprite_create_us(0x12, 0x332299de, 0.582019985f, 0.702393949f, 0.00400000019f, 0.107212f, 0);
    t = text_get_us(0x16a);
    gui_text_create_us(0xb, t, 0x8066ccff, 0.592019975f, 0.666559935f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0xb, 1, 3);
    gui_element_set_font_us(0xb, 1);
    gui_element_set_flags(0xb, 0x40, 1);
    gui_element_set_shadow_offset(0xb, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    gui_text_create_us(0xc, D_L01_001D8BFC, 0x8066ccff, 0.89962399f, 0.666559935f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0xc, 2, 3);
    gui_element_set_font_us(0xc, 1);
    gui_element_set_flags(0xc, 0x40, 1);
    gui_element_set_shadow_offset(0xc, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    t = text_get_us(0x16c);
    gui_text_create_us(0xd, t, 0x8066ccff, 0.592019975f, 0.702393949f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0xd, 1, 3);
    gui_element_set_font_us(0xd, 1);
    gui_element_set_flags(0xd, 0x40, 1);
    gui_element_set_shadow_offset(0xd, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    gui_text_create_us(0xe, D_L01_001D8C00, 0x8066ccff, 0.89962399f, 0.702393949f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0xe, 2, 3);
    gui_element_set_font_us(0xe, 1);
    gui_element_set_flags(0xe, 0x40, 1);
    gui_element_set_shadow_offset(0xe, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    t = text_get_us(0x16b);
    gui_text_create_us(0xf, t, 0x8066ccff, 0.592019975f, 0.738227963f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0xf, 1, 3);
    gui_element_set_font_us(0xf, 1);
    gui_element_set_flags(0xf, 0x40, 1);
    gui_element_set_shadow_offset(0xf, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    gui_text_create_us(0x10, D_L01_001D8C04, 0x8066ccff, 0.89962399f, 0.738227963f, 0.800000012f, 0.800000012f);
    gui_element_set_flags_level(0x10, 2, 3);
    gui_element_set_font_us(0x10, 1);
    gui_element_set_flags(0x10, 0x40, 1);
    gui_element_set_shadow_offset(0x10, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    gui_sprite_create_us(0x11, 0x706ec8ff, 0.540000021f, 0.702393949f, 0.0525000021f, 0.0646153837f, 0);
    gui_element_set_sprite(0x11, 0xeac5);
    gui_container_add_seven_us(0xa, 0xb, 0xc, 0xd, 0xe, 0xf, 0x10, 0x11);
    gui_container_add_two_us(0xa, 0x12, 0x13);
    gui_slot_assign_us(0x11, 0xa);
    gui_l01_container_create(0x14);
    gui_outline_create_us(0x18, 0x332299de, 0.707952976f, 0.816807985f, 0.409435987f, 0.0880400017f, 0.00350000011f, 0.00600000005f);
    gui_sprite_create_us(0x17, 0x332299de, 0.582019985f, 0.816807985f, 0.00400000019f, 0.0660399944f, 0);
    gui_sprite_create_us(0x15, 0x706ec8ff, 0.545859039f, 0.816807985f, 0.0525000021f, 0.0646153837f, 0);
    gui_element_set_sprite(0x15, 0xed26);
    gui_text_create_us(0x16, items_screen_bolts_text_us, 0x8066ccff, 0.89962399f, 0.816807985f, 1.0f, 1.0f);
    gui_element_set_flags_level(0x16, 2, 3);
    gui_element_set_font_us(0x16, 1);
    gui_element_set_flags(0x16, 0x40, 1);
    gui_element_set_shadow_offset(0x16, (1.0f / gui_screen_width_l01_us), (1.0f / gui_screen_height_l01_us));
    gui_container_add_four_us(0x14, 0x15, 0x16, 0x18, 0x17);
    gui_slot_assign_us(0x12, 0x14);
    gui_sprite_create_us(0x1c, 0x80808080, 0.709905982f, 0.319703996f, 0.405811995f, 0.347808003f, 0);
    gui_text_box_create_us(0x1d, (s32)D_L01_001D8C30_00488C28, 0x8066ccff, 0.294999987f, 0.414437741f, 0.375999987f, 0.379932523f, 1.0f);
    gui_textbox_set_options(0x1d, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0x1d, 0x78, 0, 0.000500000024f);
    gui_element_set_flags(0x1d, 0x40, 1);
    gui_element_set_font_us(0x1d, 1);
    gui_text_create_us(0x19, items_screen_name_text_us, 0x8066ccff, 0.292070478f, 0.179251f, 1.0f, 1.0f);
    gui_element_set_font_us(0x19, 1);
    gui_text_set_shrink_to_fit(0x19, 1);
    gui_text_set_fit_us(0x19, 0.379999995f, 0.0f);
    gui_sprite_create_us(0x1a, 0x332299de, 0.292070478f, 0.210916996f, 0.395858973f, 0.00499999989f, 0);
    gui_sprite_create_us(0x1b, 0x332299de, 0.292070478f, 0.63280803f, 0.395858973f, 0.00499999989f, 0);
    gui_container_add_four_us(0x14, 0x19, 0x1d, 0x1a, 0x1b);
    gui_outline_create_us(0x1e, 0x332299de, 0.292070478f, 0.39400202f, 0.410858989f, 0.510807991f, 0.00350000011f, 0.00600000005f);
    gui_outline_create_us(0x22, 0x332299de, 0.707952976f, 0.316098005f, 0.408905983f, 0.357403994f, 0.00350000011f, 0.00600000005f);
    gui_container_add_three(0x14, 0x1e, 0x22, 0x1c);
    gui_l01_container_create(0x23);
    gui_l01_container_create(0x2f);
    gui_sprite_create_us(0x24, 0x332299de, 0.292070478f, 0.760807991f, 0.410858989f, 0.00722000003f, 0);
    gui_container_add_us(0x23, 0x24);

    for (j = 0; j < 2; j++) {
        yoff = 0.0f;
        if (j > 0) {
            zero = yoff;
            yoff = 0.00240399991f;
        } else {
            zero = yoff;
            yoff = -0.00240399991f;
        }
        b1 = j * 5 + 0x25;
        b0 = j * 5 + 0x30;
        for (k = 0; k < 5; k++) {
            fk = (f32)k;
            gui_outline_create_us(k + b1, 0x332299de, (fk * 0.0829647481f + 0.126140997f) + zero, (f32)j * 0.112999998f + 0.702808022f, 0.0780000016f, 0.0900000036f, 0.00350000011f, 0.00600000005f);
            gui_container_add_us(0x23, k + b1);
            gui_sprite_create_us(k + b0, 0x706ec8ff, (fk * 0.0829765052f + 0.126140997f) + zero, ((f32)j * 0.109999999f + 0.704807997f) + yoff, 0.0549999997f, 0.0649999976f, 0);
            gui_container_add_us(0x2f, k + b0);
        }
    }
    gui_slot_assign_us(0x13, 0x2f);
    gui_slot_assign_us(0x14, 0x23);
    gui_element_set_flags(0x19, 0x40, 1);
    items_screen_fill();
    t = image_loader_get_us(0);
    gui_sprite_set_image_loader_by_id_us(0x1c, t);
    gui_element_set_visible(0x1c, 0);
    gui_sprite_set_fade_frames_by_id_us(0x1c, 1, 10);
    gui_element_set_sprite(0x1c, 0);
}
/* localdecomp:end func_L01_00488C28 */
