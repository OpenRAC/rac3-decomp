#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"

#include "structs/moby.h"
#include "vu0.h"
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 moby_get_colour_packed(void *);

/* localdecomp:start func_L07_003B43D8 */
extern void jumping_boss_start(u8 *);
extern void jumping_boss_reset(struct Moby *);

/* One-time setup of the jumping boss: fills its movement and turning parameters, saves the base
   health values, registers the spawn and reset callbacks and resets it. */
void jumping_boss_init_us(struct Moby *a0) {
    struct JumpingBossVars *p = a0->pvar;
    u16 t;

    p->damage.look_distance = 0x14;
    p->damage.look_height = 0xE;
    p->damage.aim_height = 1.0f;
    p->damage.life_state = 3;
    p->max_health = p->damage.max_health;
    p->damage.suckable = 0;
    p->damage.riftable = 0;
    t = a0->xp;
    p->damage.hit_sound = 0;
    p->walker.radius = 3.0f;
    p->walker.clearance = 1.2f;
    p->walker.step_up = 1.2f;
    p->walker.step_down = 1.2f;
    p->walker.max_slope = DEG_TO_RAD(180.0f);
    p->walker.turn_limit = DEG_TO_RAD(45.0f);
    p->walker.gravity = 0.0027222223579883575f;
    p->walker.stop_distance = 0.2f;
    p->base_health = t;
    walker_set_params(a0, 0.05000000074505806f, 0.3333333432674408f, DEG_TO_RAD(3.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
    p->unk_194 = jumping_boss_start;
    p->unk_198 = jumping_boss_reset;
    p->unk_1AD = 0xFF;
    p->unk_19C = -1;
    p->saved = moby_get_colour_packed(a0);
    jumping_boss_reset(a0);
}
/* localdecomp:end func_L07_003B43D8 */
