#include "common.h"
#include "version.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E7598 */
extern s32 gui_text_set_flag_by_id(s32, s32, s32);
extern f32 D_001D8538_sda, D_001D853C_sda, D_001D8540_sda, D_001D8544_sda, D_001D8548_sda, D_001D854C_sda;
__asm__(".extern D_001D8538_sda, 4");
__asm__(".extern D_001D853C_sda, 4");
__asm__(".extern D_001D8540_sda, 4");
__asm__(".extern D_001D8544_sda, 4");
__asm__(".extern D_001D8548_sda, 4");
__asm__(".extern D_001D854C_sda, 4");
extern f32 D_001D84F8_sda[2];
__asm__(".extern D_001D84F8_sda, 8");
__asm__(".extern D_L39_00243C0C, 16");
extern f32 gui_frame_mp_panel_y[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00243C10, 16");
extern f32 gui_frame_mp_panel_width[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00243C14, 16");
extern f32 gui_frame_mp_panel_height[] __attribute__((section(".sdata")));
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241130, 16");
extern f32 mp_radar_aspect_by_player_count[4] __attribute__((section(".sdata")));
extern void font_select(s32);
extern s32 text_get(s32);
extern void gui_title_fit(s32, void *, void *);
extern s32 gui_container_create(s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_slot_assign(s32, s32);
/* Multiplayer copy of the GUI frame builder: creates four models, a panel, a title, a border, up
   to two footer texts and four small decoration panels under root_id, and puts the root in a GUI
   slot. The title string overrides the default angle and the title scale. Returns 1 if every
   step succeeded. */
s32 gui_frame_build_mp(s32 slot, f32 default_angle, s32 root_id, s32 model33_id, s32 model34_id, s32 model35_id, s32 model36_id, s32 panel_id, s32 title_id, s32 border_id, s32 title,
                      s32 left_id, s32 left_text_id, s32 right_id, s32 right_text_id) {
    f32 title_scale;
    f32 angle;
    f32 aspect_scale;
    s32 ok, i;
    long base; s32 id;
    angle = default_angle;
    font_select(0);
    title_scale = 1.0f;
    gui_title_fit(title, &title_scale, &angle);
    ok = gui_container_create(root_id) != 0;
    aspect_scale = mp_radar_aspect_by_player_count[0] / mp_radar_aspect_by_player_count[*mp_local_player_count - 1];
    { s32 t = gui_model_create(model35_id, 0x35, 0x331465B7, D_001D8538_sda, D_001D853C_sda, 1.0f, aspect_scale, angle) != 0; ok = ok & t; }
    { s32 t = gui_model_create(model36_id, 0x36, 0x802299DE, D_001D8538_sda, D_001D853C_sda, 1.0f, aspect_scale, angle) != 0; ok = ok & t; }
    { s32 t = gui_model_create(model33_id, 0x33, 0x332299DE, D_001D8538_sda, D_001D853C_sda, 1.0f, aspect_scale, angle) != 0; ok = ok & t; }
    { s32 t = gui_model_create(model34_id, 0x34, 0x332299DE, D_001D8538_sda, D_001D853C_sda, 1.0f, aspect_scale, angle) != 0; ok = ok & t; }
    { s32 t = gui_sprite_create(panel_id, 0x331465B7, 0, D_001D8538_sda, D_001D853C_sda, D_001D8540_sda, D_001D8544_sda) != 0; ok = ok & t; }
    { s32 t = gui_outline_create(border_id, 0x332299DE, D_001D8538_sda, D_001D853C_sda, D_001D8540_sda, D_001D8544_sda, D_001D8548_sda, D_001D854C_sda) != 0; ok = ok & t; }
    { s32 t = gui_container_add_six(root_id, model33_id, model34_id, model35_id, model36_id, panel_id, border_id) != 0; ok = ok & t; }
    { s32 t = gui_text_create(title_id, title, 0x8066CCFF, 0.5f, 0.0745f, title_scale, title_scale) != 0; ok = ok & t; }
    { s32 t = gui_container_add(root_id, title_id) != 0; ok = ok & t; }
    { s32 t = gui_element_set_flags(title_id, 0x2040, 1) != 0; ok = ok & t; }
#ifdef VERSION_ASIA
    { s32 t = gui_text_set_flag_by_id(title_id, 2, 0) != 0; ok = ok & t; }
#endif
    if (left_id != 0) {
        { s32 t = gui_text_create(left_id, left_text_id ? text_get(left_text_id) : 0, 0x8066CCFF, 0.1675f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = gui_element_set_flags(left_id, 0x2040, 1) != 0; ok = ok & t; }
        { s32 t = gui_container_add(root_id, left_id) != 0; ok = ok & t; }
    }
    if (right_id != 0) {
        { s32 t = gui_text_create(right_id, right_text_id ? text_get(right_text_id) : 0, 0x8066CCFF, 0.8325f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = gui_element_set_flags(right_id, 0x2040, 1) != 0; ok = ok & t; }
        { s32 t = gui_container_add(root_id, right_id) != 0; ok = ok & t; }
    }
    base = 0x590000;
    for (i = 0; i < 4; i++) {
        id = i + base;
        { s32 t = gui_sprite_create(id, 0x332299DE, 0, D_001D84F8_sda[i * 4], gui_frame_mp_panel_y[i * 4], gui_frame_mp_panel_width[i * 4], gui_frame_mp_panel_height[i * 4]) != 0; ok = ok & t; }
        { s32 t = gui_element_set_sprite(id, 0xED5A) != 0; ok = ok & t; }
        { s32 t = gui_container_add(root_id, id) != 0; ok = ok & t; }
    }
    {
        s32 t = gui_slot_assign(slot, root_id) != 0;
        return ok & t;
    }
}
/* localdecomp:end func_L39_005E7598 */
