#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/card_request_write.h"
#include "structs/globals_ui.h"
#include "structs/save_types.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void card_request_write(void *, s32);


/* localdecomp:start func_003B3258 */
/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */

extern struct MemoryCardState memory_card_state;
extern u8 rtc_clock_now_003B3258;
extern u8 rtc_clock_now_b_003ADCB0;
extern s32 boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void save_data_build();
/* Builds the save image in buffer and queues card job 0x13 to write it to the given slot. */
void card_request_write(void *buffer, s32 slot) {
    struct MemoryCardState *card = &memory_card_state;
    boot_sce_cd_read_clock(&rtc_clock_now_003B3258);
    sce_scf_get_local_time_from_rtc(&rtc_clock_now_b_003ADCB0);
    save_data_build(buffer);
    card->io_buffer = (s32)buffer;
    card->save_slot = slot;
    card->job_card2 = 0;
    if (card->timer < 0) {
        card->job_card = 0;
        card->timer = 0x13;
    }
}
/* localdecomp:end func_003B3258 */


/* localdecomp:start func_003B32D8 */
extern void (*front_task_leave_callback)();
__asm__(".extern D_001D888C, 4");
__asm__(".extern D_001DA100, 16");
extern s32 front_task_step;
extern s32 game_mode_pop(s32, s32);
extern void card_screen_close(void);
/* Card screen 6: runs the pending callback `front_task_leave_callback` once and leaves the current game mode,
   then closes the card screen on a later frame. */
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
/* localdecomp:end func_003B32D8 */
