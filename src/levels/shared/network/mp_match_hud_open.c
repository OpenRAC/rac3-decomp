#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_match_hud_open.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_005D7FF8 */
extern u8 mp_match_hud_open_flag;
__asm__(".extern D_001D7F1C_sda, 1");
extern f32 D_001D7F20_sda;
__asm__(".extern D_001D7F20_sda, 4");
extern s32 D_001D7F24_sda;
__asm__(".extern D_001D7F24_sda, 4");
extern f32 mp_match_hud_upper_initial_text[];
extern f32 mp_match_hud_lower_initial_text[];
extern struct MpMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");

extern void func_L01_004D2110_005D7FF8(s32);
extern s32 gui_container_create(s32);
extern s32 gui_create_model(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_create_text(s32);
extern s32 hud_gui_movie_block_get(void);
extern s32 mp_gui_element_call_s32x2(s32, s32, s32);
extern s32 gui_model_set_frame(s32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_text(s32, void *);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_screen_set_state(s32, s32);
extern void mp_hud_node_markers_draw(void);

/* Opens the match HUD screen: creates its elements, sets their positions, sizes, colors and
   texts, draws the node markers and links everything under the screen's groups. */
void mp_match_hud_open(s32 screen) {
    s32 i;
    f32 y;
long first_marker_id = 0x7000B;

    mp_match_hud_open_flag = 1;
    func_L01_004D2110_005D7FF8(1);
    gui_container_create(0x70000);
    gui_container_create(0x70001);
    gui_container_create(0x70012);
    gui_container_create(0x7001A);
    gui_create_model(0x70002);
    gui_create_model(0x70003);
    gui_create_sprite(0x70007);
    gui_create_sprite(0x70006);
    gui_create_sprite(0x70005);
    gui_create_sprite(0x70004);
    gui_create_sprite(0x70008);
    gui_create_sprite(0x70009);
    gui_create_sprite(0x7000A);
    gui_create_sprite(0x7000B);
    gui_create_sprite(0x7000C);
    gui_create_sprite(0x7000D);
    gui_create_sprite(0x7000E);
    gui_create_sprite(0x7000F);
    gui_create_sprite(0x70010);
    gui_create_sprite(0x70011);
    gui_create_sprite(0x7001B);
    gui_create_sprite(0x7001C);
    gui_create_sprite(0x7001D);
    gui_create_sprite(0x7001E);
    gui_create_sprite(0x7001F);
    gui_create_sprite(0x70020);
    gui_create_sprite(0x70021);
    gui_create_sprite(0x70022);
    gui_create_model(0x70013);
    gui_create_model(0x70014);
    gui_create_sprite(0x70016);
    gui_create_sprite(0x70017);
    gui_create_sprite(0x70015);
    gui_create_text(0x70018);
    gui_create_text(0x70019);

    mp_gui_element_call_s32x2(0x70003, hud_gui_movie_block_get(), 0x60);
    mp_gui_element_call_s32x2(0x70002, hud_gui_movie_block_get(), 0x61);
    mp_gui_element_call_s32x2(0x70013, hud_gui_movie_block_get(), 0x90);
    mp_gui_element_call_s32x2(0x70014, hud_gui_movie_block_get(), 0x91);

    gui_model_set_frame(0x70002, D_001D7F20_sda);
    gui_model_set_frame(0x70003, D_001D7F20_sda);
    gui_model_set_frame(0x70013, 0.4f);
    gui_model_set_frame(0x70014, 0.4f);
    gui_element_set_position(0x70002, 0.92f, 0.25f);
    gui_element_set_position(0x70003, 0.92f, 0.25f);
    gui_element_set_position(0x70008, 0.934f, 0.315f);
    gui_element_set_position(0x70005, 0.95f, 0.256f);
    gui_element_set_position(0x70004, 0.923000038f, 0.256f);
    gui_element_set_position(0x7000A, 0.935f, 0.36f);
    gui_element_set_position(0x70009, 0.935f, 0.36f);
    gui_element_set_position(0x70007, 0.95f, 0.256f);
    gui_element_set_position(0x70006, 0.92f, 0.256f);
    gui_element_set_size(0x70002, 1.0f, 1.0f);
    gui_element_set_size(0x70003, 1.0f, 1.0f);
    gui_element_set_size(0x70008, 0.044f, 0.044f);
    gui_element_set_size(0x70005, 0.016f, 0.184f);
    gui_element_set_size(0x70004, 0.016f, 0.184f);
    gui_element_set_size(0x70007, 0.022f, 0.184f);
    gui_element_set_size(0x70006, 0.022f, 0.184f);
    gui_element_set_size(0x7000A, 0.048f, 0.086f);
    gui_element_set_size(0x70009, 0.048f, 0.086f);
    gui_element_set_colour(0x70002, 0x331465B7);
    gui_element_set_colour(0x70003, 0x332299DE);
    gui_element_set_colour(0x70008, 0x706EC8FF);
    gui_element_set_colour(0x70007, 0x63141527);
    gui_element_set_colour(0x70006, 0x63141527);
    gui_element_set_colour(0x70005, 0x400000FF);
    gui_element_set_colour(0x70004, 0x40FF0000);
    gui_element_set_colour(0x7000A, 0x40FF0000);
    gui_element_set_colour(0x70009, 0x63141527);

    y = -0.159f;
    for (i = 0; i < 7; i++) {
        s32 id = i + first_marker_id;
        gui_element_set_flags(id, 1, 1);
        gui_element_set_position(id, 0.887f, y + 0.25f);
        y += 0.041f;
        gui_element_set_size(id, 0.02f, 0.03f);
        gui_element_set_colour(id, D_001D7F24_sda);
    }
    gui_l01_element_set_alignment(0x70007, 3, 2);
    gui_l01_element_set_alignment(0x70006, 3, 2);
    gui_l01_element_set_alignment(0x70005, 3, 2);
    gui_l01_element_set_alignment(0x70004, 3, 2);
    gui_l01_element_set_alignment(0x7000A, 3, 2);
    gui_l01_element_set_alignment(0x70009, 3, 2);
    gui_l01_element_set_alignment(0x70016, 3, 2);
    gui_l01_element_set_alignment(0x70017, 3, 2);
    gui_element_set_sprite(0x70008, 0xED33);
    gui_element_set_position(0x70013, 0.93f, 0.2f);
    gui_element_set_position(0x70014, 0.93f, 0.2f);
    gui_element_set_position(0x70015, 0.933f, 0.265f);
    gui_element_set_position(0x70016, 0.93f, 0.13f);
    gui_element_set_position(0x70017, 0.932f, 0.210000008f);
    gui_element_set_size(0x70013, 1.0f, 1.0f);
    gui_element_set_size(0x70014, 1.0f, 1.0f);
    gui_element_set_size(0x70015, 0.044f, 0.044f);
    gui_element_set_size(0x70016, 0.05f, 0.075f);
    gui_element_set_size(0x70017, 0.05f, 0.075f);
    gui_element_set_colour(0x70013, 0x332299DE);
    gui_element_set_colour(0x70014, 0x331465B7);
    gui_element_set_colour(0x70015, 0x706EC8FF);
    gui_element_set_colour(0x70016, 0x400000FF);
    gui_element_set_colour(0x70017, 0x40FF0000);
    mp_hud_node_markers_draw();

    gui_element_set_position(0x70018, 0.905000031f, 0.078f);
    gui_element_set_shadow_offset(0x70018, 0.003f, 0.003f);
    gui_element_set_font(0x70018, 2);
    gui_element_set_size(0x70018, 0.95f, 1.0f);
    gui_element_set_colour(0x70018, 0x8066CCFF);
    gui_element_set_text(0x70018, mp_match_hud_upper_initial_text);
    gui_l01_element_set_alignment(0x70018, 1, 1);
    gui_element_set_flags(0x70018, 0x40, 1);
    gui_element_set_position(0x70019, 0.905000031f, 0.165f);
    gui_element_set_shadow_offset(0x70019, 0.003f, 0.003f);
    gui_element_set_font(0x70019, 2);
    gui_element_set_size(0x70019, 0.95f, 1.0f);
    gui_element_set_colour(0x70019, 0x8066CCFF);
    gui_element_set_text(0x70019, mp_match_hud_lower_initial_text);
    gui_l01_element_set_alignment(0x70019, 1, 1);
    gui_element_set_flags(0x70019, 0x40, 1);
    gui_element_set_sprite(0x70015, 0xED5B);

    gui_container_add(0x70000, 0x70001);
    gui_container_add(0x70001, 0x70002);
    gui_container_add(0x70001, 0x70003);
    gui_container_add(0x70001, 0x70009);
    gui_container_add(0x70001, 0x7000A);
    gui_container_add(0x70001, 0x70008);
    gui_container_add(0x70001, 0x70007);
    gui_container_add(0x70001, 0x70006);
    gui_container_add(0x70001, 0x70005);
    gui_container_add(0x70001, 0x70004);
    gui_container_add(0x70001, 0x7000B);
    gui_container_add(0x70001, 0x7000C);
    gui_container_add(0x70001, 0x7000D);
    gui_container_add(0x70001, 0x7000E);
    gui_container_add(0x70001, 0x7000F);
    gui_container_add(0x70001, 0x70010);
    gui_container_add(0x70001, 0x70011);
    gui_container_add(0x70000, 0x70012);
    gui_container_add(0x70012, 0x70014);
    gui_container_add(0x70012, 0x70016);
    gui_container_add(0x70012, 0x70017);
    gui_container_add(0x70012, 0x70015);
    gui_container_add(0x70012, 0x70013);
    gui_container_add(0x70012, 0x70018);
    gui_container_add(0x70012, 0x70019);
    gui_container_add(0x70000, 0x7001A);
    gui_container_add(0x7001A, 0x70022);
    gui_container_add(0x7001A, 0x7001B);
    gui_container_add(0x7001A, 0x7001C);
    gui_container_add(0x7001A, 0x7001D);
    gui_container_add(0x7001A, 0x7001E);
    gui_container_add(0x7001A, 0x7001F);
    gui_container_add(0x7001A, 0x70020);
    gui_container_add(0x7001A, 0x70021);
    gui_slot_assign(0x19, 0x70000);

    if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->options.variant != 0) {
        gui_element_set_flags(0x7000A, 1, 1);
    } else {
        gui_element_set_flags(0x7000A, 1, 0);
    }
    gui_screen_set_state(screen, 1);
    func_L01_004D2110_005D7FF8(0);
}
/* localdecomp:end func_L39_005D7FF8 */
