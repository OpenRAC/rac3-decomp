#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/save/save_screen_draw_message.h"
#include "structs/pad.h"
#include "structs/save_types.h"
#include "structs/render_types.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void game_reset_to_new(void);
extern void save_screen_restore(s32);
extern void challenge_mode_reset(s32);
extern void save_screen_handle_card_dialog(void);
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
extern s32 save_backup_buffer;
extern void level_sound_play(s32, s32, s32);
extern s32 text_get();
extern s32 save_card_next_step;
extern u8 D_001D5BDD;
extern void save_screen_recheck_card(void);
extern void save_screen_create_data(void);
extern s32 save_screen_mode;
extern void save_screen_draw_card_dialog(void);

extern s32 save_card_step_003B8390;
extern u8 save_card_is_load_003B8390;
extern u8 front_end_active_003B8390;
extern u16 screen_height;
extern char save_dialog_empty_message[];
extern char save_message_format[];
extern char save_message_buffer[];
extern char *text_get_alternate(s32);
extern s32 mem_set(void *, s32, s32);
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
    OverlayBoxLayout layout_copy, layout;
    
    s32 a, b;
    font_select(0);
    text = save_dialog_empty_message;
    switch (save_card_step_003B8390) {
    case 8:
        confirm_label = text_get(0x8e3); cancel_label = text_get(0x8df);
        text = text_get(0x1a3); break;
    case 14:
        if (!save_card_is_load_003B8390) break;
        goto msg196;
    case 15:
        confirm_label = text_get(0x8e3); cancel_label = text_get(0x8df);
        text = text_get_alternate(0x1a0); break;
    case 33:
        confirm_label = text_get(0x8e3); cancel_label = text_get(0x8df);
        text = text_get_alternate(0x1a9); break;
    case 12: case 13: case 31: case 32: text = text_get_alternate(0x1af); break;
    case 9: case 10: text = text_get_alternate(0x1ad); break;
    case 16: case 17: text = text_get_alternate(0x1ae); break;
    case 25: case 29: text = text_get_alternate(0x1ab); break;
    case 23: case 30: text = text_get_alternate(0x1ac); break;
    case 19: text = text_get_alternate(0x1b0); confirm_label=text_get(0x8de); break;
    case 20: text = text_get_alternate(0x1b2); confirm_label=text_get(0x8de); break;
    case 3: text = text_get_alternate(0x194); break;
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
        if (front_end_active_003B8390) text=text_get_alternate(0x1b2);
        else text=text_get_alternate(0x1b3);
        confirm_label=text_get(0x8de); break;
    case 22: text=text_get_alternate(0x1b1); confirm_label=text_get(0x8de); break;
    case 27: {
        char *dst, *fmt;
        confirm_label=text_get(0x8e2); cancel_label=text_get(0x8df);
        dst=save_message_buffer; fmt=save_message_format;
        libc_sprintf(dst,fmt,text_get_alternate(0x1a2),1,1,text_get_alternate(0x19a));
            text=dst; break;
    }
    case 26:
        confirm_label=text_get(0x8e2); cancel_label=text_get(0x8df);
        text=text_get_alternate(0x1a5); break;
    case 4: case 5: case 6:
        if (front_end_active_003B8390 && !save_card_is_load_003B8390) {
            confirm_label=text_get(0x8e2); cancel_label=text_get(0x8df);
            text=text_get_alternate(0x19c);
        } else if (D_001D5BDD) {
            confirm_label=text_get(0x8e3); text=text_get_alternate(0x19c);
        } else {
            if (save_card_is_load_003B8390) text=text_get_alternate(0x196);
            else text=text_get_alternate(0x19e);
            confirm_label=text_get(0x197);
        }
        break;
    case 7:
    msg196: text=text_get_alternate(0x196); confirm_label=text_get(0x197); break;
    default: has_message=0; break;
    }
    if (has_message) {
        mem_set(&layout,0,0x1c);
        layout.unk_02=screen_height; layout.unk_04=0x60; layout.unk_06=0x1a0; layout.unk_08=0x100;
        layout.unk_0A=0x68; layout.unk_10=0x10; layout.unk_12=1;
        layout_copy=layout;
        font_select(1);
        gui_draw_framed_message(&layout_copy,0x8066ccff,text,1,1,-1,0,(void *)confirm_label,(void *)cancel_label,0);
    }
}
/* localdecomp:end func_003B8390 */

/* localdecomp:start func_003B87E8 */
#ifdef VERSION_ASIA
extern void func_003B8DF0(s32);
extern void func_003B6C40(void);
extern void func_0039C6E0(void);
__asm__(".extern D_001D8A40, 4");
__asm__(".extern D_001D8A18, 4");
extern void func_003A5748(s32, s32, s32);
extern s32 save_card_next_step;
extern SaveScreenFlagBits overlay_message_flags;
extern u8 save_card_is_load_003B87E8;
extern s32 save_backup_buffer;
extern u8 front_end_active_003B87E8;
extern s32 overlay_message_id_003B87E8;
extern struct PadPlayer *pad_player;
extern void func_0039C3B8(void);
extern void func_0039C3D0(void);
extern void func_0039C270(void);
extern void save_data_restore(s32);
extern void func_003C1078(void);
extern u8 func_0039C288(void);
extern void func_0039C440(void);
extern s32 func_0039C050(s32, s32);
extern void func_003A9308(void);
extern void func_003B68C8();
extern s32 memory_card_type[];
extern s32 save_screen_restore_slot;
extern s32 save_screen_restore_state;
__asm__(".extern save_screen_restore_slot, 4");
extern void save_screen_restore(s32);

void save_screen_handle_card_dialog(void) {
    s32 t1, t2, t3, t4, t5, t6;

    if (pad_player->pressed2 & ASIA_OR(0x30, 0x50)) {
        func_003A5748(4, 0, 0);
    }
    switch (overlay_message_id_003B87E8) {
    case 3:
        if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) {
            overlay_message_flags.unk_00 = 0;
            overlay_message_flags.b10 = 0;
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
            if (D_001D5BDD != 0) {
                overlay_message_flags.b6 = 0;
                overlay_message_flags.b10 = 0;
                overlay_message_flags.b1 = 0;
                overlay_message_flags.b2 = 0;
                save_card_next_step = 6;
                break;
            }
            func_0039C3B8();
            func_0039C3D0();
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            if (front_end_active_003B87E8 != 0) {
                save_card_next_step = 2;
            } else {
                save_card_next_step = 6;
            }
        }
        break;
    case 15:
        t2 = pad_player->pressed2;
        if (t2 & 0x20) {
            func_0039C270();
            return;
        }
        if (!(t2 & 0x10)) break;
        if (D_001D5BDD != 0) {
            if (memory_card_type[0] != 2) {
                func_003B8DF0(-1);
                func_003A9308();
                return;
            }
            save_card_next_step = 6;
            break;
        }
        if (front_end_active_003B87E8 != 0) {
            save_card_next_step = 5;
        } else {
            save_card_next_step = 6;
            func_0039C3D0();
        }
        func_0039C3B8();
        return;
    case ASIA_OR(31, 33):
        t3 = pad_player->pressed2;
        if (t3 & 0x20) {
            func_0039C270();
            return;
        }
        if (!(t3 & 0x10)) return;
        func_0039C3B8();
        func_0039C3D0();
        if (D_001D5BDD != 0) {
            save_screen_restore(save_screen_restore_slot);
            func_003C1078();
            func_003B6C40();
        }
        return;
    case 22:
        if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) {
            func_0039C3B8();
            func_0039C3D0();
            func_0039C288();
            overlay_message_flags.b6 = 0;
            overlay_message_flags.b10 = 0;
            if (front_end_active_003B87E8 != 0) {
                save_card_next_step = save_card_next_step + 1;
            }
        }
        break;
    case 19:
    case 20:
    case 24:
        if (!(pad_player->pressed2 & ASIA_OR(0x20, 0x40))) break;
        if (D_001D5BDD != 0) {
            overlay_message_flags.b6 = 0;
            overlay_message_flags.b10 = 0;
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            save_card_next_step = 6;
            break;
        }
        if (front_end_active_003B87E8 != 0) {
            save_card_next_step = 6;
            func_0039C3D0();
            func_0039C440();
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
                if (D_001D5BDD != 0) {
            save_card_next_step = 4;
        } else {
            save_card_next_step = 4;
        }
        break;
    case 14:
        if (save_screen_mode == 2) {
            func_0039C050(0, 0);
        } else if (save_card_is_load_003B87E8 == 0) {
            save_card_next_step = 4;
            break;
        }
    case 4:
#ifdef VERSION_ASIA
        if (D_001D5BDD != 0) func_0039C3D0();
#endif
    case 5:
    case 7:
#ifndef VERSION_ASIA
        if (D_001D5BDD != 0) func_0039C3D0();
#endif
        if ((save_screen_mode == 2 || save_screen_mode == 0) && overlay_message_id_003B87E8 != 4) {
            func_003B6C68();
        }
        if (!(pad_player->pressed2 & 0x10)) return;
        func_0039C3B8();
        func_0039C3D0();
        save_card_next_step = 6;
        break;
    case 21:
        if (front_end_active_003B87E8 != 0 && save_card_is_load_003B87E8 == 0) {
            t4 = pad_player->pressed2;
            if (t4 & ASIA_OR(0x20, 0x40)) {
                func_0039C6E0();
                func_0039C270();
                func_0039C3D0();
                func_003A9308();
                return;
            }
            if (t4 & 0x10) {
                overlay_message_flags.b1 = 0;
                overlay_message_flags.b2 = 0;
                func_0039C3B8();
                save_card_next_step = 6;
            }
            break;
        }
        if (D_001D5BDD != 0) {
            if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) {
                func_003B8DF0(-1);
                func_003A9308();
            }
            return;
        }
        t5 = pad_player->pressed2;
        if (((t5 & ASIA_OR(0x20, 0x40)) && save_card_is_load_003B87E8 == 0) || ((t5 & 0x10) && save_card_is_load_003B87E8 != 0)) {
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            save_card_next_step = 6;
        }
        break;
    case 26:
    case 27:
        t6 = pad_player->pressed2;
        if (t6 & ASIA_OR(0x20, 0x40)) {
            func_0039C6E0();
            func_0039C270();
            func_0039C3D0();
            func_003A9308();
            return;
        }
        if (!(t6 & 0x10)) return;
        func_0039C3B8();
        func_0039C3D0();
        save_card_next_step = 6;
        break;
    case 6:
        if (front_end_active_003B87E8 != 0) {
            if (save_card_is_load_003B87E8 == 0) {
                if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) {
                    func_0039C6E0();
                    overlay_message_flags.b1 = 0;
                    overlay_message_flags.b2 = 0;
                    func_003B68C8();
                }
                if (!(pad_player->pressed2 & 0x10)) return;
                func_0039C3B8();
                func_0039C3D0();
                save_card_next_step = 6;
                break;
            }
            if (!(pad_player->pressed2 & 0x10)) return;
            func_0039C3B8();
            func_0039C3D0();
            save_card_next_step = 6;
            break;
        }
        if (D_001D5BDD != 0) {
            if (!(pad_player->pressed2 & 0x20)) return;
            func_003B8DF0(-1);
            func_003A9308();
            return;
        }
        if (!(pad_player->pressed2 & 0x10)) return;
        func_0039C3B8();
        func_0039C3D0();
        save_card_next_step = 6;
        break;
    case 11:
        if (*(s32 *)&overlay_message_flags & 6) return;
        save_card_next_step = 5;
        break;
    }
}
#else
__asm__(".extern D_001D8A40, 4");
__asm__(".extern D_001D8A18, 4");
extern SaveScreenFlagBits save_screen_flags;
extern u8 save_card_is_load_003B87E8;
extern u8 front_end_active_003B87E8;
extern s32 save_card_step_003B87E8;
extern struct Pad *hero_pad;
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

    if (hero_pad->pressed & 0x50) {
        level_sound_play(4, 0, 0);
    }
    switch (save_card_step_003B87E8) {
    case 3:
        if (hero_pad->pressed & 0x40) {
            save_screen_flags.unk_00 = 0;
            save_card_next_step = 5;
        }
        break;
    case 8:
        pressed_8 = hero_pad->pressed;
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
        pressed_15 = hero_pad->pressed;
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
        pressed_33 = hero_pad->pressed;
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
        if (hero_pad->pressed & 0x40) {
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
        if (!(hero_pad->pressed & 0x40)) break;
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
        if (!(hero_pad->pressed & 0x10)) return;
        save_card_answer_no();
        save_card_clear_requests();
        save_card_next_step = 6;
        break;
    case 21:
        if (front_end_active_003B87E8 != 0 && save_card_is_load_003B87E8 == 0) {
            pressed_21 = hero_pad->pressed;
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
            if (hero_pad->pressed & 0x40) {
                challenge_mode_reset(-1);
                request_level_1();
            }
            return;
        }
        pressed_21b = hero_pad->pressed;
        if (((pressed_21b & 0x40) && save_card_is_load_003B87E8 == 0) || ((pressed_21b & 0x10) && save_card_is_load_003B87E8 != 0)) {
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            save_card_next_step = 6;
        }
        break;
    case 26:
    case 27:
        pressed_26 = hero_pad->pressed;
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
                if (hero_pad->pressed & 0x40) {
                    game_reset_to_new();
                    save_screen_flags.b1 = 0;
                    save_screen_flags.b2 = 0;
                    save_screen_new_game_done();
                }
                if (!(hero_pad->pressed & 0x10)) return;
                save_card_answer_no();
                save_card_clear_requests();
                save_card_next_step = 6;
                break;
            }
            if (!(hero_pad->pressed & 0x10)) return;
            save_card_answer_no();
            save_card_clear_requests();
            save_card_next_step = 6;
            break;
        }
        if (D_001D5BDD != 0) {
            if (!(hero_pad->pressed & 0x20)) return;
            challenge_mode_reset(-1);
            request_level_1();
            return;
        }
        if (!(hero_pad->pressed & 0x10)) return;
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
#endif
/* localdecomp:end func_003B87E8 */
