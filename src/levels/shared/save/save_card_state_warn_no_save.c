#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/save_card_state_warn_no_save.h"

/* localdecomp:start func_L39_005A5C90 */
extern s32 card_dialog_state_mp_sda;
extern s32 card_dialog_flags_mp_sda;
extern s32 mp_first_card_type[];

/* Save screen state 27, warning about a card without a save: either answer (flags 0x2020) goes
   back to the no-save state. */
void save_card_state_warn_no_save(void)
{
    s32 flags;
    s32 card_type;

    card_type = mp_first_card_type[0];
    if (2 != card_type) {
        card_dialog_state_mp_sda = 4;
        return;
    }
    flags = card_dialog_flags_mp_sda;
    if (flags & 0x2020) {
        s32 new_flags = flags & ~0x20;
        *(s32 *)0x002403F8 = 14;
        *(s32 *)0x002403FC = new_flags & ~0x2000;
    }
}
/* localdecomp:end func_L39_005A5C90 */

/* localdecomp:start func_L39_005A5CE8 */
extern s32 card_dialog_flags_mp;
extern s32 card_dialog_state_mp;
__asm__(".extern D_L39_002403FC, 16");
__asm__(".extern D_L39_002403F8, 16");
extern s32 mp_first_card_type[];
extern void save_card_clear_answers(void);
/* Save screen state 33, asks before overwriting a slot: 'no' (flag 0x20) returns to the has-save
   state, 'yes' (flag 0x2000) starts the save. */
void save_card_state_ask_overwrite(void) {
    s32 next_state;
    if (mp_first_card_type[0] != 2) {
        next_state = 4;
    } else {
        s32 flags = card_dialog_flags_mp;
        if (flags & 0x20) {
            save_card_clear_answers();
            next_state = 0x12;
        } else if (flags & 0x2000) {
            next_state = 0x1D;
        } else {
            return;
        }
    }
    card_dialog_state_mp = next_state;
}
/* localdecomp:end func_L39_005A5CE8 */

/* localdecomp:start func_L39_005A5D48 */
typedef struct MpCardCreateRequestView { s32 pad0[4]; s32 info_result; s32 pad14[0x4D]; s32 x148; } MpCardCreateRequestView;
extern MpCardCreateRequestView mp_memcard_block;
extern s32 save_card_save_start_callback_mp;
extern s32 save_card_save_done_callback_mp;
extern s32 save_card_load_start_callback_mp;
extern s32 save_card_load_done_callback_mp;
extern s32 save_card_create_done_callback_mp;
extern s32 card_dialog_flags_mp_005A5D48;
extern u8 memcard_load_requested_mp;
extern u8 save_card_trouble_mp;
extern s32 card_dialog_flags_mp;
__asm__(".extern D_L39_0024BE78, 16");
__asm__(".extern D_L39_002403FC, 16");
extern s32 save_card_select_slot();
extern void save_card_clear_answers(void);

/* Requests a new save in a slot: if the slot number is accepted, sets flag 0x10, drops the load,
   save and message requests and keeps only on_created as a callback. Returns 1, or 0 for a bad
   slot. */
s32 save_request_create(s32 slot, s32 on_created)
{
    s32 accepted = save_card_select_slot(slot);
    if (accepted != 0) {
        s32 flags = card_dialog_flags_mp_005A5D48;
        flags |= 0x10;
        flags &= ~4;
        flags &= ~2;
        save_card_create_done_callback_mp = on_created;
        mp_memcard_block.x148 = 0;
        card_dialog_flags_mp = flags & ~0x40;
        mp_memcard_block.info_result = 0;
        save_card_save_start_callback_mp = 0;
        save_card_save_done_callback_mp = 0;
        save_card_load_start_callback_mp = 0;
        save_card_load_done_callback_mp = 0;
        save_card_trouble_mp = 0;
        memcard_load_requested_mp = 0;
        save_card_clear_answers();
    }
    return accepted;
}
/* localdecomp:end func_L39_005A5D48 */

/* localdecomp:start func_L39_005A5DE0 */
extern s32 save_card_save_start_callback_mp;
extern s32 save_card_save_done_callback_mp;
extern s32 save_card_load_start_callback_mp;
extern s32 save_card_load_done_callback_mp;
extern s32 save_card_create_done_callback_mp;
extern s32 save_card_request_slot_mp;
extern u8 memcard_load_requested_mp;
extern u8 save_card_trouble_mp;
extern s32 card_dialog_flags_mp;
__asm__(".extern D_L39_0024BE78, 16");
__asm__(".extern D_L39_002403FC, 16");
extern void save_card_clear_answers(void);

/* Requests a save to a slot: stores the two save callbacks, sets the save flag (2) and clears
   the load, message and overwrite flags. */
void save_request_save(s32 on_start, s32 slot, s32 on_done)
{
    save_card_save_start_callback_mp = on_start;
    save_card_save_done_callback_mp = on_done;
    save_card_request_slot_mp = slot;
    mp_memcard_block.x148 = 0;
    save_card_load_start_callback_mp = 0;
    save_card_load_done_callback_mp = 0;
    save_card_create_done_callback_mp = 0;
    save_card_trouble_mp = 0;
    memcard_load_requested_mp = 0;
    save_card_clear_answers();
    mp_memcard_block.info_result = 0;
    {
        s32 flags = card_dialog_flags_mp;
        flags &= ~4;
        flags |= 2;
        flags &= ~0x40;
        flags &= ~0x10;
        flags &= ~0x4000;
        card_dialog_flags_mp = flags;
    }
}
/* localdecomp:end func_L39_005A5DE0 */
