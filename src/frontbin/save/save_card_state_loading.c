#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_card_state_loading.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 pad[0x15C]; s32 manager_state; u8 pad2[4]; s32 job; u8 pad3[4]; s32 error; } SaveCardLoadingView;
extern SaveCardLoadingView memory_card_state_0039B9B0;
extern s32 overlay_message_flags_0039B9B0;
extern s32 overlay_message_id_0039B9B0;
/* localdecomp:start func_0039B9B0 */
/* Save screen state 23: clears the load request and, once the card is free, shows the load
   failure message if the load hit an error. */
void save_card_state_loading(void) {
    SaveCardLoadingView *card;
    s32 flags;
    flags = overlay_message_flags_0039B9B0 & ~4;
    overlay_message_flags_0039B9B0 = flags;
    card = &memory_card_state_0039B9B0;
    if (card->manager_state == 2 && card->job < 0) {
        if (card->error != 0) {
            overlay_message_flags_0039B9B0 = flags | 0x40;
            overlay_message_id_0039B9B0 = 0x16;
        } else {
            overlay_message_id_0039B9B0 = card->manager_state;
        }
    }
}
/* localdecomp:end func_0039B9B0 */

/* Candidate for `save_card_state_save_failed` (PAL retail).
   The retail accesses both globals in the assembler's "lui + 16-bit offset"
   form with the destination reused: through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did). */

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

typedef struct { u8 pad0[0x24]; s32 f24; u8 pad28[0x15C - 0x28]; s32 manager_state; s32 pad160; s32 job; s32 pad168; s32 error; u8 pad170[0xC]; s32 f17C; } SaveCardWaitView;
extern SaveCardWaitView memory_card_state_0039BA38[];
extern void (*save_card_save_done_callback)();
extern s32 overlay_message_id_0039BA38;
extern s32 overlay_message_flags_0039BA38;
/* localdecomp:start func_0039BA38 */
__asm__(".extern D_001D62F8, 4");
/* Save screen state 25: waits for the save to finish, then shows the failure message or returns
   to state 1, and runs the after-save callback once. */
void save_card_state_saving(void) {
    SaveCardWaitView *card = memory_card_state_0039BA38;
    s32 flags = overlay_message_flags_0039BA38 & ~2;
    overlay_message_flags_0039BA38 = flags;
    if (card->manager_state == 2) {
        if (card->job < 0) {
            if (card->error != 0 || card->f24 != 0) {
                card->f17C = 0;
                overlay_message_flags_0039BA38 = flags | 0x440;
                overlay_message_id_0039BA38 = 0x18;
            } else {
                card->f17C = 1;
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
