#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_005437C8 */
extern s32 hover_vehicle_burn_point_ids;
extern void hover_vehicle_bob(struct Moby *a);
extern void hover_vehicle_joints_update(struct Moby *a);
extern void vehicle_spawn_damage_effects(int a, struct Moby *b, int c, void *d);

typedef struct {
    /* 0x000 */ u8 pad_00[0x384];
    /* 0x384 */ int vehicle;
} HoverVehicleAnimateVars;


/* Per-frame cosmetics of a vehicle: the hover bob, the animated joints and exhaust, and one more
   update over 6 entries of a table (purpose unknown). */
void hover_vehicle_animate(struct Moby *moby)
{
    int vehicle = ((HoverVehicleAnimateVars *)moby->pvar)->vehicle;
    hover_vehicle_bob(moby);
    hover_vehicle_joints_update(moby);
    vehicle_spawn_damage_effects(vehicle, moby, 6, &hover_vehicle_burn_point_ids);
}
/* localdecomp:end func_L39_005437C8 */
