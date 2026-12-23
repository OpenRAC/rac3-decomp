#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_screen_enter.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
extern void temp_buffer_set_override(s32);
extern void save_data_build(s32);
extern void buffer_pool_init(s32);
extern s32 buffer_pool_take(s32);
extern s32 save_data_block;
extern s32 save_data_buffer;
extern s32 save_temp_block;
extern s32 save_temp_buffer;
extern s32 save_backup_block;
extern s32 save_backup_buffer;
extern u8 front_end_active[];
extern u8 front_end_active_003B6DB0[];
extern void level_sound_play(s32, s32, s32);
typedef struct { u8 on; u8 pad[7]; } F;
typedef struct { void (*fn)(); s32 pad; } T;
extern s32 save_screen_mode_003B6E78;
extern F D_001D8A48_003B6E78[1];
extern T save_slot_action_handlers[1];
typedef struct { s32 a[7]; } R;
extern R memory_card_state[];
extern void save_slot_new_game();
extern void save_slot_load();
extern void save_slot_save();
extern void save_slot_save_level_1();
extern void save_slot_action_empty();
extern f32 save_row_spacing;
extern f32 save_rows_top;
extern f32 save_name_x;
extern f32 save_name_y;
extern f32 save_date_x;
extern f32 save_date_y;
extern f32 save_time_x;
extern f32 save_time_y;
extern f32 save_bolts_x;
extern f32 save_bolts_y;
extern f32 save_row_icon_y;
extern f32 save_highlight_x;
extern f32 save_row_panel_y;
extern f32 save_picture_left;
extern f32 save_picture_right;
extern f32 save_panel_height;
extern f32 save_picture_panel_width;
extern f32 save_info_panel_width;
extern s32 save_counter_text[2];
extern void save_screen_text_buffers_init(void);
extern void gui_container_create_by_id();
extern s32 save_screen_text_buffer(u32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_container_add_seven(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_four(s32, s32, s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 save_screen_mode_003B7640;
extern s32 text_get();
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_003B7B58 */
typedef struct { u8 p0[0x4954]; s32 f4954; u8 p4958[0x7080 - 0x4958]; u8 f7080[4]; } SaveDiscToc;
__asm__(".extern D_001D8A40, 4");
__asm__(".extern D_001D8A20, 8");
__asm__(".extern D_001D8A30, 8");
__asm__(".extern D_001D8B38, 8");
extern s32 save_preview_first_buffers[2];
extern s32 save_preview_second_buffers[2];
extern s32 save_preview_blocks[2];
extern u8 front_end_active_003B7B58;
extern SaveDiscToc disc_toc[];
extern s32 save_card_next_step;
extern s32 buffer_pool_take(s32);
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
        image_loader_configure(image_loader_get(i), save_preview_first_buffers[i], save_preview_second_buffers[i], disc_toc->f4954, (s32)disc_toc->f7080);
    }
    save_screen_alloc_buffers();
    save_screen_build_frame();
    save_screen_build_rows();
    save_slot_actions_assign();
    save_card_next_step = 0;
}
/* localdecomp:end func_003B7B58 */

/* localdecomp:start func_003B7C90 */
typedef struct { u8 p[0x1C4]; u32 f1C4; } SaveListPad;
typedef struct { u8 on; u8 pad[7]; } SaveSlotEnabled;
typedef struct { void (*fn)(); s32 pad; } SaveSlotAction;
__asm__(".extern D_001D8AB4, 4");
__asm__(".extern D_001D8A48_003B7C90, 8");
__asm__(".extern D_001D5BDC_003B7C90, 1");
__asm__(".extern D_001D8A68, 4");
__asm__(".extern D_001D8A6C, 4");
__asm__(".extern D_001D8A94, 4");
__asm__(".extern D_001D8A98, 4");
extern SaveListPad *hero_pad;
extern SaveSlotEnabled D_001D8A48_003B7C90[1];
extern SaveSlotAction save_slot_action_handlers_003B7C90[1];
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
    u32 pressed = hero_pad->f1C4;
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
    } else if (pressed & 0x40) {
        if (D_001D8A48_003B7C90[save_slot_selected].on) {
            if (save_slot_action_handlers_003B7C90[save_slot_selected].fn) {
                save_slot_action_handlers_003B7C90[save_slot_selected].fn();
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
