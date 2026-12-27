#include "common.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L22_003EA600 */
extern s32 damage_queue_get(struct Moby *, s32, s32);
extern void moby_break_explode(struct Moby *, s32, s32, s32, s32, f32, f32, f32);

/* Breaks the moby (probably a breakable prop) once a hit of any kind is pending on it. */
void breakable_wreck_1edb_update(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0)) {
        moby_break_explode(moby, 0x1F, 0, 0x1EDB, 0xC050C020, 0.0f, -0.8f, 0.5f);
    }
}
/* localdecomp:end func_L22_003EA600 */
