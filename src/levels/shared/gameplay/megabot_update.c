#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "common.h"

/* localdecomp:start func_L06_003506E0 */
extern void megabot_place_turret(void *arg0, u8 *arg1);
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad1[52 - 33];
    u16 flags;
    u8 pad2[104 - 54];
    void *vars;
} MegabotMoby;
extern u8 megabot_state_table[];
extern void megabot_init(MegabotMoby *, void *);
extern s32 megabot_upkeep(MegabotMoby *, void *);
extern s32 moby_state_table_run(MegabotMoby *, void *);
extern void megabot_stomp(MegabotMoby *, void *);
extern void megabot_thruster_wash(MegabotMoby *, void *);
extern void megabot_update_thrusters(MegabotMoby *, void *);
/* Per-frame update of the Megabot: initializes it in state 0, runs its table-driven state code,
   then places its turret, handles the stomp and runs two more of its effects. */
void megabot_update(MegabotMoby *moby) {
    void *pvars;
    if (moby->flags & 2) return;
    pvars = moby->vars;
    if (moby->state == 0) megabot_init(moby, pvars);
    if (megabot_upkeep(moby, pvars) == 0) return;
    if (moby_state_table_run(moby, megabot_state_table)) {
        ((void (*)(MegabotMoby *, void *))megabot_place_turret)(moby, pvars);
        megabot_stomp(moby, pvars);
        megabot_thruster_wash(moby, pvars);
        megabot_update_thrusters(moby, pvars);
    }
}
/* localdecomp:end func_L06_003506E0 */
