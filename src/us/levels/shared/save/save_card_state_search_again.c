#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern s32 D_001D4CEC_sda_005A3920;
extern int D_001D4CEC_sda_005A3920;
extern int D_L39_00240578;

/* localdecomp:start func_L39_005A3920 */

/*
 * When the struct's mode is 2 and +0x164 is negative, resets fields, sets a global to 0x20 and
 * clears bit 0x800 in another global.
 */
void save_card_state_search_again_us(void)
{
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block_us;

    if (p->state == 2 && p->request < 0) {
        p->result = 0;
        p->request = 7;
        p->request_card = 0;
        D_L39_00240578 = 0x20;
        card_dialog_flags_mp_us = D_001D4CEC_sda_005A3920 & ~0x800;
    }
}
/* localdecomp:end func_L39_005A3920 */
