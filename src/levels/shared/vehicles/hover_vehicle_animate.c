#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005437C8 */
extern s32 hover_vehicle_burn_point_ids;
extern void hover_vehicle_bob(u8 *a);
extern void hover_vehicle_joints_update(u8 *a);
extern void vehicle_spawn_damage_effects(int a, u8 *b, int c, void *d);

/* Per-frame cosmetics of a vehicle: the hover bob, the animated joints and exhaust, and one more
   update over 6 entries of a table (purpose unknown). */
void hover_vehicle_animate(u8 *moby)
{
    int vehicle = *(int *)(*(u8 **)(moby + 104) + 900);
    hover_vehicle_bob(moby);
    hover_vehicle_joints_update(moby);
    vehicle_spawn_damage_effects(vehicle, moby, 6, &hover_vehicle_burn_point_ids);
}
/* localdecomp:end func_L39_005437C8 */
