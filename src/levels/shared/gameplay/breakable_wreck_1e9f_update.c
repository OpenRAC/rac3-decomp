#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003CFFB8 */
extern s32 damage_queue_get(s32, s32, s32);
extern void moby_break_with_effects(f32, s32, s32, f32, s32, s32, s32, s32, s32, s32, u32);

/* If `damage_queue_get` returns a record for the moby (probably a hit on it), breaks it apart
   with `moby_break_with_effects`, leaving class 7837. */
void breakable_wreck_1e9d_update(s32 a0) {
    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_break_with_effects(0.0f, a0, 31, 0.0f, 0, 7837, 1, 1, 1, 1, 0xC050C020);
    }
}
/* localdecomp:end func_L03_003CFFB8 */

/* localdecomp:start func_L03_003D0020 */
extern void moby_emit_glare_burst(u8 *, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern u16 rand_int(s32, s32);

/* Every 60 to 400 frames, throws a burst of 10 glares from the moby; the countdown is the
   halfword at +0x96. */
void glare_burst_emitter_update(u8 *moby) {
    if (*(u16 *)(moby + 150) == 0) {
        moby_emit_glare_burst(moby, 0, 10, 0.0f, 0.0f, 0.25f, -0.04f, 1.0f, -8.0f, 7.0f);
        *(u16 *)(moby + 150) = rand_int(60, 400);
    }
    (*(u16 *)(moby + 150))--;
}
/* localdecomp:end func_L03_003D0020 */

/* localdecomp:start func_L03_003D00A8 */
extern void moby_break_with_effects(f32, s32, s32, f32, s32, s32, s32, s32, s32, s32, u32);
extern s32 damage_queue_get(s32, s32, s32);
/* If `damage_queue_get` returns a record for the moby (probably a hit on it), breaks it apart
   with `moby_break_with_effects`, leaving class 7839. */
void breakable_wreck_1e9f_update(u8 *moby) {
    if (((s32 (*)(u8 *, s32, s32))damage_queue_get)(moby, -1, 0)) {
        ((void (*)(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32))moby_break_with_effects)(moby, 31, 0, 7839, 1, 1, 1, 0, 0xC050C020, 1.5f, 8.0f);
    }
}
/* localdecomp:end func_L03_003D00A8 */
