#include "common.h"

/* localdecomp:start func_L01_0047DB60 */
extern s32 D_L01_002E9F98_0047DB60[];
/* Returns the pause menu's current screen number (the first word of its state). */
s32 func_L01_0047DB60(void) {
    return D_L01_002E9F98_0047DB60[0];
}
/* localdecomp:end func_L01_0047DB60 */

/* localdecomp:start func_L01_0047DB70 */
typedef struct {
    u8 pad0[0x50];
    s32 x50[1];
} D_002E9FD8_t;
extern D_002E9FD8_t D_L01_002E9F98;

/* Returns the item chosen in the pause menu for equip slot i (state +0x50). */
s32 func_L01_0047DB70(s32 slot) {
    return D_L01_002E9F98.x50[slot];
}
/* localdecomp:end func_L01_0047DB70 */
