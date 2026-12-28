#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B1768 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 moby_get_colour_packed(void *);
extern void wheeled_boss_reset(struct Moby *);
extern void wheeled_boss_start(u8 *);

/* Initialises a walker moby's vars: sets speeds and limits, calls walker_set_params, installs two
 * callbacks (`wheeled_boss_start` and `wheeled_boss_reset`), stores an id and then calls
 * `wheeled_boss_reset`. */
void wheeled_boss_init_us(struct Moby *a0)
{
    struct WheeledBossVars *p = a0->pvar;
    u16 t;

    p->damage.aim_height = 1.0f;
    p->damage.look_distance = 0x14;
    p->damage.look_height = 0xE;
    p->damage.life_state = 3;
    p->max_health = p->damage.max_health;
    p->damage.suckable = 0;
    p->damage.riftable = 0;
    t = a0->xp;
    p->damage.hit_sound = 0;
    p->unk_D4 = 0;
    p->walker_radius = 3.0f;
    p->clearance = 1.0f;
    p->step_up = 1.5f;
    p->step_down = 0.25f;
    p->max_slope = DEG_TO_RAD(180.0f);
    p->turn_limit = DEG_TO_RAD(10.0f);
    p->gravity = 0.0027222224f;
    p->base_health = t;
    walker_set_params(a0, 0.0055555557f, 0.16666667f, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
    p->unk_194 = wheeled_boss_start;
    p->unk_198 = wheeled_boss_reset;
    p->unk_1AD = 0xFF;
    p->unk_19C = -1;
    p->colour = moby_get_colour_packed(a0);
    wheeled_boss_reset(a0);
}
/* localdecomp:end func_L07_003B1768 */
