#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_elements_create.h"

/* localdecomp:start func_L39_00688460 */
/*
 * mp_menu_elements_create: Creates the GUI elements of a screen's panel: a shadow, a frame and a fill (the ids are also
 * returned through p5, p3 and p4), two corner pieces (p1 and p2), a spinner, two scroll arrows
 * and 30 + 1 + 2 text and arrow elements, all stored in the table at +0x64 of the object. The
 * five floats are the panel's position, size and depth (f1 and f2 centre, f3 and f4 size, f5
 * depth). Each element is attached to a slot container.
 */
typedef struct {
    u8 pad0[0x64];
    s32 ids[0x29];
} MpMenuPanelElements;
extern s32 mp_menu_slot_next_id(void);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_create_sprite(s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 mp_menu_widget_container_id;
__asm__(".extern D_L39_0024736C, 16");
extern s32 mp_menu_widget_container_id_sda;
void mp_menu_elements_create(void *menu, f32 x, f32 y, f32 width, f32 height, f32 depth, void *corner_a_id, void *corner_b_id, void *frame_id, void *fill_id, void *shadow_id) {
    MpMenuPanelElements *table = (MpMenuPanelElements *)menu;
    s32 i;

    table->ids[0] = *(s32 *)shadow_id = mp_menu_slot_next_id();
    gui_model_create(*(s32 *)shadow_id, 0x3F, 0x80000000, x, y, width + 0.006f, height + 0.006f, depth);
    gui_container_add(mp_menu_widget_container_id, *(s32 *)shadow_id);
    table->ids[1] = *(s32 *)frame_id = mp_menu_slot_next_id();
    gui_model_create(*(s32 *)frame_id, 0x3F, 0x331465B7, x, y, width + 0.001f, height + 0.001f, depth);
    gui_container_add(mp_menu_widget_container_id_sda, *(s32 *)frame_id);
    table->ids[2] = *(s32 *)fill_id = mp_menu_slot_next_id();
    gui_model_create(*(s32 *)fill_id, 0x40, 0x802299DE, x, y, width, height, depth);
    gui_container_add(mp_menu_widget_container_id_sda, *(s32 *)fill_id);
    table->ids[3] = *(s32 *)corner_a_id = mp_menu_slot_next_id();
    gui_model_create(*(s32 *)corner_a_id, 0x3D, 0x332299DE, x, y, width, height, depth);
    gui_container_add(mp_menu_widget_container_id_sda, *(s32 *)corner_a_id);
    table->ids[4] = *(s32 *)corner_b_id = mp_menu_slot_next_id();
    gui_model_create(*(s32 *)corner_b_id, 0x3E, 0x332299DE, x, y, width, height, depth);
    gui_container_add(mp_menu_widget_container_id_sda, *(s32 *)corner_b_id);
    table->ids[5] = mp_menu_slot_next_id();
    gui_create_sprite(table->ids[5]);
    gui_element_set_flags(table->ids[5], 1, 0);
    gui_l01_element_set_alignment(table->ids[5], 3, 3);
    gui_container_add(mp_menu_widget_container_id, table->ids[5]);
    table->ids[6] = mp_menu_slot_next_id();
    gui_model_create(table->ids[6], 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.5f);
    gui_element_set_flags(table->ids[6], 1, 0);
    gui_container_add(mp_menu_widget_container_id, table->ids[6]);
    table->ids[7] = mp_menu_slot_next_id();
    gui_model_create(table->ids[7], 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, -1.0f, 0.5f);
    gui_element_set_flags(table->ids[7], 1, 0);
    gui_container_add(mp_menu_widget_container_id, table->ids[7]);
    for (i = 0; i < 30; i++) {
        table->ids[8 + i] = mp_menu_slot_next_id();
        gui_create_sprite(table->ids[8 + i]);
        gui_element_set_flags(table->ids[8 + i], 1, 0);
        gui_l01_element_set_alignment(table->ids[8 + i], 3, 3);
        gui_container_add(mp_menu_widget_container_id, table->ids[8 + i]);
    }
    for (i = 0; i < 1; i++) {
        table->ids[0x26 + i] = mp_menu_slot_next_id();
        gui_outline_create(table->ids[0x26 + i], 0x332299DE, 0.5f, 0.5f, 0.5f, 0.5f, 0.05f, 0.05f);
        gui_element_set_flags(table->ids[0x26 + i], 1, 0);
        gui_container_add(mp_menu_widget_container_id, table->ids[0x26 + i]);
    }
    for (i = 0; i < 2; i++) {
        table->ids[0x27 + i] = mp_menu_slot_next_id();
        gui_create_sprite(table->ids[0x27 + i]);
        gui_element_set_flags(table->ids[0x27 + i], 1, 0);
        gui_l01_element_set_alignment(table->ids[0x27 + i], 3, 3);
        gui_container_add(mp_menu_widget_container_id, table->ids[0x27 + i]);
    }
}
/* localdecomp:end func_L39_00688460 */

/* localdecomp:start func_L39_006888B8 */
/*
 * mp_menu_frame_elements_create: Builds the elements every lobby screen shares and stores their
 * ids in the shared frame element table `mp_menu_frame_elements` (the GUI element ids of the title bar,
 * background panels, footers and arrows that every lobby screen shares): the two backdrop
 * strips, the title bar panels, the footer panels, corner and arrow pieces, the title and
 * footer texts (texts 0xFFF, 0x218, 0xCD5, 0xFE4), the hint line (id 0x10, text 0xF69), 75 + 40
 * text elements and 8 arrow elements for the row lists. It ends with `mp_menu_frame_reset`(0).
 * Called once, when the first screen is built.
 */
typedef struct {
    s32 off;
    s32 len;
} MpDiscDirectoryEntry;
typedef struct {
    u8 pad0[0x4954];
    s32 base;
    MpDiscDirectoryEntry e[1];
} MpDiscDirectory;
extern MpDiscDirectory mp_disc_directory;
extern s32 mp_menu_frame_elements[];
extern s32 mp_menu_frame_container_id;
__asm__(".extern D_L39_0024737C, 16");
extern s32 mp_menu_image_load_address;
__asm__(".extern D_L39_00247520, 16");
extern u8 mp_menu_hint_line_format[];
extern s32 mp_menu_status_line_text;
__asm__(".extern D_L39_0024D7B0, 32");
extern s32 mp_menu_frame_container_id_sda;
extern f32 D_001DC30C_sda;
__asm__(".extern D_001DC30C_sda, 4");
extern f32 D_001DC314_sda;
__asm__(".extern D_001DC314_sda, 4");
extern f32 D_001DC318_sda;
__asm__(".extern D_001DC318_sda, 4");
extern f32 D_001DC32C_sda;
__asm__(".extern D_001DC32C_sda, 4");
extern f32 D_001DC330_sda;
__asm__(".extern D_001DC330_sda, 4");
extern f32 D_001DC334_sda;
__asm__(".extern D_001DC334_sda, 4");
extern f32 D_001DC338_sda;
__asm__(".extern D_001DC338_sda, 4");
extern f32 D_001DC33C_sda;
__asm__(".extern D_001DC33C_sda, 4");
extern f32 D_001DC340_sda;
__asm__(".extern D_001DC340_sda, 4");
extern s32 mp_menu_row_id_next(void);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern s32 rand_int_mp(s32, s32);
extern s32 disc_read(s32, s32, s32);
extern s32 image_unpacker_get(s32);
extern void image_unpacker_set_source_mp(s32, s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 text_get(s32);
extern void gui_create_text(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern void mp_menu_frame_reset(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);

void mp_menu_frame_elements_create(void) {
    s32 i;
    s32 j;
    s32 sector;

    mp_menu_frame_elements[4] = mp_menu_row_id_next();
    gui_sprite_create(mp_menu_frame_elements[4], 0, 0.5f, 0.5f, 1.999f, 1.0f, 0);
    gui_sprite_set_fade_frames_by_id(mp_menu_frame_elements[4], 1, 8);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[4]);
    mp_menu_frame_elements[5] = mp_menu_row_id_next();
    gui_sprite_create(mp_menu_frame_elements[5], 0, 0.5f, 0.5f, 1.999f, 1.0f, 0);
    gui_sprite_set_fade_frames_by_id(mp_menu_frame_elements[5], 1, 8);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[5]);
    sector = mp_disc_directory.e[rand_int_mp(0x41, 0x46)].off + mp_disc_directory.base;
    disc_read(mp_menu_image_load_address, sector, mp_disc_directory.e[rand_int_mp(0x41, 0x46)].len);
    image_unpacker_set_source_mp(image_unpacker_get(0), mp_menu_image_load_address, 0);
    gui_sprite_set_image_loader_by_id(mp_menu_frame_elements[4], image_unpacker_get(0));
    gui_sprite_set_image_loader_by_id(mp_menu_frame_elements[5], image_unpacker_get(0));
    gui_element_set_sprite(mp_menu_frame_elements[4], 1);
    gui_element_set_sprite(mp_menu_frame_elements[5], 1);

    mp_menu_frame_elements[0xB] = mp_menu_row_id_next();
    gui_sprite_create(mp_menu_frame_elements[0xB], 0x331465B7, 0.5f, 0.5f, D_001DC334_sda, D_001DC338_sda, 0);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0xB]);
    mp_menu_frame_elements[0] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[0], 0x3D, 0x332299DE, D_001DC33C_sda, D_001DC340_sda, 1.0f, 1.0f, 0.62f);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0]);
    mp_menu_frame_elements[1] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[1], 0x3E, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.62f);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[1]);
    mp_menu_frame_elements[2] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[2], 0x3F, 0x331465B7, 0.5f, 0.5f, 1.0f, 1.0f, 0.62f);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[2]);
    mp_menu_frame_elements[3] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[3], 0x40, 0x802299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.62f);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[3]);
    mp_menu_frame_elements[8] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[8], 0x35, 0x331465B7, D_001DC33C_sda, D_001DC340_sda, 1.0f, 1.0f, D_001DC30C_sda);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[8]);
    mp_menu_frame_elements[9] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[9], 0x36, 0x802299DE, D_001DC33C_sda, D_001DC340_sda, 1.0f, 1.0f, D_001DC30C_sda);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[9]);
    mp_menu_frame_elements[6] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[6], 0x33, 0x332299DE, D_001DC33C_sda, D_001DC340_sda, 1.0f, 1.0f, D_001DC30C_sda);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[6]);
    mp_menu_frame_elements[7] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[7], 0x34, 0x332299DE, D_001DC33C_sda, D_001DC340_sda, 1.0f, 1.0f, D_001DC30C_sda);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[7]);
    mp_menu_frame_elements[0xA] = mp_menu_row_id_next();
    gui_outline_create(mp_menu_frame_elements[0xA], 0x332299DE, D_001DC33C_sda, D_001DC340_sda, D_001DC334_sda, D_001DC338_sda, D_001DC314_sda, D_001DC318_sda);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0xA]);
    mp_menu_frame_elements[0x92] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[0x92], 0x66, 0x332299DE, 0.5f, 0.5f, 0.5f, 0.5f, 0.0f);
    gui_element_set_flags(mp_menu_frame_elements[0x92], 1, 0);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0x92]);
    mp_menu_frame_elements[0x93] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[0x93], 0x68, 0x332299DE, 0.5f, 0.5f, 0.5f, 0.5f, 0.0f);
    gui_element_set_flags(mp_menu_frame_elements[0x93], 1, 0);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0x93]);
    for (i = 0; i < 4; i++) {
        mp_menu_frame_elements[0x94 + i] = mp_menu_row_id_next();
        gui_model_create(mp_menu_frame_elements[0x94 + i], 0x69, 0x332299DE, 0.5f, 0.5f, 0.5f, 0.5f, 0.0f);
        gui_element_set_flags(mp_menu_frame_elements[0x94 + i], 1, 0);
        gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0x94 + i]);
    }

    mp_menu_frame_elements[0x15] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[0x15], 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.5f);
    gui_element_set_flags(mp_menu_frame_elements[0x15], 1, 0);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0x15]);
    mp_menu_frame_elements[0x16] = mp_menu_row_id_next();
    gui_model_create(mp_menu_frame_elements[0x16], 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, -1.0f, 0.5f);
    gui_element_set_flags(mp_menu_frame_elements[0x16], 1, 0);
    gui_container_add(mp_menu_frame_container_id_sda, mp_menu_frame_elements[0x16]);
    mp_menu_frame_elements[0xC] = mp_menu_row_id_next();
    gui_text_create(mp_menu_frame_elements[0xC], text_get(0xFFF), 0x8066CCFF, 0.5f, 0.07f, 1.2f, 1.2f);
    gui_element_set_flags(mp_menu_frame_elements[0xC], 0x40, 1);
    gui_container_add(mp_menu_frame_container_id_sda, mp_menu_frame_elements[0xC]);
    mp_menu_frame_elements[0xD] = mp_menu_row_id_next();
    gui_text_create(mp_menu_frame_elements[0xD], text_get(0x218), 0x8066CCFF, D_001DC330_sda, 0.93f, 1.0f, 1.0f);
    gui_element_set_flags(mp_menu_frame_elements[0xD], 0x40, 1);
    gui_l01_element_set_alignment(mp_menu_frame_elements[0xD], 3, 3);
    gui_container_add(mp_menu_frame_container_id_sda, mp_menu_frame_elements[0xD]);
    mp_menu_frame_elements[0xE] = mp_menu_row_id_next();
    gui_text_create(mp_menu_frame_elements[0xE], text_get(0xCD5), 0x8066CCFF, D_001DC32C_sda, 0.93f, 1.0f, 1.0f);
    gui_element_set_flags(mp_menu_frame_elements[0xE], 0x40, 1);
    gui_l01_element_set_alignment(mp_menu_frame_elements[0xE], 3, 3);
    gui_container_add(mp_menu_frame_container_id_sda, mp_menu_frame_elements[0xE]);
    mp_menu_frame_elements[0xF] = mp_menu_row_id_next();
    gui_text_create(mp_menu_frame_elements[0xF], text_get(0xCD5), 0x8066CCFF, 0.5f, 0.93f, 1.0f, 1.0f);
    gui_element_set_flags(mp_menu_frame_elements[0xF], 0x40, 1);
    gui_container_add(mp_menu_frame_container_id_sda, mp_menu_frame_elements[0xF]);
    mp_menu_frame_elements[0x10] = mp_menu_row_id_next();
    gui_create_text(mp_menu_frame_elements[0x10]);
    mp_sprintf((u8 *)&mp_menu_status_line_text, mp_menu_hint_line_format, text_get(0xF69));
    gui_element_set_position(mp_menu_frame_elements[0x10], 0.5f, 0.85f);
    gui_l01_element_set_alignment(mp_menu_frame_elements[0x10], 3, 3);
    gui_element_set_flags(mp_menu_frame_elements[0x10], 0x40, 1);
    gui_element_set_colour(mp_menu_frame_elements[0x10], 0x80CCCCCC);
    gui_text_set_shrink_to_fit(mp_menu_frame_elements[0x10], 1);
    gui_text_set_fit(mp_menu_frame_elements[0x10], 0.8f, 0.0f);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0x10]);
    mp_menu_frame_elements[0x12] = mp_menu_row_id_next();
    gui_sprite_create(mp_menu_frame_elements[0x12], 0x80000000, 0.5f, 0.93f, 0.5f, 0.055f, 0);
    gui_element_set_flags(mp_menu_frame_elements[0x12], 1, 0);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0x12]);
    mp_menu_frame_elements[0x13] = mp_menu_row_id_next();
    gui_outline_create(mp_menu_frame_elements[0x13], 0x332299DE, 0.5f, 0.93f, 0.5f, 0.055f, 0.004f, 0.005f);
    gui_element_set_flags(mp_menu_frame_elements[0x13], 1, 0);
    gui_container_add(mp_menu_frame_container_id_sda, mp_menu_frame_elements[0x13]);
    mp_menu_frame_elements[0x11] = mp_menu_row_id_next();
    gui_text_create(mp_menu_frame_elements[0x11], text_get(0xFE4), 0x8066CCFF, 0.5f, 0.93f, 0.6f, 1.0f);
    gui_element_set_flags(mp_menu_frame_elements[0x11], 0x40, 1);
    gui_element_set_flags(mp_menu_frame_elements[0x11], 1, 0);
    gui_container_add(mp_menu_frame_container_id_sda, mp_menu_frame_elements[0x11]);
    mp_menu_frame_elements[0x14] = mp_menu_row_id_next();
    gui_create_sprite(mp_menu_frame_elements[0x14]);
    gui_element_set_flags(mp_menu_frame_elements[0x14], 1, 0);
    gui_l01_element_set_alignment(mp_menu_frame_elements[0x14], 3, 3);
    gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0x14]);
    for (i = 0; i < 75; i++) {
        mp_menu_frame_elements[0x17 + i] = mp_menu_row_id_next();
        gui_create_sprite(mp_menu_frame_elements[0x17 + i]);
        gui_element_set_flags(mp_menu_frame_elements[0x17 + i], 1, 0);
        gui_l01_element_set_alignment(mp_menu_frame_elements[0x17 + i], 3, 3);
        gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0x17 + i]);
    }
    for (i = 0; i < 8; i++) {
        mp_menu_frame_elements[0x62 + i] = mp_menu_row_id_next();
        gui_outline_create(mp_menu_frame_elements[0x62 + i], 0x332299DE, 0.5f, 0.5f, 0.5f, 0.5f, 0.05f, 0.05f);
        gui_element_set_flags(mp_menu_frame_elements[0x62 + i], 1, 1);
        gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0x62 + i]);
    }
    for (i = 0; i < 40; i++) {
        mp_menu_frame_elements[0x6A + i] = mp_menu_row_id_next();
        gui_create_sprite(mp_menu_frame_elements[0x6A + i]);
        gui_element_set_flags(mp_menu_frame_elements[0x6A + i], 1, 0);
        gui_l01_element_set_alignment(mp_menu_frame_elements[0x6A + i], 3, 3);
        gui_container_add(mp_menu_frame_container_id, mp_menu_frame_elements[0x6A + i]);
    }
    for (j = 0x98; j < 0x9E; j++) {
        mp_menu_frame_elements[j] = 0;
    }
    mp_menu_frame_reset(0);
}
/* localdecomp:end func_L39_006888B8 */
