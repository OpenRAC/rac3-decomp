#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/card_message_handle_input.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern s32 front_task_step;
extern void card_message_handle_input(void);

extern u8 save_card_is_load;
extern s32 overlay_message_id;
extern SaveScreenFlagBits overlay_message_flags;
extern u8 front_end_active;
extern u8 D_001D5BDD;
extern struct PadPlayer *pad_player;
extern struct MemoryCardState memory_card_state;
extern s32 save_card_request_create(s32, s32);
extern void game_reset_to_new(void);
extern void request_level_1(void);
/* localdecomp:start func_003B3E60 */
__asm__(".extern D_001D888C, 4");
/* Handles the buttons pressed at the memory card message for the current card state: sets card
   request flags, starts the game without saving, resets to a new game or moves to the next step. */
void card_message_handle_input(void) {
    u32 pressed;
    switch (overlay_message_id) {
    case 3:
        if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) {
            overlay_message_flags.unk_00 = 0;
            front_task_step++;
        }
        break;
    case 8:
        pressed = pad_player->pressed2;
        if (pressed & 0x20) {
            overlay_message_flags.b3 = 1;
        } else if (pressed & 0x10) {
            if (D_001D5BDD) { request_level_1(); break; }
            overlay_message_flags.b5 = 1;
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            if (front_end_active == 0) front_task_step++;
        }
        break;
    case 15:
        pressed = pad_player->pressed2;
        if (pressed & 0x20) {
            save_card_request_create(0, 0);
        } else if (pressed & 0x10) {
            if (D_001D5BDD) { request_level_1(); break; }
            overlay_message_flags.b5 = 1;
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            if (front_end_active == 0) front_task_step++;
        }
        break;
    case 22:
        if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) {
            overlay_message_flags.b6 = 0;
            overlay_message_flags.b10 = 0;
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            /* both arms merge; retail keeps the dead `front_end_active` load */
            if (front_end_active == 0) front_task_step++; else front_task_step++;
        }
        break;
    case 19: case 20: case 24: {
        struct MemoryCardState *card = (struct MemoryCardState *)&memory_card_state;
        if (card->type != 2) { request_level_1(); break; }
        if (card->unk_10 == 0) overlay_message_id = 11;
        else if (card->unk_10 == -1) { card->unk_10 = 0; overlay_message_id = 11; }
        else if (card->unk_10 == -2) overlay_message_id = 7;
        else overlay_message_id = 14;
        front_task_step++;
        break;
    }
    case 14:
        if (save_card_is_load == 0) break;
    case 4: case 5: case 7:
        if (pad_player->pressed2 & 0x10) {
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            front_task_step++;
        }
        break;
    case 21:
        if (front_end_active != 0 && save_card_is_load == 0) {
            pressed = pad_player->pressed2;
            if (pressed & ASIA_OR(0x20, 0x40)) {
                game_reset_to_new();
                overlay_message_flags.b1 = 0;
                overlay_message_flags.b2 = 0;
                overlay_message_flags.b5 = 1;
                request_level_1();
                break;
            }
            if (pressed & 0x10) {
                overlay_message_flags.b1 = 0;
                overlay_message_flags.b2 = 0;
                front_task_step++;
            }
        } else if (D_001D5BDD) {
            if (pad_player->pressed2 & ASIA_OR(0x20, 0x40)) request_level_1();
        } else if (pad_player->pressed2 & 0x10) {
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            front_task_step++;
        }
        break;
    case 26: case 27:
        pressed = pad_player->pressed2;
        if (pressed & ASIA_OR(0x20, 0x40)) {
            game_reset_to_new();
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            overlay_message_flags.b5 = 1;
            request_level_1();
        } else if (pressed & 0x10) {
            overlay_message_flags.b5 = 1;
            front_task_step++;
        }
        break;
    case 6:
        if (front_end_active != 0) {
            if (save_card_is_load == 0 && (pad_player->pressed2 & ASIA_OR(0x20, 0x40))) {
                game_reset_to_new();
                overlay_message_flags.b1 = 0;
                overlay_message_flags.b2 = 0;
                request_level_1();
            }
            if (pad_player->pressed2 & 0x10) {
                overlay_message_flags.b5 = 1;
                overlay_message_flags.b1 = 0;
                overlay_message_flags.b2 = 0;
                front_task_step++;
            }
        } else if (D_001D5BDD) {
            if (pad_player->pressed2 & 0x20) request_level_1();
        } else if (pad_player->pressed2 & 0x10) {
            overlay_message_flags.b5 = 1;
            overlay_message_flags.b1 = 0;
            overlay_message_flags.b2 = 0;
            front_task_step++;
        }
        break;
    case 1: case 11: case 18:
        if (!overlay_message_flags.b1 && !overlay_message_flags.b2) front_task_step++;
        break;
    case 2: case 9: case 10: case 12: case 13: case 16: case 17: case 23: case 25:
    case 28: case 29: case 30:
#ifndef VERSION_ASIA
    case 31: case 32:
#endif
        break;
    }
}
/* localdecomp:end func_003B3E60 */
