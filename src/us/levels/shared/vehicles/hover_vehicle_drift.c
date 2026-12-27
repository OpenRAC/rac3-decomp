#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00543CF8 */
#include "vu0.h"

typedef struct HoverDriftVars HoverDriftVars;
typedef struct HoverDriftVehicle HoverDriftVehicle;


extern s32 hover_vehicle_collide_move_us(void *);

/* Physics of a vehicle that is not being flown: damps its velocity and lets it fall (twice as
   fast when empty; with a gunner aboard the fall is damped instead), moves it, and records
   whether it is still in motion. Returns 1 if it hit something. */
s32 hover_vehicle_drift_us(struct Moby *a) {
    HoverDriftVars *o = a->pvar;
    s32 r;

    o->unk_290 -= o->unk_290 * 0.05000000447034836f;
    if (fabs_asm(o->unk_290) < 0.001f) {
        o->unk_290 = 0;
    }
    o->unk_294 -= o->unk_294 * 0.05000000447034836f;
    if (fabs_asm(o->unk_294) < 0.001f) {
        o->unk_294 = 0;
    }
    if (o->vehicle != 0 && o->vehicle->unk_2DC != 0) {
        o->unk_298 -= o->unk_298 * 0.05000000447034836f;
        if (fabs_asm(o->unk_298) < 0.001f) {
            o->unk_298 = 0;
        }
    } else {
        o->unk_298 -= 0.0027222223579883575f;
        if (o->vehicle != 0 && o->vehicle->unk_2DC == 0 && o->vehicle->unk_2D8 == 0) {
            o->unk_298 -= 0.0027222223579883575f;
        }
    }
    r = hover_vehicle_collide_move_us(a);
    if (r != 0 && o->unk_298 == 0.0f) {
        o->vehicle->unk_300 = 0;
    } else {
        o->vehicle->unk_300 = 1;
    }
    return r;
}
/* localdecomp:end func_L39_00543CF8 */
