#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/moby.h"

/* NTSC-U version of `gadget_page_build`. Constants changed from PAL to NTSC-U: 8 -> 10. */
extern struct Moby *image_loader_get_us(s32);

/* localdecomp:start func_L01_004832F8 */
extern s32 D_L01_001D8708, D_L01_001D870C, D_L01_001D8710, D_L01_001D8714;
typedef struct {
    /* 0x0000 */ u8 pad0[0x4954 + DISC_TOC_SHIFT];
    /* 0x4954 */ s32 unk_4954;
} GadgetPageDiscToc;
extern GadgetPageDiscToc D_00160C40_004832F8;
extern f32 gadget_page_grid_x_us, gadget_page_grid_y_us, gadget_page_cell_spacing_x_us, gadget_page_cell_spacing_y_us;
extern f32 D_L01_001D8770, D_L01_001D8774, D_L01_001D8778, D_L01_001D877C;
extern f32 D_L01_001D8780, D_L01_001D8784, D_L01_001D8788, D_L01_001D878C;
extern f32 D_L01_001D8790_004832F8, gadget_page_cell_height_us, gadget_page_outline_width_us, gadget_page_outline_height_us;
__asm__(".extern D_L01_001D8708, 4");
__asm__(".extern D_L01_001D870C, 4");
__asm__(".extern D_L01_001D8710, 4");
__asm__(".extern D_L01_001D8714, 4");
__asm__(".extern D_L01_001D86F8, 4");
__asm__(".extern D_L01_001D86FC, 4");
__asm__(".extern D_L01_001D8700, 4");
__asm__(".extern D_L01_001D8704, 4");
__asm__(".extern D_L01_001D8770, 4");
__asm__(".extern D_L01_001D8774, 4");
__asm__(".extern D_L01_001D8778, 4");
__asm__(".extern D_L01_001D877C, 4");
__asm__(".extern D_L01_001D8780, 4");
__asm__(".extern D_L01_001D8784, 4");
__asm__(".extern D_L01_001D8788, 4");
__asm__(".extern D_L01_001D878C, 4");
__asm__(".extern D_L01_001D8790_004832F8, 4");
__asm__(".extern D_L01_001D8794, 4");
__asm__(".extern D_L01_001D8798, 4");
__asm__(".extern D_L01_001D879C, 4");
extern u8 gadget_page_name_text_us[], gadget_page_description_text_us[];
extern void *buffer_pool_take_us(s32);
extern void gui_title_fit_text_l01(s32, f32 *, f32 *);
extern s32 image_loader_configure_us(void *, s32, s32, s32, s32);
extern s32 text_get_us(s32);
extern void gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_text_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font_us(s32, s32);
extern s32 gui_container_add_two_us(s32, s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern void movie_play_us(s32);
extern s32 gui_outline_create_us(s32, u32, f32, f32, f32, f32, f32, f32);
extern void gui_sprite_create_us(s32, u32, f32, f32, f32, f32, s32);
extern s32 gui_text_box_create_us(s32, void *, u32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_shadow_enabled_us(s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit_us(s32, f32, f32);
extern s32 gui_container_add_five_us(s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_four_us(s32, s32, s32, s32, s32);
extern s32 gui_sprite_set_image_loader_by_id_us(s32, void *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);
extern s32 gui_container_add_us(s32, s32);
extern s32 gui_slot_assign_us(s32, s32);
extern void gadget_page_icons_refresh(void);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern void gui_textbox_restart(s32);

static __inline__ s32 slot_offset_00486B58(s32 i, s32 j, f32 *off) {
    s32 ok = 0;
    *off = 0.0f;
    if (j <= 0 || i < 4) {
        if (j > 0) *off = gadget_page_cell_spacing_x_us * 0.5f;
        ok = 1;
    }
    return ok;
}

/* Builds the pause menu's gadget page (probably): sets up its image loaders, then creates the
   title, button prompts, description panel, preview images and the two rows of five and four item
   cells. */
void gadget_page_build_us(void) {
    f32 scale = 1.0f, zero = 0.0f;
    s32 i, j, index;
    f32 offset;
    s32 a, b, c;
    D_L01_001D8708 = (s32)buffer_pool_take_us(0);
    D_L01_001D8710 = (s32)buffer_pool_take_us(0);
    D_L01_001D870C = D_L01_001D8708 + 0x9600;
    D_L01_001D8714 = D_L01_001D8710 + 0x9600;
    gui_title_fit_text_l01(0x103, &scale, &zero);
    image_loader_configure_us(image_loader_get_us(0), D_L01_001D8708, D_L01_001D870C, D_00160C40_004832F8.unk_4954, (s32)&D_00160C40_004832F8 + DISC_TOC_SHIFT + 0x6478);
    image_loader_configure_us(image_loader_get_us(1), D_L01_001D8710, D_L01_001D8714, D_00160C40_004832F8.unk_4954, (s32)&D_00160C40_004832F8 + DISC_TOC_SHIFT + 0x5800);
    gadget_page_name_text_us[0] = 0;
    gadget_page_description_text_us[0] = 0;
    gui_frame_build_us(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 0xD0008,
        text_get_us(0x103), 0xD0006, ASIA_OR(0x1FE1, 0x124), 0xD0007, 0xCD5, zero);
    gui_text_create_us(0xD0009, text_get_us(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xD0009, 1);
    gui_text_create_us(0xD000A, text_get_us(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xD000A, 1);
    gui_container_add_two_us(0xD000B, 0xD0009, 0xD000A);
    gui_element_set_size(0xD0005, scale, scale);
    movie_play_us(0xF0001);
    movie_play_us(0xF000E);
    movie_play_us(0xF001A);
    movie_play_us(0xF0009);
    movie_play_us(0xF0025);
    movie_play_us(0xF0003);
    gui_outline_create_us(0xF0004, 0x332299DE, 0.332655f, 0.372141f, 0.48969f, 0.468423f, gadget_page_outline_width_us, gadget_page_outline_height_us);
    gui_sprite_create_us(0xF0005, 0x332299DE, 0.332655f, 0.210096f, 0.466855f, 0.004917f, 0);
    gui_sprite_create_us(0xF0006, 0x332299DE, 0.332655f, 0.578772f, 0.466855f, 0.004917f, 0);
    gui_text_box_create_us(0xF0008, gadget_page_description_text_us, 0x8066CCFF, 0.336166f, 0.388667f, 0.460996f, 0.3115f, 1.0f);
    gui_text_create_us(0xF0007, (s32)gadget_page_name_text_us, 0x8066CCFF, 0.328167f, 0.179251f, 1.0f, 1.0f);
    gui_element_set_shadow_enabled_us(0xF0007, 1);
    gui_element_set_shadow_enabled_us(0xF0008, 1);
    gui_text_set_shrink_to_fit(0xF0007, 1);
    gui_text_set_fit_us(0xF0007, 0.460996f, 0.0f);
    gui_element_set_font_us(0xF0008, 1);
    gui_container_add_five_us(0xF0003, 0xF0004, 0xF0005, 0xF0006, 0xF0008, 0xF0007);
    gui_outline_create_us(0xF000A, 0x332299DE, D_L01_001D8770, D_L01_001D8774, D_L01_001D8778, D_L01_001D877C, gadget_page_outline_width_us, gadget_page_outline_height_us);
    gui_outline_create_us(0xF000C, 0x332299DE, D_L01_001D8780, D_L01_001D8784, D_L01_001D8788, D_L01_001D878C, gadget_page_outline_width_us, gadget_page_outline_height_us);
    gui_sprite_create_us(0xF000B, 0x80808080, D_L01_001D8770 + 0.00048825f, D_L01_001D8774 + 0.002404f,
        (D_L01_001D8778 - gadget_page_outline_width_us * 2.0f) + 0.0009765f, D_L01_001D877C - gadget_page_outline_height_us * 2.0f, 0);
    gui_sprite_create_us(0xF000D, 0x80808080, D_L01_001D8780 + 0.000244125f, D_L01_001D8784 + 0.001202f,
        (D_L01_001D8788 - gadget_page_outline_width_us * 2.0f) + 0.00048825f, (D_L01_001D878C - gadget_page_outline_height_us * 2.0f) + 0.002404f, 0);
    gui_container_add_four_us(0xF0003, 0xF000A, 0xF000C, 0xF000B, 0xF000D);
    gui_sprite_set_image_loader_by_id_us(0xF000B, image_loader_get_us(0));
    gui_sprite_set_image_loader_by_id_us(0xF000D, image_loader_get_us(1));
    gui_element_set_visible(0xF000B, 0);
    gui_sprite_set_fade_frames_by_id_us(0xF000B, 1, 10);
    gui_element_set_visible(0xF000D, 0);
    gui_sprite_set_fade_frames_by_id_us(0xF000D, 1, 10);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 2; j++) {
            if (slot_offset_00486B58(i, j, &offset)) {
                index = i + j * 5;
                a = index + 0xF000F;
                gui_outline_create_us(a, 0x332299DE, (gadget_page_grid_x_us + offset) + (f32)i * gadget_page_cell_spacing_x_us,
                    gadget_page_grid_y_us + (f32)j * gadget_page_cell_spacing_y_us, D_L01_001D8790_004832F8, gadget_page_cell_height_us, gadget_page_outline_width_us, gadget_page_outline_height_us);
                b = index + 0xF001B;
                gui_sprite_create_us(b, 0x8066CCFF, (gadget_page_grid_x_us + offset) + (f32)i * gadget_page_cell_spacing_x_us,
                    gadget_page_grid_y_us + (f32)j * gadget_page_cell_spacing_y_us, D_L01_001D8790_004832F8 - gadget_page_outline_width_us * 6.0f, gadget_page_cell_height_us - gadget_page_outline_width_us * 8.0f, 0);
                c = index + 0xF0026;
                gui_sprite_create_us(c, 0x192299DE, (gadget_page_grid_x_us + offset) + (f32)i * gadget_page_cell_spacing_x_us,
                    gadget_page_grid_y_us + (f32)j * gadget_page_cell_spacing_y_us, D_L01_001D8790_004832F8 - gadget_page_outline_width_us * 2.0f, gadget_page_cell_height_us - gadget_page_outline_height_us * 2.0f, 0);
                gui_container_add_us(0xF001A, b);
                gui_container_add_us(0xF000E, a);
                gui_container_add_us(0xF0025, c);
                gui_element_set_visible(c, 0);
            }
        }
    }
    gui_sprite_create_us(0xF0019, 0x332299DE, 0.333237f, gadget_page_grid_y_us + gadget_page_cell_spacing_y_us * 0.5f, 0.487357f, 0.0055f, 0);
    gui_outline_create_us(0xF0002, 0x332299DE, gadget_page_grid_x_us, gadget_page_grid_y_us, D_L01_001D8790_004832F8, gadget_page_cell_height_us, gadget_page_outline_width_us, gadget_page_outline_height_us);
    gui_container_add_two_us(0xF000E, 0xF0019, 0xF0002);
    gui_container_add_five_us(0xF0001, 0xF0025, 0xF000E, 0xF001A, 0xF0009, 0xF0003);
    gui_slot_assign_us(19, 0xF0001);
    gadget_page_icons_refresh();
    gui_textbox_set_options(0xF0008, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0xF0008, 120, 0, 0.0005f);
    gui_element_set_font_us(0xF0007, 1);
    gui_textbox_restart(0xF0008);
}
/* localdecomp:end func_L01_004832F8 */
