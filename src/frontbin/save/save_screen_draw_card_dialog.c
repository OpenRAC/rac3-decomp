#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_draw_card_dialog.h"
#include "structs/globals_ui.h"
#include "structs/render_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void game_reset_to_new(void);
extern s32 save_screen_mode;
extern void challenge_mode_reset(s32);
extern void save_screen_recheck_card(void);
extern s32 save_screen_create_data(void);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void save_screen_handle_card_dialog(void);
extern void save_screen_draw_card_dialog(void);


extern s32 overlay_message_id_003B7FD8;
extern u8 save_card_is_load_003B7FD8;
extern u8 front_end_active_003B7FD8;
extern u8 D_001D5BDD;
extern u16 front_screen_height;
extern char save_dialog_empty_message[];
extern char save_dialog_format[];
extern char save_dialog_text_buffer[];
extern char *text_get_alternate(s32);
extern s32 mem_set(void *, s32, s32);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern void libc_sprintf();
/* localdecomp:start func_003B7FD8 */
extern s32 text_get(s32);
extern void font_select(s32);

/* Draws the card dialog that matches the card state (`overlay_message_id`): a message with up to two
   button labels. States without a message draw nothing. */
void save_screen_draw_card_dialog(void) {
    char *message;
    s32 left_label = 0, right_label = 0, has_dialog = 1;
    OverlayBoxLayout copy, box;
    
    s32 a, b;
    font_select(0);
    message = save_dialog_empty_message;
    switch (overlay_message_id_003B7FD8) {
    case 8:
        left_label = text_get(0x8e3); right_label = text_get(0x8df);
        message = text_get(0x1a3); break;
    case 14:
        if (!save_card_is_load_003B7FD8) break;
        goto msg196;
    case 15:
        left_label = text_get(0x8e3); right_label = text_get(0x8df);
        message = text_get_alternate(0x1a0); break;
    case 33:
        left_label = text_get(0x8e3); right_label = text_get(0x8df);
        message = text_get_alternate(0x1a9); break;
    case 12: case 13: case 31: case 32: message = text_get_alternate(0x1af); break;
    case 9: case 10: message = text_get_alternate(0x1ad); break;
    case 16: case 17: message = text_get_alternate(0x1ae); break;
    case 25: case 29: message = text_get_alternate(0x1ab); break;
    case 23: case 30: message = text_get_alternate(0x1ac); break;
    case 19: message = text_get_alternate(0x1b0); left_label=text_get(0x8de); break;
    case 20: message = text_get_alternate(0x1b2); left_label=text_get(0x8de); break;
    case 3: message = text_get_alternate(0x194); break;
    case 21: {
        if (save_card_is_load_003B7FD8) goto msg196;
        if (front_end_active_003B7FD8) {
            char *dst=save_dialog_text_buffer, *fmt=save_dialog_format;
            libc_sprintf(dst,fmt,text_get(0x199),1,1,text_get(0x19a));
            message=dst;
            left_label=text_get(0x8e2); right_label=text_get(0x8df);
        } else {
            char *dst=save_dialog_text_buffer, *fmt=save_dialog_format;
            libc_sprintf(dst,fmt,text_get_alternate(0x199),1,1,text_get_alternate(0x19a));
            message=dst;
            left_label=text_get(0x8e2);
        }
        break;
    }
    case 24:
        if (front_end_active_003B7FD8) message=text_get_alternate(0x1b2);
        else message=text_get_alternate(0x1b3);
        left_label=text_get(0x8de); break;
    case 22: message=text_get_alternate(0x1b1); left_label=text_get(0x8de); break;
    case 27: {
        char *dst, *fmt;
        left_label=text_get(0x8e2); right_label=text_get(0x8df);
        dst=save_dialog_text_buffer; fmt=save_dialog_format;
        libc_sprintf(dst,fmt,text_get_alternate(0x1a2),1,1,text_get_alternate(0x19a));
            message=dst; break;
    }
    case 26:
        left_label=text_get(0x8e2); right_label=text_get(0x8df);
        message=text_get_alternate(0x1a5); break;
    case 4: case 5: case 6:
        if (front_end_active_003B7FD8 && !save_card_is_load_003B7FD8) {
            left_label=text_get(0x8e2); right_label=text_get(0x8df);
            message=text_get_alternate(0x19c);
        } else if (D_001D5BDD) {
            left_label=text_get(0x8e3); message=text_get_alternate(0x19c);
        } else {
            if (save_card_is_load_003B7FD8) message=text_get_alternate(0x196);
            else message=text_get_alternate(0x19e);
            left_label=text_get(0x197);
        }
        break;
    case 7:
    msg196: message=text_get_alternate(0x196); left_label=text_get(0x197); break;
    default: has_dialog=0; break;
    }
    if (has_dialog) {
        mem_set(&box,0,0x1c);
        box.unk_02=front_screen_height; box.unk_04=0x60; box.unk_06=0x1a0; box.unk_08=0x100;
        box.unk_0A=0x68; box.unk_10=0x10; box.unk_12=1;
        copy=box;
        font_select(1);
        gui_draw_framed_message(&copy,0x8066ccff,message,1,1,-1,0,(void *)left_label,(void *)right_label,0);
    }
}
/* localdecomp:end func_003B7FD8 */

/* localdecomp:start func_003B8430 */
__asm__(".extern D_001D8A40, 4");
__asm__(".extern D_001D8A18, 4");
extern void level_sound_play(s32, s32, s32);
extern s32 save_card_next_step;
extern SaveScreenFlagBits overlay_message_flags;
extern u8 save_card_is_load_003B8430;
extern s32 save_backup_buffer;
extern u8 front_end_active_003B8430;
extern s32 overlay_message_id_003B8430;
extern struct PadPlayer *pad_player;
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
extern s32 save_screen_restore_slot;
extern s32 save_screen_restore_state;
__asm__(".extern save_screen_restore_slot, 4");
extern void save_screen_restore(s32);

/* Handles the buttons of the card dialog. Depending on the card state (`overlay_message_id`) a press
   answers the prompt, starts a card operation, leaves the screen or moves it to another screen
   state (`save_card_next_step`). Triangle (0x10) and Cross (0x40) also play menu sound 4. */
void save_screen_handle_card_dialog(void) {
    s32 t1, t2, t3, t4, t5, t6;

    if (pad_player->pressed2 & ASIA_OR(0x30, 0x50)) {
        level_sound_play(4, 0, 0);
    }
    switch (overlay_message_id_003B8430) {
    case 3:
        if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) {
            overlay_message_flags.unk_00 = 0;
#ifdef VERSION_ASIA
            overlay_message_flags.b10 = 0;
#endif
            save_card_next_step = 5;
        }
        break;
    case 8:
        t1 = pad_player->pressed2;
        if (t1 & 0x20) {
            overlay_message_flags.b3 = 1;
            break;
        }
        if (t1 & 0x10) {
#ifdef VERSION_ASIA
            if (D_001D5BDD != 0) {
                overlay_message_flags.b6 = 0;
                overlay_message_flags.b10 = 0;
                overlay_message_flags.b1 = 0;
                overlay_message_flags.b2 = 0;
                save_card_next_step = 6;
                break;
            }
#else
            if (D_001D5BDD != 0) {
                challenge_mode_reset(-1);
                request_level_1();
                return;
            }
#endif
            save_card_answer_no();
            save_card_clear_requests();
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            if (front_end_active_003B8430 != 0) {
                save_card_next_step = 2;
            } else {
                save_card_next_step = 6;
            }
        }
        break;
    case 15:
        t2 = pad_player->pressed2;
        if (t2 & 0x20) {
            save_card_answer_yes();
            return;
        }
        if (!(t2 & 0x10)) break;
        if (D_001D5BDD != 0) {
            if (memory_card_type[0] != 2) {
                challenge_mode_reset(-1);
                request_level_1();
                return;
            }
            save_card_next_step = 6;
            break;
        }
        if (front_end_active_003B8430 != 0) {
            save_card_next_step = 5;
        } else {
            save_card_next_step = 6;
            save_card_clear_requests();
        }
        save_card_answer_no();
        return;
    case ASIA_OR(31, 33):
        t3 = pad_player->pressed2;
        if (t3 & 0x20) {
            save_card_answer_yes();
            return;
        }
        if (!(t3 & 0x10)) return;
        save_card_answer_no();
        save_card_clear_requests();
        if (D_001D5BDD != 0) {
#ifdef VERSION_ASIA
            save_screen_restore(save_screen_restore_slot);
#else
            save_data_restore(save_backup_buffer);
#endif
            message_screen_preset_clear();
            save_screen_recheck_card();
        }
        return;
    case 22:
        if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) {
            save_card_answer_no();
            save_card_clear_requests();
            save_card_take_trouble_flag();
            overlay_message_flags.b6 = 0;
            overlay_message_flags.b10 = 0;
            if (front_end_active_003B8430 != 0) {
                save_card_next_step = save_card_next_step + 1;
            }
        }
        break;
    case 19:
    case 20:
    case 24:
        if (!(pad_player->pressed2 & ASIA_OR(0x20, 0x40))) break;
#ifdef VERSION_ASIA
        if (D_001D5BDD != 0) {
            overlay_message_flags.b6 = 0;
            overlay_message_flags.b10 = 0;
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            save_card_next_step = 6;
            break;
        }
#else
        if (D_001D5BDD != 0) return;
#endif
        if (front_end_active_003B8430 != 0) {
            save_card_next_step = 6;
            save_card_clear_requests();
            save_card_dismiss_message();
            return;
        }
        overlay_message_flags.b6 = 0;
        overlay_message_flags.b10 = 0;
        overlay_message_flags.b1 = 0;
        overlay_message_flags.b2 = 0;
        save_card_next_step = 5;
        break;
    case 1:
        if (*(s32 *)&overlay_message_flags & 6) return;
        if (D_001D5BDD != 0) {
            save_card_next_step = 6;
        } else {
            save_card_next_step = 4;
        }
        break;
    case 18:
        if (*(s32 *)&overlay_message_flags & 6) return;
        /* BUG: both branches do the same. */
        if (D_001D5BDD != 0) {
            save_card_next_step = 4;
        } else {
            save_card_next_step = 4;
        }
        break;
    case 14:
        if (save_screen_mode == 2) {
            save_card_request_create(0, 0);
        } else if (save_card_is_load_003B8430 == 0) {
            save_card_next_step = 4;
            break;
        }
    case 4:
#ifdef VERSION_ASIA
        if (D_001D5BDD != 0) save_card_clear_requests();
#endif
    case 5:
    case 7:
#ifdef VERSION_ASIA
        if ((save_screen_mode == 2 || save_screen_mode == 0) && overlay_message_id_003B8430 != 4) {
#else
        if (save_screen_mode == 2 || save_screen_mode == 0) {
#endif
            save_screen_create_data();
        }
        if (!(pad_player->pressed2 & 0x10)) return;
        save_card_answer_no();
        save_card_clear_requests();
        save_card_next_step = 6;
        break;
    case 21:
        if (front_end_active_003B8430 != 0 && save_card_is_load_003B8430 == 0) {
            t4 = pad_player->pressed2;
            if (t4 & ASIA_OR(0x20, 0x40)) {
                game_reset_to_new();
                save_card_answer_yes();
                save_card_clear_requests();
                request_level_1();
                return;
            }
            if (t4 & 0x10) {
                overlay_message_flags.b1 = 0;
                overlay_message_flags.b2 = 0;
                save_card_answer_no();
                save_card_next_step = 6;
            }
            break;
        }
        if (D_001D5BDD != 0) {
            if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) {
                challenge_mode_reset(-1);
                request_level_1();
            }
            return;
        }
        t5 = pad_player->pressed2;
        if (((t5 & ASIA_OR(0x20, 0x40)) && save_card_is_load_003B8430 == 0) || ((t5 & 0x10) && save_card_is_load_003B8430 != 0)) {
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            save_card_next_step = 6;
        }
        break;
    case 26:
    case 27:
        t6 = pad_player->pressed2;
        if (t6 & ASIA_OR(0x20, 0x40)) {
            game_reset_to_new();
            save_card_answer_yes();
            save_card_clear_requests();
            request_level_1();
            return;
        }
        if (!(t6 & 0x10)) return;
        save_card_answer_no();
        save_card_clear_requests();
        save_card_next_step = 6;
        break;
    case 6:
        if (front_end_active_003B8430 != 0) {
            if (save_card_is_load_003B8430 == 0) {
                if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) {
                    game_reset_to_new();
                    overlay_message_flags.b1 = 0;
                    overlay_message_flags.b2 = 0;
                    save_screen_new_game_done();
                }
                if (!(pad_player->pressed2 & 0x10)) return;
                save_card_answer_no();
                save_card_clear_requests();
                save_card_next_step = 6;
                break;
            }
            if (!(pad_player->pressed2 & 0x10)) return;
            save_card_answer_no();
            save_card_clear_requests();
            save_card_next_step = 6;
            break;
        }
        if (D_001D5BDD != 0) {
            if (!(pad_player->pressed2 & 0x20)) return;
            challenge_mode_reset(-1);
            request_level_1();
            return;
        }
        if (!(pad_player->pressed2 & 0x10)) return;
        save_card_answer_no();
        save_card_clear_requests();
        save_card_next_step = 6;
        break;
    case 11:
        if (*(s32 *)&overlay_message_flags & 6) return;
        save_card_next_step = 5;
        break;
    }
}
/* localdecomp:end func_003B8430 */
