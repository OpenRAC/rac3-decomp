#include "common.h"

/* localdecomp:start func_L39_005D6A78 */
typedef struct { s32 w0; s32 w4; s32 w8; u8 pad[0x10]; } E_5D4508;
extern E_5D4508 D_L39_004840A0[];
extern u8 *func_L39_0061BF38(s32);
/* Looks up the slot number of local hero `hero_index` (word +0x2544 of the record) and sets that
   entry of D_L39_004840A0 to type 5 with `value`. */
void func_L39_005D6A78(s32 hero_index, s32 value) {
    s32 slot = *(s32 *)(func_L39_0061BF38(hero_index) + 9540);
    D_L39_004840A0[slot].w0 = 5;
    D_L39_004840A0[slot].w8 = value;
}
/* localdecomp:end func_L39_005D6A78 */
