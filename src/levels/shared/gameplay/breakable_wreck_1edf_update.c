#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_004022A0 */
extern s32 damage_queue_get(s32, s32, s32);
extern void moby_break_explode(f32, f32, f32, s32, s32, s32, s32, u32);

/* If the moby has been hit, breaks it with `moby_break_explode` using a second set of piece mask,
   offsets and color. */
void breakable_wreck_1edf_update(s32 moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_break_explode(2.5f, -5.6f, 1.0f, moby, 31, 0, 7903, 0xC0508080);
    }
}
/* localdecomp:end func_L20_004022A0 */
