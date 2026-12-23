#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_screen_frame_create.h"

typedef struct { int a, b, c; } T;

/* declared by functions of L39_0067BC58.c, which this file was cut from */
extern char *text_get(s32);

/* localdecomp:start func_L39_0067BE08 */
/*
 * mp_screen_frame_create: Builds the frame that every multiplayer screen is drawn in, as GUI
 * elements, under the container p4. p0 is the screen's GUI slot. p1, p2 and p3 are the
 * background panels (two sliding gradient strips and a tinted box, 0x331465B7); the lobby
 * artwork is unpacked into a texture picked at random (`rand_int_mp`, 0x41 to 0x46 from the
 * table at `mp_disc_directory`) and set on the strips. p5 to p8 are the four corner pieces (types 0x33
 * to 0x36, tinted 0x332299DE or 0x802299DE, all scaled by `scale`), p10 the title bar. p9 is
 * the title text: it is shrunk (never beyond `mp_frame_title_width_max` wide) and the corners get a frame
 * blend value from its width. p12/p13 and p14/p15 are two optional footer texts (element id and
 * text number). Every call's result is ANDed; returns 1 when all elements were made and
 * attached.
 */
typedef struct { s32 offset, size; } MpFrameImageEntry;
typedef struct {
    u8 pad[0x4954];
    s32 base;
    MpFrameImageEntry images[1];
} MpFrameImageDirectory;

extern MpFrameImageDirectory mp_disc_directory;
extern s32 mp_menu_image_load_address;
extern f32 mp_frame_title_width_start;
extern f32 mp_frame_title_blend_start;
extern f32 mp_frame_title_width_max;
extern f32 mp_frame_title_blend_max;
__asm__(".extern D_001DB0D4_sda, 4");
extern f32 D_001DB0D4_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0D8_sda, 4");
extern f32 D_001DB0D8_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0DC_sda, 4");
extern f32 D_001DB0DC_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0E0_sda, 4");
extern f32 D_001DB0E0_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0E4_sda, 4");
extern f32 D_001DB0E4_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0E8_sda, 4");
extern f32 D_001DB0E8_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0EC_sda, 4");
extern f32 D_001DB0EC_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0F0_sda, 4");
extern f32 D_001DB0F0_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0F4_sda, 4");
extern f32 D_001DB0F4_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0F8_sda, 4");
extern f32 D_001DB0F8_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DC364_sda, 4");
extern f32 mp_frame_title_blend_start_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DC36C_sda, 4");
extern f32 mp_frame_title_blend_max_sda __attribute__((section(".sdata")));

extern s32 gui_container_create(s32);
extern f32 rand_range_mp(f32, f32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 rand_int_mp(s32, s32);
extern void disc_read(s32, s32, s32);
extern s32 image_unpacker_get(s32);
extern s32 image_unpacker_set_source_mp(s32, s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_five(s32, s32, s32, s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void gui_element_get_rect_mp(s32, f32 *);
extern f32 lerp(f32, f32, f32);
extern s32 gui_model_set_frame(s32, f32);

extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);

s32 mp_screen_frame_create(s32 slot, s32 panel_a, s32 panel_b, s32 panel_tint, s32 container, s32 corner_a, s32 corner_b, s32 corner_c,
                      f32 scale, s32 corner_d, s32 title_id, s32 title_bar, s32 title_text, s32 footer_a_id, s32 footer_a_text,
                      s32 footer_b_id, s32 footer_b_text) {
    f32 title_box[4];
    s32 all_ok;
    f32 scroll;
    f32 title_width;
    f32 blend;
    s32 image_offset;

    all_ok = gui_container_create(container) != 0;
    scroll = rand_range_mp(0.0f, 1.0f);
    scroll = scroll + scroll;
    { s32 ok = gui_sprite_create(panel_a, 0, scroll + 0.0f, 0.5f, 1.999f, 1.0f, 0) != 0; all_ok &= ok; }
    { s32 ok = gui_sprite_create(panel_b, 0, scroll + -2.0f, 0.5f, 1.999f, 1.0f, 0) != 0; all_ok &= ok; }
    { s32 ok = gui_sprite_create(panel_tint, 0x331465B7, D_001DB0E4_sda, D_001DB0E8_sda, D_001DB0EC_sda, D_001DB0F0_sda, 0) != 0; all_ok &= ok; }
    image_offset = mp_disc_directory.images[rand_int_mp(0x41, 0x46)].offset + mp_disc_directory.base;
    disc_read(mp_menu_image_load_address, image_offset, mp_disc_directory.images[rand_int_mp(0x41, 0x46)].size);
    image_unpacker_set_source_mp(image_unpacker_get(0), mp_menu_image_load_address, 0);
    { s32 ok = gui_sprite_set_image_loader_by_id(panel_a, image_unpacker_get(0)) != 0; all_ok &= ok; }
    { s32 ok = gui_sprite_set_image_loader_by_id(panel_b, image_unpacker_get(0)) != 0; all_ok &= ok; }
    { s32 ok = gui_element_set_sprite(panel_a, 1) != 0; all_ok &= ok; }
    { s32 ok = gui_element_set_sprite(panel_b, 1) != 0; all_ok &= ok; }
    { s32 ok = gui_container_add_three(container, panel_a, panel_b, panel_tint) != 0; all_ok &= ok; }
    { s32 ok = gui_model_create(corner_c, 0x35, 0x331465B7, D_001DB0E4_sda, D_001DB0E8_sda, 1.0f, 1.0f, scale) != 0; all_ok &= ok; }
    { s32 ok = gui_model_create(corner_d, 0x36, 0x802299DE, D_001DB0E4_sda, D_001DB0E8_sda, 1.0f, 1.0f, scale) != 0; all_ok &= ok; }
    { s32 ok = gui_model_create(corner_a, 0x33, 0x332299DE, D_001DB0E4_sda, D_001DB0E8_sda, 1.0f, 1.0f, scale) != 0; all_ok &= ok; }
    { s32 ok = gui_model_create(corner_b, 0x34, 0x332299DE, D_001DB0E4_sda, D_001DB0E8_sda, 1.0f, 1.0f, scale) != 0; all_ok &= ok; }
    { s32 ok = gui_outline_create(title_bar, 0x332299DE, D_001DB0E4_sda, D_001DB0E8_sda, D_001DB0EC_sda, D_001DB0F0_sda, D_001DB0F4_sda, D_001DB0F8_sda) != 0; all_ok &= ok; }
    { s32 ok = gui_container_add_five(container, corner_a, corner_b, corner_c, corner_d, title_bar) != 0; all_ok &= ok; }
    { s32 ok = gui_text_create(title_id, title_text, 0x8066CCFF, 0.5f, 0.07f, 1.2f, 1.2f) != 0; all_ok &= ok; }
    { s32 ok = gui_container_add(container, title_id) != 0; all_ok &= ok; }
    { s32 ok = gui_element_set_flags(title_id, 0x40, 1) != 0; all_ok &= ok; }
    gui_element_set_size(title_id, 1.2f, 1.2f);
    gui_element_get_rect_mp(title_id, title_box);
    title_width = title_box[2] - title_box[0];
    if (mp_frame_title_width_max < title_width) {
        f32 fit_scale = mp_frame_title_width_max * 1.2f / title_width;
        gui_element_set_size(title_id, fit_scale, fit_scale);
        title_width = mp_frame_title_width_max;
    }
    blend = lerp(mp_frame_title_blend_start, mp_frame_title_blend_max_sda,
                      (title_width - mp_frame_title_width_start) / (mp_frame_title_width_max - mp_frame_title_width_start));
    if (mp_frame_title_blend_max < blend) {
        blend = mp_frame_title_blend_max;
    } else if (blend < mp_frame_title_blend_start_sda) {
        blend = mp_frame_title_blend_start_sda;
    }
    gui_model_set_frame(corner_a, blend);
    gui_model_set_frame(corner_b, blend);
    gui_model_set_frame(corner_c, blend);
    gui_model_set_frame(corner_d, blend);
    if (footer_a_id != 0) {
        { s32 ok = gui_text_create(footer_a_id, (s32)text_get(footer_a_text), 0x8066CCFF, D_001DB0D4_sda, D_001DB0D8_sda, 1.0f, 1.0f) != 0; all_ok &= ok; }
        { s32 ok = gui_element_set_flags(footer_a_id, 0x40, 1) != 0; all_ok &= ok; }
        { s32 ok = gui_l01_element_set_alignment(footer_a_id, 3, 3) != 0; all_ok &= ok; }
        { s32 ok = gui_container_add(container, footer_a_id) != 0; all_ok &= ok; }
    }
    if (footer_b_id != 0) {
        { s32 ok = gui_text_create(footer_b_id, (s32)text_get(footer_b_text), 0x8066CCFF, D_001DB0DC_sda, D_001DB0E0_sda, 1.0f, 1.0f) != 0; all_ok &= ok; }
        { s32 ok = gui_element_set_flags(footer_b_id, 0x40, 1) != 0; all_ok &= ok; }
        { s32 ok = gui_l01_element_set_alignment(footer_b_id, 3, 3) != 0; all_ok &= ok; }
        { s32 ok = gui_container_add(container, footer_b_id) != 0; all_ok &= ok; }
    }
    {
        s32 ok = gui_slot_assign(slot, container) != 0;
        return all_ok & ok;
    }
}
/* localdecomp:end func_L39_0067BE08 */
