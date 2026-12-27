#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "common.h"
typedef vu0_v4 t0v;
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern void gadgebot_dismount_us(struct Moby *);
extern void gadgebot_dismount_us(struct Moby *obj);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* localdecomp:start func_U_L19_00334958 */
extern void moby_pick_end_point(void *, void *, void *);
extern void moby_anim_blend_us(u8 *, s32, s32, s32);
extern char hero_position_us[];


/* Takes a Gadgebot off what it is riding: picks an end point beside it and, if the way there is
   clear, clears the mount's triggered flag and hops down (state 16). */
void gadgebot_dismount_us(struct Moby *obj) {
    t0v t0;
    vu0_v4 t1;
    struct GadgebotDismountVars *vars = obj->pvar;
    moby_pick_end_point(vars->moby, hero_position_us, &t0);
    t1 = t0;
    t1.z += vars->walker_radius + vars->clearance;
    if (coll_sphere_push(&t1, 0, obj, vars->walker_radius) == 0) {
        *(vu0_v4 *)&vars->exit_point = t0;
        moby_set_triggered(vars->moby, 0);
        vars->moby = 0;
        obj->collision = (((s32 *)obj->pclass))[4];
        moby_set_state(obj, 0x10, 4);
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 0x14);
        }
    }
}
/* localdecomp:end func_U_L19_00334958 */
