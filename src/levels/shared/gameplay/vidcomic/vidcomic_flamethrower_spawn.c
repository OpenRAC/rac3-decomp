#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00351CB0 */
typedef int u128_350DA0 __attribute__((mode(TI)));
typedef struct { u8 pad[0x18]; s32 x18; } V_350DA0;
typedef struct { u8 pad[0x10]; u128_350DA0 pos; u8 pad20[0x10]; u8 x30; u8 pad31[0x68 - 0x31]; V_350DA0 *x68; } O_350DA0;
extern O_350DA0 *moby_spawn(s32, s32);
extern void vidcomic_flamethrower_update(O_350DA0 *);
/* Spawns the flamethrower moby at the given moby's position, runs its first update and returns
   it (0 if no moby slot is free). */
O_350DA0 *vidcomic_flamethrower_spawn(O_350DA0 *source) {
    O_350DA0 *moby = moby_spawn(5951, 128);
    if (moby != 0) {
        moby->x30 = 255;
        moby->x68->x18 = 0;
        moby->pos = source->pos;
        vidcomic_flamethrower_update(moby);
    }
    return moby;
}
/* localdecomp:end func_L30_00351CB0 */
