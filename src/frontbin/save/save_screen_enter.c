#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_enter.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 save_slot_row_spacing;
extern f32 save_slot_list_top;
extern f32 save_slot_highlight_x;
extern f32 save_slot_highlight_y_offset;
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


typedef struct { u8 p0[0x4954]; s32 f4954; u8 p4958[0x7080 - 0x4958]; u8 f7080[4]; } SaveDiscToc;
extern s32 save_preview_first_buffers[2];
extern s32 save_preview_second_buffers[2];
extern s32 save_preview_pool_blocks[2];
extern u8 front_end_active_003B77A0;
extern SaveDiscToc disc_toc[];
extern s32 save_card_next_step;
extern s32 buffer_pool_take(s32);
extern void *menu_buffer(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern void *image_loader_get(s32);
extern void save_screen_build_frame(void);
extern void save_screen_build_rows(void);
extern void save_slot_actions_assign();
/* localdecomp:start func_003B77A0 */
__asm__(".extern D_001D8A40, 4");
__asm__(".extern D_001D8A20, 8");
__asm__(".extern D_001D8A30, 8");
__asm__(".extern D_001D8B38, 8");
extern void save_screen_alloc_buffers(void);
/* Enter callback of the save slot screen: gives each of the four preview players two buffers,
   builds the screen and sets its state (`save_card_next_step`) to 0. */
void save_screen_enter(void) {
    s32 i;
    s32 block;
    s32 aligned;
    for (i = 0; i < 4; i++) {
        if (front_end_active_003B77A0 != 0) {
            save_preview_first_buffers[i] = (s32)menu_buffer(i * 2);
            save_preview_second_buffers[i] = (s32)menu_buffer(i * 2 + 1);
        } else {
            block = buffer_pool_take(0);
            save_preview_pool_blocks[i] = block;
            aligned = (block + 15) & 0xFFFFFFF0;
            save_preview_first_buffers[i] = aligned;
            aligned = block + 0x8D00;
            aligned = (aligned + 15) & 0xFFFFFFF0;
            save_preview_second_buffers[i] = aligned;
        }
        image_loader_configure(image_loader_get(i), save_preview_first_buffers[i], save_preview_second_buffers[i], disc_toc->f4954, (s32)disc_toc->f7080);
    }
    save_screen_alloc_buffers();
    save_screen_build_frame();
    save_screen_build_rows();
    save_slot_actions_assign();
    save_card_next_step = 0;
}
/* localdecomp:end func_003B77A0 */

typedef struct { u8 p[0x1C4]; u32 f1C4; } SaveListPad;
typedef struct { u8 on; u8 pad[7]; } SaveSlotEnabled;
typedef struct { void (*fn)(); s32 pad; } SaveSlotAction;
extern SaveListPad *pad_player;
extern SaveSlotEnabled D_001D8A48_003B78D8[1];
extern SaveSlotAction save_slot_action_handlers[1];
extern s32 save_slot_selected;
extern u8 front_end_active_003B78D8;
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
/* localdecomp:start func_003B78D8 */
/* from boot_elf's func_003B7C90 (its twin), with the cursor stepped in place */
__asm__(".extern D_001D8AB4, 4");
__asm__(".extern D_001D8A48_003B78D8, 8");
__asm__(".extern D_001D5BDC_003B78D8, 1");
__asm__(".extern D_001D8A68, 4");
__asm__(".extern D_001D8A6C, 4");
__asm__(".extern D_001D8A94, 4");
__asm__(".extern D_001D8A98, 4");
extern s32 level_sound_play(s32, s32, s32);
/* Handles input on the save slot list: up and down move to the next selectable slot, Cross runs
   its action, Triangle or Start and Select leave the screen. Also moves and pulses the selection
   highlight. */
void save_screen_handle_input(s32 screen) {
    u32 pressed = pad_player->f1C4;
    s32 tried = 0;
    if (pressed & 0x4000) {
        s32 found = 0;
        do {
            save_slot_selected++;
            if (save_slot_selected >= 4) save_slot_selected = 0;
            if (D_001D8A48_003B78D8[save_slot_selected].on) found = 1;
            tried++;
            if (found) break;
        } while (tried < 4);
        level_sound_play(3, 0, 0);
    } else if (pressed & 0x1000) {
        s32 found = 0;
        do {
            save_slot_selected--;
            if (save_slot_selected < 0) save_slot_selected = 3;
            if (D_001D8A48_003B78D8[save_slot_selected].on) found = 1;
            tried++;
            if (found) break;
        } while (tried < 4);
        level_sound_play(3, 0, 0);
    } else if (pressed & 0x40) {
        SaveSlotEnabled *f = D_001D8A48_003B78D8;
        if (f[save_slot_selected].on) {
            SaveSlotAction *t = save_slot_action_handlers;
            if (t[save_slot_selected].fn) {
                t[save_slot_selected].fn();
                level_sound_play(4, 0, 0);
            }
        }
    } else if (pressed & 0x10) {
        level_sound_play(4, 0, 0);
        if (D_001D5BDD) {
            gui_screen_queue_next(main_menu_screen_get_with_arg());
            gui_screen_stop(screen);
        } else if (front_end_active_003B78D8) {
            gui_screen_queue_next(main_menu_screen());
            gui_screen_stop(screen);
        } else {
            gui_screen_queue_next(gui_empty_screen_ensure(0));
            gui_screen_stop(screen);
        }
    } else if (pressed & 0x900) {
        level_sound_play(4, 0, 0);
        if (D_001D5BDD) {
            gui_screen_queue_next(main_menu_screen_get_with_arg());
            gui_screen_stop(screen);
        } else if (!front_end_active_003B78D8) {
            gui_screen_queue_next(gui_empty_screen_get());
            gui_screen_stop(screen);
        }
    }
    gui_element_set_position_by_id(0x4C0038, save_slot_highlight_x, save_slot_list_top + save_slot_highlight_y_offset + (f32)save_slot_selected * save_slot_row_spacing);
    gui_highlight_step_pulse();
    gui_highlight_apply_pulse(0x4C0038);
}
/* localdecomp:end func_003B78D8 */
