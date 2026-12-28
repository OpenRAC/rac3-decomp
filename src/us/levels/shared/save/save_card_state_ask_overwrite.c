#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

extern s32 mp_first_card_type_us[];

/* localdecomp:start func_L39_005A4078 */
#ifdef VERSION_ASIA
extern s32 overlay_message_flags_g;
extern void save_card_clear_answers(void);
extern s32 memory_card_type_005A4078[];
extern u32 overlay_message_flags_005A4078;
extern s32 overlay_message_id_005A4078;
__asm__(".extern overlay_message_flags_005A4078, 16");
__asm__(".extern overlay_message_id_005A4078, 16");
void save_card_state_ask_overwrite_us(void) {
    s32 next_state;
    extern struct MemoryCardState memory_card_state_overwrite[];
    struct MemoryCardState *card = memory_card_state_overwrite;
    if (card->type != 2) {
        if (card->unk_17C != 0) {
            overlay_message_id_005A4078 = 3;
            overlay_message_flags_g |= 1;
            return;
        }
        next_state = 4;
    } else {
        u32 flags = ASIA_OR(overlay_message_flags_g, overlay_message_flags_005A4078);
        if (flags & 0x20) {
            save_card_clear_answers();
            next_state = 0x12;
        } else if (flags & 0x2000) {
            next_state = 0x1D;
        } else {
            return;
        }
    }
    overlay_message_id_005A4078 = next_state;
}
#else
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
__asm__(".extern D_L39_0024057C, 16");
__asm__(".extern D_L39_00240578, 16");
extern void save_card_clear_answers_us(void);

/* Picks the next memory-card state: 4 when the card state is not 2, otherwise 0x12 (after
 * `save_card_clear_answers_us`) when flag 0x20 is set, 0x1D when flag 0x2000 is set, else leaves it unchanged. */
void save_card_state_ask_overwrite_us(void) {
    s32 r;
    if (mp_first_card_type_us[0] != 2) {
        r = 4;
    } else {
        s32 x = card_dialog_flags_mp_us;
        if (x & 0x20) {
            save_card_clear_answers_us();
            r = 0x12;
        } else if (x & 0x2000) {
            r = 0x1D;
        } else {
            return;
        }
    }
    D_L39_00240578 = r;
}
#endif
/* localdecomp:end func_L39_005A4078 */
