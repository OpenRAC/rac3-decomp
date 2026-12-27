#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/save_request_load.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A5E98 */
extern struct MpMemcardBlock mp_memcard_block;
extern s32 save_card_load_start_callback_mp;
extern s32 save_card_load_done_callback_mp;
extern s32 save_card_request_slot_mp;
extern s32 save_card_save_start_callback_mp;
extern s32 save_card_save_done_callback_mp;
extern s32 save_card_create_done_callback_mp;
extern u8 save_card_trouble_mp __attribute__((section(".sdata")));
extern u8 memcard_load_requested_mp;
__asm__(".extern D_L39_0024BE70, 16");
extern s32 card_dialog_flags_mp;
__asm__(".extern D_L39_002403FC, 16");
extern void save_card_clear_answers(void);

/* Requests a load from a slot: stores the two load callbacks, sets the load flag (4) and clears
   the save, message and overwrite flags. */
void save_request_load(s32 on_start, s32 slot, s32 on_done) {
    save_card_load_start_callback_mp = on_start;
    save_card_load_done_callback_mp = on_done;
    mp_memcard_block.card_index = 0;
    mp_memcard_block.result = 0;
    save_card_request_slot_mp = slot;
    save_card_save_start_callback_mp = 0;
    save_card_save_done_callback_mp = 0;
    save_card_create_done_callback_mp = 0;
    save_card_trouble_mp = 0;
    save_card_clear_answers();
    card_dialog_flags_mp |= 4;
    card_dialog_flags_mp &= ~2;
    card_dialog_flags_mp &= ~0x40;
    card_dialog_flags_mp &= ~0x10;
    memcard_load_requested_mp = 1;
    card_dialog_flags_mp &= ~0x4000;
}
/* localdecomp:end func_L39_005A5E98 */
