#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00422480 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D6A40, 4");
__asm__(".extern D_L01_001D6A44, 4");
__asm__(".extern D_L01_001DFCF8, 4");
__asm__(".extern D_001D52FC, 4");
extern s32 quick_select_hold_state;
extern s32 quick_select_hold_delay;
extern s32 quick_select_hold_timer;
extern u8 *hero_pad;
extern u8 quick_select_tap_get(void);
extern void quick_select_tap_clear(void);
extern void quick_select_hold_reset(void);

/* quick_select_hold_update: the ring's hold check. The state (`quick_select_hold_state`) goes 1 -> 2
   with a countdown (`quick_select_hold_timer`) from the hold delay (`quick_select_hold_delay`); in 2 a tap
   cancels, reaching 0 with Triangle held gives 3 (ring ready), letting go gives 0. */
void quick_select_hold_update(void) {
    switch (quick_select_hold_state) {
    case 0: /* idle */
        break;
    case 1:
        quick_select_hold_state = 2;
        quick_select_hold_timer = quick_select_hold_delay;
        break;
    case 2:
        quick_select_hold_timer--;
        if (quick_select_tap_get()) {
            quick_select_tap_clear();
            quick_select_hold_reset();
            return;
        }
        if (quick_select_hold_timer == 0) {
            /* 0x10: Triangle held */
            if (*(s32 *)(hero_pad + 0x1A0) & 0x10) {
                quick_select_hold_state++;
            } else {
                quick_select_hold_state = 0;
            }
        } else if (!(*(s32 *)(hero_pad + 0x1A0) & 0x10)) {
            quick_select_hold_state = 0;
        }
        break;
    }
}
/* localdecomp:end func_L01_00422480 */

LINKER_REMNANT("asm/levels", func_L01_00422538);

/* localdecomp:start func_L01_00422548 */
extern s32 vram_alloc_start[];
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern s32 level_current;
extern s32 D_L01_001D76D8;
extern u8 D_L01_001DFBC0[];
extern u8 moby_class_slots_l01[];
extern u8 moby_class_slot_texture_indices[];
extern u8 D_L01_00200670[];
extern u8 tie_class_slot_table[];
extern u8 tie_class_texture_indices[];
extern u8 D_L01_00243800[];
extern u8 shrub_class_slot_table[];
extern u8 shrub_class_texture_indices[];
extern u8 D_L01_00239DF0[];
extern void disc_callback_install(void);
extern void packet_buffers_set_size(void);
extern void init_memory_slots(void);
extern void fill_words(void *, s32, s32);
extern void screen_params_init(void);
extern void view_projection_setup(void);
extern void pixel_queries_clear(void);
extern void packet_buffers_reset(void);
extern void particle_types_init(void);
extern void install_packet_dma_handlers(void);
extern void moby_groups_reset(void);
extern void give_starting_items(void);
extern void hero_item_grant(s32);
extern void objectives_refresh_all(void);

/* Resets engine state at level start: sound, graphics and memory systems, clears a set of
   tables, gives the starting items and, outside level 0, loads the per-level setup. */
void level_state_reset(void) {
    s32 value;
    s32 level;
    disc_callback_install();
    packet_buffers_set_size();
    init_memory_slots();
    value = vram_alloc_start[0];
    vram_alloc_ptr = value;
    vram_alloc_base = value;
    fill_words(D_L01_001DFBC0, 0x87654321, 16);
    fill_words(moby_class_slots_l01, -1, 8192);
    fill_words(moby_class_slot_texture_indices, -1, 3840);
    fill_words(D_L01_00200670, 0, 240);
    fill_words(tie_class_slot_table, -1, 8192);
    fill_words(tie_class_texture_indices, -1, 2048);
    fill_words(D_L01_00243800, 0, 128);
    fill_words(shrub_class_slot_table, -1, 4096);
    fill_words(shrub_class_texture_indices, -1, 1024);
    fill_words(D_L01_00239DF0, 0, 64);
    screen_params_init();
    view_projection_setup();
    pixel_queries_clear();
    packet_buffers_reset();
    particle_types_init();
    install_packet_dma_handlers();
    moby_groups_reset();
    give_starting_items();
    level = level_current;
    if (level != 0) {
        hero_item_grant(level % 60);
        objectives_refresh_all();
    }
    D_L01_001D76D8 = 0;
}
/* localdecomp:end func_L01_00422548 */

/* localdecomp:start func_L01_004226C8 */
extern u16 vendor_stock[] __attribute__((section(".sdata")));
extern s32 vendor_item_listed(s32 a0);

/* Cleans the vendor's stock list: empties entries for unlisted items or item 0, then closes the
   gaps. Returns 0 if something was removed and no filled entry was moved afterwards, else 1. */
s32 vendor_stock_compact(void) {
    s32 result = 1;
    s32 i;
    s32 k;
    s32 id;
    s32 empty;

    for (i = 0; i < 32; i++) {
        u16 entry = vendor_stock[i];
        if (entry != 0xFFFF) {
            id = entry & 0x3FFF;
            if (vendor_item_listed(id) == 0 || id == 0) {
                vendor_stock[i] = 0xFFFF;
                result = 0;
            }
        }
    }
    for (i = 0, empty = 0xFFFF; i < 32; i++) {
        if (vendor_stock[i] == empty) {
            for (k = i + 1; k < 32; k++) {
                u16 next_entry = vendor_stock[k];
                if (next_entry != 0xFFFF) {
                    result = 1;
                }
                vendor_stock[k - 1] = next_entry;
            }
            vendor_stock[31] = 0xFFFF;
        }
    }
    return result;
}
/* localdecomp:end func_L01_004226C8 */

/* localdecomp:start func_L01_004227D8 */
extern u8 item_owned[];
extern u8 item_new[];
extern s32 equipped_suit;
extern s32 level_current;
extern void item_give(s32 a0);
extern void objectives_refresh_all(void);
extern s32 vendor_stock_compact(void);
extern void vendor_stock_fill(s32 a0);

/* Gives the items every save has (items 23, 6, 36 to 38 and 3, making 23 the equipped suit),
   then cleans and restocks the vendor list for the current level. */
void give_starting_items(void) {
    if (item_owned[23] == 0) {
        item_give(23);
        equipped_suit = 23;
    }
    if (item_owned[6] == 0) {
        item_new[6] = 1;
        item_owned[6] = 1;
        objectives_refresh_all();
    }
    if (item_owned[36] == 0) {
        item_owned[36] = 1;
        item_new[36] = 1;
        objectives_refresh_all();
        item_owned[37] = 1;
        item_new[37] = 1;
        objectives_refresh_all();
        item_new[38] = 1;
        item_owned[38] = 1;
        objectives_refresh_all();
    }
    vendor_stock_compact();
    item_owned[3] = 1;
    item_new[3] = 1;
    objectives_refresh_all();
    vendor_stock_fill(level_current);
}
/* localdecomp:end func_L01_004227D8 */

/* localdecomp:start func_L01_004228B0 */
extern s32 vendor_item_available(s32 i, s32 a);
extern void vendor_stock_add(s32 i);

/* Adds to the vendor's stock every item from 1 to 155 that is on offer on the given level. */
void vendor_stock_fill(s32 level)
{
    s32 i;

    for (i = 0; i < 156; i++) {
        if (vendor_item_available(i, level) && i != 0) {
            vendor_stock_add(i);
        }
    }
}
/* localdecomp:end func_L01_004228B0 */
