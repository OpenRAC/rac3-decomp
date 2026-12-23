#include "common.h"
#include "names/levels/level_24.h"

/* localdecomp:start func_L24_0035A908 */
#include "vu0.h"

extern void hover_enemy_shift_height(void *, f32);

/* Ends the charge if the moby is in state 9 or the flag is set: adds the flight velocity back
   onto its position, undoes the hover height shift and clears mode bit 0x100. */
void hover_enemy_end_charge(u8 *moby, s32 force) {
    u8 *pvars;
    if (force != 0 || moby[0x20] == 9) {
        pvars = *(u8 **)(moby + 0x68);
        vec_add_ab(moby + 0x10, moby + 0x10, pvars + 0x170);
        hover_enemy_shift_height(moby, -*(f32 *)(pvars + 0x1BC));
        *(u16 *)(moby + 0x34) &= 0xFEFF;
    }
}
/* localdecomp:end func_L24_0035A908 */
