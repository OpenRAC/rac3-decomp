#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_radar_start.h"

/* localdecomp:start func_L39_005E0510 */
extern u8 mp_radar_open[8];
__asm__(".extern D_L39_00243970, 8");
extern f32 mp_radar_blip_height_scale;
__asm__(".extern D_L39_00243950, 4");
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
extern u8 mp_radar_red_score_text[] __attribute__((section(".sdata")));
extern u8 mp_radar_blue_score_text[] __attribute__((section(".sdata")));
extern s32 gui_context_index(void);
extern void func_L01_004D2110();
extern void gui_container_create(s32);
extern void gui_create_model(s32);
extern void gui_create_sprite(s32);
extern void gui_create_text(s32);
extern s32 hud_gui_movie_block_get(void);
extern s32 mp_gui_element_call_s32x2(s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_colour(s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_l01_element_set_alignment(s32, s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern void gui_element_set_font(s32, s32);
extern void gui_element_set_text(s32, void *);
extern void gui_container_add(s32, s32);
extern void gui_slot_assign(s32, s32);
extern void gui_screen_set_state(s32, s32);

/* Start callback of the multiplayer radar: creates its frame models, eight blips, the two team
   bars and their labels and the other elements around them, and places them for the number of
   players. */
void mp_radar_start(s32 screen) {
    s32 i;
    do { s32 idx = gui_context_index(); s32 v = 1; mp_radar_open[idx] = v; func_L01_004D2110(1, v); } while (0);
    gui_container_create(0x30000);
    gui_container_create(0x3000c);
    gui_create_model(0x30001);
    gui_create_model(0x30002);
    gui_create_model(0x30003);
    gui_create_model(0x3000d);
    gui_create_model(0x3000e);
    gui_create_sprite(0x30004);
    gui_create_sprite(0x30005);
    gui_create_sprite(0x30006);
    gui_create_sprite(0x30007);
    gui_create_sprite(0x30008);
    gui_create_sprite(0x30009);
    gui_create_sprite(0x3000a);
    gui_create_sprite(0x3000b);
    gui_create_sprite(0x3000f);
    gui_create_sprite(0x30010);
    gui_create_sprite(0x30011);
    gui_create_sprite(0x30012);
    gui_create_sprite(0x30013);
    gui_create_text(0x30014);
    gui_create_text(0x30015);
    gui_create_text(0x30016);
    gui_create_text(0x30017);
    mp_gui_element_call_s32x2(0x30001, hud_gui_movie_block_get(), 0x2f);
    mp_gui_element_call_s32x2(0x30002, hud_gui_movie_block_get(), 0x30);
    mp_gui_element_call_s32x2(0x30003, hud_gui_movie_block_get(), 0x31);
    mp_gui_element_call_s32x2(0x3000d, hud_gui_movie_block_get(), 0x24);
    mp_gui_element_call_s32x2(0x3000e, hud_gui_movie_block_get(), 0x23);
    if (*local_player_count_ptr >= 3) {
        gui_element_set_position(0x30001, 0.865f, 0.93f);
        gui_element_set_position(0x30002, 0.865f, 0.93f);
        gui_element_set_position(0x30003, 0.865f, 0.93f);
    } else {
        gui_element_set_position(0x30001, 0.865f, 0.83f);
        gui_element_set_position(0x30002, 0.865f, 0.83f);
        gui_element_set_position(0x30003, 0.865f, 0.83f);
    }
    gui_element_set_colour(0x30001, 0x332299de);
    gui_element_set_colour(0x30002, 0x331465b7);
    gui_element_set_colour(0x30003, 0x331465b7);
    gui_element_set_size(0x30001, 1.75f, 1.75f);
    gui_element_set_size(0x30002, 1.75f, 1.75f);
    gui_element_set_size(0x30003, 1.75f, 1.75f);
    for (i = 0x30004; i <= 0x3000B; i++) {
        gui_element_set_size(i, 0.03f, mp_radar_blip_height_scale * 0.03f);
        gui_element_set_flags(i, 1, 0);
        gui_l01_element_set_alignment(i, 3, 3);
        gui_element_set_sprite(i, 0xED35);
    }
    gui_element_set_position(0x3000f, 0.925f, 0.095f);
    gui_element_set_position(0x3000d, 0.5f, 0.5f);
    gui_element_set_position(0x3000e, 0.5f, 0.5f);
    gui_element_set_position(0x30011, 0.375f, -0.405f);
    gui_element_set_position(0x30010, 0.375f, -0.43f);
    gui_element_set_position(0x30012, 0.83f, 0.08f);
    gui_element_set_position(0x30013, 0.74f, 0.08f);
    gui_element_set_position(0x30014, 0.825f, 0.062f);
    gui_element_set_position(0x30015, 0.74f, 0.062f);
    gui_element_set_position(0x30016, 0.77f, 0.12f);
    gui_element_set_position(0x30017, 0.78f, 0.06f);
    gui_element_set_flags(0x3000d, 1, 1);
    gui_element_set_flags(0x3000e, 1, 1);
    gui_element_set_flags(0x3000f, 1, 1);
    gui_element_set_flags(0x30011, 1, 1);
    gui_element_set_flags(0x30010, 1, 1);
    gui_element_set_flags(0x30014, 1, 1);
    gui_element_set_flags(0x30015, 1, 1);
    gui_element_set_size(0x3000d, 1.0f, 1.0f);
    gui_element_set_size(0x3000e, 1.0f, 1.0f);
    gui_element_set_size(0x3000f, 0.06f, 0.06f);
    gui_element_set_size(0x30012, 0.073f, 0.055f);
    gui_element_set_size(0x30013, 0.073f, 0.055f);
    gui_element_set_size(0x30014, 0.7f, 0.75f);
    gui_element_set_size(0x30015, 0.7f, 0.75f);
    gui_element_set_size(0x30016, 0.55f, 0.7f);
    gui_element_set_size(0x30017, 0.6f, 0.7f);
    gui_element_set_colour(0x3000d, 0x331465b7);
    gui_element_set_colour(0x3000e, 0x332299de);
    gui_element_set_colour(0x3000f, 0x706ec8ff);
    gui_element_set_colour(0x30011, 0x600000ff);
    gui_element_set_colour(0x30010, 0x60ff0000);
    gui_element_set_colour(0x30012, 0x600000ff);
    gui_element_set_colour(0x30013, 0x60ff0000);
    gui_element_set_colour(0x30014, 0x8066ccff);
    gui_element_set_colour(0x30015, 0x8066ccff);
    gui_element_set_colour(0x30016, 0x8066ccff);
    gui_element_set_colour(0x30017, 0x8066ccff);
    gui_element_set_shadow_offset(0x30014, 0.003f, 0.003f);
    gui_element_set_font(0x30014, 2);
    gui_element_set_text(0x30014, mp_radar_red_score_text);
    gui_l01_element_set_alignment(0x30014, 3, 3);
    gui_element_set_shadow_offset(0x30014, 0.003f, 0.003f);
    gui_element_set_font(0x30014, 2);
    gui_element_set_text(0x30015, mp_radar_blue_score_text);
    gui_l01_element_set_alignment(0x30014, 3, 3);
    gui_l01_element_set_alignment(0x30011, 2, 3);
    gui_l01_element_set_alignment(0x30010, 2, 3);
    gui_container_add(0x30000, 0x30002);
    gui_container_add(0x30000, 0x30001);
    gui_container_add(0x30000, 0x30003);
    gui_container_add(0x30000, 0x30016);
    gui_container_add(0x30000, 0x30017);
    gui_container_add(0x30000, 0x3000c);
    gui_container_add(0x3000C, 0x3000d);
    gui_container_add(0x3000C, 0x3000e);
    gui_container_add(0x3000C, 0x3000f);
    gui_container_add(0x3000C, 0x30011);
    gui_container_add(0x3000C, 0x30010);
    gui_container_add(0x3000C, 0x30012);
    gui_container_add(0x3000C, 0x30013);
    gui_container_add(0x3000C, 0x30014);
    gui_container_add(0x3000C, 0x30015);
    for (i = 0x30004; i <= 0x3000B; i++) {
        gui_container_add(0x30000, i);
    }
    gui_slot_assign(0x15, 0x30000);
    gui_screen_set_state(screen, 1);
    func_L01_004D2110(0);
}
/* localdecomp:end func_L39_005E0510 */
