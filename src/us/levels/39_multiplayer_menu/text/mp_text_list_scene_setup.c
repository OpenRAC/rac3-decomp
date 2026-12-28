#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"


/* declared by functions of L39_0067A788.c, which this file was cut from */


/* localdecomp:start func_L39_0067A458 */
__asm__(".extern D_001DB154_sda, 4");
__asm__(".extern D_001DB158_sda, 4");
__asm__(".extern D_001DB134_sda, 4");
extern void mp_image_buffers_init(void);
extern void gfx_set_fill_color_us(s32, s32, s32);
extern char *text_get_us(s32);
extern s32 mp_screen_frame_create(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, f32);
extern s32 gui_l01_container_create(s32);
extern void mp_net_status_tables_set(unsigned int);
extern s32 gui_container_add_us(s32, s32);
extern s32 gui_create_text_us(s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text(s32 id, s32 v);
extern s32 func_003E3DF0_0067A458(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_slot_assign_us(s32, s32);
extern s32 gui_sprite_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_outline_create_us(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_create_sprite_us(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_model_create_us(s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 mp_menu_language_index_us[];
extern u8 mp_text_list_rows_us[];
extern u8 mp_net_message_box_text_us[];
extern u8 mp_menu_transition_pending_us;
extern f32 D_001DB154_sda __attribute__((section(".sdata")));
extern f32 D_001DB158_sda __attribute__((section(".sdata")));
extern s32 D_001DB134_sda __attribute__((section(".sdata")));

/* Sets up the network screen: frame, title, list of texts and status line. */
void mp_text_list_scene_setup_us(void) {
    s32 i;
    u8 *p;

    mp_image_buffers_init();
    gfx_set_fill_color_us(0, 0, 0);
    mp_screen_frame_create(0, 0x450001, 0x450002, 0x450003, 0x450000, 0x450004, 0x450005, 0x450006,
                      0x450007, 0x450008, 0x450009, text_get_us(0x1000), 0x45000A, MP_FOOTER_TEXT,
                      0x45000B, 0x177, 9.0f);
    gui_l01_container_create(0x45000D);
    BY_VERSION(mp_net_status_tables_set(mp_menu_language_index_us[0]), mp_net_status_tables_set(mp_menu_language_index_us[0]), mp_net_status_tables_set(0));
    gui_container_add_us(0x450000, 0x45000D);
    p = mp_text_list_rows_us;
    for (i = 0x45000E; i <= 0x45001C; i++) {
        gui_create_text_us(i);
        gui_container_add_us(0x45000D, i);
        gui_l01_element_set_alignment(i, 1, 3);
        gui_element_set_flags(i, 1, 0);
        *p = 0;
        gui_element_set_text(i, (s32)p);
        p += 0x100;
    }
    gui_l01_container_create(0x45001D);
    func_003E3DF0_0067A458(0x45001E, 0, 0x80FFFFFF, 0.5f, 0.5f, 0.7f, 0.4f, 1.0f);
    gui_container_add_us(0x45001D, 0x45001E);
    gui_slot_assign_us(1, 0x45001D);
    gui_element_set_text(0x45001E, (s32)mp_net_message_box_text_us);
    gui_sprite_create_us(0x45000C, 0x80808080, 0, 0.5f, 0.5f, D_001DB154_sda, D_001DB158_sda);
    gui_element_set_sprite(0x45000C, 0xED5C);
    gui_container_add_us(0x450000, 0x45000C);
    gui_l01_container_create(0x450026);
    gui_container_add_us(0x450000, 0x450026);
    gui_element_set_flags(0x450026, 1, 0);
    gui_outline_create_us(0x45001F, 0x332299DE, 0.5f, 0.5f, 0.82f, 0.5f, 0.004f, 0.005f);
    gui_element_set_flags(0x45001F, 1, 1);
    gui_container_add_us(0x450026, 0x45001F);
    for (i = 0; i < 3; i++) {
        gui_create_sprite_us(i + 0x450020);
        gui_element_set_flags(i + 0x450020, 1, 1);
        gui_l01_element_set_alignment(i + 0x450020, 3, 3);
        gui_element_set_position(i + 0x450020, 0.5f, 0.5f);
        gui_element_set_size(i + 0x450020, 0.8f, 0.004f);
        gui_element_set_colour(i + 0x450020, 0x332299DE);
        gui_container_add_us(0x450026, i + 0x450020);
    }
    gui_model_create_us(0x450024, 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.5f);
    gui_element_set_flags(0x450024, 1, 1);
    gui_container_add_us(0x450026, 0x450024);
    gui_model_create_us(0x450025, 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, -1.0f, 0.5f);
    gui_element_set_flags(0x450025, 1, 1);
    gui_container_add_us(0x450026, 0x450025);
    gui_create_sprite_us(0x450023);
    gui_element_set_flags(0x450023, 1, 1);
    gui_l01_element_set_alignment(0x450023, 3, 3);
    gui_container_add_us(0x450026, 0x450023);
    mp_menu_transition_pending_us = 0;
    D_001DB134_sda = 1;
}
/* localdecomp:end func_L39_0067A458 */
