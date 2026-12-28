#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/obani_moons_records.h"
#include "structs/moby.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(struct ObaniPathEnemyRecord2 *, s32, s32, s32);
extern s32 obani_path_enemy_init_us(struct Moby *);

/* localdecomp:start func_L11_003A7E98 */
extern void walker_set_params(void *, f32, f32, f32, f32);

/* Sets up the path enemy's pvars (walker limits, 100 health) and starts it in state 1. Always
   returns 0. */
s32 obani_path_enemy_init_us(struct Moby *a0)
{
    struct ObaniPathEnemyRecord *v = a0->pvar;

    a0->bangles = 0xFF;
    v->reaction.probe_range = 0.5f;
    v->reaction.probe_offset = 0.5f;
    v->reaction.no_flinch = 1;
    v->reaction.light_hit_key = 0;
    v->reaction.heavy_hit_key = 0;
    v->reaction.death_key = 0;
    v->reaction.state = 6;
    v->reaction.behavior = 3;
    v->reaction.repel = 0.150000006f;
    v->reaction.finish_frame = 0xFF;
    v->walker.radius = 0.699999988f;
    v->walker.clearance = 0.5f;
    v->walker.step_up = 0.5f;
    v->walker.step_down = 1.0f;
    v->walker.max_slope = DEG_TO_RAD(45.0f);
    v->walker.turn_limit = DEG_TO_RAD(20.0f);
    v->walker.gravity = 0.0027222223579883575f;
    walker_set_params(a0, 0.013888888992369175f, 0.3333333432674408f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    v->damage.look_distance = 0x14;
    v->damage.look_height = 0xE;
    if (v->damage.max_health == 0) {
        v->damage.max_health = 100;
        v->damage.health = 100.0f;
    }
    v->damage.hit_sound = 1;
    v->damage.life_state = 1;
    v->damage.aim_height = 2.0f;
    moby_set_state(a0, 1, 0);
    if (a0->cur_seq != 2) {
        moby_anim_blend_us(a0, 2, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L11_003A7E98 */
