#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A35F0 */
typedef struct {
    u8 reserved0[0x164];
    s32 previous;
    s32 current;
} State_L39_005A35F0;

extern State_L39_005A35F0 mp_memcard_block_us;

/* Sets the previous and current values of the global state record `mp_memcard_block_us` to -1 and sets the
 * global at 0x240578 to 6. */
void save_l39_card_state_recheck(void) {
    mp_memcard_block_us.previous = -1;
    *(s32 *)0x00240578 = 6;
    mp_memcard_block_us.current = -1;
}
/* localdecomp:end func_L39_005A35F0 */
