#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/kerwan_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_003F3DF8 */
#include "vu0.h"
extern u8 *D_001E015C;
extern void moby_sounds_stop(void *, s32);
extern f32 angle_add(f32, f32);
extern void vec_to_moby_space(void *, void *, void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Keeps the moby attached to a parent moby: on its first frame it records its position and
   rotation relative to the parent, and afterwards reapplies them. */
void attached_moby_update(struct Moby *moby) {
    struct AttachedMobyVars *pvars = moby->pvar;
    struct AttachedMobyParent *parent = D_001E015C + pvars->unk_00 * 256;
    vu0_v4 offset;

    if (parent == 0) {
        moby->mode_flags = (moby->mode_flags | 0x43) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
    }
    if (moby->state == 0) {
        pvars->angle = angle_add(moby->rotation.x, -parent->angle);
        pvars->angle2 = angle_add(moby->rotation.y, -parent->angle2);
        pvars->angle3 = angle_add(moby->rotation.z, -parent->angle3);
        vec_sub_ba(&offset, &moby->position, &parent->unk_10);
        vec_to_moby_space(parent, &pvars->unk_20, &offset, 0);
        moby_set_state(moby, 1, -1);
    } else {
        vec_rotate_by_matrix(&offset, &pvars->unk_20, &parent->unk_C0);
        vec_add_ab(&moby->position, &offset, &parent->unk_10);
        moby->rotation.x = angle_add(pvars->angle, parent->angle);
        moby->rotation.y = angle_add(pvars->angle2, parent->angle2);
        moby->rotation.z = angle_add(pvars->angle3, parent->angle3);
    }
}
/* localdecomp:end func_L16_003F3DF8 */
