#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"
#include "structs/frontbin_records.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_005A3888 */
#ifdef VERSION_ASIA
extern void save_card_state_prompt_overwrite(void);
extern s32 overlay_message_id_005A3888_lui;
__asm__(".extern overlay_message_id_005A3888_lui, 16");
extern struct MemoryCardState memory_card_state_005A3888[];
extern s32 overlay_message_id_005A3888;
void save_card_state_search_wait_us(void) {
    struct MemoryCardState *card = memory_card_state_005A3888;
    if (card->state != 2) return;
    if (card->timer >= 0) return;
    {
        if (card->message != 0) {
            save_card_state_prompt_overwrite();
            overlay_message_id_005A3888_lui = 4;
        } else if (card->type != 2) {
            overlay_message_id_005A3888_lui = 4;
        } else if (card->save_slot == -2) {
            if (card->unk_0C + card->unk_20 >= 0x258) overlay_message_id_005A3888_lui = 0xE;
            else overlay_message_id_005A3888_lui = 0x15;
        } else if (card->save_slot >= -1) {
            overlay_message_id_005A3888_lui = 0x12;
        }
    }
}
#else

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001D4CE8_sda;

/* Sets the menu value D_001D4CE8_sda from the global state block (to 14, 4 or 21 depending on its
 * fields and a total under 600) when mode 2 has no selection; also writes 18 to a fixed address in
 * one case. */
void save_card_state_search_wait_us(void) {
    struct MpMemcardBlock *state = &mp_memcard_block_us;
    s16 phase;
    if (state->state != 2 || state->request >= 0) {
        return;
    }
    if (state->error != 0) {
        D_001D4CE8_sda = 14;
        return;
    }
    if (state->type != 2) {
        D_001D4CE8_sda = 4;
        return;
    }
    phase = state->file_status;
    if (phase == -2) {
        if (state->free_clusters + state->reclaimable < 600) {
            D_001D4CE8_sda = 21;
        } else {
            D_001D4CE8_sda = 14;
        }
        return;
    }
    if (phase >= -1) {
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 18;
    }
}
#endif
/* localdecomp:end func_L39_005A3888 */
