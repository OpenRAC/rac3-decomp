#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00351CB0 */
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ s32 unk_18;
} V_350DA0;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 pad20[0x10];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 pad31[0x68 - 0x31];
    /* 0x68 */ V_350DA0 *unk_68;
} O_350DA0;
extern struct Moby *moby_spawn(s32, s32);
extern void vidcomic_flamethrower_update(O_350DA0 *);
/* Spawns the flamethrower moby at the given moby's position, runs its first update and returns
   it (0 if no moby slot is free). */
O_350DA0 *vidcomic_flamethrower_spawn(O_350DA0 *source) {
    struct Moby *moby = moby_spawn(5951, 128);
    if (moby != 0) {
        moby->update_dist = 255;
        ((V_350DA0 *)moby->pvar)->unk_18 = 0;
        *(vu0_q *)&moby->position = source->pos;
        vidcomic_flamethrower_update(moby);
    }
    return moby;
}
/* localdecomp:end func_L30_00351CB0 */
