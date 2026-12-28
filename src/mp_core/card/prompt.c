#include "common.h"
#include "version.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/pad.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_handle_card_prompt(void);
extern void mp_draw_card_prompt(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_card_prompt */
extern s32 mp_card_dialog_state;
typedef struct {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ s32 centerX;
    /* 0x0C */ s32 centerY;
} PromptScreen;
extern PromptScreen mp_screen_width __attribute__((section(".sdata")));
extern u8 mp_front_end_card_prompts;
extern u8 mp_card_load_mode;
extern char mp_default_card_message[];
extern char mp_card_prompt_format[];
extern char mp_card_prompt_text[];
extern u8 mp_card_return_on_cancel;
extern char *mp_get_string(s32);
extern s32 func_00120048(char *, char *, ...);
extern void mp_font_print(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/*
 * Choose localized text for the card worker's current state. Center the message and place up to
 * two response labels below it.
 */
void mp_draw_card_prompt(void) {
    char *message = mp_default_card_message;
    char *leftLabel = 0;
    s32 visible = 1;
    char *rightLabel = 0;
    switch (mp_card_dialog_state) {
    case 8:
        leftLabel = mp_get_string(0x8E3);
        rightLabel = mp_get_string(0x8DF);
        message = mp_get_string(0x1A3);
        break;
    case 14:
        if (mp_card_load_mode != 0) {
            message = mp_get_string(0x196);
            leftLabel = mp_get_string(0x11E8);
            break;
        }
    /* Outside load mode, state 14 shares the two-choice prompt. */
    case 15:
        leftLabel = mp_get_string(0x8E3);
        rightLabel = mp_get_string(0x8DF);
        message = mp_get_string(0x1A0);
        break;
    case 12: case 13: case 31: case 32:
        message = mp_get_string(0x1AF);
        break;
    case 9: case 10:
        message = mp_get_string(0x1AD);
        break;
    case 16: case 17:
        message = mp_get_string(0x1AE);
        break;
    case 25: case 29:
        message = mp_get_string(0x1AB);
        break;
    case 23: case 30:
        message = mp_get_string(0x1AC);
        break;
    case 19:
        message = mp_get_string(0x1B0);
        leftLabel = mp_get_string(0x8DE);
        break;
    case 20:
        message = mp_get_string(0x1B2);
        leftLabel = mp_get_string(0x8DE);
        break;
    case 3:
        message = mp_get_string(0x194);
        break;
    case 21:
        if (mp_card_load_mode != 0) {
            message = mp_get_string(0x196);
            leftLabel = mp_get_string(0x11E8);
            break;
        }
        if (mp_front_end_card_prompts != 0) {
            func_00120048(mp_card_prompt_text, mp_card_prompt_format, mp_get_string(0x199), 1, 1, mp_get_string(0x19A));
            message = mp_card_prompt_text;
            leftLabel = mp_get_string(0x8E2);
            rightLabel = mp_get_string(0x8DF);
        } else {
            message = mp_get_string(0x199);
            leftLabel = mp_get_string(0x11E8);
        }
        break;
    case 24:
        message = mp_get_string(0x1B2);
        leftLabel = mp_get_string(0x8DE);
        break;
    case 22:
        message = mp_get_string(0x1B1);
        leftLabel = mp_get_string(0x8DE);
        break;
    case 27:
        leftLabel = mp_get_string(0x8E2);
        rightLabel = mp_get_string(0x8DF);
        func_00120048(mp_card_prompt_text, mp_card_prompt_format, mp_get_string(0x1A2), 1, 1, mp_get_string(0x11E8));
        message = mp_card_prompt_text;
        break;
    case 26:
        leftLabel = mp_get_string(0x8E2);
        rightLabel = mp_get_string(0x8DF);
        message = mp_get_string(0x1A5);
        break;
    case 4: case 5: case 6:
        if (mp_front_end_card_prompts != 0 && mp_card_load_mode == 0) {
            leftLabel = mp_get_string(0x8E2);
            rightLabel = mp_get_string(0x8DF);
            message = mp_get_string(0x19C);
        } else if (mp_card_return_on_cancel != 0) {
            leftLabel = mp_get_string(0x8E2);
            message = mp_get_string(0x19C);
        } else {
            if (mp_card_load_mode != 0) {
                message = mp_get_string(0x196);
            } else {
                message = mp_get_string(0x19E);
            }
            leftLabel = mp_get_string(0x11E8);
        }
        break;
    case 7:
        message = mp_get_string(0x196);
        leftLabel = mp_get_string(0x11E8);
        break;
    default:
        visible = 0;
        break;
    }
    if (visible) {
        if (message != 0) mp_font_print((f32)mp_screen_width.centerX, (f32)mp_screen_width.centerY, 0x8066CCFF, message, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (leftLabel != 0) mp_font_print((f32)(mp_screen_width.centerX - 100), (f32)(mp_screen_width.centerY + 70), 0x8066CCFF, leftLabel, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (rightLabel != 0) mp_font_print((f32)(mp_screen_width.centerX + 100), (f32)(mp_screen_width.centerY + 70), 0x8066CCFF, rightLabel, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
    }
}
/* localdecomp:end mp_draw_card_prompt */
/* localdecomp:start mp_handle_card_prompt */
#ifdef VERSION_ASIA
extern s32 D_L39_00240578;
extern CardDialogFlagBits card_dialog_flags_mp_us;
extern s32 D_001D8294_sda;
extern u8 D_L39_00242B2C;
extern u8 D_L39_00242B2D;
extern u8 memcard_load_requested_mp_us;
extern struct Pad *mp_active_pad_us;
extern struct MpMemcardBlock mp_memcard_block_us;
extern void game_mode_pop_mp(s32, s32);
extern void save_request_create_us(s32, s32);
extern void mp_card_screen_hook_stub(void);
extern void mp_l39_request_first_level_us(void);
__asm__(".extern D_001D8294_sda, 4");
void mp_handle_card_prompt(void) {
    u32 p;
    switch (D_L39_00240578) {
    case 3:
        if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
            card_dialog_flags_mp_us.unk_00 = 0;
            D_001D8294_sda++;
        }
        break;
    case 8:
        p = mp_active_pad_us->pressed;
        if (p & 0x20) {
            card_dialog_flags_mp_us.b3 = 1;
        } else if (p & 0x10) {
            if (D_L39_00242B2D) { mp_l39_request_first_level_us(); break; }
            card_dialog_flags_mp_us.b5 = 1;
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            if (D_L39_00242B2C == 0) game_mode_pop_mp(6, 0);
        }
        break;
    case 15:
        p = mp_active_pad_us->pressed;
        if (p & 0x20) {
            save_request_create_us(0, 0);
        } else if (p & 0x10) {
            if (D_L39_00242B2D) { mp_l39_request_first_level_us(); break; }
            card_dialog_flags_mp_us.b5 = 1;
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            if (D_L39_00242B2C == 0) D_001D8294_sda++;
        }
        break;
    case 22:
        if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
            card_dialog_flags_mp_us.b6 = 0;
            card_dialog_flags_mp_us.b10 = 0;
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            if (D_L39_00242B2C == 0) D_001D8294_sda++; else D_001D8294_sda++;
        }
        break;
    case 19: case 20: case 24: {
        struct MpMemcardBlock *e = &mp_memcard_block_us;
        if (e->type != 2) { mp_l39_request_first_level_us(); break; }
        if (e->result == 0) D_L39_00240578 = 11;
        else if (e->result == -1) { e->result = 0; D_L39_00240578 = 11; }
        else if (e->result == -2) D_L39_00240578 = 7;
        else D_L39_00240578 = 14;
        D_001D8294_sda++;
        break;
    }
    case 14:
        if (memcard_load_requested_mp_us == 0) break;
    case 4: case 5: case 7:
        if (mp_active_pad_us->pressed & 0x40) {
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            D_001D8294_sda++;
        }
        break;
    case 21:
        if (D_L39_00242B2C != 0 && memcard_load_requested_mp_us == 0) {
            if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                mp_card_screen_hook_stub();
                card_dialog_flags_mp_us.b1 = 0;
                card_dialog_flags_mp_us.b2 = 0;
                card_dialog_flags_mp_us.b5 = 1;
                mp_l39_request_first_level_us();
            }
            else if (mp_active_pad_us->pressed & 0x40) {
                card_dialog_flags_mp_us.b1 = 0;
                card_dialog_flags_mp_us.b2 = 0;
                D_001D8294_sda++;
            }
        } else if (D_L39_00242B2D) {
            if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) mp_l39_request_first_level_us();
        } else if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            D_001D8294_sda++;
        }
        break;
    case 26: case 27:
        p = mp_active_pad_us->pressed;
        if (p & ASIA_OR(0x20, 0x40)) {
            mp_card_screen_hook_stub();
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            card_dialog_flags_mp_us.b5 = 1;
            mp_l39_request_first_level_us();
        } else if (p & 0x10) {
            card_dialog_flags_mp_us.b5 = 1;
            D_001D8294_sda++;
        }
        break;
    case 6:
        if (D_L39_00242B2C != 0) {
            if (memcard_load_requested_mp_us == 0) {
                if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                    mp_card_screen_hook_stub();
                    card_dialog_flags_mp_us.b1 = 0;
                    card_dialog_flags_mp_us.b2 = 0;
                    mp_l39_request_first_level_us();
                }
                if (mp_active_pad_us->pressed & 0x10) {
                    card_dialog_flags_mp_us.b5 = 1;
                    card_dialog_flags_mp_us.b1 = 0;
                    card_dialog_flags_mp_us.b2 = 0;
                    D_001D8294_sda++;
                }
            } else if (mp_active_pad_us->pressed & 0x40) {
                card_dialog_flags_mp_us.b5 = 1;
                card_dialog_flags_mp_us.b1 = 0;
                card_dialog_flags_mp_us.b2 = 0;
                D_001D8294_sda++;
            }
        } else if (D_L39_00242B2D) {
            if (mp_active_pad_us->pressed & 0x20) mp_l39_request_first_level_us();
        } else if (mp_active_pad_us->pressed & 0x40) {
            card_dialog_flags_mp_us.b5 = 1;
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            D_001D8294_sda++;
        }
        break;
    case 1: case 11: case 18:
        if (!card_dialog_flags_mp_us.b1 && !card_dialog_flags_mp_us.b2) D_001D8294_sda++;
        break;
    case 2: case 9: case 10: case 12: case 13: case 16: case 17: case 23: case 25:
    case 28: case 29: case 30:
        break;
    }
}
#else
/* from frontbin's `card_message_handle_input` (src/frontbin/3B3E60.c) */
typedef struct { u32 active:1, saveRequested:1, loadRequested:1, formatConfirmed:1, probeRequested:1, cancel:1, messageActive:1, showSaveError:1, showLoadError:1, transition:1, noticePending:1, reserved:21; } CardDialogFlags;
extern CardDialogFlags mp_card_dialog_flags;
extern s32 mp_card_action_step;
extern struct MpPrimaryPad *mp_primary_pad;
extern struct MpMemcardBlock mp_memcard_block;
extern s32 mp_pop_mode(s32, s32);
extern s32 mp_request_slot_probe(s32, s32);
extern void mp_card_screen_hook_stub(void);
extern void mp_request_first_level(void);
__asm__(".extern mp_card_action_step, 4");
/*
 * Interpret button presses in the current dialog state. Confirm, cancel or retry the card
 * operation and advance the action once the prompt is resolved.
 */
void mp_handle_card_prompt(void) {
    u32 buttons;
    switch (mp_card_dialog_state) {
    case 3:
        if (mp_primary_pad->buttons & 0x40) {
            mp_card_dialog_flags.active = 0;
            mp_card_action_step++;
        }
        break;
    /* Bit 0x20 confirms formatting. Bit 0x10 declines it. */
    case 8:
        buttons = mp_primary_pad->buttons;
        if (buttons & 0x20) {
            mp_card_dialog_flags.formatConfirmed = 1;
        } else if (buttons & 0x10) {
            if (mp_card_return_on_cancel) { mp_request_first_level(); break; }
            mp_card_dialog_flags.cancel = 1;
            mp_card_dialog_flags.saveRequested = 0;
            mp_card_dialog_flags.loadRequested = 0;
            if (mp_front_end_card_prompts == 0) mp_pop_mode(6, 0);
        }
        break;
    case 15:
        buttons = mp_primary_pad->buttons;
        if (buttons & 0x20) {
            mp_request_slot_probe(0, 0);
        } else if (buttons & 0x10) {
            if (mp_card_return_on_cancel) { mp_request_first_level(); break; }
            mp_card_dialog_flags.cancel = 1;
            mp_card_dialog_flags.saveRequested = 0;
            mp_card_dialog_flags.loadRequested = 0;
            if (mp_front_end_card_prompts == 0) mp_card_action_step++;
        }
        break;
    case 22:
        if (mp_primary_pad->buttons & 0x40) {
            mp_card_dialog_flags.messageActive = 0;
            mp_card_dialog_flags.noticePending = 0;
            mp_card_dialog_flags.saveRequested = 0;
            mp_card_dialog_flags.loadRequested = 0;
            if (mp_front_end_card_prompts == 0) mp_card_action_step++; else mp_card_action_step++;
        }
        break;
    case 19: case 20: case 24: {
        struct MpMemcardBlock *card = &mp_memcard_block;
        /* Only a type 2 card can resume the operation here. */
        if (card->type != 2) { mp_request_first_level(); break; }
        if (card->result == 0) mp_card_dialog_state = 11;
        else if (card->result == -1) { card->result = 0; mp_card_dialog_state = 11; }
        else if (card->result == -2) mp_card_dialog_state = 7;
        else mp_card_dialog_state = 14;
        mp_card_action_step++;
        break;
    }
    case 14:
        if (mp_card_load_mode == 0) break;
    case 4: case 5: case 7:
        if (mp_primary_pad->buttons & 0x40) {
            mp_card_dialog_flags.saveRequested = 0;
            mp_card_dialog_flags.loadRequested = 0;
            mp_card_action_step++;
        }
        break;
    case 21:
        if (mp_front_end_card_prompts != 0 && mp_card_load_mode == 0) {
            if (mp_primary_pad->buttons & 0x40) {
                mp_card_screen_hook_stub();
                mp_card_dialog_flags.saveRequested = 0;
                mp_card_dialog_flags.loadRequested = 0;
                mp_card_dialog_flags.cancel = 1;
                mp_request_first_level();
            }
        } else if (mp_card_return_on_cancel) {
            if (mp_primary_pad->buttons & 0x40) mp_request_first_level();
        } else if (mp_primary_pad->buttons & 0x40) {
            mp_card_dialog_flags.saveRequested = 0;
            mp_card_dialog_flags.loadRequested = 0;
            mp_card_action_step++;
        }
        break;
    case 26: case 27:
        buttons = mp_primary_pad->buttons;
        if (buttons & 0x40) {
            mp_card_screen_hook_stub();
            mp_card_dialog_flags.saveRequested = 0;
            mp_card_dialog_flags.loadRequested = 0;
            mp_card_dialog_flags.cancel = 1;
            mp_request_first_level();
        } else if (buttons & 0x10) {
            mp_card_dialog_flags.cancel = 1;
            mp_card_action_step++;
        }
        break;
    case 6:
        if (mp_front_end_card_prompts != 0) {
            if (mp_card_load_mode == 0) {
                if (mp_primary_pad->buttons & 0x40) {
                    mp_card_screen_hook_stub();
                    mp_card_dialog_flags.saveRequested = 0;
                    mp_card_dialog_flags.loadRequested = 0;
                    mp_request_first_level();
                }
                if (mp_primary_pad->buttons & 0x10) {
                    mp_card_dialog_flags.cancel = 1;
                    mp_card_dialog_flags.saveRequested = 0;
                    mp_card_dialog_flags.loadRequested = 0;
                    mp_card_action_step++;
                }
            } else if (mp_primary_pad->buttons & 0x40) {
                mp_card_dialog_flags.cancel = 1;
                mp_card_dialog_flags.saveRequested = 0;
                mp_card_dialog_flags.loadRequested = 0;
                mp_card_action_step++;
            }
        } else if (mp_card_return_on_cancel) {
            if (mp_primary_pad->buttons & 0x20) mp_request_first_level();
        } else if (mp_primary_pad->buttons & 0x40) {
            mp_card_dialog_flags.cancel = 1;
            mp_card_dialog_flags.saveRequested = 0;
            mp_card_dialog_flags.loadRequested = 0;
            mp_card_action_step++;
        }
        break;
    /* Wait for both the save and load requests to clear. */
    case 1: case 11: case 18:
        if (!mp_card_dialog_flags.saveRequested && !mp_card_dialog_flags.loadRequested) mp_card_action_step++;
        break;
    case 2: case 9: case 10: case 12: case 13: case 16: case 17: case 23: case 25:
    case 28: case 29: case 30: case 31: case 32:
        break;
    }
}
#endif
/* localdecomp:end mp_handle_card_prompt */
LINKER_REMNANT("asm/mp_core/remnants", func_0029A4C0);
