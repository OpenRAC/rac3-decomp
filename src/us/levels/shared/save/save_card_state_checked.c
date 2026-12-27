#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_save_records.h"
#include "structs/globals_save.h"

extern struct MpMemcardBlock mp_memcard_block_us;

/* localdecomp:start func_L39_005A3618 */
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;

/* Clears flag 0x20 in a global; if the state record is in state 2, sets the global at 0x240578 to 7
 * (when its field 5 is 0) or 0xB, clearing field 4 first if set. */
void save_card_state_checked_us(void) {
    struct MpMemcardBlock *s = (struct MpMemcardBlock *)&mp_memcard_block_us;

    card_dialog_flags_mp_us = card_dialog_flags_mp_us & ~0x20;
    if (s->type == 2) {
        if (s->formatted == 0) {
            D_L39_00240578 = 7;
        } else if (s->result != 0) {
            s->result = 0;
            D_L39_00240578 = 0xB;
        } else {
            D_L39_00240578 = 0xB;
        }
    }
}
/* localdecomp:end func_L39_005A3618 */
