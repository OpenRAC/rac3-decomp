#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L22_003E94D8 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern void moby_record_motion(void *, void *, void *, void *);
/*
 * Takes a point 0.12 units behind the moby along its matrix row and passes that offset and the
 * moby's rotation to `moby_record_motion` on pvars +0x30.
 */
void conveyor_record_motion_mylon(struct Moby *moby) {
    struct VarsRecord *pvars = moby->pvar;
    f32 point[4];
    f32 offset[4];
    vec_set_length(point, &moby->matrix[1], -0.120000005f);
    vec_add_ba(point, point, &moby->position);
    vec_sub_ba(offset, point, &moby->position);
    moby_record_motion(&pvars->unk_30, offset, &moby->rotation, &moby->rotation);
}
/* localdecomp:end func_L22_003E94D8 */
