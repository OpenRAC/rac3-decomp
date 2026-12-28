#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/frontbin_records.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_005A3680 */
#ifdef VERSION_ASIA
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_005A3680;
extern s32 overlay_message_id_005A3680;
__asm__(".extern overlay_message_flags_005A3680, 16");
__asm__(".extern overlay_message_id_005A3680, 16");
extern s32 memory_card_type[];
extern u8 D_001D5BDD;
void save_card_state_no_format_us(void) {
    extern struct MemoryCardState memory_card_state_unformatted[];
    struct MemoryCardState *card = memory_card_state_unformatted;
    if (card->type != 2) {
        overlay_message_id_g = 4;
        return;
    }
    if (card->unk_10 != 0) {
        overlay_message_id_g = 5;
        return;
    }
    if (D_001D5BDD != 0 || (overlay_message_flags_005A3680 & 0x12)) overlay_message_id_005A3680 = 8;
}
#else
extern s32 mp_first_card_type_us[];
extern u8 D_001D729D_sda;
extern s32 D_001D4CE8_sda;

/* Menu state handler: sets D_001D4CE8_sda to 4 when `mp_first_card_type_us`[0] is not 2, otherwise sets state
 * word 0x00240578 to 8 when a button bit (0x12) is set or D_001D729D_sda is nonzero. */
void save_card_state_no_format_us(void) {
    if (mp_first_card_type_us[0] != 2) {
        D_001D4CE8_sda = 4;
        return;
    }
    if (D_001D729D_sda == 0) {
        if ((*(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C) & 0x12) == 0) {
            return;
        }
    }
    *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 8;
}
#endif
/* localdecomp:end func_L39_005A3680 */
