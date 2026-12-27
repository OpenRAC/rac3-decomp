#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L18_00352288 */

extern void vehicle_move_and_collide(void *);
extern struct Hero hero;

/* Update of the vehicle while it is left to drift: damps its sideways velocity, applies gravity
   (twice as strong when the hero is not riding it) and moves it. */
void vehicle_drift_update(struct Moby *moby) {
    struct VehicleVars *pvars = moby->pvar;

    pvars->drift_offset.x = pvars->drift_offset.x - pvars->drift_offset.x * 0.060000002f;
    if (fabs_asm(pvars->drift_offset.x) < 0.001f) {
        pvars->drift_offset.x = 0.0f;
    }
    pvars->drift_offset.y = pvars->drift_offset.y - pvars->drift_offset.y * 0.060000002f;
    if (fabs_asm(pvars->drift_offset.y) < 0.001f) {
        pvars->drift_offset.y = 0.0f;
    }
    pvars->drift_offset.z -= 0.00392f;
    if (hero.state != 0x31 || hero.vehicle_moby != moby) {
        pvars->drift_offset.z -= 0.00392f;
    }
    vehicle_move_and_collide(moby);
}
/* localdecomp:end func_L18_00352288 */
