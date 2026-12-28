#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_card_state_no_room.h"
#include "structs/frontbin_records.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39BCB0.c's earlier functions */
extern s32 memory_card_type[];

extern s32 save_card_step;
/* localdecomp:start func_0039BD20 */
#ifdef VERSION_ASIA
extern s32 overlay_message_id_g;
extern s32 overlay_message_id_0039BD20;
__asm__(".extern overlay_message_id_0039BD20, 16");
void save_card_state_no_room(void) {
    extern struct MemoryCardState memory_card_state_no_room[];
    struct MemoryCardState *card = memory_card_state_no_room;
    if (card->type != 2) {
        overlay_message_id_g = 4;
        return;
    }
    if (card->unk_10 != 0) overlay_message_id_0039BD20 = 5;
}
#else
/* from frontbin's `save_card_state_no_room` */
__asm__(".extern D_001D4CE8_0039BD20, 16");
/* Save screen state 21, not enough room: returns to state 4 when the card is no longer ready. */
void save_card_state_no_room(void) {
    if (memory_card_type[0] != 2) {
        save_card_step = 4;
    }
}
#endif
/* localdecomp:end func_0039BD20 */
