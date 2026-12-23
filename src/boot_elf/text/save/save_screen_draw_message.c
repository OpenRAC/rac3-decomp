#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/save/save_screen_draw_message.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void game_reset_to_new(void);
extern void challenge_mode_reset(s32);
extern void save_screen_handle_card_dialog(void);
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
extern SaveListPad *hero_pad_003B7C90;
extern SaveSlotEnabled D_001D8A48_003B7C90[1];
extern SaveSlotAction save_slot_action_handlers_003B7C90[1];
extern s32 save_slot_selected;
extern u8 front_end_active_003B7C90;
extern u8 D_001D5BDD;
extern s32 main_menu_screen_003B7C90(void);
extern s32 gui_empty_screen_ensure(s32);
extern s32 main_menu_screen_get_with_arg(void);
extern s32 gui_empty_screen_get_003B7C90(void);
extern void gui_screen_queue_next_003B7C90(s32);
extern void gui_screen_stop_003B7C90(s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern void gui_highlight_step_pulse();
extern void gui_highlight_apply_pulse(s32);
extern void save_screen_recheck_card(void);
extern void save_screen_create_data(void);
extern void save_screen_create_data_alt(void);
extern s32 save_screen_mode;
extern s8 save_card_is_load;
extern s32 save_card_next_step;
extern s32 save_card_step[];
extern void save_slot_actions_assign(s32);
extern void save_screen_refresh_slots(void);
extern void save_screen_handle_input(s32);
extern s32 save_card_next_step;
extern s32 save_card_step[];
extern s32 save_card_next_step;
extern u8 save_write_started;
extern s32 save_card_step_003B8040;
extern void save_screen_check_ready(void);
extern void save_screen_update_list(s32);
extern void save_screen_start_card_work();
extern void front_end_idle_reset(void);
extern s32 boot_front_end_done;
extern u8 front_end_active_003B8040;
extern u8 D_001D5BDD;
extern void front_end_combo_cooldown_start(void);
extern void *main_menu_screen();
extern void *main_menu_screen_get_with_arg_003B8040();
extern s32 *gui_empty_screen_get();
extern s32 gui_empty_screen_ensure_003B8040();
extern s32 save_screen_request_is(s32);
extern void request_level_change(s32, s32);
extern s32 gui_screen_queue_next();
extern void gui_screen_stop(void *);
extern s32 save_screen_close_requested(void);
extern void save_screen_clear_close_request(void);
typedef struct { s32 p0; void *vt; } SaveGuiObject;
extern s32 save_data_block;
extern s32 save_backup_block;
extern s32 save_temp_block;
extern s32 save_preview_blocks[2];
extern u8 front_end_active[];
extern u8 front_end_active[];
extern u8 front_end_active[];
extern s32 save_card_next_step_g;
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void save_screen_draw_card_dialog(void);
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 save_screen_gui_ready;
extern s32 save_screen_gui[2];
extern void save_screen_enter();
extern void save_screen_exit();
extern void save_screen_update();
extern void save_screen_draw_first(void);
extern void save_screen_draw();

typedef struct {
    s16 f0;
    u16 f2;
    s16 f4, f6, f8, fA, fC, fE;
    s16 f10;
    u16 f12;
    s16 f14, f16, f18, f1A;
} SaveMessageBoxLayout;
extern s32 save_card_step_003B8390;
extern u8 save_card_is_load_003B8390;
extern u8 front_end_active_003B8390;
extern u8 D_001D5BDD;
extern u16 screen_height;
extern char save_dialog_empty_message[];
extern char save_message_format[];
extern char save_message_buffer[];
extern char *text_get_alternate(s32);
extern s32 func_0011A264(void *, s32, s32);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern void libc_sprintf();
/* localdecomp:start func_003B8390 */
extern void font_select(s32);

/* Draws the message box for the current step of the memory card save screen (`save_card_step`): picks
   the body text and the confirm and cancel labels for that step and draws them in a box. Steps
   without a message draw nothing. */
void save_screen_draw_card_dialog(void) {
    char *text;
    s32 confirm_label = 0, cancel_label = 0, has_message = 1;
    SaveMessageBoxLayout layout_copy, layout;
    
    s32 a, b;
    font_select(0);
    text = (char *)save_dialog_empty_message;
    switch (save_card_step_003B8390) {
    case 8:
        confirm_label = text_get(0x8e3); cancel_label = text_get(0x8df);
        text = text_get(0x1a3); break;
    case 14:
        if (!save_card_is_load_003B8390) break;
        goto msg196;
    case 15:
        confirm_label = text_get(0x8e3); cancel_label = text_get(0x8df);
        text = (char *)text_get_alternate(0x1a0); break;
    case 33:
        confirm_label = text_get(0x8e3); cancel_label = text_get(0x8df);
        text = (char *)text_get_alternate(0x1a9); break;
    case 12: case 13: case 31: case 32: text = (char *)text_get_alternate(0x1af); break;
    case 9: case 10: text = (char *)text_get_alternate(0x1ad); break;
    case 16: case 17: text = (char *)text_get_alternate(0x1ae); break;
    case 25: case 29: text = (char *)text_get_alternate(0x1ab); break;
    case 23: case 30: text = (char *)text_get_alternate(0x1ac); break;
    case 19: text = (char *)text_get_alternate(0x1b0); confirm_label=text_get(0x8de); break;
    case 20: text = (char *)text_get_alternate(0x1b2); confirm_label=text_get(0x8de); break;
    case 3: text = (char *)text_get_alternate(0x194); break;
    case 21: {
        if (save_card_is_load_003B8390) goto msg196;
        if (front_end_active_003B8390) {
            char *dst=save_message_buffer, *fmt=save_message_format;
            libc_sprintf(dst,fmt,text_get(0x199),1,1,text_get(0x19a));
            text=dst;
            confirm_label=text_get(0x8e2); cancel_label=text_get(0x8df);
        } else {
            char *dst=save_message_buffer, *fmt=save_message_format;
            libc_sprintf(dst,fmt,text_get_alternate(0x199),1,1,text_get_alternate(0x19a));
            text=dst;
            confirm_label=text_get(0x8e2);
        }
        break;
    }
    case 24:
        if (front_end_active_003B8390) text=(char *)text_get_alternate(0x1b2);
        else text=(char *)text_get_alternate(0x1b3);
        confirm_label=text_get(0x8de); break;
    case 22: text=(char *)text_get_alternate(0x1b1); confirm_label=text_get(0x8de); break;
    case 27: {
        char *dst, *fmt;
        confirm_label=text_get(0x8e2); cancel_label=text_get(0x8df);
        dst=save_message_buffer; fmt=save_message_format;
        libc_sprintf(dst,fmt,text_get_alternate(0x1a2),1,1,text_get_alternate(0x19a));
            text=dst; break;
    }
    case 26:
        confirm_label=text_get(0x8e2); cancel_label=text_get(0x8df);
        text=(char *)text_get_alternate(0x1a5); break;
    case 4: case 5: case 6:
        if (front_end_active_003B8390 && !save_card_is_load_003B8390) {
            confirm_label=text_get(0x8e2); cancel_label=text_get(0x8df);
            text=(char *)text_get_alternate(0x19c);
        } else if (D_001D5BDD) {
            confirm_label=text_get(0x8e3); text=(char *)text_get_alternate(0x19c);
        } else {
            if (save_card_is_load_003B8390) text=(char *)text_get_alternate(0x196);
            else text=(char *)text_get_alternate(0x19e);
            confirm_label=text_get(0x197);
        }
        break;
    case 7:
    msg196: text=(char *)text_get_alternate(0x196); confirm_label=text_get(0x197); break;
    default: has_message=0; break;
    }
    if (has_message) {
        func_0011A264(&layout,0,0x1c);
        layout.f2=screen_height; layout.f4=0x60; layout.f6=0x1a0; layout.f8=0x100;
        layout.fA=0x68; layout.f10=0x10; layout.f12=1;
        layout_copy=layout;
        font_select(1);
        gui_draw_framed_message(&layout_copy,0x8066ccff,(void *)text,1,1,-1,0,(void *)confirm_label,(void *)cancel_label,0);
    }
}
/* localdecomp:end func_003B8390 */

/* localdecomp:start func_003B87E8 */
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, rest:21; } SaveScreenFlagBits;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } SaveDialogPad;
__asm__(".extern D_001D8A40, 4");
__asm__(".extern D_001D8A18, 4");
extern SaveScreenFlagBits save_screen_flags;
extern u8 save_card_is_load_003B87E8;
extern s32 save_backup_buffer;
extern u8 front_end_active_003B87E8;
extern s32 save_card_step_003B87E8;
extern SaveDialogPad *hero_pad_003B87E8;
extern u8 D_001D5BDD;
extern void save_card_answer_no(void);
extern void save_card_clear_requests(void);
extern void save_card_answer_yes(void);
extern void save_data_restore(s32);
extern void message_screen_preset_clear(void);
extern u8 save_card_take_trouble_flag(void);
extern void save_card_dismiss_message(void);
extern s32 save_card_request_create(s32, s32);
extern void request_level_1(void);
extern void save_screen_new_game_done();
extern s32 memory_card_type[];

/* Handles pad input for the current step of the memory card save screen (`save_card_step`): acts on
   cross, circle and triangle, updates the save screen flags (`save_screen_flags`) and picks the next step
   (`save_card_next_step`). Cross or triangle also plays sound 4. */
void save_screen_handle_card_dialog(void) {
    s32 pressed_8, pressed_15, pressed_33, pressed_21, pressed_21b, pressed_26;

    if (hero_pad_003B87E8->f1A4 & 0x50) {
        level_sound_play(4, 0, 0);
    }
    switch (save_card_step_003B87E8) {
    case 3:
        if (hero_pad_003B87E8->f1A4 & 0x40) {
            save_screen_flags.b0 = 0;
            save_card_next_step = 5;
        }
        break;
    case 8:
        pressed_8 = hero_pad_003B87E8->f1A4;
        if (pressed_8 & 0x20) {
            save_screen_flags.b3 = 1;
            break;
        }
        if (pressed_8 & 0x10) {
            if (D_001D5BDD != 0) {
                challenge_mode_reset(-1);
                request_level_1();
                return;
            }
            save_card_answer_no();
            save_card_clear_requests();
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            if (front_end_active_003B87E8 != 0) {
                save_card_next_step = 2;
            } else {
                save_card_next_step = 6;
            }
        }
        break;
    case 15:
        pressed_15 = hero_pad_003B87E8->f1A4;
        if (pressed_15 & 0x20) {
            save_card_answer_yes();
            return;
        }
        if (!(pressed_15 & 0x10)) break;
        if (D_001D5BDD != 0) {
            if (memory_card_type[0] != 2) {
                challenge_mode_reset(-1);
                request_level_1();
                return;
            }
            save_card_next_step = 6;
            break;
        }
        if (front_end_active_003B87E8 != 0) {
            save_card_next_step = 5;
        } else {
            save_card_next_step = 6;
            save_card_clear_requests();
        }
        save_card_answer_no();
        return;
    case 33:
        pressed_33 = hero_pad_003B87E8->f1A4;
        if (pressed_33 & 0x20) {
            save_card_answer_yes();
            return;
        }
        if (!(pressed_33 & 0x10)) return;
        save_card_answer_no();
        save_card_clear_requests();
        if (D_001D5BDD != 0) {
            save_data_restore(save_backup_buffer);
            message_screen_preset_clear();
            save_screen_recheck_card();
        }
        return;
    case 22:
        if (hero_pad_003B87E8->f1A4 & 0x40) {
            save_card_answer_no();
            save_card_clear_requests();
            save_card_take_trouble_flag();
            save_screen_flags.b6 = 0;
            save_screen_flags.b10 = 0;
            if (front_end_active_003B87E8 != 0) {
                save_card_next_step = save_card_next_step + 1;
            }
        }
        break;
    case 19:
    case 20:
    case 24:
        if (!(hero_pad_003B87E8->f1A4 & 0x40)) break;
        if (D_001D5BDD != 0) return;
        if (front_end_active_003B87E8 != 0) {
            save_card_next_step = 6;
            save_card_clear_requests();
            save_card_dismiss_message();
            return;
        }
        save_screen_flags.b6 = 0;
        save_screen_flags.b10 = 0;
        save_screen_flags.b1 = 0;
        save_screen_flags.b2 = 0;
        save_card_next_step = 5;
        break;
    case 1:
        if (*(s32 *)&save_screen_flags & 6) return;
        if (D_001D5BDD != 0) {
            save_card_next_step = 6;
        } else {
            save_card_next_step = 4;
        }
        break;
    case 18:
        if (*(s32 *)&save_screen_flags & 6) return;
        if (D_001D5BDD != 0) {
            save_card_next_step = 4;
        } else {
            save_card_next_step = 4;
        }
        break;
    case 14:
        if (save_screen_mode == 2) {
            save_card_request_create(0, 0);
        } else if (save_card_is_load_003B87E8 == 0) {
            save_card_next_step = 4;
            break;
        }
    case 4:
    case 5:
    case 7:
        if (save_screen_mode == 2 || save_screen_mode == 0) {
            save_screen_create_data();
        }
        if (!(hero_pad_003B87E8->f1A4 & 0x10)) return;
        save_card_answer_no();
        save_card_clear_requests();
        save_card_next_step = 6;
        break;
    case 21:
        if (front_end_active_003B87E8 != 0 && save_card_is_load_003B87E8 == 0) {
            pressed_21 = hero_pad_003B87E8->f1A4;
            if (pressed_21 & 0x40) {
                game_reset_to_new();
                save_card_answer_yes();
                save_card_clear_requests();
                request_level_1();
                return;
            }
            if (pressed_21 & 0x10) {
                save_screen_flags.b1 = 0;
                save_screen_flags.b2 = 0;
                save_card_answer_no();
                save_card_next_step = 6;
            }
            break;
        }
        if (D_001D5BDD != 0) {
            if (hero_pad_003B87E8->f1A4 & 0x40) {
                challenge_mode_reset(-1);
                request_level_1();
            }
            return;
        }
        pressed_21b = hero_pad_003B87E8->f1A4;
        if (((pressed_21b & 0x40) && save_card_is_load_003B87E8 == 0) || ((pressed_21b & 0x10) && save_card_is_load_003B87E8 != 0)) {
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            save_card_next_step = 6;
        }
        break;
    case 26:
    case 27:
        pressed_26 = hero_pad_003B87E8->f1A4;
        if (pressed_26 & 0x40) {
            game_reset_to_new();
            save_card_answer_yes();
            save_card_clear_requests();
            request_level_1();
            return;
        }
        if (!(pressed_26 & 0x10)) return;
        save_card_answer_no();
        save_card_clear_requests();
        save_card_next_step = 6;
        break;
    case 6:
        if (front_end_active_003B87E8 != 0) {
            if (save_card_is_load_003B87E8 == 0) {
                if (hero_pad_003B87E8->f1A4 & 0x40) {
                    game_reset_to_new();
                    save_screen_flags.b1 = 0;
                    save_screen_flags.b2 = 0;
                    save_screen_new_game_done();
                }
                if (!(hero_pad_003B87E8->f1A4 & 0x10)) return;
                save_card_answer_no();
                save_card_clear_requests();
                save_card_next_step = 6;
                break;
            }
            if (!(hero_pad_003B87E8->f1A4 & 0x10)) return;
            save_card_answer_no();
            save_card_clear_requests();
            save_card_next_step = 6;
            break;
        }
        if (D_001D5BDD != 0) {
            if (!(hero_pad_003B87E8->f1A4 & 0x20)) return;
            challenge_mode_reset(-1);
            request_level_1();
            return;
        }
        if (!(hero_pad_003B87E8->f1A4 & 0x10)) return;
        save_card_answer_no();
        save_card_clear_requests();
        save_card_next_step = 6;
        break;
    case 11:
        if (*(s32 *)&save_screen_flags & 6) return;
        save_card_next_step = 5;
        break;
    }
}
/* localdecomp:end func_003B87E8 */
