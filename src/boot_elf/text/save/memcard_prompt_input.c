#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/memcard_prompt_input.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef struct { u8 pad0[0x18]; u16 h18; u8 pad1a[0x12E]; s32 f148; u8 pad14c[0x18]; s32 f164; s32 f168; u8 pad16c[8]; s32 f174; } CardMessageCardState;
extern void card_message_handle_input(void);
/* --- end of declarations from other files --- */



extern s32 save_card_step_003B3BF8;
extern u8 save_card_is_load_003B3BF8;
extern u8 front_end_active_003B3BF8;
extern u8 D_001D5BDD_003B3BF8;
extern u8 memcard_prompt_empty_text[];
extern u8 memcard_prompt_format[];
extern s32 text_get();
extern void libc_sprintf();
extern void font_draw_string(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, rest:21; } SaveScreenFlagBits;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } SaveDialogPad;
typedef struct { u8 pad0[8]; s32 f8; u8 pad0c[4]; s32 f10; } CardMessageStatusView;
extern s32 save_card_step;
extern SaveScreenFlagBits save_screen_flags;
extern s32 front_task_step;
extern u8 front_end_active;
extern u8 D_001D5BDD;
extern u8 save_card_is_load_003B3BF8;
extern SaveDialogPad *hero_pad;
extern CardMessageCardState memory_card_state;
extern s32 save_card_request_create(s32, s32);
extern void game_reset_to_new(void);
extern void request_level_1(void);
/* localdecomp:start func_003B4218 */
/* the copy of func_003B3E60 */
__asm__(".extern D_001D888C, 4");
extern u8 save_card_is_load_003B4218_a003B4218 __asm__("D_001D9FA0_003B4218");
/* Handles button presses for the memory card prompt according to its state `save_card_step`: cross
   (0x40), triangle (0x10) or circle (0x20) sets request bits in `save_screen_flags`, moves to the next
   task step or calls `request_level_1`. */
void card_message_handle_input(void) {
    u32 pressed;
    switch (save_card_step) {
    case 3:
        if (hero_pad->f1A4 & 0x40) {
            save_screen_flags.b0 = 0;
            front_task_step++;
        }
        break;
    case 8:
        pressed = hero_pad->f1A4;
        if (pressed & 0x20) {
            save_screen_flags.b3 = 1;
        } else if (pressed & 0x10) {
            if (D_001D5BDD) { request_level_1(); break; }
            save_screen_flags.b5 = 1;
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            if (front_end_active == 0) front_task_step++;
        }
        break;
    case 15:
        pressed = hero_pad->f1A4;
        if (pressed & 0x20) {
            save_card_request_create(0, 0);
        } else if (pressed & 0x10) {
            if (D_001D5BDD) { request_level_1(); break; }
            save_screen_flags.b5 = 1;
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            if (front_end_active == 0) front_task_step++;
        }
        break;
    case 22:
        if (hero_pad->f1A4 & 0x40) {
            save_screen_flags.b6 = 0;
            save_screen_flags.b10 = 0;
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            /* both arms merge; retail keeps the dead `front_end_active` load */
            if (front_end_active == 0) front_task_step++; else front_task_step++;
        }
        break;
    case 19: case 20: case 24: {
        CardMessageStatusView *card = (CardMessageStatusView *)&memory_card_state;
        if (card->f8 != 2) { request_level_1(); break; }
        if (card->f10 == 0) save_card_step = 11;
        else if (card->f10 == -1) { card->f10 = 0; save_card_step = 11; }
        else if (card->f10 == -2) save_card_step = 7;
        else save_card_step = 14;
        front_task_step++;
        break;
    }
    case 14:
        if (save_card_is_load_003B4218_a003B4218 == 0) break;
    case 4: case 5: case 7:
        if (hero_pad->f1A4 & 0x10) {
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            front_task_step++;
        }
        break;
    case 21:
        if (front_end_active != 0 && save_card_is_load_003B4218_a003B4218 == 0) {
            pressed = hero_pad->f1A4;
            if (pressed & 0x40) {
                game_reset_to_new();
                save_screen_flags.b1 = 0;
                save_screen_flags.b2 = 0;
                save_screen_flags.b5 = 1;
                request_level_1();
                break;
            }
            if (pressed & 0x10) {
                save_screen_flags.b1 = 0;
                save_screen_flags.b2 = 0;
                front_task_step++;
            }
        } else if (D_001D5BDD) {
            if (hero_pad->f1A4 & 0x40) request_level_1();
        } else if (hero_pad->f1A4 & 0x10) {
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            front_task_step++;
        }
        break;
    case 26: case 27:
        pressed = hero_pad->f1A4;
        if (pressed & 0x40) {
            game_reset_to_new();
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            save_screen_flags.b5 = 1;
            request_level_1();
        } else if (pressed & 0x10) {
            save_screen_flags.b5 = 1;
            front_task_step++;
        }
        break;
    case 6:
        if (front_end_active != 0) {
            if (save_card_is_load_003B4218_a003B4218 == 0 && (hero_pad->f1A4 & 0x40)) {
                game_reset_to_new();
                save_screen_flags.b1 = 0;
                save_screen_flags.b2 = 0;
                request_level_1();
            }
            if (hero_pad->f1A4 & 0x10) {
                save_screen_flags.b5 = 1;
                save_screen_flags.b1 = 0;
                save_screen_flags.b2 = 0;
                front_task_step++;
            }
        } else if (D_001D5BDD) {
            if (hero_pad->f1A4 & 0x20) request_level_1();
        } else if (hero_pad->f1A4 & 0x10) {
            save_screen_flags.b5 = 1;
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            front_task_step++;
        }
        break;
    case 1: case 11: case 18:
        if (!save_screen_flags.b1 && !save_screen_flags.b2) front_task_step++;
        break;
    case 2: case 9: case 10: case 12: case 13: case 16: case 17: case 23: case 25:
    case 28: case 29: case 30: case 31: case 32:
        break;
    }
}
/* localdecomp:end func_003B4218 */
