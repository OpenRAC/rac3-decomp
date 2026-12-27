#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_005D6508 */
__asm__(".extern D_L39_002412DC, 16");
extern CardScreenRecheckGuiManager mp_gui_manager __attribute__((section(".data")));
extern u8 mp_gui_pool_small_memory[];
extern u8 mp_gui_pool_large_memory[];
extern s32 current_level_mp;
extern u8 D_001A46D4[];
extern void map_reveal_set_disabled(s32);
extern void gui_handlers_register(void);
extern void gui_screen_metrics_setup(s32);
extern void *gui_manager_init(void);
extern s32 *gui_context_get(s32);
extern s32 gui_page_init(void *, u32);
extern s32 gui_manager_add_page(void *, u32, s32);
extern s32 icon_source_get(void);
extern s32 image_loader_get(s32);
extern s32 image_source_get(void);
extern s32 image_unpacker_get(s32);
extern void gui_manager_set_image_source(void *, s32, s32);
extern s32 gui_manager_init_pool(void *, s32, s32, void *, s32);
extern void gui_manager_select_page(void *, s32);
extern void mp_gui_screens_reopen(void);

/* Sets up the multiplayer GUI: registers the element types, creates five contexts and their
   buffer objects and allocates two pools. When the current level is 39 and `current_level_mp` is
   not, it then calls `mp_gui_screens_reopen`. Returns 1 if both pools were made. */
s32 mp_gui_setup(void) {
    s32 ok = 1;
    void *obj;
    s32 i;

    map_reveal_set_disabled(1);
    gui_handlers_register();
    gui_screen_metrics_setup(1);
    gui_manager_init();
    if (mp_gui_manager.unk_04 != 0) {
        obj = &mp_gui_manager;
    } else {
        obj = gui_manager_init();
    }
    for (i = 0; i < 5; i++) {
        gui_page_init(gui_context_get(i), i);
        gui_manager_add_page(obj, i, (s32)gui_context_get(i));
    }
    gui_manager_set_image_source(obj, 0, icon_source_get());
    gui_manager_set_image_source(obj, 1, image_loader_get(0));
    gui_manager_set_image_source(obj, 2, image_loader_get(1));
    gui_manager_set_image_source(obj, 3, image_loader_get(2));
    gui_manager_set_image_source(obj, 4, image_loader_get(3));
    gui_manager_set_image_source(obj, 5, image_source_get());
    gui_manager_set_image_source(obj, 6, image_unpacker_get(0));
    gui_manager_set_image_source(obj, 7, image_unpacker_get(1));
    gui_manager_set_image_source(obj, 8, image_unpacker_get(1));
    gui_manager_set_image_source(obj, 9, image_unpacker_get(1));
    ok = (ok != 0) & (gui_manager_init_pool(obj, 0, 0x400, mp_gui_pool_small_memory, 0x10) != 0);
    ok = (ok != 0) & (gui_manager_init_pool(obj, 1, 0x1E800, mp_gui_pool_large_memory, 0x64) != 0);
    gui_manager_select_page(obj, 0);
    if (current_level_mp != 0x27 && D_001A46D4[0] == 0x27) {
        mp_gui_screens_reopen();
    }
    return ok;
}
/* localdecomp:end func_L39_005D6508 */

/* localdecomp:start func_L39_005D6730 */
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern s32 mp_match_hud_screen(s32);
extern s32 gui_screen_reset_state(s32);
extern s32 *hud_gauges_screen(s32);
extern void gui_context_select(s32);
extern s32 gui_screen_open(s32);
extern void *mp_splitscreen_filler_screen_get(s32);
extern s32 hud_bolts_screen(s32);
extern s32 hud_health_screen(s32);
extern s32 mp_radar_screen_get(s32);
extern s32 hud_weapon_screen(s32);
extern s32 mp_scoreboard_screen_get(s32);
extern void mp_player_menu_open_set(s32, s32);

/* Runs `gui_screen_reset_state` and then `gui_screen_open` on the multiplayer screen records, the shared ones
   and those of each local player, selecting each player's GUI context in turn (probably
   resetting and re-registering the screens). Also clears each player's byte in `mp_player_menu_open`. */
void mp_gui_screens_reopen(void) {
    s32 i;
    s32 shared_context;

    shared_context = (*mp_local_player_count < 2) ? 0 : 4;
    gui_screen_reset_state(mp_match_hud_screen(0));
    gui_screen_reset_state(hud_gauges_screen(0));
    gui_context_select(shared_context);
    gui_screen_open(mp_match_hud_screen(0));
    gui_screen_open(hud_gauges_screen(0));
    gui_screen_open(mp_splitscreen_filler_screen_get(0));
    for (i = 0; i < *mp_local_player_count; i++) {
        gui_screen_reset_state(hud_bolts_screen(i));
        gui_screen_reset_state(hud_health_screen(i));
        gui_screen_reset_state(mp_radar_screen_get(i));
        gui_screen_reset_state(hud_weapon_screen(i));
        gui_screen_reset_state(mp_scoreboard_screen_get(i));
        mp_player_menu_open_set(i, 0);
        gui_context_select(i);
        gui_screen_open(hud_bolts_screen(i));
        gui_screen_open(hud_health_screen(i));
        gui_screen_open(mp_radar_screen_get(i));
        gui_screen_open(hud_weapon_screen(i));
        gui_screen_open(mp_scoreboard_screen_get(i));
    }
    gui_context_select(0);
}
/* localdecomp:end func_L39_005D6730 */
