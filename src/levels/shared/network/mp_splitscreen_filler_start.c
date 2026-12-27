#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_splitscreen_filler_start.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_005DE818 */
struct MpFillerGuiElement;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 (*fn10)(struct MpFillerGuiElement *, void *);
} MpFillerGuiElementVtable;
typedef struct MpFillerGuiElement {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ MpFillerGuiElementVtable *vt;
    /* 0x0C */ u8 padC[0x50 - 0xC];
    /* 0x50 */ s32 unk_50;
} MpFillerGuiElement;
extern u8 mp_splitscreen_filler_open;
extern void *mp_sprite_type_id;
extern u8 mp_splitscreen_filler_color[];
extern CardScreenRecheckGuiManager mp_gui_manager[];
extern s32 *mp_local_player_count;
extern void func_L01_004D2110_005DE818(s32);
extern void gui_container_create(s32);
extern void gui_create_sprite(s32);
extern void gui_context_select(s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void *gui_manager_init();
extern void *gui_manager_current_page(void *);
extern MpFillerGuiElement *gui_page_find_element(void *, s32);
extern s32 image_unpacker_get(s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void gui_container_add(s32, s32);
extern void gui_slot_assign(s32, s32);
extern void gui_screen_set_state(s32, s32);

/* Start callback of the split-screen filler screen: creates the three pictures that cover unused
   parts of the display, puts them in one container in GUI slot 0 and marks the screen ready. */
void mp_splitscreen_filler_start(s32 screen) {
    void *base;
    CardScreenRecheckGuiManager *manager;
    MpFillerGuiElement *element;
    mp_splitscreen_filler_open = 1;
    func_L01_004D2110_005DE818(1);
    gui_container_create(0x80000);
    gui_create_sprite(0x80001);
    gui_create_sprite(0x80002);
    gui_create_sprite(0x80003);
    gui_context_select((*mp_local_player_count < 2) ? 0 : 4);

    gui_element_set_colour(0x80001, (mp_splitscreen_filler_color[3] << 24) | (mp_splitscreen_filler_color[2] << 16) | (mp_splitscreen_filler_color[1] << 8) | mp_splitscreen_filler_color[0]);
    gui_element_set_position(0x80001, 0.8333333f, 0.25f);
    gui_element_set_size(0x80001, -0.3333333f, -0.5f);
    manager = mp_gui_manager;
    if (manager->unk_04) base = manager;
    else base = gui_manager_init();
    element = gui_page_find_element(gui_manager_current_page(base), 0x80001);
    if (element == 0 || element->vt->fn10(element, mp_sprite_type_id) == 0) element = 0;
    element->unk_50 = image_unpacker_get(1);
    gui_element_set_sprite(0x80001, 1);

    gui_element_set_colour(0x80002, (mp_splitscreen_filler_color[3] << 24) | (mp_splitscreen_filler_color[2] << 16) | (mp_splitscreen_filler_color[1] << 8) | mp_splitscreen_filler_color[0]);
    gui_element_set_position(0x80002, 0.16666667f, 0.75f);
    gui_element_set_size(0x80002, 0.33333334f, 0.5f);
    manager = mp_gui_manager;
    if (manager->unk_04) base = manager;
    else base = gui_manager_init();
    element = gui_page_find_element(gui_manager_current_page(base), 0x80002);
    if (element == 0 || element->vt->fn10(element, mp_sprite_type_id) == 0) element = 0;
    element->unk_50 = image_unpacker_get(2);
    gui_element_set_sprite(0x80002, 1);

    gui_element_set_colour(0x80003, (mp_splitscreen_filler_color[3] << 24) | (mp_splitscreen_filler_color[2] << 16) | (mp_splitscreen_filler_color[1] << 8) | mp_splitscreen_filler_color[0]);
    gui_element_set_position(0x80003, 0.75f, 0.95f);
    gui_element_set_size(0x80003, 0.5f, 0.9f);
    manager = mp_gui_manager;
    if (manager->unk_04) base = manager;
    else base = gui_manager_init();
    element = gui_page_find_element(gui_manager_current_page(base), 0x80003);
    if (element == 0 || element->vt->fn10(element, mp_sprite_type_id) == 0) element = 0;
    element->unk_50 = image_unpacker_get(1);
    gui_element_set_sprite(0x80003, 1);

    gui_container_add(0x80000, 0x80001);
    gui_container_add(0x80000, 0x80002);
    gui_container_add(0x80000, 0x80003);
    gui_slot_assign(0, 0x80000);
    gui_screen_set_state(screen, 1);
    func_L01_004D2110_005DE818(0);
}
/* localdecomp:end func_L39_005DE818 */
