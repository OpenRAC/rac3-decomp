#include "common.h"
#include "version.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_pause_menu_start.h"
#include "structs/globals_ui.h"

/* declared by functions of L39_005E31D8.c, which this file was cut from */
extern s32 gui_context_index(void);
extern s32 *mp_local_player_count;

/* localdecomp:start func_L39_005E3C18 */
extern s32 *local_player_count_ptr;
extern void gui_element_set_size(s32, f32, f32);
extern s32 mp_loading_strings[] __attribute__((section(".sdata")));
extern f32 D_001D832C_sda;
extern f32 mp_splash_text_alpha;
__asm__(".extern D_001D832C_sda, 4");
__asm__(".extern D_001D8330_sda, 4");
__asm__(".extern D_001D8318_sda, 4");
extern struct MpPauseMenuItems mp_pause_menu_items[];
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_create(s32);
extern s32 gui_container_add_five(s32, s32, s32, s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 text_get(s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern void mp_pause_menu_place_highlight(void);
extern void mp_pause_menu_show_main(void);
/* Creates the multiplayer pause menu: its panel, highlight bar and six text items (three choices
   and a confirmation prompt with two answers), with a 10 frame input delay. */
void mp_pause_menu_start(void) {
    s32 i;
    s32 j;
    f32 row_y;
    mp_loading_strings[gui_context_index()] = 10;
    gui_model_create(0xD0000, 0x3D, 0x332299DE, 0.5f, 0.5f, ASIA_OR(1.2f, 1.0f), 1.0f, 0.7f);
    gui_model_create(0xD0001, 0x3E, 0x332299DE, 0.5f, 0.5f, ASIA_OR(1.2f, 1.0f), 1.0f, 0.7f);
    gui_model_create(0xD0002, 0x3F, 0x331465B7, 0.5f, 0.5f, ASIA_OR(1.2f, 1.0f), 1.0f, 0.7f);
    gui_model_create(0xD0003, 0x40, 0x802299DE, 0.5f, 0.5f, ASIA_OR(1.2f, 1.0f), 1.0f, 0.7f);
    gui_sprite_create(0xD0028, 0x402299DE, 0, 0.5f, 0.5f, ASIA_OR(0.3999996f, 0.333333f), 0.025f);
    gui_container_create(0xD000B);
    gui_container_add_five(0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0028);
    gui_slot_assign(0x10, 0xD000B);
    gui_container_create(0xD0025);
    for (i = 0; i < 6; i++) {
        gui_text_create(mp_pause_menu_items[i].element_id, text_get(mp_pause_menu_items[i].text), 0x8066CCFF, 0.0f, 0.0f, 1.0f, 1.0f);
#ifdef VERSION_ASIA
        if (*local_player_count_ptr >= 2) {
            gui_element_set_size(mp_pause_menu_items[i].element_id, 0.75f, 0.75f);
        }
#else
        gui_element_set_flags(mp_pause_menu_items[i].element_id, 0x2040, 1);
#endif
        gui_container_add(0xD0025, mp_pause_menu_items[i].element_id);
    }
    gui_slot_assign(0x11, 0xD0025);
    row_y = D_001D832C_sda;
    for (j = 0; j < 3; j++) {
        gui_element_set_position(mp_pause_menu_items[j].element_id, 0.5f, row_y);
        row_y += mp_splash_text_alpha;
    }
    gui_element_set_position(mp_pause_menu_items[3].element_id, 0.5f, D_001D832C_sda);
    gui_element_set_position(mp_pause_menu_items[4].element_id, 0.35f, D_001D832C_sda + mp_splash_text_alpha * 2);
    gui_element_set_position(mp_pause_menu_items[5].element_id, 0.65f, D_001D832C_sda + mp_splash_text_alpha * 2);
    mp_pause_menu_place_highlight();
    mp_pause_menu_show_main();
}
/* localdecomp:end func_L39_005E3C18 */

/* localdecomp:start func_L39_005E3F08 */
__asm__(".extern D_001D8334_sda, 4");
__asm__(".extern D_001D8338_sda, 4");
__asm__(".extern D_001D833C_sda, 4");
__asm__(".extern D_001D8340_sda, 4");
__asm__(".extern D_001D8344_sda, 4");
__asm__(".extern D_001D8348_sda, 4");
__asm__(".extern D_001D834C_sda, 4");
__asm__(".extern D_001D8350_sda, 4");
__asm__(".extern D_001D8354_sda, 4");
__asm__(".extern D_001D8358_sda, 4");
__asm__(".extern D_001D8308_sda, 4");
__asm__(".extern D_L39_00241120, 16");
extern f32 mp_splash_pulse_direction;
extern f32 mp_splash_caption_y;
extern f32 D_001D833C_sda;
extern f32 mp_match_mode_format;
extern f32 D_001D8344_sda;
extern f32 mp_match_score_format;
extern f32 D_001D834C_sda;
extern f32 mp_match_no_capture_limit_format;
extern f32 D_001D8354_sda;
extern f32 mp_match_option_22_format;
extern s32 D_001D8308_sda;
extern void gui_element_set_size(s32, f32, f32);

/* Places the pause menu highlight bar on the current player's selected item, with sizes chosen
   by the number of players. */
void mp_pause_menu_place_highlight(void) {
    f32 top_y = 0.43f;
    f32 height = 0.05f;
    f32 width = 0.45f;
    f32 spacing = 0.077f;
    f32 x = 0.502f;
    s32 player_count = *mp_local_player_count;
    if (player_count >= 2) {
        if (player_count >= 3) {
            top_y = mp_splash_pulse_direction;
            height = mp_splash_caption_y;
            width = D_001D833C_sda;
            spacing = mp_match_mode_format;
            x = D_001D8344_sda;
        } else {
            top_y = mp_match_score_format;
            height = D_001D834C_sda;
            width = mp_match_no_capture_limit_format;
            spacing = D_001D8354_sda;
            x = mp_match_option_22_format;
        }
    }
    gui_element_set_size(0xD0028, width, height);
    gui_element_set_position(0xD0028, x, top_y + (&D_001D8308_sda)[gui_context_index()] * spacing);
}
/* localdecomp:end func_L39_005E3F08 */
