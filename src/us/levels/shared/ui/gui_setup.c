#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_00474DB0 */
extern u8 gui_manager_l01_us[];
extern u8 gui_pool_0_buffer_us[], gui_pool_1_buffer_us[];
extern s32 level_current_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} GuiSetupData;

__asm__(".extern D_001D545C, 4");
/* Sets up the GUI: its handler tables, screen metrics, page, object table and two memory pools
   and, outside Vid-Comic levels, the four HUD screens. Returns 1 when both pools were set up. */
s32 gui_setup_us(void)
{
    extern void quick_select_ring_shown_set(s32);
    extern void gui_handlers_register_us(void);
    extern void gui_screen_metrics_setup_us(s32);
    extern void *gui_manager_init_us();
    extern void *weapon_panel_construct_us(s32);
    extern void gui_page_init_us(void *, s32);
    extern void gui_manager_add_page_us(void *, s32, void *);
    extern void *icon_source_get_us(void);
    extern void *image_loader_get_us(s32);
    extern void *image_source_get_us(void);
    extern void *image_unpacker_get_us(s32);
    extern void gui_manager_set_image_source_us(void *, s32, void *);
    extern s32 gui_manager_init_pool_us(void *, s32, s32, void *, s32);
    extern void gui_manager_select_page_us(void *, s32);
    extern s32 is_vidcomic_level(s32);
    extern void *hud_bolts_screen(s32);
    extern void *hud_health_screen(s32);
    extern void *hud_weapon_screen(s32);
    extern void *hud_gauges_screen(void);
    extern void gui_screen_reset_state_us(void *);
    extern void gui_screen_open_us(void *);
    s32 ok = 1;
    s32 i, r;
    GuiSetupData *p;
    void *group;
    quick_select_ring_shown_set(1);
    gui_handlers_register_us();
    gui_screen_metrics_setup_us(0);
    gui_manager_init_us();
    p = gui_manager_l01_us;
    if (p->unk_04 != 0) {
        group = p;
    } else {
        group = gui_manager_init_us();
    }
    for (i = 0; i < 1; i++) {
        gui_page_init_us(weapon_panel_construct_us(i), i);
        gui_manager_add_page_us(group, i, weapon_panel_construct_us(i));
    }
    gui_manager_set_image_source_us(group, 0, icon_source_get_us());
    gui_manager_set_image_source_us(group, 1, image_loader_get_us(0));
    gui_manager_set_image_source_us(group, 2, image_loader_get_us(1));
    gui_manager_set_image_source_us(group, 3, image_loader_get_us(2));
    gui_manager_set_image_source_us(group, 4, image_loader_get_us(3));
    gui_manager_set_image_source_us(group, 5, image_source_get_us());
    gui_manager_set_image_source_us(group, 6, image_unpacker_get_us(0));
    gui_manager_set_image_source_us(group, 7, image_unpacker_get_us(1));
    gui_manager_set_image_source_us(group, 8, image_unpacker_get_us(1));
    gui_manager_set_image_source_us(group, 9, image_unpacker_get_us(1));
    r = gui_manager_init_pool_us(group, 0, 0x400, gui_pool_0_buffer_us, 16);
    ok = (ok != 0) & (r != 0);
    r = gui_manager_init_pool_us(group, 1, 0x12000, gui_pool_1_buffer_us, 100);
    ok = (ok != 0) & (r != 0);
    gui_manager_select_page_us(group, 0);
    if (!is_vidcomic_level(level_current_us)) {
        gui_screen_reset_state_us(hud_bolts_screen(0));
        gui_screen_reset_state_us(hud_health_screen(0));
        gui_screen_reset_state_us(hud_weapon_screen(0));
        gui_screen_reset_state_us(hud_gauges_screen());
        gui_screen_open_us(hud_bolts_screen(0));
        gui_screen_open_us(hud_health_screen(0));
        gui_screen_open_us(hud_weapon_screen(0));
        gui_screen_open_us(hud_gauges_screen());
    }
    return ok;
}
/* localdecomp:end func_L01_00474DB0 */
