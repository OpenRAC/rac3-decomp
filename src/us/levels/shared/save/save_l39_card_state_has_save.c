#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern s32 mp_first_card_type_us[];
extern s32 D_001D4CEC_sda_005A3D20;
extern int mp_first_card_type_us[];
extern int D_001D4CEC_sda_005A3D20;
extern int D_L39_00240578;

/* localdecomp:start func_L39_005A3D20 */
extern s32 save_message_state;
extern struct {
    /* 0x00 */ s32 unk_00[2];
    /* 0x08 */ s32 type;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 result;
} mp_first_card;
__asm__(".extern save_message_state, 16");
__asm__(".extern D_001D4CEC_sda_005A3D20, 4");

/* Save screen state 18, the card holds a save: acts on load, save, re-check and failure flags,
   and leaves when the card is no longer ready. */
void save_l39_card_state_has_save_us(void) {
    s32 w = card_dialog_flags_mp_us;

    if (w & 4) {
        D_L39_00240578 = 0x1E;
    }
    if (w & 2) {
        D_L39_00240578 = 0x1D;
    }
    if (w & 0x800) {
        D_L39_00240578 = 0xC;
    }
    if (w & 0x80) {
        D_L39_00240578 = 0x18;
        D_001D4CEC_sda_005A3D20 = (w ^ 0x80) | 0x40;
    } else if (w & 0x100) {
        D_L39_00240578 = 0x16;
        D_001D4CEC_sda_005A3D20 = (w ^ 0x100) | 0x40;
    }
#ifdef VERSION_ASIA
    else if (mp_first_card.type != 2) {
        D_L39_00240578 = 4;
    } else if (mp_first_card.result != 0) {
        save_message_state = 5;
    }
#else
    else if (mp_first_card_type_us[0] != 2) {
        D_L39_00240578 = 4;
    }
#endif
}
/* localdecomp:end func_L39_005A3D20 */
