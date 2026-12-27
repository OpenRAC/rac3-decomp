#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/text/mp_text_list_scene_setup.h"


/* declared by functions of L39_0067A788.c, which this file was cut from */

/* localdecomp:start func_L39_0067CF68 */
__asm__(".extern D_001DB174_sda, 4");
__asm__(".extern D_001DB178_sda, 4");
__asm__(".extern D_001DB154_sda, 4");
extern void mp_image_buffers_init(void);
extern void gfx_set_fill_color(s32, s32, s32);
extern char *text_get(s32);
extern s32 mp_screen_frame_create(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, f32);
extern s32 pause_three_row_panel_post_draw(s32);
extern void mp_net_status_tables_set(unsigned int);
extern s32 gui_container_add(s32, s32);
extern s32 gui_create_text(s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text(s32 id, s32 v);
extern s32 gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_create_sprite(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 mp_menu_language_index[];
extern u8 mp_text_list_rows[];
extern u8 mp_net_message_box_text[];
extern u8 mp_menu_transition_pending;
extern f32 D_001DB174_sda __attribute__((section(".sdata")));
extern f32 D_001DB178_sda __attribute__((section(".sdata")));
extern s32 mp_net_setup_state __attribute__((section(".sdata")));

/*
 * Sets up the network screen: frame, title, list of texts and status line. Finishes by clearing
 * `mp_menu_transition_pending` and setting `mp_net_setup_state`.
 */
void mp_text_list_scene_setup(void) {
    s32 element_id;
    u8 *row_text;

    mp_image_buffers_init();
    gfx_set_fill_color(0, 0, 0);
    mp_screen_frame_create(0, 0x450001, 0x450002, 0x450003, 0x450000, 0x450004, 0x450005, 0x450006,
                      0x450007, 0x450008, 0x450009, text_get(0x1000), 0x45000A, 0x124,
                      0x45000B, 0x177, 9.0f);
    pause_three_row_panel_post_draw(0x45000D);
    mp_net_status_tables_set(mp_menu_language_index[0]);
    gui_container_add(0x450000, 0x45000D);
    row_text = mp_text_list_rows;
    for (element_id = 0x45000E; element_id <= 0x45001C; element_id++) {
        gui_create_text(element_id);
        gui_container_add(0x45000D, element_id);
        gui_l01_element_set_alignment(element_id, 1, 3);
        gui_element_set_flags(element_id, 1, 0);
        *row_text = 0;
        gui_element_set_text(element_id, (s32)row_text);
        row_text += 0x100;
    }
    pause_three_row_panel_post_draw(0x45001D);
    gui_text_box_create(0x45001E, 0, 0x80FFFFFF, 0.5f, 0.5f, 0.7f, 0.4f, 1.0f);
    gui_container_add(0x45001D, 0x45001E);
    gui_slot_assign(1, 0x45001D);
    gui_element_set_text(0x45001E, (s32)mp_net_message_box_text);
    gui_sprite_create(0x45000C, 0x80808080, 0, 0.5f, 0.5f, D_001DB174_sda, D_001DB178_sda);
    gui_element_set_sprite(0x45000C, 0xED5C);
    gui_container_add(0x450000, 0x45000C);
    pause_three_row_panel_post_draw(0x450026);
    gui_container_add(0x450000, 0x450026);
    gui_element_set_flags(0x450026, 1, 0);
    gui_outline_create(0x45001F, 0x332299DE, 0.5f, 0.5f, 0.82f, 0.5f, 0.004f, 0.005f);
    gui_element_set_flags(0x45001F, 1, 1);
    gui_container_add(0x450026, 0x45001F);
    for (element_id = 0; element_id < 3; element_id++) {
        gui_create_sprite(element_id + 0x450020);
        gui_element_set_flags(element_id + 0x450020, 1, 1);
        gui_l01_element_set_alignment(element_id + 0x450020, 3, 3);
        gui_element_set_position(element_id + 0x450020, 0.5f, 0.5f);
        gui_element_set_size(element_id + 0x450020, 0.8f, 0.004f);
        gui_element_set_colour(element_id + 0x450020, 0x332299DE);
        gui_container_add(0x450026, element_id + 0x450020);
    }
    gui_model_create(0x450024, 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.5f);
    gui_element_set_flags(0x450024, 1, 1);
    gui_container_add(0x450026, 0x450024);
    gui_model_create(0x450025, 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, -1.0f, 0.5f);
    gui_element_set_flags(0x450025, 1, 1);
    gui_container_add(0x450026, 0x450025);
    gui_create_sprite(0x450023);
    gui_element_set_flags(0x450023, 1, 1);
    gui_l01_element_set_alignment(0x450023, 3, 3);
    gui_container_add(0x450026, 0x450023);
    mp_menu_transition_pending = 0;
    mp_net_setup_state = 1;
}
/* localdecomp:end func_L39_0067CF68 */
