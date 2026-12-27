#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L01_00300678 */
extern s32 hero_state[];
extern void moby_anim_blend(void *, s32, s32, s32);

/* Update of the heli-pack moby: while the hero is in state 8 (the glide) it blends into sequence
   6, the spinning rotor. */
void heli_pack_update(struct Moby *moby) {
    if (hero_state[0] == 8) {
        if (moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, 0, 8);
        }
    }
}
/* localdecomp:end func_L01_00300678 */
