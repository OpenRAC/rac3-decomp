#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/shared_weapons.h"

/* localdecomp:start func_L01_00301F98 */
extern vu0_v4 nanotech_orbit_offsets[];
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ f32 unk_28;
} NanotechOrbPositionOrbPoint;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u8 *orb_point;
} NanotechOrbPositionPvars;


/* Writes to out the position of nanotech orb idx: its shared offset turned about the holder's
   axis (and scaled to the orb's radius in state 2), added to the holder's anchor and raised by
   the bob height. */
void nanotech_orb_position(struct Moby *moby, struct MineThrowVars *out, s32 orb) {
    vu0_v4 offset;
    struct NanotechVars *pvars;
    NanotechOrbPositionOrbPoint *orb_point;
    pvars = moby->pvar;
    vec_rotate_axis(&offset, &nanotech_orbit_offsets[orb], &pvars->axis, pvars->axis.w);
    orb_point = ((NanotechOrbPositionPvars *)((u8 *)pvars + (orb << 2)))->orb_point;

    if (orb_point != 0 && moby->state == 2)
        vec_set_length(&offset, &offset, orb_point->unk_28);
    vec_add_ba(out, &pvars->anchor, &offset);
    out->unk_00.z += pvars->bob_height;
}
/* localdecomp:end func_L01_00301F98 */
