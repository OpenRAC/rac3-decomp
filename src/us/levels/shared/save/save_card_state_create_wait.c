#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A3B88 */
typedef struct {
    u8 reserved0[0x18];
    u16 phase;
    u8 reserved1A[0x12E];
    s32 field148;
    u8 reserved14C[0x10];
    s32 mode;
    u8 reserved160[4];
    s32 selected;
    u8 reserved168[4];
    s32 extra;
} MpCardJobCancelView;

extern MpCardJobCancelView mp_memcard_block_us;
extern s32 D_001D4CEC_sda;

/* When the state's mode is 2 and selected is negative, either sets D_001D4CEC_sda flag 0x40 and
 * writes 0x14 to the word at 0x00240578, or clears field 0x148, writes 0x1F there and resets the
 * phase. */
void save_card_state_create_wait(void) {
    MpCardJobCancelView *state = &mp_memcard_block_us;
    if (state->mode != 2 || state->selected >= 0) {
        return;
    }
    if (state->extra != 0) {
        D_001D4CEC_sda = *(s32 *)0x0024057C | 0x40;
        *(s32 *)0x00240578 = 0x14;
    } else {
        state->field148 = 0;
        *(s32 *)0x00240578 = 0x1F;
        state->phase = 0;
    }
}
/* localdecomp:end func_L39_005A3B88 */
