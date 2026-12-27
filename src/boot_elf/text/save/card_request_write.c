#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/card_request_write.h"
#include "structs/save_types.h"
#include "structs/globals_save.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void card_request_write(void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */
extern s32 front_task_step;

/* localdecomp:start func_003B3610 */
extern struct MemoryCardState memory_card_state;
extern u8 memcard_save_clock;
extern u8 memcard_save_clock_b_003ADCB0;
extern s32 boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void save_data_build();
/* Starts a save: reads and converts the clock, packs the game state into `save_data` and queues
   memory card operation 0x13 for `slot` unless one is already queued. */
void card_request_write(void *save_data, s32 slot) {
    struct MemoryCardState *card = &memory_card_state;
    boot_sce_cd_read_clock(&memcard_save_clock);
    sce_scf_get_local_time_from_rtc(&memcard_save_clock_b_003ADCB0);
    save_data_build(save_data);
    card->io_buffer = (s32)save_data;
    card->save_slot = slot;
    card->job_card2 = 0;
    if (card->timer < 0) {
        card->job_card = 0;
        card->timer = 0x13;
    }
}
/* localdecomp:end func_003B3610 */

/* localdecomp:start func_003B3690 */
__asm__(".extern D_001D888C, 4");
extern void (*front_task_leave_callback)();
extern s32 game_mode_pop(s32, s32);
extern void card_screen_close(void);
/* Front-end task 6: runs and clears the one-shot callback `front_task_leave_callback`, leaves the current screen,
   then finishes two frames later. */
void card_screen_run_callback(void) {
    s32 step = front_task_step;
    switch (step) {
    case 0:
        if (front_task_leave_callback != 0) {
            front_task_leave_callback();
            front_task_leave_callback = 0;
        }
        game_mode_pop(0, 0);
        step = front_task_step;
        step += 1;
        front_task_step = step;
        break;
    case 1:
        front_task_step = 2;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B3690 */
