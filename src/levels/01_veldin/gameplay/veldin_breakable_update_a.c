#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003B1DC0 */
extern u8 zero_vector;
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);
/* Breakable object: once it takes a hit it plays its sound, throws debris, drops bolts and
   removes itself. */
void veldin_breakable_update_a(struct Moby *moby) {
    moby->mode_flags |= 0x800;
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x7F, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003B1DC0 */

/* localdecomp:start func_L01_003B1E88 */
/* Breakable object: once it takes a hit it plays its sound, throws debris, drops bolts and
   removes itself. Identical to `veldin_breakable_update_a`. */
void veldin_breakable_update_b(struct Moby *moby) {
    moby->mode_flags |= 0x800;
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x7F, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003B1E88 */
