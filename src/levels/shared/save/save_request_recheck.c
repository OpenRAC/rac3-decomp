#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/save_request_recheck.h"

/* localdecomp:start func_L39_005A5F48 */
extern s32 card_dialog_flags_mp;
__asm__(".extern D_L39_002403FC, 16");
extern s32 mp_selected_card_index[];
extern s32 card_dialog_flags_mp_sda;

/* Flags a re-check of the card (0x800) and clears the card word at +0x148. */
void save_request_recheck(void) {
    mp_selected_card_index[0] = 0;
    card_dialog_flags_mp_sda = card_dialog_flags_mp | 0x800;
}
/* localdecomp:end func_L39_005A5F48 */
