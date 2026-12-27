#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_0039D9D0 */
extern s32 damage_queue_get(struct Moby *, s32, s32);
extern void crate_debris_spawn(struct Moby *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_remove(struct Moby *);
extern u8 zero_vector[];

/* When anything hits the moby, throws its debris pieces and removes it. */
void debris_on_hit_update(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0)) {
        crate_debris_spawn(moby, 255, zero_vector, 255, 180, 0, 0, 35, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L03_0039D9D0 */
