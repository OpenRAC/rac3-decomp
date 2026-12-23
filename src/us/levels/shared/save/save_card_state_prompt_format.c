#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A5728 (src/levels/shared/L39_005A5238.c) */
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern s32 mp_first_card_type_us[];
extern s32 D_001D4CE8_sda_005A3AB8;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern s32 mp_first_card_type_us[];
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
extern u8 D_L39_00242B2C;
extern s32 D_001D4CE8_sda_005A3AB8;
extern s32 D_001D4CE8_sda_005A3AB8;
extern int mp_first_card_type_us[];
extern int D_001D4CE8_sda_005A3AB8;
extern int D_L39_00240578;
extern s32 D_001D4CE8_sda_005A3AB8;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern int mp_first_card_type_us[];
extern int D_001D4CE8_sda_005A3AB8;
extern int D_L39_00240578;

/* localdecomp:start func_L39_005A3AB8 */
extern s32 mp_first_card_type_us[];
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
extern u8 D_L39_00242B2C;
extern s32 D_001D4CE8_sda_005A3AB8;

/* Menu state handler for a save-card prompt: goes to state 4 when `mp_first_card_type_us`[0] is not 2, on bit
 * 0x20 clears it and picks state 0x1B or 0xE, and on bit 0x2000 sets state 0x10. */
void func_L39_005A3AB8(void) {
    if (mp_first_card_type_us[0] != 2) {
        D_001D4CE8_sda_005A3AB8 = 4;
        return;
    }
    if (card_dialog_flags_mp_us & 0x20) {
        card_dialog_flags_mp_us = card_dialog_flags_mp_us ^ 0x20;
        if (D_L39_00242B2C != 0) {
            D_001D4CE8_sda_005A3AB8 = 0x1B;
        } else {
            D_001D4CE8_sda_005A3AB8 = 0xE;
        }
        return;
    }
    if (card_dialog_flags_mp_us & 0x2000) {
        D_L39_00240578 = 0x10;
    }
}
/* localdecomp:end func_L39_005A3AB8 */
