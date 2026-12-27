#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* NTSC-U version of `heli_pack_update`. Constants changed from PAL to NTSC-U: 8 -> 10. */
#include "vu0.h"

/* localdecomp:start func_L01_00300608 */
extern s32 hero_state_us[];
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Update of the heli-pack moby: while the hero is in state 8 (the glide) it blends into sequence
   6, the spinning rotor. */
void heli_pack_update_us(struct Moby *a0) {
    if (hero_state_us[0] == 8) {
        if (a0->cur_seq != 6) {
            moby_anim_blend_us(a0, 6, 0, 10);
        }
    }
}
/* localdecomp:end func_L01_00300608 */
