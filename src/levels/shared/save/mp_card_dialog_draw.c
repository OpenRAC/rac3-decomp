#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E31D8 */
extern s32 card_dialog_state_mp;
typedef struct { s32 w; s32 h; s32 x; s32 y; } ScreenLayout;
extern ScreenLayout screen_width_l39 __attribute__((section(".sdata")));
extern u8 D_L39_002429AC;
extern u8 memcard_load_requested_mp;
extern char D_L39_00243A00[];
extern char card_dialog_message_format_mp[];
extern char card_dialog_message_buffer_mp[];
extern u8 D_L39_002429AD;
extern char *text_get(s32);
extern s32 mp_sprintf(char *, char *, ...);
extern void font_draw_string(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* Draws the memory card dialog for the current state: a message and up to two button prompts. */
void mp_card_dialog_draw(void) {
    char *message = D_L39_00243A00;
    char *prompt = 0;
    s32 visible = 1;
    char *second_prompt = 0;
    switch (card_dialog_state_mp) {
    case 8:
        prompt = text_get(0x8E3);
        second_prompt = text_get(0x8DF);
        message = text_get(0x1A3);
        break;
    case 14:
        if (memcard_load_requested_mp != 0) {
            message = text_get(0x196);
            prompt = text_get(0x11E8);
            break;
        }
    case 15:
        prompt = text_get(0x8E3);
        second_prompt = text_get(0x8DF);
        message = text_get(0x1A0);
        break;
    case 12: case 13: case 31: case 32:
        message = text_get(0x1AF);
        break;
    case 9: case 10:
        message = text_get(0x1AD);
        break;
    case 16: case 17:
        message = text_get(0x1AE);
        break;
    case 25: case 29:
        message = text_get(0x1AB);
        break;
    case 23: case 30:
        message = text_get(0x1AC);
        break;
    case 19:
        message = text_get(0x1B0);
        prompt = text_get(0x8DE);
        break;
    case 20:
        message = text_get(0x1B2);
        prompt = text_get(0x8DE);
        break;
    case 3:
        message = text_get(0x194);
        break;
    case 21:
        if (memcard_load_requested_mp != 0) {
            message = text_get(0x196);
            prompt = text_get(0x11E8);
            break;
        }
        if (D_L39_002429AC != 0) {
            mp_sprintf(card_dialog_message_buffer_mp, card_dialog_message_format_mp, text_get(0x199), 1, 1, text_get(0x19A));
            message = card_dialog_message_buffer_mp;
            prompt = text_get(0x8E2);
            second_prompt = text_get(0x8DF);
        } else {
            message = text_get(0x199);
            prompt = text_get(0x11E8);
        }
        break;
    case 24:
        message = text_get(0x1B2);
        prompt = text_get(0x8DE);
        break;
    case 22:
        message = text_get(0x1B1);
        prompt = text_get(0x8DE);
        break;
    case 27:
        prompt = text_get(0x8E2);
        second_prompt = text_get(0x8DF);
        mp_sprintf(card_dialog_message_buffer_mp, card_dialog_message_format_mp, text_get(0x1A2), 1, 1, text_get(0x11E8));
        message = card_dialog_message_buffer_mp;
        break;
    case 26:
        prompt = text_get(0x8E2);
        second_prompt = text_get(0x8DF);
        message = text_get(0x1A5);
        break;
    case 4: case 5: case 6:
        if (D_L39_002429AC != 0 && memcard_load_requested_mp == 0) {
            prompt = text_get(0x8E2);
            second_prompt = text_get(0x8DF);
            message = text_get(0x19C);
        } else if (D_L39_002429AD != 0) {
            prompt = text_get(0x8E2);
            message = text_get(0x19C);
        } else {
            if (memcard_load_requested_mp != 0) {
                message = text_get(0x196);
            } else {
                message = text_get(0x19E);
            }
            prompt = text_get(0x11E8);
        }
        break;
    case 7:
        message = text_get(0x196);
        prompt = text_get(0x11E8);
        break;
    default:
        visible = 0;
        break;
    }
    if (visible) {
        if (message != 0) font_draw_string((f32)screen_width_l39.x, (f32)screen_width_l39.y, 0x8066CCFF, message, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (prompt != 0) font_draw_string((f32)(screen_width_l39.x - 100), (f32)(screen_width_l39.y + 70), 0x8066CCFF, prompt, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (second_prompt != 0) font_draw_string((f32)(screen_width_l39.x + 100), (f32)(screen_width_l39.y + 70), 0x8066CCFF, second_prompt, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_005E31D8 */

/* localdecomp:start func_L39_005E3618 */
/* from frontbin's `card_message_handle_input` (src/frontbin/3B3E60.c) */
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, rest:21; } CardDialogFlagBits;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } CardDialogPad;
typedef struct { u8 pad0[8]; s32 f8; u8 pad0c[4]; s32 f10; } CardDialogMemcard;
extern s32 card_dialog_state_mp;
extern CardDialogFlagBits card_dialog_flags_mp;
extern s32 D_001D82DC_sda;
extern u8 D_L39_002429AC;
extern u8 D_L39_002429AD;
extern u8 memcard_load_requested_mp;
extern CardDialogPad *mp_active_pad;
extern CardDialogMemcard mp_memcard_block;
extern s32 game_mode_pop_mp(s32, s32);
extern s32 save_request_create(s32, s32);
extern void func_L01_003F19B0_005E3618(void);
extern void mp_l39_request_first_level(void);
__asm__(".extern D_001D82DC_sda, 4");
/* Handles button presses for the memory card dialog according to its state, updating the dialog
   flags, moving on to the next step or closing it. */
void mp_card_dialog_input(void) {
    u32 buttons;
    switch (card_dialog_state_mp) {
    case 3:
        if (mp_active_pad->f1A4 & 0x40) {
            card_dialog_flags_mp.b0 = 0;
            D_001D82DC_sda++;
        }
        break;
    case 8:
        buttons = mp_active_pad->f1A4;
        if (buttons & 0x20) {
            card_dialog_flags_mp.b3 = 1;
        } else if (buttons & 0x10) {
            if (D_L39_002429AD) { mp_l39_request_first_level(); break; }
            card_dialog_flags_mp.b5 = 1;
            card_dialog_flags_mp.b1 = 0;
            card_dialog_flags_mp.b2 = 0;
            if (D_L39_002429AC == 0) game_mode_pop_mp(6, 0);
        }
        break;
    case 15:
        buttons = mp_active_pad->f1A4;
        if (buttons & 0x20) {
            save_request_create(0, 0);
        } else if (buttons & 0x10) {
            if (D_L39_002429AD) { mp_l39_request_first_level(); break; }
            card_dialog_flags_mp.b5 = 1;
            card_dialog_flags_mp.b1 = 0;
            card_dialog_flags_mp.b2 = 0;
            if (D_L39_002429AC == 0) D_001D82DC_sda++;
        }
        break;
    case 22:
        if (mp_active_pad->f1A4 & 0x40) {
            card_dialog_flags_mp.b6 = 0;
            card_dialog_flags_mp.b10 = 0;
            card_dialog_flags_mp.b1 = 0;
            card_dialog_flags_mp.b2 = 0;
            if (D_L39_002429AC == 0) D_001D82DC_sda++; else D_001D82DC_sda++;
        }
        break;
    case 19: case 20: case 24: {
        CardDialogMemcard *memcard = &mp_memcard_block;
        if (memcard->f8 != 2) { mp_l39_request_first_level(); break; }
        if (memcard->f10 == 0) card_dialog_state_mp = 11;
        else if (memcard->f10 == -1) { memcard->f10 = 0; card_dialog_state_mp = 11; }
        else if (memcard->f10 == -2) card_dialog_state_mp = 7;
        else card_dialog_state_mp = 14;
        D_001D82DC_sda++;
        break;
    }
    case 14:
        if (memcard_load_requested_mp == 0) break;
    case 4: case 5: case 7:
        if (mp_active_pad->f1A4 & 0x40) {
            card_dialog_flags_mp.b1 = 0;
            card_dialog_flags_mp.b2 = 0;
            D_001D82DC_sda++;
        }
        break;
    case 21:
        if (D_L39_002429AC != 0 && memcard_load_requested_mp == 0) {
            if (mp_active_pad->f1A4 & 0x40) {
                func_L01_003F19B0_005E3618();
                card_dialog_flags_mp.b1 = 0;
                card_dialog_flags_mp.b2 = 0;
                card_dialog_flags_mp.b5 = 1;
                mp_l39_request_first_level();
            }
        } else if (D_L39_002429AD) {
            if (mp_active_pad->f1A4 & 0x40) mp_l39_request_first_level();
        } else if (mp_active_pad->f1A4 & 0x40) {
            card_dialog_flags_mp.b1 = 0;
            card_dialog_flags_mp.b2 = 0;
            D_001D82DC_sda++;
        }
        break;
    case 26: case 27:
        buttons = mp_active_pad->f1A4;
        if (buttons & 0x40) {
            func_L01_003F19B0_005E3618();
            card_dialog_flags_mp.b1 = 0;
            card_dialog_flags_mp.b2 = 0;
            card_dialog_flags_mp.b5 = 1;
            mp_l39_request_first_level();
        } else if (buttons & 0x10) {
            card_dialog_flags_mp.b5 = 1;
            D_001D82DC_sda++;
        }
        break;
    case 6:
        if (D_L39_002429AC != 0) {
            if (memcard_load_requested_mp == 0) {
                if (mp_active_pad->f1A4 & 0x40) {
                    func_L01_003F19B0_005E3618();
                    card_dialog_flags_mp.b1 = 0;
                    card_dialog_flags_mp.b2 = 0;
                    mp_l39_request_first_level();
                }
                if (mp_active_pad->f1A4 & 0x10) {
                    card_dialog_flags_mp.b5 = 1;
                    card_dialog_flags_mp.b1 = 0;
                    card_dialog_flags_mp.b2 = 0;
                    D_001D82DC_sda++;
                }
            } else if (mp_active_pad->f1A4 & 0x40) {
                card_dialog_flags_mp.b5 = 1;
                card_dialog_flags_mp.b1 = 0;
                card_dialog_flags_mp.b2 = 0;
                D_001D82DC_sda++;
            }
        } else if (D_L39_002429AD) {
            if (mp_active_pad->f1A4 & 0x20) mp_l39_request_first_level();
        } else if (mp_active_pad->f1A4 & 0x40) {
            card_dialog_flags_mp.b5 = 1;
            card_dialog_flags_mp.b1 = 0;
            card_dialog_flags_mp.b2 = 0;
            D_001D82DC_sda++;
        }
        break;
    case 1: case 11: case 18:
        if (!card_dialog_flags_mp.b1 && !card_dialog_flags_mp.b2) D_001D82DC_sda++;
        break;
    case 2: case 9: case 10: case 12: case 13: case 16: case 17: case 23: case 25:
    case 28: case 29: case 30: case 31: case 32:
        break;
    }
}
/* localdecomp:end func_L39_005E3618 */
