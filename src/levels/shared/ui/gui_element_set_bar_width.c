#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/variants/levels/shared/ui/gui_element_set_bar_width.h"

/* localdecomp:start func_L01_004783E0 */
extern void gui_element_set_size(f32);
/* Sizes a GUI bar element by value / max (at most 1, and 0 for a negative max) times its full
   width. */
void gui_element_set_bar_width(s32 element_id, s32 value, s32 max, f32 full_width) {
    f32 ratio;
    if (max == 0) {
        max = 1;
    }
    if (max > 0) {
        ratio = (f32)value / (f32)max;
    } else {
        ratio = 0.0f;
    }
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    gui_element_set_size(full_width * ratio);
}
/* localdecomp:end func_L01_004783E0 */

/* localdecomp:start func_L01_00478450 */
extern void gui_model_set_frame(f32);
/* Sets a GUI model element's frame to value / max (at most 1, and 0 for a negative max) times
   the full frame. */
void gui_model_set_bar_frame(s32 element_id, s32 value, s32 max, f32 full_frame) {
    f32 ratio;
    if (max == 0) {
        max = 1;
    }
    if (max > 0) {
        ratio = (f32)value / (f32)max;
    } else {
        ratio = 0.0f;
    }
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    gui_model_set_frame(full_frame * ratio);
}
/* localdecomp:end func_L01_00478450 */

/* localdecomp:start func_L01_004784C0 */
typedef struct {
    u8 kind;
    u8 level;
    u8 pad[0x66];
    s32 xp;
    u8 tail[0xF0-0x6C];
} WeaponXpRow;
extern u8 item_weapon_rows[];
extern u8 weapon_table_l01[];
extern s32 item_xp[];
extern void gui_element_set_bar_width_004784C0(s32, s32, s32, f32, f32);
/* Sizes a weapon's XP bar: the XP gathered in its current level over what the level needs, or
   full when the row has no XP target. */
void hud_weapon_xp_bar_set(s32 item,s32 element_id,f32 width,f32 height) {
    extern s32 weapon_set_level(s32,s32);
    u8 *item_row = item_weapon_rows+item;
    WeaponXpRow *rows=(WeaponXpRow *)weapon_table_l01;
    s32 previous_total;
    s32 level_total;
    if (rows[*item_row].xp>0) {
        previous_total=0;
        if (rows[*item_row].level) {
            previous_total=rows[*item_row].level;
            weapon_set_level(item,previous_total-1);
            level_total=rows[*item_row].xp;
            weapon_set_level(item,previous_total);
            previous_total=level_total;
        }
        gui_element_set_bar_width_004784C0(element_id,(item_xp[item]>>5)-previous_total,rows[*item_row].xp-previous_total,width,height);
    } else {
        gui_element_set_bar_width_004784C0(element_id,1,1,width,height);
    }
}
/* localdecomp:end func_L01_004784C0 */

/* localdecomp:start func_L01_004785E8 */
typedef struct { u8 pad[4648]; s32 item_in_hand; u8 pad2[9700 - 4652]; u8 body_kind; } S474;
extern S474 hero;
/* Returns the item in the hero's hand, or 0 when it is the wrench or the hero is not in
   Ratchet's body. */
s32 hud_held_weapon(void) {
    S474 *hero_block = &hero;
    s32 item = hero_block->item_in_hand;
    if (item == 9) item = 0;
    if (hero_block->body_kind) item = 0;
    return item;
}
/* localdecomp:end func_L01_004785E8 */

/* localdecomp:start func_L01_00478608 */
extern u8 gui_manager_l01[];
extern u8 gui_pool_0_buffer[], gui_pool_1_buffer[];
extern s32 level_current;
__asm__(".extern D_001D545C, 4");
/* Sets up the GUI: its handler tables, screen metrics, page, object table and two memory pools
   and, outside Vid-Comic levels, the four HUD screens. Returns 1 when both pools were set up. */
s32 gui_setup(void)
{
    extern void func_L01_004CB540_00478608(s32);
    extern void gui_handlers_register(void);
    extern void gui_screen_metrics_setup(s32);
    extern void *gui_manager_init();
    extern void *gui_context_get(s32);
    extern void gui_page_init(void *, s32);
    extern void gui_manager_add_page(void *, s32, void *);
    extern void *icon_source_get(void);
    extern void *image_loader_get(s32);
    extern void *image_source_get(void);
    extern void *image_unpacker_get(s32);
    extern void gui_manager_set_image_source(void *, s32, void *);
    extern s32 gui_manager_init_pool(void *, s32, s32, void *, s32);
    extern void gui_manager_select_page(void *, s32);
    extern s32 is_vidcomic_level(s32);
    extern void *hud_bolts_screen(s32);
    extern void *hud_health_screen(s32);
    extern void *hud_weapon_screen(s32);
    extern void *hud_gauges_screen(void);
    extern void gui_screen_reset_state(void *);
    extern void gui_screen_open(void *);
    s32 ok = 1;
    s32 i, r;
    u8 *gui;
    void *manager;
    func_L01_004CB540_00478608(1);
    gui_handlers_register();
    gui_screen_metrics_setup(1);
    gui_manager_init();
    gui = gui_manager_l01;
    if (*(s32 *)(gui + 4) != 0) {
        manager = gui;
    } else {
        manager = gui_manager_init();
    }
    for (i = 0; i < 1; i++) {
        gui_page_init(gui_context_get(i), i);
        gui_manager_add_page(manager, i, gui_context_get(i));
    }
    gui_manager_set_image_source(manager, 0, icon_source_get());
    gui_manager_set_image_source(manager, 1, image_loader_get(0));
    gui_manager_set_image_source(manager, 2, image_loader_get(1));
    gui_manager_set_image_source(manager, 3, image_loader_get(2));
    gui_manager_set_image_source(manager, 4, image_loader_get(3));
    gui_manager_set_image_source(manager, 5, image_source_get());
    gui_manager_set_image_source(manager, 6, image_unpacker_get(0));
    gui_manager_set_image_source(manager, 7, image_unpacker_get(1));
    gui_manager_set_image_source(manager, 8, image_unpacker_get(1));
    gui_manager_set_image_source(manager, 9, image_unpacker_get(1));
    r = gui_manager_init_pool(manager, 0, 0x400, gui_pool_0_buffer, 16);
    ok = (ok != 0) & (r != 0);
    r = gui_manager_init_pool(manager, 1, 0x12000, gui_pool_1_buffer, 100);
    ok = (ok != 0) & (r != 0);
    gui_manager_select_page(manager, 0);
    if (!is_vidcomic_level(level_current)) {
        gui_screen_reset_state(hud_bolts_screen(0));
        gui_screen_reset_state(hud_health_screen(0));
        gui_screen_reset_state(hud_weapon_screen(0));
        gui_screen_reset_state(hud_gauges_screen());
        gui_screen_open(hud_bolts_screen(0));
        gui_screen_open(hud_health_screen(0));
        gui_screen_open(hud_weapon_screen(0));
        gui_screen_open(hud_gauges_screen());
    }
    return ok;
}
/* localdecomp:end func_L01_00478608 */

/* localdecomp:start func_L01_00478898 */
extern void gui_sources_update(void);
extern void *gui_manager_init();

extern void gui_manager_update_image_sources(void *);
extern u8 gui_manager_l01[];
 
/* Calls the method at vtable offset 0x10 of every object in the GUI manager's object table. */
void gui_sources_update(void) {
    void *manager = gui_manager_l01;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = gui_manager_init();
    }
    gui_manager_update_image_sources(manager);
}
/* localdecomp:end func_L01_00478898 */

/* localdecomp:start func_L01_004788D0 */
typedef struct {
    u8 pad0[0x38];
    u16 icon;       /* 0x38 */
    u8 pad3A[0x8A - 0x3A];
    u16 max_ammo;   /* 0x8A */
    u8 pad8C[0xF0 - 0x8C];
} WeaponHudRow;
typedef struct {
    u8 pad0[0x14];
    s32 recent_weapons[2]; /* 0x14: recent_guns[1] and [2] */
} RecentGunsBlock;
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D8048, 1");
__asm__(".extern D_L01_001D8049, 1");
extern u8 hud_weapon_fill_skip_once;
extern u8 hud_update_suppressed;
extern s32 game_mode_current;       /* no size hint: Ps2EeAs reads it with `lui` */
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern s32 player_bolts[];
extern u8 weapon_table_l01[];
extern u8 gui_manager_l01[];
extern s32 gui_context_select(void);   /* its (unused) result keeps $v0 busy: the next temporary is $v1 */
extern void *gui_manager_init();
extern s32 gui_manager_update(void *);
extern void *gui_page_element_sweep(s32);
extern void gui_sweep_step(void *, s32);
extern s32 hud_held_weapon(void);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text(s32, s32);
extern void hud_weapon_xp_update(s32);
extern void hud_weapon_show(s32);

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } GuiManagerHead;

/* hud_weapon_fill: each gameplay frame with a hand item other than the wrench: its icon,
   recent_guns[1] and [2] smaller, the ammo, the XP bar and V label; keeps the weapon HUD
   up for 20 more frames. The game block's address is written at each read (a pointer local
   would tie the recent gun to its register). */
void hud_weapon_fill(void) {
    GuiManagerHead *group;
    GuiManagerHead *list;
    s32 item;

    if (hud_update_suppressed != 0) {
        return;
    }
    gui_context_select();
    list = (GuiManagerHead *)gui_manager_l01;
    if (list->x4) group = list;
    else group = gui_manager_init(list);
    gui_manager_update(group);
    if (game_mode_current != 5 && hud_weapon_fill_skip_once == 0) {
        item = hud_held_weapon();
        if (item != 0) {
            hud_weapon_icon_set(((WeaponHudRow *)weapon_table_l01)[item_weapon_rows[item]].icon, 0);
            if (((RecentGunsBlock *)player_bolts)->recent_weapons[0] != 0) {
                hud_weapon_icon_set(((WeaponHudRow *)weapon_table_l01)[item_weapon_rows[((RecentGunsBlock *)player_bolts)->recent_weapons[0]]].icon, 1);
            } else {
                hud_weapon_icon_set(0, 1);
            }
            if (((RecentGunsBlock *)player_bolts)->recent_weapons[1] != 0) {
                hud_weapon_icon_set(((WeaponHudRow *)weapon_table_l01)[item_weapon_rows[((RecentGunsBlock *)player_bolts)->recent_weapons[1]]].icon, 2);
            } else {
                hud_weapon_icon_set(0, 2);
            }
            hud_weapon_ammo_text(item_ammo[item], ((WeaponHudRow *)weapon_table_l01)[item_weapon_rows[item]].max_ammo);
            hud_weapon_xp_update(item);
            hud_weapon_show(8);
        }
    }
    hud_weapon_fill_skip_once = 0;
    gui_sweep_step(gui_page_element_sweep(0), 20);
}
/* localdecomp:end func_L01_004788D0 */

/* localdecomp:start func_L01_00478AA0 */
extern void gui_run_callbacks_before_draw(void);
extern void *gui_manager_init();

extern void gui_manager_run_deferred_calls(void *);
extern u8 gui_manager_l01[];
 
/* Runs and clears the callbacks queued at +0x64 of the GUI manager's data. */
void gui_run_callbacks_before_draw(void) {
    void *manager = gui_manager_l01;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = gui_manager_init();
    }
    gui_manager_run_deferred_calls(manager);
}
/* localdecomp:end func_L01_00478AA0 */

/* localdecomp:start func_L01_00478AD8 */
extern void gui_run_callbacks_after_draw(void);
extern void *gui_manager_init();

extern void gui_manager_run_deferred_calls_2(void *);
extern u8 gui_manager_l01[];
 
/* Runs and clears the callbacks queued at +0x50 of the GUI manager's data. */
void gui_run_callbacks_after_draw(void) {
    void *manager = gui_manager_l01;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = gui_manager_init();
    }
    gui_manager_run_deferred_calls_2(manager);
}
/* localdecomp:end func_L01_00478AD8 */
