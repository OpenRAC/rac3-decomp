#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_save_records.h"
#include "structs/globals_save.h"
#include "structs/frontbin_records.h"
#include "structs/save_types.h"

extern struct MpMemcardBlock mp_memcard_block_us;

/* localdecomp:start func_L39_005A3618 */
#ifdef VERSION_ASIA
extern s32 save_card_settle_frames;
__asm__(".extern save_card_settle_frames, 4");
extern s32 overlay_message_id_005A3618;
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_g;
extern volatile s32 overlay_message_flags_005A3618;
__asm__(".extern overlay_message_flags_005A3618, 16");
__asm__(".extern overlay_message_id_005A3618, 16");

void save_card_state_checked_us(void) {
    extern s32 save_card_settle_frames;
    extern struct MemoryCardState memory_card_state_check[];
    struct MemoryCardState *card;
    struct MemoryCardState *state;
    s32 none; s32 zero;
    overlay_message_flags_g = overlay_message_flags_005A3618 & ~0x20;
    card = memory_card_state_check;
    none = 0;
    if (card->type != 2) return;
    if (card->unk_10 != 0 && card->held == 0) {
        card->unk_10 = 0;
        overlay_message_id_005A3618 = 7;
    }
    zero = 0;
    if (card->held == none) {
        overlay_message_id_g = 7;
        return;
    }
    if (memory_card_state_check->type == 2) {
        if (memory_card_state_check->unk_10 != 0 && memory_card_state_check->held != 0) {
            memory_card_state_check->unk_10 = zero;
            overlay_message_id_g = 0xB;
            return;
        }
        state = memory_card_state_check;
        if (state->type == 2 && state->unk_10 != zero) return;
    }
    if (save_card_settle_frames > zero) overlay_message_id_005A3618 = 0xB;
}
#else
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
#endif
/* localdecomp:end func_L39_005A3618 */
