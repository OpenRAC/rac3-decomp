#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_004018A8 */
extern s32 damage_queue_get(struct Moby *, s32, s32);
extern void moby_break_explode(struct Moby *, s32, s32, s32, s32, f32, f32, f32);
/* If the moby has been hit, breaks it with `moby_break_explode` using this object's piece mask,
   offsets and color. */
void breakable_wreck_1eae_update(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0)) {
        moby_break_explode(moby, 7, 0, 7854, 0xC050C020, 0.7f, -0.2f, 0.25f);
    }
}
/* localdecomp:end func_L20_004018A8 */
