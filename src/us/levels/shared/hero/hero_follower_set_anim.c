#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_0050B8B0 */
extern struct Hero hero_us;
extern s32 hero_follower_sequence(s32, s32 *);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/*
 * Starts an animation blend on the moby stored of the global block, using the value looked up for
 * the key, the given mode and fade; if the lookup fails and the moby is animating, blends to
 * animation 0 over 7.
 */
void hero_follower_set_anim_us(s32 key, s32 mode, f32 fade) {
    struct Hero *base = &hero_us;
    s32 value;
    if (base->unk_2800 == 0 || base->unk_2804 == 0) {
        return;
    }
    if (hero_follower_sequence(key, &value) != 0) {
        moby_anim_blend_us(base->unk_2800, value, mode, (s32)fade);
    } else if (*((u8 *)base->unk_2800 + 0x43) != 0) {
        moby_anim_blend_us(base->unk_2800, 0, 0, 7);
    }
}
/* localdecomp:end func_L01_0050B8B0 */
