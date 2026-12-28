#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_card_state_loading.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern struct MemoryCardState memory_card_state_0039B9B0;
extern s32 overlay_message_flags_0039B9B0;
extern s32 overlay_message_id_0039B9B0;
/* localdecomp:start func_0039B9B0 */
/* Save screen state 23: clears the load request and, once the card is free, shows the load
   failure message if the load hit an error. */
void save_card_state_loading(void) {
    struct MemoryCardState *card;
    s32 flags;
    flags = overlay_message_flags_0039B9B0 & ~4;
    overlay_message_flags_0039B9B0 = flags;
    card = &memory_card_state_0039B9B0;
    if (card->state == 2 && card->timer < 0) {
        if (card->message != 0) {
            overlay_message_flags_0039B9B0 = flags | 0x40;
            overlay_message_id_0039B9B0 = 0x16;
        } else {
            overlay_message_id_0039B9B0 = card->state;
        }
    }
}
/* localdecomp:end func_0039B9B0 */

/*
 * The retail accesses both globals in the assembler's "lui + 16-bit offset" form with the
 * destination reused: through an alias declared sized with an `.extern X, 16` hint
 * (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the
 * hint makes it expand with lui, as SN's single-pass Ps2EeAs did).
 */

/* localdecomp:start func_0039BA10 */
extern s32 overlay_message_flags_0039BA10;
extern s32 overlay_message_id_0039BA10;
__asm__(".extern D_001D4CEC_0039BA10, 16");
__asm__(".extern D_001D4CE8_0039BA10, 16");
/* Save screen state 24, save failed message: returns to state 4 once the message is dismissed. */
void save_card_state_save_failed(void) {
    if (!(overlay_message_flags_0039BA10 & 0x40)) overlay_message_id_0039BA10 = 4;
}
/* localdecomp:end func_0039BA10 */

extern struct MemoryCardState memory_card_state_0039BA38[];
extern void (*save_card_save_done_callback)();
extern s32 overlay_message_id_0039BA38;
extern s32 overlay_message_flags_0039BA38;
/* localdecomp:start func_0039BA38 */
__asm__(".extern D_001D62F8, 4");
/* Save screen state 25: waits for the save to finish, then shows the failure message or returns
   to state 1, and runs the after-save callback once. */
void save_card_state_saving(void) {
    struct MemoryCardState *card = memory_card_state_0039BA38;
    s32 flags = overlay_message_flags_0039BA38 & ~2;
    overlay_message_flags_0039BA38 = flags;
    if (card->state == 2) {
        if (card->timer < 0) {
            if (card->message != 0 || card->unk_24 != 0) {
#ifdef VERSION_ASIA
                if (card->unk_17C != 0) {
                    card->unk_17C = 0;
                    overlay_message_flags_0039BA38 = flags | 0x400;
                }
                overlay_message_flags_0039BA38 |= 0x40;
#else
                card->unk_17C = 0;
                overlay_message_flags_0039BA38 = flags | 0x440;
#endif
                overlay_message_id_0039BA38 = 0x18;
            } else {
                card->unk_17C = 1;
                overlay_message_id_0039BA38 = 1;
            }
            if (save_card_save_done_callback != 0) {
                save_card_save_done_callback();
                save_card_save_done_callback = 0;
            }
        }
    }
}
/* localdecomp:end func_0039BA38 */
