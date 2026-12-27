#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"
#include "vu0.h"

/* localdecomp:start func_L21_003B2A40 */
extern struct Moby *moby_spawn(s32, s32);
void vec_set_length(void *, void *, f32);

/*
 * Spawns a class 0x1C79 moby 0.25 units from the given moby along its matrix row, with its
 * rotation and forward axis; stores twice arg1 in pvars +0x14. Returns it, or 0.
 */
struct Moby *obani_timed_blast_shot_spawn(struct ObaniTimedBlastMember *owner, s32 arg1) {
    struct Moby *moby;
    struct ObaniTimedBlastShotVars *pvars;
    vu0_v4 offset;

    moby = moby_spawn(0x1C79, 0x80);
    if (moby != 0) {
        moby->parent = owner;
        moby->update_dist = 0xFF;
        moby->position = owner->pos;
        pvars = moby->pvar;
        moby->rotation = owner->rotation;
        vec_set_length(&offset, &owner->unk_E0, 0.25f);
        vec_add_ab(&moby->position, &offset, &moby->position);
        pvars->unk_00 = owner->matrix;
        pvars->unk_14 = (s32) ((f32) arg1 + (f32) arg1);
    }
    return moby;
}
/* localdecomp:end func_L21_003B2A40 */
