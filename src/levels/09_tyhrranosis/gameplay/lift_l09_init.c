#include "common.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_003EA810 */
extern s32 loaded_chunk_tyhrranosis[];
extern void moby_set_state(void *, s32, s32);

/* On the lift's first frame records its base height and picks the starting state from its
   variant (pvars+0x76) and the current level chunk, placing it 10 units above or below the base
   where needed. */
void lift_l09_init(struct Moby *moby) {
    struct LiftL09Vars *pvars;
    if (moby->state != 0) return;
    pvars = moby->pvar;
    moby->update_dist = 0xFF;
    pvars->position_z = moby->position.z;
    if (pvars->unk_76 == 0) {
        s32 chunk = loaded_chunk_tyhrranosis[0];
        if (chunk == 0 || chunk == 2) {
            moby_set_state(moby, 1, -1);
        } else {
            moby->position.z += 10.0f;
            moby_set_state(moby, 3, -1);
        }
    } else {
        if (loaded_chunk_tyhrranosis[0] == 1) {
            moby_set_state(moby, 7, -1);
        } else {
            moby->position.z -= 10.0f;
            moby_set_state(moby, 5, -1);
        }
    }
}
/* localdecomp:end func_L09_003EA810 */
