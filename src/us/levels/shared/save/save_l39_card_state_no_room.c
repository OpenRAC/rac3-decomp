#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/frontbin_records.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_005A3E30 */
#ifdef VERSION_ASIA
extern s32 overlay_message_id_g;
extern s32 overlay_message_id_005A3E30;
__asm__(".extern overlay_message_id_005A3E30, 16");
void save_l39_card_state_no_room_us(void) {
    extern struct MemoryCardState memory_card_state_no_room[];
    struct MemoryCardState *card = memory_card_state_no_room;
    if (card->type != 2) {
        overlay_message_id_g = 4;
        return;
    }
    if (card->unk_10 != 0) overlay_message_id_005A3E30 = 5;
}
#else
extern s32 mp_first_card_type_us[];

/* Sets the menu state word at 0x00240578 to 4 when `mp_first_card_type_us`[0] is not 2. */
void save_l39_card_state_no_room_us(void) {
    if (mp_first_card_type_us[0] != 2) {
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 4;
    }
}
#endif
/* localdecomp:end func_L39_005A3E30 */
