#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_card_state_loading.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern struct MemoryCardState memory_card_state;
extern s32 save_screen_flags;
extern s32 save_card_step;
/* localdecomp:start func_0039BD90 */
/* Save screen state 23: clears the load request and, once the card is free, shows the load
   failure message if the load hit an error. */
void save_card_state_loading(void) {
    struct MemoryCardState *card = &memory_card_state;
    save_screen_flags &= ~4;
    if (card->state == 2 && card->timer < 0) {
        if (card->message != 0) {
            save_screen_flags |= 0x40;
            save_card_step = 0x16;
        } else {
            save_card_step = card->state;
        }
    }
}
/* localdecomp:end func_0039BD90 */
