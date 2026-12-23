#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005E09A8 */
typedef struct {
    u8 reserved0[0x164];
    s32 field164;
    s32 field168;
} State_L39_005E09A8;

extern State_L39_005E09A8 mp_memcard_block_us;

/* If the field at +0x164 of the global state `mp_memcard_block_us` is negative, clears the field at +0x168 and
 * sets +0x164 to 32. */
void func_L39_005E09A8(void) {
    State_L39_005E09A8 *state = &mp_memcard_block_us;
    if (state->field164 < 0) {
        state->field168 = 0;
        state->field164 = 32;
    }
}
/* localdecomp:end func_L39_005E09A8 */
