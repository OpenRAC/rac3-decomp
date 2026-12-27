#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/hud_bolts_start.h"
#include "structs/ui_types.h"

LINKER_REMNANT("asm/levels", func_L01_00478BC8);

/* localdecomp:start func_L01_00478BD0 */
typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ void **unk_08;
    /* 0x0C */ u8 padC[0x14];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} O_478BD0;
__asm__(".extern D_L01_001D8058_00478BD0, 1");
__asm__(".extern D_L01_001D8060, 4");
__asm__(".extern D_L01_001DC1E0_00478BD0, 4");
__asm__(".extern D_L01_001DC1B0_00478BD0, 4");
extern u8 D_L01_001D8058_00478BD0;
extern f32 hud_doubler_scale;
extern s32 gui_text_type_id_l01;
extern s32 gui_sprite_type_id_l01;
extern u8 D_L01_001E0370_00478BD0[1];
extern u8 D_L01_001E0388_00478BD0[1];
extern u8 hud_bolts_second_tally_text[1];
extern u8 hud_doubler_text[1];
extern CardScreenRecheckGuiManager gui_manager_l01;
extern void moby_empty_update_20(s32);
extern void fill_words(void *, s32, s32);
extern void gui_container_create(s32);
extern void gui_create_model(s32);
extern void gui_create_text(s32);
extern void gui_create_sprite(s32);
extern void gui_text_set_fit(s32, f32, f32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 hud_gui_movie_block_get(void);
extern s32 gui_element_set_flags_l01(s32, s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_text(s32, void *);
extern s32 gui_element_set_flags_level(s32, s32, s32);
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_container_add(s32, s32);
extern void gui_text_create_shadowed(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void gui_screen_set_state(s32, s32);
extern void hud_bolts_reset(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4A];
    /* 0x4A */ u16 unk_4A;
} HudBoltsStartSprite;


/* Start callback of the bolt HUD screen: creates the model, text and sprite elements, places,
   sizes and colors them, adds them to container 0x10000 in root slot 5 and draws the first
   values. */
void hud_bolts_start(s32 screen) {
    O_478BD0 *element;
    O_478BD0 *sprite;
    void *manager;

    D_L01_001D8058_00478BD0 = 1;
    moby_empty_update_20(1);
    fill_words(D_L01_001E0370_00478BD0, 0, 0x18);
    fill_words(D_L01_001E0370_00478BD0, 0, 0x30);
    fill_words(D_L01_001E0370_00478BD0, 0, 8);
    gui_container_create(0x10000);
    gui_create_model(0x10001);
    gui_create_model(0x10002);
    gui_create_text(0x10003);
    gui_text_set_fit(0x10003, 0.209999993f, 0.899999976f);
    gui_text_set_shrink_to_fit(0x10003, 1);
    gui_create_text(0x10005);
    gui_create_text(0x10006);
    gui_create_sprite(0x10004);
    gui_element_set_flags_l01(0x10002, hud_gui_movie_block_get(), 0x23);
    gui_element_set_flags_l01(0x10001, hud_gui_movie_block_get(), 0x24);
    gui_element_set_colour(0x10002, 0x332299DE);
    gui_element_set_colour(0x10001, 0x331465B7);
    gui_element_set_position(0x10003, 0.884998024f, 0.0599999987f);
    gui_element_set_position(0x10004, 0.927497029f, 0.0866660029f);
    gui_element_set_position(0x10005, 0.868999004f, 0.118500002f);
    gui_element_set_position(0x10006, 0.868999004f, 0.148499995f);
    gui_element_set_size(0x10003, 0.949999988f, 0.949999988f);
    gui_element_set_size(0x10005, 0.8f, 1.0f);
    gui_element_set_size(0x10006, 0.8f, 1.0f);
    gui_element_set_size(0x10004, 0.0577499978f, 0.0710769221f);
    gui_element_set_colour(0x10003, 0x7075D5FF);
    gui_element_set_colour(0x10005, 0x7075D5FF);
    gui_element_set_colour(0x10006, 0x7075D5FF);
    gui_element_set_colour(0x10004, 0x706EC8FF);
    gui_element_set_text(0x10003, D_L01_001E0370_00478BD0);
    gui_element_set_flags_level(0x10003, 2, 1);
    gui_element_set_text(0x10005, D_L01_001E0388_00478BD0);
    gui_element_set_flags_level(0x10005, 2, 1);
    gui_element_set_text(0x10006, hud_bolts_second_tally_text);
    gui_element_set_flags_level(0x10006, 2, 1);
    if (gui_manager_l01.unk_04 != 0) { manager = &gui_manager_l01; } else { manager = gui_manager_init(); }
    element = (O_478BD0 *)gui_page_find_element(gui_manager_current_page(manager), 0x10003);
    if ((element == 0) || (((s32 (*)(void *, s32))element->unk_08[4])(element, gui_text_type_id_l01) == 0)) { element = 0; }
    gui_element_set_flags_front(element, 0x40, 1);
    element->unk_20 = 0.00499999989f;
    element->unk_24 = 0.00499999989f;
    if (gui_manager_l01.unk_04 != 0) { manager = &gui_manager_l01; } else { manager = gui_manager_init(); }
    element = (O_478BD0 *)gui_page_find_element(gui_manager_current_page(manager), 0x10005);
    if ((element == 0) || (((s32 (*)(void *, s32))element->unk_08[4])(element, gui_text_type_id_l01) == 0)) { element = 0; }
    gui_element_set_flags_front(element, 0x40, 1);
    element->unk_20 = 0.00499999989f;
    element->unk_24 = 0.00499999989f;
    if (gui_manager_l01.unk_04 != 0) { manager = &gui_manager_l01; } else { manager = gui_manager_init(); }
    element = (O_478BD0 *)gui_page_find_element(gui_manager_current_page(manager), 0x10006);
    if ((element == 0) || (((s32 (*)(void *, s32))element->unk_08[4])(element, gui_text_type_id_l01) == 0)) { element = 0; }
    gui_element_set_flags_front(element, 0x40, 1);
    element->unk_20 = 0.00499999989f;
    element->unk_24 = 0.00499999989f;
    gui_element_set_sprite(0x10004, 0xED26);
    if (gui_manager_l01.unk_04 != 0) { manager = &gui_manager_l01; } else { manager = gui_manager_init(); }
    element = (O_478BD0 *)gui_page_find_element(gui_manager_current_page(manager), 0x10004);
    sprite = ((element == 0) || (((s32 (*)(void *, s32))element->unk_08[4])(element, gui_sprite_type_id_l01) == 0)) ? 0 : element;
    ((HudBoltsStartSprite *)sprite)->unk_4A = 0;
    gui_container_add(0x10000, 0x10001);
    gui_container_add(0x10000, 0x10002);
    gui_container_add(0x10000, 0x10003);
    gui_container_add(0x10000, 0x10005);
    gui_container_add(0x10000, 0x10006);
    gui_container_add(0x10000, 0x10004);
    gui_text_create_shadowed(0x10007, (s32)hud_doubler_text, 0x7075D5FF, 0.925000012f, 0.150000006f, hud_doubler_scale, hud_doubler_scale, 0.00499999989f, 0.00499999989f);
    gui_container_add(0x10000, 0x10007);
    gui_slot_assign(5, 0x10000);
    gui_element_set_flags(0x10000, 1, 0);
    gui_screen_set_state(screen, 1);
    hud_bolts_reset();
    moby_empty_update_20(0);
}
/* localdecomp:end func_L01_00478BD0 */

/* localdecomp:start func_L01_00479200 */
__asm__(".extern D_L01_001D8058, 1");
extern u8 D_L01_001D8058;
extern s32 hud_bolts_screen(s32);
extern s32 gui_screen_pause(s32);
/* If the bolt HUD is built, hides its container and moves its screen from state 1 to 2. Returns
   whether it did. */
s32 hud_bolts_dismiss(void) {
    if (D_L01_001D8058 != 0) {
        gui_element_set_flags(0x10000, 1, 0);
        return gui_screen_pause(hud_bolts_screen(0));
    }
    return 0;
}
/* localdecomp:end func_L01_00479200 */

/* localdecomp:start func_L01_00479248 */
__asm__(".extern D_L01_001D8058, 1");
/* Hides the bolt HUD if it is built; returns 1 if so, else 0. */
s32 hud_bolts_hide(void) {
    if (D_L01_001D8058 != 0) {
        gui_element_set_flags(0x10000, 1, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00479248 */

/* localdecomp:start func_L01_00479280 */
extern s32 hud_bolts_screen_00479280(s32);
extern s32 gui_screen_resume(s32);
/* Moves the bolt HUD screen from state 2 back to 1. */
void hud_bolts_resume(void) {
    gui_screen_resume(hud_bolts_screen_00479280(0));
}
/* localdecomp:end func_L01_00479280 */
