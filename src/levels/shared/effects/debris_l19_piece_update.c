#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/* localdecomp:start func_L19_00345E20 */
#include "vu0.h"
extern f32 debris_l19_piece_scale_factor;
__asm__(".extern D_L19_001DD2A8, 4");
extern f32 angle_add(f32, f32);
extern void moby_remove(void *);

/*
 * Update of a flying piece: moves it by its velocity under gravity, spins it, and removes it when
 * the counter runs out.
 */
void debris_l19_piece_update(struct Moby *moby) {
    struct DebrisPiece2Vars *pvars = moby->pvar;

    moby->scale = moby->pclass->scale * debris_l19_piece_scale_factor;
    pvars->unk_00.z = pvars->unk_00.z - 0.006f;
    vec_add_ba(&moby->position, &moby->position, pvars);
    vec_add_ab(&moby->rotation, &moby->rotation, &pvars->unk_10);
    moby->rotation.x = angle_add(moby->rotation.x, pvars->unk_10.x);
    moby->rotation.y = angle_add(moby->rotation.y, pvars->unk_10.y);
    moby->rotation.z = angle_add(moby->rotation.z, pvars->unk_10.z);
    moby->class_byte--;
    if (moby->class_byte == 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L19_00345E20 */
