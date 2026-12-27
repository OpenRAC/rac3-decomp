#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L10_003BC128 */
extern u8 zero_vector_zeldrin[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* Update for a breakable prop: on any damage it plays its sound, throws its pieces, drops its
   bolts and removes itself. */
void breakable_l10_prop_update(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        moby_break_apart(moby, 0x1FFF, zero_vector_zeldrin, 1, 30, 1.0f, 3.0f, 6.0f, 3.0f, 6.0f,
                          255, -1.0f, -1.0f, 180, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003BC128 */
