#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_save.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
/* --- end of declarations from other files --- */

/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */
extern s32 front_task_step;
extern void card_screen_close(void);

/* localdecomp:start func_003B3730 */
extern s8 save_card_is_load[];
/* Front-end task 4: flags a re-check of the memory card and sets `save_card_is_load`, requests screen 4,
   then finishes on the next frame. */
void card_screen_recheck(void) {
    s32 step;

    step = front_task_step;
    switch (step) {                               /* irregular */
    case 0:
        save_card_request_recheck();
        save_card_is_load[0] = 1;
        /* fallthrough */
    case 1:
        game_mode_push(4, 1, 1, 0, 0);
        front_task_step = (s32) (front_task_step + 1);
        return;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B3730 */
