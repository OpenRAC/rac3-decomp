#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L10_003C6208 */
extern s32 D_L10_001D6694_003C6208;
extern CutscenePlayback cutscene_scene_us;
extern f32 angle_add_us(f32, f32);

/*
 * Updates a moby: when the global mode is 2 and a state counter lies in a 30-frame window, turns
 * its angle by 0.105 rad; otherwise copies a flag bit and a value from the parent.
 */
void cutscene_turning_moby_update_us(struct Moby *m) {
    s32 v = D_L10_001D6694_003C6208;
    struct MobyClass *p;

    if (v == 2) {
        if (cutscene_scene_us.slot == v && (u32)(cutscene_scene_us.frame - 0x14B) < 0x1E) {
            m->rotation.z = angle_add_us(m->rotation.z, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        }
    } else {
        p = m->pclass;
        m->mode_flags &= 0xFFBE;
        m->mode_flags |= p->mode_flags & 0x1000;
        m->collision = p->collision;
    }
}
/* localdecomp:end func_L10_003C6208 */
