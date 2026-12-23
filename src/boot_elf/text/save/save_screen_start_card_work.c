#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_screen_start_card_work.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_element_set_visible_by_id(s32 arg0, s32 arg1);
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
extern s32 level_sound_play(s32, s32, s32);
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
typedef struct { u8 p0[0x4954]; s32 f4954; u8 p4958[0x7080 - 0x4958]; u8 f7080[4]; } SaveDiscToc;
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
typedef struct { u8 p[0x1C4]; u32 f1C4; } SaveListPad;
typedef struct { u8 on; u8 pad[7]; } SaveSlotEnabled;
typedef struct { void (*fn)(); s32 pad; } SaveSlotAction;
extern SaveListPad *hero_pad;
extern SaveSlotEnabled D_001D8A48_003B7C90[1];
extern SaveSlotAction save_slot_action_handlers_003B7C90[1];
extern s32 save_slot_selected;
extern u8 front_end_active_003B7C90;
extern u8 D_001D5BDD;
extern void *main_menu_screen(void);
extern void gui_empty_screen_ensure(s32);
extern void main_menu_screen_get_with_arg(void);
extern s32 *gui_empty_screen_get(void);
extern s32 gui_screen_queue_next(s32);
extern void gui_screen_stop(s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern void gui_highlight_step_pulse();
extern void gui_highlight_apply_pulse(s32);

/* localdecomp:start func_003B7ED8 */
extern void save_screen_recheck_card(void);
extern s32 save_screen_create_data(void);
extern s32 save_screen_create_data_alt(void);
extern s32 save_screen_mode;
extern s8 save_card_is_load;
extern s32 save_card_next_step;
extern s32 save_card_step[];
/* Starts the card work the save screen needs, chosen from `save_card_step` and the screen's mode, then
   sets the screen to state 2. */
void save_screen_start_card_work(void) {
    s32 mode = save_screen_mode;
    s32 card_state = save_card_step[0];
    save_card_is_load = (mode == 1);
    if (card_state == 0xB || ((u32)(card_state - 6) < 2U && mode == 1)) {
        save_screen_recheck_card();
    } else if ((u32)(card_state - 6) < 2U) {
        save_screen_create_data();
    } else if (card_state == 0xE && mode != 1 && (mode == 0 || mode == 3)) {
        save_screen_create_data_alt();
    }
    save_card_next_step = 2;
}
/* localdecomp:end func_003B7ED8 */

/* localdecomp:start func_003B7F80 */
extern void save_slot_actions_assign(s32);
extern void save_screen_refresh_slots(void);
extern void save_screen_handle_input(s32);
/* Per-frame work of the slot list state: assigns the slot actions, refreshes the slot texts and
   handles input. */
void save_screen_update_list(s32 screen) {
    save_slot_actions_assign(screen);
    save_screen_refresh_slots();
    save_screen_handle_input(screen);
}
/* localdecomp:end func_003B7F80 */

/* localdecomp:start func_003B7FB8 */
extern s32 save_card_next_step;
extern s32 save_card_step[];
/* In state 0, shows the slot list when `save_card_step` is 1 or 18; otherwise hides it and goes to
   state 1. */
void save_screen_check_ready(void) {
    s32 card_state;

    if (save_card_next_step == 0) {
        card_state = save_card_step[0];
        switch (card_state) {                           /* irregular */
        case 18:
            /* fallthrough */
        case 1:
            gui_element_set_visible_by_id(0x4C003C, 1);
            gui_element_set_visible_by_id(0xD000B, 1);
            return;
        default:
            gui_element_set_visible_by_id(0x4C003C, 0);
            gui_element_set_visible_by_id(0xD000B, 0);
            save_card_next_step = 1;
            break;
        }
    }
}
/* localdecomp:end func_003B7FB8 */
