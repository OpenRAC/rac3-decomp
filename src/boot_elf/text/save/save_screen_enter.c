#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_screen_enter.h"
#include "structs/pad.h"
#include "structs/save_types.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
extern s32 buffer_pool_take(s32);
extern void level_sound_play(s32, s32, s32);
extern f32 save_row_spacing;
extern f32 save_rows_top;
extern f32 save_highlight_x;
extern f32 save_row_panel_y;

/* localdecomp:start func_003B7B58 */
__asm__(".extern D_001D8A40, 4");
__asm__(".extern D_001D8A20, 8");
__asm__(".extern D_001D8A30, 8");
__asm__(".extern D_001D8B38, 8");
extern s32 save_preview_first_buffers[2];
extern s32 save_preview_second_buffers[2];
extern s32 save_preview_blocks[2];
extern u8 front_end_active_003B7B58;
extern struct DiscToc disc_toc[];
extern s32 save_card_next_step;
extern void *menu_buffer(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern void *image_loader_get(s32);
extern void save_screen_alloc_buffers(void);
extern void save_screen_build_frame(void);
extern void save_screen_build_rows(void);
extern void save_slot_actions_assign();
/* Enter callback of the save slot screen: gives each of the four preview players two buffers,
   builds the screen and sets its state to 0. */
void save_screen_enter(void) {
    s32 i;
    s32 block;
    s32 aligned;
    for (i = 0; i < 4; i++) {
        if (front_end_active_003B7B58 != 0) {
            save_preview_first_buffers[i] = (s32)menu_buffer(i * 2);
            save_preview_second_buffers[i] = (s32)menu_buffer(i * 2 + 1);
        } else {
            block = buffer_pool_take(0);
            save_preview_blocks[i] = block;
            aligned = (block + 15) & 0xFFFFFFF0;
            save_preview_first_buffers[i] = aligned;
            aligned = block + 0x8D00;
            aligned = (aligned + 15) & 0xFFFFFFF0;
            save_preview_second_buffers[i] = aligned;
        }
        image_loader_configure(image_loader_get(i), save_preview_first_buffers[i], save_preview_second_buffers[i], disc_toc->base_sector, (s32)disc_toc->unk_7080);
    }
    save_screen_alloc_buffers();
    save_screen_build_frame();
    save_screen_build_rows();
    save_slot_actions_assign();
    save_card_next_step = 0;
}
/* localdecomp:end func_003B7B58 */

/* localdecomp:start func_003B7C90 */
__asm__(".extern D_001D8AB4, 4");
__asm__(".extern D_001D8A48_003B7C90, 8");
__asm__(".extern D_001D5BDC_003B7C90, 1");
__asm__(".extern D_001D8A68, 4");
__asm__(".extern D_001D8A6C, 4");
__asm__(".extern D_001D8A94, 4");
__asm__(".extern D_001D8A98, 4");
extern struct Pad *hero_pad;
extern SaveSlotActionsAssignView D_001D8A48_003B7C90[1];
extern NewGameKeepProgressView save_slot_action_handlers[1];
extern s32 save_slot_selected;
extern u8 front_end_active_003B7C90;
extern u8 D_001D5BDD;
extern s32 main_menu_screen(void);
extern s32 gui_empty_screen_ensure(s32);
extern s32 main_menu_screen_get_with_arg(void);
extern s32 gui_empty_screen_get(void);
extern void gui_screen_queue_next(s32);
extern void gui_screen_stop(s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern void gui_highlight_step_pulse();
extern void gui_highlight_apply_pulse(s32);
/* Handles input on the save slot list: up and down move to the next selectable slot, Cross runs
   its action, Triangle or Start and Select leave the screen. Also moves and pulses the
   highlight. */
void save_screen_handle_input(s32 screen) {
    u32 pressed = hero_pad->menu_pressed;
    s32 i;
    s32 tried = 0;
    if (pressed & 0x4000) {
        s32 found = 0;
        i = save_slot_selected;
        do {
            i++;
            if (i >= 4) i = 0;
            if (D_001D8A48_003B7C90[i].on) found = 1;
            tried++;
            if (found) break;
        } while (tried < 4);
        save_slot_selected = i;
        ((s32 (*)(s32, s32, s32))level_sound_play)(3, 0, 0);
    } else if (pressed & 0x1000) {
        s32 found = 0;
        i = save_slot_selected;
        do {
            i--;
            { s32 lim = -1; if (i <= lim) i = 3; lim = 0; }
            if (D_001D8A48_003B7C90[i].on) found = 1;
            tried++;
            if (found) break;
        } while (tried < 4);
        save_slot_selected = i;
        ((s32 (*)(s32, s32, s32))level_sound_play)(3, 0, 0);
    } else if (pressed & ASIA_OR(0x20, 0x40)) {
        if (D_001D8A48_003B7C90[save_slot_selected].on) {
            if (save_slot_action_handlers[save_slot_selected].fn) {
                save_slot_action_handlers[save_slot_selected].fn();
                ((s32 (*)(s32, s32, s32))level_sound_play)(4, 0, 0);
            }
        }
    } else if (pressed & 0x10) {
        ((s32 (*)(s32, s32, s32))level_sound_play)(4, 0, 0);
        if (D_001D5BDD) {
            gui_screen_queue_next(main_menu_screen_get_with_arg());
            gui_screen_stop(screen);
        } else if (front_end_active_003B7C90) {
            gui_screen_queue_next(main_menu_screen());
            gui_screen_stop(screen);
        } else {
            gui_screen_queue_next(gui_empty_screen_ensure(0));
            gui_screen_stop(screen);
        }
    } else if (pressed & 0x900) {
        ((s32 (*)(s32, s32, s32))level_sound_play)(4, 0, 0);
        if (D_001D5BDD) {
            gui_screen_queue_next(main_menu_screen_get_with_arg());
            gui_screen_stop(screen);
        } else if (!front_end_active_003B7C90) {
            gui_screen_queue_next(gui_empty_screen_get());
            gui_screen_stop(screen);
        }
    }
    gui_element_set_position_by_id(0x4C0038, save_highlight_x, save_rows_top + save_row_panel_y + (f32)save_slot_selected * save_row_spacing);
    gui_highlight_step_pulse();
    gui_highlight_apply_pulse(0x4C0038);
}
/* localdecomp:end func_003B7C90 */
