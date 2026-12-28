#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"
#include "structs/frontbin_records.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_005A3B88 */
#ifdef VERSION_ASIA
extern struct MemoryCardState memory_card_state_005A3B88;
extern s32 overlay_message_flags_005A3B88;
extern s32 overlay_message_flags_005A3B88_lui;
extern s32 overlay_message_id_005A3B88_lui;
__asm__(".extern overlay_message_flags_005A3B88_lui, 16");
__asm__(".extern overlay_message_id_005A3B88_lui, 16");
extern void (*D_001D6304)(void);
__asm__(".extern D_001D6304, 4");
extern s32 save_card_slot_to_keep;
__asm__(".extern save_card_slot_to_keep, 4");

void save_card_state_create_wait_us(void) {
        struct MemoryCardState *card = &memory_card_state_005A3B88;
    if (card->state == 2 && card->timer < 0) {
        if (card->message != 0) {
            overlay_message_id_005A3B88_lui = 0x14;
            overlay_message_flags_005A3B88 = ASIA_OR(overlay_message_flags_005A3B88, overlay_message_flags_005A3B88_lui) | 0x40;
        } else {
            card->job_card2 = 0;
            card->save_slot = 0;
            if (overlay_message_flags_005A3B88_lui & 0x1000) {
                card->save_slot = save_card_slot_to_keep;
                overlay_message_flags_005A3B88_lui = overlay_message_flags_005A3B88_lui & ~0x1000;
                save_card_slot_to_keep = -1;
            }
            overlay_message_id_005A3B88_lui = 0x12;
        }
        if (D_001D6304 != 0) {
            D_001D6304();
            D_001D6304 = 0;
        }
    }
}
#else

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001D4CEC_sda;

/* When the state's mode is 2 and selected is negative, either sets D_001D4CEC_sda flag 0x40 and
 * writes 0x14 to the word at 0x00240578, or clears field 0x148, writes 0x1F there and resets the
 * phase. */
void save_card_state_create_wait_us(void) {
    struct MpMemcardBlock *state = &mp_memcard_block_us;
    if (state->state != 2 || state->request >= 0) {
        return;
    }
    if (state->error != 0) {
        D_001D4CEC_sda = *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C) | 0x40;
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 0x14;
    } else {
        state->card_index = 0;
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 0x1F;
        state->file_status = 0;
    }
}
#endif
/* localdecomp:end func_L39_005A3B88 */
