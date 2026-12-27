#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/save_screen_set_step_6_copy.h"
#include "structs/globals_save.h"


/* localdecomp:start func_L01_00432158 */
extern struct MemoryCardState memory_card_state;
extern s32 save_card_step;

/* Sets `save_card_step` to 6 and resets the two fields of `memory_card_state` to -1. */
void save_screen_set_step_6(void) {
    struct MemoryCardState *record = &memory_card_state;
    record->timer = -1;
    save_card_step = 6;
    record->job_card = -1;
}
/* localdecomp:end func_L01_00432158 */

/* localdecomp:start func_L01_00432180 */

/* Sets `save_card_step` to 6 and resets the two fields of `memory_card_state` to -1. */
void save_screen_set_step_6_copy(void) {
    struct MemoryCardState *record = &memory_card_state;
    record->timer = -1;
    save_card_step = 6;
    record->job_card = -1;
}
/* localdecomp:end func_L01_00432180 */
