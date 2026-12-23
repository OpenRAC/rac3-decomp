#include "common.h"

/* localdecomp:start func_L01_003F3378 */
extern f32 D_L01_001D5FE8[2];
/* Sets a player's entry of the float table at D_L01_001D5FE8 (camera setup puts 0.85 there) and
   returns the entry's address. */
f32 *func_L01_003F3378(int player, f32 value) {
    f32 *entry = &D_L01_001D5FE8[player];
    *entry = value;
    return entry;
}
/* localdecomp:end func_L01_003F3378 */

LINKER_REMNANT("asm/levels", func_L01_003F3390);
