#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/shared_vehicles_records.h"
#include "structs/enemy.h"


/* localdecomp:start func_L01_0045B538 */
extern void walker_probe_ground(struct Moby *, struct WalkerRecord *, f32);
extern struct HitReaction *moby_reaction_vars(struct Moby *);
extern void walker_restore_position(struct Moby *, struct WalkerRecord *);
extern s32 walker_inside_boundary(struct Moby *);
extern s32 walker_below_zone_height(struct Moby *, struct WalkerRecord *);
extern void damage_queue_add_unpushed(struct Moby *, s32, s32, u8 *, f32);


/* The shorter form of walker_check_ground used by walker_move_by: undoes a step onto flagged
   ground, keeps the moby on the ground, updates the grounded and airborne counts and boundary
   flags, and applies the water or death-zone kill. */
void walker_check_ground_short(struct Moby *moby, struct WalkerRecord *walker) {
    s32 blocked = 0;
    struct HitReaction *zone;
    f32 moby_z;
    f32 ground_z;

    walker_probe_ground(moby, walker, 0.0f);
    if (walker->ground_material != -1 && walker->ground_frames != 0) {
        zone = moby_reaction_vars(moby);
        if (zone != 0 && zone->checks_ground != 0 && zone->lethal_materials != 0 &&
            ((zone->lethal_materials >> walker->ground_material) & 1)) {
            blocked = 1;
            walker->status |= 0x200;
        }
    }
    if (blocked) {
        walker_restore_position(moby, walker);
        walker_probe_ground(moby, walker, 0.0f);
    }
    moby_z = moby->position.z;
    ground_z = walker->ground_z;
    if (moby_z <= ground_z) {
        if (ground_z <= moby_z - walker->velocity.z) {
            moby->position.z = ground_z;
        }
        walker->air_frames = 0;
        (walker->ground_frames)++;
    } else {
        walker->ground_frames = 0;
        (walker->air_frames)++;
    }
    if (walker->state & 1) {
        if (walker_inside_boundary(moby)) {
            walker->state &= ~1;
        } else {
            walker->status |= 0x100;
        }
    }
    if (walker->flags & 0x200) {
        if (walker_below_zone_height(moby, walker)) {
            damage_queue_add_unpushed(moby, 0, 0x10000, &moby->position, 255.0f);
        }
    }
}
/* localdecomp:end func_L01_0045B538 */
