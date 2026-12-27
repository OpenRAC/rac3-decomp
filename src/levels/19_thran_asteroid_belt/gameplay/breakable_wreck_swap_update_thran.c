#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L19_003CDB98 */
extern void moby_class_bangles(struct Moby *, u16 *, s32 *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 enemy_take_hit_from_pvars(struct Moby *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern struct BreakableWreckSwapRecord *moby_spawn(s32, s32);
extern void moby_update_bounds(struct BreakableWreckSwapRecord *);
extern void moby_remove(struct Moby *);


/* Update of a breakable enemy or object with health in pvars+0x30. When the health runs out it
   throws its bangles as debris, spawns a class 0x1DF4 moby with the same transform in its place
   and removes itself. */
void breakable_wreck_swap_update_thran(struct Moby *moby) {
    struct BreakableWreckSwapUpdateThranVars *pvars = moby->pvar;
    struct BreakableWreckSwapRecord *wreck;
    vu0_v4 axis;
    vu0_v4 *axis_ptr;

    if (moby->state == 0) {
        u16 bangle_mask;
        s32 bangle_count;
        moby_class_bangles(moby, &bangle_mask, &bangle_count);
        moby->bangles = bangle_mask;
        if (pvars->unk_30 <= 0.0f) pvars->unk_30 = 30.0f;
        if (pvars->unk_34 <= 0) pvars->unk_30 = 30.0f;
        moby_set_state(moby, 1, -1);
    }
    if (enemy_take_hit_from_pvars(moby, 0, 0, 0) != 0) {
        pvars->unk_36 = pvars->unk_150;
    }
    if (pvars->unk_30 <= 0.0f) {
        axis_ptr = &axis;
        *axis_ptr = *(vu0_v4 *)&moby->matrix[2];
        vec_set_length(axis_ptr, axis_ptr, 0.040000003f);
        crate_debris_spawn(moby, moby->bangles, axis_ptr, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                          3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        wreck = moby_spawn(0x1DF4, 0x80);
        wreck->position = moby->position;
        wreck->rotation = moby->rotation;
        wreck->unk_C0 = moby->matrix[0];
        wreck->unk_D0 = moby->matrix[1];
        wreck->unk_E0 = moby->matrix[2];
        wreck->update_dist = moby->update_dist;
        wreck->draw_dist = moby->draw_dist;
        wreck->unk_34 &= 0xFFFE;
        wreck->unk_31 = 1;
        wreck->unk_98 = ((BreakableWreckSwapRecordUnk24 *)wreck->unk_24)->unk_10;
        moby_update_bounds(wreck);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L19_003CDB98 */
