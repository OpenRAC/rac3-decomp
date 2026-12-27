#include "common.h"
#include "names/boot_elf.h"
#include "structs/hero.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern s32 save_card_step[];
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;

/* localdecomp:start func_0039BCB0 */
extern s32 save_screen_flags[];

/* Save screen state 19, format failed message: returns to state 4 once the message is dismissed. */
void save_card_state_format_failed(void) {
    if (!(save_screen_flags[0] & 0x40)) save_card_step[0] = 4;
}
/* localdecomp:end func_0039BCB0 */

/* localdecomp:start func_0039BCD8 */
extern void (*save_card_create_done_callback)(void);
/* Save screen state 20, create failed message: runs the after-create callback once and returns
   to state 4 when the message is dismissed. */
void save_card_state_create_failed(void) {
    if (save_card_create_done_callback != 0) {
        save_card_create_done_callback();
        save_card_create_done_callback = 0;
    }
    if (!(save_screen_flags[0] & 0x40)) save_card_step[0] = 4;
}
/* localdecomp:end func_0039BCD8 */
