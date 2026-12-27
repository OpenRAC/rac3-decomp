#include "common.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_003A8D68 */
#include "vu0.h"

extern s32 vidcomic_hero_view_clamp_enabled;
extern s32 vidcomic_camera_override_enabled;
extern vu0_q vidcomic_camera_zone_positions[];
extern s32 moby_state_entered(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);

/* Update of the vid-comic camera controller moby: in state 0 clears its smoothing state and the
   32 camera zone offsets, turns on the clamp that keeps the hero in view, and moves to state 1. */
void vidcomic_camera_moby_update(struct Moby *moby) {
    struct VidcomicCameraMobyVars *pvars = moby->pvar;
    s32 i;

    if (moby->state == 0) {
        if (moby_state_entered(moby)) {
            vidcomic_camera_override_enabled = 0;
            vidcomic_hero_view_clamp_enabled = 1;
            moby->update_dist = 0xFF;
            qzero(pvars);
            qzero(&pvars->unk_10);
            pvars->unk_20 = 0;
            pvars->unk_24 = 0;
            pvars->unk_28 = 0;
            for (i = 0x1F; i >= 0; i--) {
                qzero(&vidcomic_camera_zone_positions[i]);
            }
        }
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L30_003A8D68 */
