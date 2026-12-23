#include "common.h"

/* localdecomp:start func_L16_00402D30 */
/* Stores 2 in the word at offset 0x38 of the second argument; the first is unused. */
void func_L16_00402D30(s32 arg0, void *target) {
    *(s32 *)((u8 *)target + 0x38) = 2;
}
/* localdecomp:end func_L16_00402D30 */
