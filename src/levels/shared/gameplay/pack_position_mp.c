#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005BA488 */
/* Packs a position into one word: x and y in half units (11 bits each) and z in whole units (10
   bits). */
void pack_position_mp(f32 *pos, u32 *packed) {
    *packed = ((s32)(pos[0] + pos[0]) << 21) | (((s32)(pos[1] + pos[1]) & 0x7FF) << 10) | ((s32)pos[2] & 0x3FF);
}
/* localdecomp:end func_L39_005BA488 */
