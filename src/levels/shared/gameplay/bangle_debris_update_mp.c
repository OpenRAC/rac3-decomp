#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0051AD80 */
extern f32 render_time_fraction_mp;
extern s32 func_L01_003F7EE8(u8 *self);
extern s32 rand_below_mp(s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_remove(u8 *);

/* Update of a loose piece: it falls with drop physics until it lands (or, late on, at random),
   then fades out by 2 opacity a tick and removes itself. */
void bangle_debris_update_mp(u8 *moby)
{
    switch (moby[0x20]) {
    case 0:
        if (func_L01_003F7EE8(moby) != 0 ||
            (0.949999988079071044921875f < render_time_fraction_mp && rand_below_mp(10) == 0)) {
            moby_set_state(moby, 1, -1);
            *(u16 *)(moby + 0x34) |= 0x2800;
        }
        break;
    case 1:
        func_L01_003F7EE8(moby);
        if (moby[0x23] < 2)
            moby_remove(moby);
        else
            moby[0x23] -= 2;
        break;
    }
}
/* localdecomp:end func_L39_0051AD80 */
