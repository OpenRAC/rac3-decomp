#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_save.h"
#include "structs/pad.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void card_message_handle_input(void);
/* --- end of declarations from other files --- */


extern s32 save_card_step;
extern SaveScreenFlagBits save_screen_flags;
extern s32 front_task_step;
extern u8 front_end_active;
extern u8 D_001D5BDD;
extern struct Pad *hero_pad;
extern struct MemoryCardState memory_card_state;
extern s32 save_card_request_create(s32, s32);
extern void game_reset_to_new(void);
extern void request_level_1(void);
/* localdecomp:start func_003B4218 */
/* the copy of `card_message_handle_input` */
__asm__(".extern D_001D888C, 4");
extern u8 save_card_is_load_003B4218_a003B4218 __asm__("D_001D9FA0_003B4218");
/* Handles button presses for the memory card prompt according to its state `save_card_step`: cross
   (0x40), triangle (0x10) or circle (0x20) sets request bits in `save_screen_flags`, moves to the next
   task step or calls `request_level_1`. */
void card_message_handle_input(void) {
    u32 pressed;
    switch (save_card_step) {
    case 3:
        if (hero_pad->pressed & 0x40) {
            save_screen_flags.unk_00 = 0;
            front_task_step++;
        }
        break;
    case 8:
        pressed = hero_pad->pressed;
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
        pressed = hero_pad->pressed;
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
        if (hero_pad->pressed & 0x40) {
            save_screen_flags.b6 = 0;
            save_screen_flags.b10 = 0;
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            /* both arms merge; retail keeps the dead `front_end_active` load */
            if (front_end_active == 0) front_task_step++; else front_task_step++;
        }
        break;
    case 19: case 20: case 24: {
        struct MemoryCardState *card = (struct MemoryCardState *)&memory_card_state;
        if (card->type != 2) { request_level_1(); break; }
        if (card->unk_10 == 0) save_card_step = 11;
        else if (card->unk_10 == -1) { card->unk_10 = 0; save_card_step = 11; }
        else if (card->unk_10 == -2) save_card_step = 7;
        else save_card_step = 14;
        front_task_step++;
        break;
    }
    case 14:
        if (save_card_is_load_003B4218_a003B4218 == 0) break;
    case 4: case 5: case 7:
        if (hero_pad->pressed & 0x10) {
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            front_task_step++;
        }
        break;
    case 21:
        if (front_end_active != 0 && save_card_is_load_003B4218_a003B4218 == 0) {
            pressed = hero_pad->pressed;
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
            if (hero_pad->pressed & 0x40) request_level_1();
        } else if (hero_pad->pressed & 0x10) {
            save_screen_flags.b1 = 0;
            save_screen_flags.b2 = 0;
            front_task_step++;
        }
        break;
    case 26: case 27:
        pressed = hero_pad->pressed;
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
            if (save_card_is_load_003B4218_a003B4218 == 0 && (hero_pad->pressed & 0x40)) {
                game_reset_to_new();
                save_screen_flags.b1 = 0;
                save_screen_flags.b2 = 0;
                request_level_1();
            }
            if (hero_pad->pressed & 0x10) {
                save_screen_flags.b5 = 1;
                save_screen_flags.b1 = 0;
                save_screen_flags.b2 = 0;
                front_task_step++;
            }
        } else if (D_001D5BDD) {
            if (hero_pad->pressed & 0x20) request_level_1();
        } else if (hero_pad->pressed & 0x10) {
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
