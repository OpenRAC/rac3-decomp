#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00672118 */
/* Maps a damage source code to its statistics slot, 0 to 8; -1 if unknown. */
s32 mp_source_to_stat_slot(u32 source)
{
    s32 slot = -1;
    switch (source) {
    case 3:
        slot = 0;
        break;
    case 1:
        slot = 1;
        break;
    case 2:
        slot = 2;
        break;
    case 4:
        slot = 3;
        break;
    case 5:
        slot = 4;
        break;
    case 6:
        slot = 5;
        break;
    case 9:
        slot = 6;
        break;
    case 7:
        slot = 7;
        break;
    case 10:
        slot = 8;
        break;
    }
    return slot;
}
/* localdecomp:end func_L39_00672118 */

/* localdecomp:start func_L39_00672190 */
/* Maps a statistics slot, 0 to 8, back to its damage source code; -1 if out of range. */
s32 mp_stat_slot_to_source(u32 slot) {
    s32 source = -1;
    switch (slot) {
    case 0: source = 3; break;
    case 1: source = 1; break;
    case 2: source = 2; break;
    case 3: source = 4; break;
    case 4: source = 5; break;
    case 5: source = 6; break;
    case 6: source = 9; break;
    case 7: source = 7; break;
    case 8: source = 10; break;
    }
    return source;
}
/* localdecomp:end func_L39_00672190 */
