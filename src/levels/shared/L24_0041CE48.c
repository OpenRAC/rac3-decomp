#include "common.h"

/* localdecomp:start func_L24_0041CE48 */
typedef struct { s32 a,b; } E_0041CE48;
typedef struct { u8 pad[0x24DF0]; E_0041CE48 rows[4]; } P_0041CE48;
extern P_0041CE48 *D_L24_001D67C8;
__asm__(".extern D_L24_001D67C8, 16");
/* Stores the pair (arg, callback) in slot 0 to 3 of the table at +0x24DF0 of the HUD object.
   Returns 1, or 0 when there is no HUD object or the slot number is out of range. */
s32 func_L24_0041CE48(s32 arg,s32 callback,u32 slot) {
    P_0041CE48 *hud=D_L24_001D67C8;
    if(hud && slot<4) {hud->rows[slot].a=arg;hud->rows[slot].b=callback;return 1;}
    return 0;
}
/* localdecomp:end func_L24_0041CE48 */
