#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L18_00351688 */

extern void vehicle_move_and_collide_us(void *);
extern struct Hero hero_us;

/* Update of the vehicle while it is left to drift: damps its sideways velocity, applies gravity
   (twice as strong when the hero is not riding it) and moves it. */
void vehicle_drift_update_us(struct Moby *moby) {
    struct VehicleVars *v = moby->pvar;

    v->drift_offset.x = v->drift_offset.x - v->drift_offset.x * 0.0500000045f;
    if (fabs_asm(v->drift_offset.x) < 0.001f) {
        v->drift_offset.x = 0.0f;
    }
    v->drift_offset.y = v->drift_offset.y - v->drift_offset.y * 0.0500000045f;
    if (fabs_asm(v->drift_offset.y) < 0.001f) {
        v->drift_offset.y = 0.0f;
    }
    v->drift_offset.z -= 0.00272222236f;
    if (hero_us.state != 0x31 || hero_us.vehicle_moby != moby) {
        v->drift_offset.z -= 0.00272222236f;
    }
    vehicle_move_and_collide_us(moby);
}
/* localdecomp:end func_L18_00351688 */
