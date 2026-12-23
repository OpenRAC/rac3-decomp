#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_0050B8B0 */
extern u8 hero_us[];
extern s32 hero_follower_sequence(s32, s32 *);
extern void func_003BE4F0(void *, s32, s32, s32);

/* Starts an animation blend on the moby stored at +0x2800 of the global block, using the value
 * looked up for the key, the given mode and fade; if the lookup fails and the moby is animating,
 * blends to animation 0 over 7. */
void hero_follower_set_anim(s32 key, s32 mode, f32 fade) {
    u8 *base = hero_us;
    s32 value;
    if (*(s32 *)(base + 0x2800) == 0 || *(s32 *)(base + 0x2804) == 0) {
        return;
    }
    if (hero_follower_sequence(key, &value) != 0) {
        func_003BE4F0(*(u8 **)(base + 0x2800), value, mode, (s32)fade);
    } else if (*(*(u8 **)(base + 0x2800) + 0x43) != 0) {
        func_003BE4F0(*(u8 **)(base + 0x2800), 0, 0, 7);
    }
}
/* localdecomp:end func_L01_0050B8B0 */
