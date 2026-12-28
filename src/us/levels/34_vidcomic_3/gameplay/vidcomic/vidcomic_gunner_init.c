#include "common.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* localdecomp:start func_L34_0034FB88 */
extern void moby_set_state(void *, s32, s32);
extern struct Hero D_001A4BE0_0034FB88;
extern s32 *vidcomic_splines_l34_us[];

/* Initializes a moby's vars with constants, sets its y to a global height, copies that height into
 * each point of its path table, then enters state 1 (with flags set) or state 2 depending on a vars
 * flag. */
void vidcomic_gunner_init_us(struct Moby *obj)
{
    struct VidcomicGunnerVars *p = obj->pvar;
    s32 *tbl;
    s32 i;

    p->damage.aim_height = 0.75f;
    p->damage.health = 3.0f;
    p->walker_radius = 0.5f;
    p->clearance = 0.5f;
    p->step_up = 0.5f;
    p->step_down = 1.0f;
    p->max_slope = DEG_TO_RAD(45.0f);
    p->turn_limit = DEG_TO_RAD(20.0f);
    p->gravity = 0.0027222224f;
    obj->mode_flags |= 0x100;
    obj->position.y = D_001A4BE0_0034FB88.pos.y;
    if (p->spline_index != -1) {
        tbl = vidcomic_splines_l34_us[p->spline_index];
        for (i = 0; i < tbl[0]; i++) {
            *(f32 *)((u8 *)tbl + 0x14 + i * 16) = D_001A4BE0_0034FB88.pos.y;
        }
    }
    if (p->starts_hidden != 0) {
        obj->collision = 0;
        obj->mode_flags |= 0x41;
        moby_set_state(obj, 1, -1);
    } else {
        moby_set_state(obj, 2, -1);
    }
}
/* localdecomp:end func_L34_0034FB88 */
