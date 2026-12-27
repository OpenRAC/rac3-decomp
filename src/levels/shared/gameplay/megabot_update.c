#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "common.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L06_003506E0 */
extern void megabot_place_turret(void *arg0, u8 *arg1);
extern u8 megabot_state_table[];
extern void megabot_init(struct Moby *, void *);
extern s32 megabot_upkeep(struct Moby *, void *);
extern s32 moby_state_table_run(struct Moby *, void *);
extern void megabot_stomp(struct Moby *, void *);
extern void megabot_thruster_wash(struct Moby *, void *);
extern void megabot_update_thrusters(struct Moby *, void *);
/* Per-frame update of the Megabot: initializes it in state 0, runs its table-driven state code,
   then places its turret, handles the stomp and runs two more of its effects. */
void megabot_update(struct Moby *moby) {
    struct MegabotVars3 *pvars;
    if (moby->mode_flags & 2) return;
    pvars = moby->pvar;
    if (moby->state == 0) megabot_init(moby, pvars);
    if (megabot_upkeep(moby, pvars) == 0) return;
    if (moby_state_table_run(moby, megabot_state_table)) {
        ((void (*)(struct Moby *, void *))megabot_place_turret)(moby, pvars);
        megabot_stomp(moby, pvars);
        megabot_thruster_wash(moby, pvars);
        megabot_update_thrusters(moby, pvars);
    }
}
/* localdecomp:end func_L06_003506E0 */
