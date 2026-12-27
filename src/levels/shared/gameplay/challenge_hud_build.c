#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/challenge_hud_build.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/ui_types.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* localdecomp:start func_L01_003B4840 */
__asm__(".extern D_L01_001DE64C, 4");
__asm__(".extern D_L01_001DE650, 4");
__asm__(".extern D_L01_001DE654, 4");
__asm__(".extern D_L01_001DE658, 4");
__asm__(".extern D_L01_001DE65C, 4");
__asm__(".extern D_L01_001DE660, 4");
__asm__(".extern D_L01_001DE664, 4");
__asm__(".extern D_L01_001DE668, 4");
__asm__(".extern D_L01_001DE66C, 4");
__asm__(".extern D_L01_001DE670, 4");
__asm__(".extern D_L01_001DE674, 4");
__asm__(".extern D_L01_001DE678, 4");
__asm__(".extern D_L01_001DE67C, 4");
__asm__(".extern D_L01_001DE680, 4");
__asm__(".extern D_L01_001DE684, 4");
__asm__(".extern D_L01_001DE688, 4");
__asm__(".extern D_L01_001DE68C, 4");
__asm__(".extern D_L01_001DE690, 4");
__asm__(".extern D_L01_001DE694, 4");
extern f32 challenge_hud_panel_x;
extern f32 challenge_hud_panel_y;
extern f32 challenge_hud_panel_width;
extern f32 challenge_hud_panel_height;
extern f32 challenge_hud_panel_frame;
extern f32 challenge_hud_time_label_x;
extern f32 challenge_hud_label_y;
extern f32 challenge_hud_label_width;
extern f32 challenge_hud_label_height;
extern f32 challenge_hud_time_x;
extern f32 challenge_hud_value_y;
extern f32 challenge_hud_value_width;
extern f32 challenge_hud_value_height;
extern f32 challenge_hud_count_panel_frame;
extern f32 challenge_hud_count_bar_x;
extern f32 challenge_hud_count_bar_width;
extern f32 challenge_hud_count_bar_height;
extern f32 challenge_hud_count_x;
extern f32 challenge_hud_count_label_x;
typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ void **unk_08;
    /* 0x0C */ u8 padC[0x14];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} ChallengeHudElement;
extern CardScreenRecheckGuiManager gui_manager_l01;
extern u8 challenge_hud_empty_text[];
extern s32 gui_text_type_id_l01;
extern void moby_empty_update_20(s32);
extern void gui_container_create(s32);
extern void gui_create_model(s32);
extern void gui_create_text(s32);
extern void gui_create_sprite(s32);
extern s32 hud_gui_movie_block_get(void);
extern void gui_element_set_flags_l01(s32, s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_model_set_frame(s32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_text(s32, void *);
extern void gui_element_set_flags_level(s32, s32, s32);
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void gui_element_set_flags_front(void *, s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 challenge_has_extra_hud(void *a, struct ChallengeVars *b);

/* Builds the on-screen widgets of a timed round: the bars, labels and clock text, plus a second
   set on level 26. Does nothing if the round has no time limit. */
void challenge_hud_build(struct Moby *moby, struct ChallengeVars *vars) {
    ChallengeHudElement *widget;
    void *gui;

    if (vars->unk_24 == 0) {
        return;
    }
    moby_empty_update_20(1);
    gui_container_create(0x140000);
    gui_create_model(0x140001);
    gui_create_model(0x140002);
    gui_create_sprite(0x140003);
    gui_create_text(0x140004);
    if (challenge_has_extra_hud(moby, vars)) {
        gui_create_sprite(0x140005);
        gui_create_sprite(0x140006);
        gui_create_text(0x140007);
    }
    gui_element_set_flags_l01(0x140001, hud_gui_movie_block_get(), 0x6A);
    gui_element_set_flags_l01(0x140002, hud_gui_movie_block_get(), 0x6B);
    gui_element_set_position(0x140001, challenge_hud_panel_x, challenge_hud_panel_y);
    gui_element_set_position(0x140002, challenge_hud_panel_x, challenge_hud_panel_y);
    if (challenge_has_extra_hud(moby, vars)) {
        gui_model_set_frame(0x140001, challenge_hud_count_panel_frame);
        gui_model_set_frame(0x140002, challenge_hud_count_panel_frame);
    } else {
        gui_model_set_frame(0x140001, challenge_hud_panel_frame);
        gui_model_set_frame(0x140002, challenge_hud_panel_frame);
    }
    gui_element_set_colour(0x140001, 0x332299DE);
    gui_element_set_colour(0x140002, 0x331465B7);
    gui_element_set_size(0x140001, challenge_hud_panel_width, challenge_hud_panel_height);
    gui_element_set_size(0x140002, challenge_hud_panel_width, challenge_hud_panel_height);
    gui_element_set_position(0x140003, challenge_hud_time_label_x, challenge_hud_label_y);
    gui_element_set_colour(0x140003, 0x706EC8FF);
    gui_element_set_size(0x140003, challenge_hud_label_width, challenge_hud_label_height);
    gui_element_set_sprite(0x140003, 0xEC5A);
    gui_element_set_position(0x140004, challenge_hud_time_x, challenge_hud_value_y);
    gui_element_set_colour(0x140004, 0x8066CCFF);
    gui_element_set_size(0x140004, challenge_hud_value_width, challenge_hud_value_height);
    gui_element_set_text(0x140004, challenge_hud_empty_text);
    gui_element_set_flags_level(0x140004, 2, 3);
    if (gui_manager_l01.unk_04 != 0) { gui = &gui_manager_l01; } else { gui = gui_manager_init(); }
    widget = (ChallengeHudElement *)gui_page_find_element(gui_manager_current_page(gui), 0x140004);
    if ((widget == 0) || (((s32 (*)(void *, s32))widget->unk_08[4])(widget, gui_text_type_id_l01) == 0)) { widget = 0; }
    gui_element_set_flags_front(widget, 0x40, 1);
    widget->unk_20 = 0.005f;
    widget->unk_24 = 0.005f;
    gui_container_add(0x140000, 0x140002);
    gui_container_add(0x140000, 0x140001);
    gui_container_add(0x140000, 0x140003);
    gui_container_add(0x140000, 0x140004);
    if (challenge_has_extra_hud(moby, vars)) {
        gui_element_set_position(0x140005, challenge_hud_count_bar_x, challenge_hud_value_y);
        gui_element_set_size(0x140005, challenge_hud_count_bar_width, challenge_hud_count_bar_height);
        gui_element_set_colour(0x140005, 0x332299DE);
        gui_element_set_flags_level(0x140005, 3, 3);
        gui_element_set_position(0x140006, challenge_hud_count_label_x, challenge_hud_label_y);
        gui_element_set_colour(0x140006, 0x706EC8FF);
        gui_element_set_size(0x140006, challenge_hud_label_width, challenge_hud_label_height);
        gui_element_set_sprite(0x140006, 0xED55);
        gui_element_set_position(0x140007, challenge_hud_count_x, challenge_hud_value_y);
        gui_element_set_colour(0x140007, 0x8066CCFF);
        gui_element_set_size(0x140007, challenge_hud_value_width, challenge_hud_value_height);
        gui_element_set_text(0x140007, challenge_hud_empty_text);
        gui_element_set_flags_level(0x140007, 3, 3);
        if (gui_manager_l01.unk_04 != 0) { gui = &gui_manager_l01; } else { gui = gui_manager_init(); }
        widget = (ChallengeHudElement *)gui_page_find_element(gui_manager_current_page(gui), 0x140007);
        if ((widget == 0) || (((s32 (*)(void *, s32))widget->unk_08[4])(widget, gui_text_type_id_l01) == 0)) { widget = 0; }
        gui_element_set_flags_front(widget, 0x40, 1);
        widget->unk_20 = 0.005f;
        widget->unk_24 = 0.005f;
        gui_container_add(0x140000, 0x140005);
        gui_container_add(0x140000, 0x140006);
        gui_container_add(0x140000, 0x140007);
    }
    gui_slot_assign(0, 0x140000);
    moby_empty_update_20(0);
}
/* localdecomp:end func_L01_003B4840 */
