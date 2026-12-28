#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/frontbin_records.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_005A3A78 */
#ifdef VERSION_ASIA
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_g;
extern s32 overlay_message_id_005A3A78;
__asm__(".extern overlay_message_id_005A3A78, 16");
void save_card_state_offer_creation_us(void) {
    extern struct MemoryCardState memory_card_state_no_save[];
    struct MemoryCardState *card = memory_card_state_no_save;
    if (card->state != 2 || card->timer >= 0) return;
    if (card->type != 2) {
        overlay_message_id_g = 4;
        return;
    }
    if (card->unk_10 != 0) {
        overlay_message_id_g = 5;
        return;
    }
    if (overlay_message_flags_g & 0x12) overlay_message_id_005A3A78 = 15;
}
#else
extern s32 mp_first_card_type_us[];
extern s32 D_001D4CEC_sda;
extern s32 D_001D4CE8_sda;

/* Sets a mode word to 4 unless the state at `mp_first_card_type_us` is 2; otherwise, when flag bits 0x12 are set
 * in D_001D4CEC_sda, writes 15 to the word at 0x00240578. */
void save_card_state_offer_creation_us(void) {
    if (mp_first_card_type_us[0] != 2) {
        D_001D4CE8_sda = 4;
        return;
    }
    if (D_001D4CEC_sda & 0x12) {
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 15;
    }
}
#endif
/* localdecomp:end func_L39_005A3A78 */
