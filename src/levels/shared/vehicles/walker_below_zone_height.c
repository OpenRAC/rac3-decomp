#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_below_zone_height.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_0045D158 */
extern struct HitReaction *moby_reaction_vars(struct Moby *);
extern f32 gravity_height_at(u8 *);
extern s32 level_custom_gravity __attribute__((section(".sdata")));


/* Returns 1 when the moby, while above its ground, is more than 0.5 below the height of its zone
   (probably the water surface). */
s32 walker_below_zone_height(struct Moby *moby, struct WalkerRecord *walker) {
    struct HitReaction *zone;
    s32 submerged;
    f32 height;
    if (moby->position.z <= walker->ground_z) {
        return 0;
    }
    zone = moby_reaction_vars(moby);
    if (zone == 0) {
        return 0;
    }
    submerged = 0;
    if (level_custom_gravity != 0) {
        height = gravity_height_at(&moby->position);
        if (height < zone->minimum_height - 0.5f) {
            submerged = 1;
        }
    } else {
        height = moby->position.z;
        if (height < zone->minimum_height - 0.5f) {
            submerged = 1;
        }
    }
    return submerged;
}
/* localdecomp:end func_L01_0045D158 */
