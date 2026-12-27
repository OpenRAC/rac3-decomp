#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `wrench_update_animation`. Constants changed from PAL to NTSC-U: 6 -> 7; 14 ->
 * 17.
 */
extern struct Hero hero_us;

/* localdecomp:start func_L01_003377B8 */
/* The wrench object's animation: sequence 11 while the hero is in state 0x37, else from
   sequences 11, 19 and 18 back to 1. Both blends go through one helper that skips the call
   when the moby already plays the sequence; the current sequence comes from an int accessor
   narrowed to a byte, which is what leaves retail's `andi` and its copy of the raw value. */
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);

static inline s32 seq_00337E10(struct Moby *moby)
{
    return moby->cur_seq;
}

static inline void blend_00337E10(struct Moby *moby, s32 seq, s32 start, s32 frames)
{
    if (moby->cur_seq != seq) {
        moby_anim_blend_us(moby, seq, start, frames);
    }
}

/* Picks the wrench object's animation: sequence 11 while the hero is in state 0x37, otherwise
 * returns it to sequence 1 once it is playing 11, 19 or 18. */
void wrench_update_animation_us(struct Moby *moby)
{
    if (hero_us.state == 0x37) {
        blend_00337E10(moby, 11, 0, 7);
    } else {
        u8 seq = seq_00337E10(moby);

        if (seq == 11 || seq == 19 || seq == 18) {
            blend_00337E10(moby, 1, 0, 17);
        }
    }
}
/* localdecomp:end func_L01_003377B8 */
