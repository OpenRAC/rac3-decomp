#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */
extern s32 front_task_step;
extern struct MemoryCardState memory_card_state;
extern void card_screen_close(void);

/* localdecomp:start func_003B37C8 */
extern void save_card_request_save();
extern void card_save_to_slot_0();
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
/* Front-end task 2: starts the memory card check with `card_save_to_slot_0` (save) as its callback,
   requests screen 4, then finishes. */
void card_screen_save(void) {
    switch (front_task_step) {
    case 0:
        save_card_request_save(card_save_to_slot_0, 0, 0);
    case 1:
        game_mode_push(4, 1, 1, 0, 0);
        front_task_step++;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B37C8 */

/* localdecomp:start func_003B3858 */
extern void save_card_request_overwrite();
/* Front-end task 1: like task 2 (`card_screen_save`), but starts the card check through
   `save_card_request_overwrite`, which also sets flag 0x4000. */
void card_screen_save_overwrite(void) {
    switch (front_task_step) {
    case 0:
        save_card_request_overwrite(card_save_to_slot_0, 0, 0);
    case 1:
        game_mode_push(4, 1, 1, 0, 0);
        front_task_step++;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B3858 */

extern void card_message_handle_input(void);
extern void boot_screen_step_set(s32);
extern s32 card_check_prompt_delay;
extern s32 save_card_step;
/* localdecomp:start func_003B38E8 */
__asm__(".extern D_001D4CE8, 16");
extern void card_save_to_slot_0(void);
extern void save_card_request_save(void (*)(void), s32, s32);
extern void card_message_draw(void);

/* Front-end task 7: starts the memory card check, draws its prompt and accepts button input
   after 30 frames, then calls `boot_screen_step_set`(1) if the prompt state is 1 or 18 and finishes. */
void card_screen_save_with_message(void) {
    switch (front_task_step) {
    case 0:
        save_card_request_save(card_save_to_slot_0, 0, 0);
        card_message_draw();
        card_check_prompt_delay = 30;
        front_task_step++;
        break;
    case 1:
        card_message_draw();
        {
        s32 frames_left = card_check_prompt_delay;
        if (frames_left > 0) {
            frames_left--;
            card_check_prompt_delay = frames_left;
        }
        card_check_prompt_delay = frames_left;
        if (frames_left == 0) {
            card_message_handle_input();
        }
        }
        break;
    case 2:
        if (save_card_step == 1 || save_card_step == 18) {
            boot_screen_step_set(1);
        }
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B38E8 */

/* localdecomp:start func_003B39C8 */
/* Queues memory card operation 0xD for slot 0, unless an operation is already queued. */
void card_load_from_slot_0(void) {
    struct MemoryCardState *card = (struct MemoryCardState *)&memory_card_state;
    s32 operation = card->timer;
    card->save_slot = 0;
    card->job_card2 = 0;
    if (operation < 0) {
        card->job_card = 0;
        card->timer = 0xD;
    }
}
/* localdecomp:end func_003B39C8 */
