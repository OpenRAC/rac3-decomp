#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A35C8 */
typedef struct {
    u8 reserved0[0x164];
    s32 previous;
    s32 current;
} State_L39_005A35C8;

extern State_L39_005A35C8 mp_memcard_block_us;

/* Resets the two state values (previous and current) in `mp_memcard_block_us` to -1 and sets a global mode
 * value to 6. */
void save_card_state_check(void) {
    mp_memcard_block_us.previous = -1;
    *(s32 *)0x00240578 = 6;
    mp_memcard_block_us.current = -1;
}
/* localdecomp:end func_L39_005A35C8 */
