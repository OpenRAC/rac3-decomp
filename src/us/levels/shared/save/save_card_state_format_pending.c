#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A3760 */
typedef struct {
    u8 reserved0[0x10];
    s32 field10;
    u8 reserved14[0x150];
    s32 field164;
    s32 field168;
} MpCardJobCancelView;

extern MpCardJobCancelView mp_memcard_block_us;
extern s32 D_001D4CE8_sda;

/* Clears a field of the global state block at `mp_memcard_block_us`, sets two other fields (0 and 3) when the
 * selection field is negative, and sets a menu value D_001D4CE8_sda to 10. */
void func_L39_005A3760(void) {
    MpCardJobCancelView *state = &mp_memcard_block_us;
    state->field10 = 0;
    if (state->field164 < 0) {
        state->field168 = 0;
        state->field164 = 3;
    }
    D_001D4CE8_sda = 10;
}
/* localdecomp:end func_L39_005A3760 */
