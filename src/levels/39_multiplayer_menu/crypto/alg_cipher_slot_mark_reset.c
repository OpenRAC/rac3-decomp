#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00507500 */
/* alg_cipher_slot_mark_reset: Marks a cipher slot as needing a reset before its next use (sets the flag at +0x28 to 1).
 * Parameter arg0 is the slot. */
void alg_cipher_slot_mark_reset(void *slot) {
    *(s32 *)((u8 *)slot + 0x28) = 1;
}
/* localdecomp:end func_L39_00507500 */
