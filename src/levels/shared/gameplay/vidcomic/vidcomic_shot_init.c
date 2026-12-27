#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_003A11E0 */
extern f32 vidcomic_l31_shot_scale;
extern void moby_sounds_stop(struct Moby *, s32);
/*
 * Initializes a shot: sets its scale (smaller for secondary shots, which also lose their collision
 * and sounds) and two parameters of its pvars.
 */
void vidcomic_shot_init(struct Moby *moby) {
    struct VidcomicShotVars *vars = moby->pvar;
    f32 scale = 1.0f;
    if (vars->is_primary == 0) {
        scale = vars->scale;
    }
    moby->scale = moby->pclass->scale * vidcomic_l31_shot_scale * scale;
    if (vars->is_primary == 0) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    vars->unk_0C = 4;
    vars->unk_0E = 15;
}
/* localdecomp:end func_L31_003A11E0 */

/* localdecomp:start func_L31_003A1270 */

extern void light_release(void *);
extern void moby_remove(struct Moby *);

/* Removes a shot, first releasing its light if it is a primary one. */
void vidcomic_shot_remove(struct Moby *moby) {
    struct VidcomicShotVars *vars = moby->pvar;
    if (vars->is_primary) light_release(&vars->light_handle);
    moby_remove(moby);
}
/* localdecomp:end func_L31_003A1270 */
