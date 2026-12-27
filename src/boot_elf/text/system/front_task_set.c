#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void card_set_buffer(void *);
extern void card_screen_open();
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003B35C8);

extern s32 front_task_current;
extern s32 front_task_step;

/* localdecomp:start func_003B35D0 */
/* Selects the front-end task run by `card_screen_update` (0 means none) and restarts it at step 0. */
void card_screen_open(s32 task) { front_task_current = task; front_task_step = 0; }
/* localdecomp:end func_003B35D0 */

/* localdecomp:start func_003B35E0 */
extern void *front_save_buffer;
/* Sets the buffer that the next save is packed into. */
void card_set_buffer(void *buffer) {
    front_save_buffer = buffer;
}
/* localdecomp:end func_003B35E0 */

/* localdecomp:start func_003B35E8 */
extern void card_request_write(void *, s32);
/* Saves the game into the registered buffer (slot 0), if one has been set. */
void card_save_to_slot_0(void) {
    if (front_save_buffer != 0) card_request_write(front_save_buffer, 0);
}
/* localdecomp:end func_003B35E8 */
