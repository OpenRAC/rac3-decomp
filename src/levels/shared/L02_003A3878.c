#include "common.h"

typedef struct Obj_003A2C98 {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0xC];
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    u8 pad34[0x20];
    f32 f54;
    f32 f58;
    u8 pad5C[4];
    f32 f60[1];
} Obj_003A2C98;

/* localdecomp:start func_L02_003A3878 */
/* Returns 1 when bit 7 of byte 3 of the block is set and the word at +0x5C is zero, else 0.
   func_L02_003A28A8 uses the result to choose which routine it calls for its draw callback. */
s32 func_L02_003A3878(u8 *block) {
    s32 result = 0;
    if (block[3] & 0x80) {
        result = *(s32 *)(block + 92) == 0;
    }
    return result;
}
/* localdecomp:end func_L02_003A3878 */
