#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/frontbin_records.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_005A36D0 */
#ifdef VERSION_ASIA
extern s32 overlay_message_flags_005A36D0;
extern u8 front_end_active_005A36D0;
extern s32 overlay_message_id_005A36D0_lui;
__asm__(".extern overlay_message_flags_005A36D0, 16");
__asm__(".extern front_end_active_005A36D0, 16");
__asm__(".extern overlay_message_id_005A36D0_lui, 16");
extern s32 memory_card_state_005A36D0[];
extern s32 overlay_message_id_005A36D0;
extern void save_card_clear_answers(void);
void save_card_state_ask_format_us(void) {
    s32 flags;
    if (memory_card_state_005A36D0[2] != 2) {
        overlay_message_id_005A36D0 = 4;
        return;
    }
    if (memory_card_state_005A36D0[4] != 0) {
        overlay_message_id_005A36D0 = 5;
        return;
    }
    flags = overlay_message_flags_005A36D0;
    if (flags & 0x20) {
        save_card_clear_answers();
        if (front_end_active_005A36D0) overlay_message_id_005A36D0 = 0x1A;
        else overlay_message_id_005A36D0 = 7;
    } else if (flags & 8) {
        overlay_message_flags_005A36D0 = flags ^ 8;
        overlay_message_id_005A36D0_lui = 9;
    }
}
#else
extern s32 mp_first_card_type_us[];
extern s32 D_001D4CE8_sda;
extern u8 D_L39_00242B2C;
extern void save_card_clear_answers_us(void);

/* Chooses the next game screen state in D_001D4CE8_sda: 4 when `mp_first_card_type_us`[0] is not 2, 0x1A or 7
 * when flag 0x20 is set (calling `save_card_clear_answers_us`), and otherwise turns flag 8 into a request code 9
 * in a global. */
void save_card_state_ask_format_us(void) {
    s32 flags;
    if (mp_first_card_type_us[0] != 2) {
        D_001D4CE8_sda = 4;
        return;
    }
    flags = *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C);
    if (flags & 0x20) {
        save_card_clear_answers_us();
        if (D_L39_00242B2C != 0) {
            D_001D4CE8_sda = 0x1A;
        } else {
            D_001D4CE8_sda = 7;
        }
        return;
    }
    if (flags & 8) {
        *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C) = flags ^ 8;
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 9;
    }
}
#endif
/* localdecomp:end func_L39_005A36D0 */
