#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

extern void searchlight_drone_init(struct Moby *);

/* localdecomp:start func_L19_003AB928 */

extern void walker_set_params(void *, f32, f32, f32, f32);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);

/* Initializes the searchlight enemy's pvars: walker speeds, health (100 unless preset), cleared
   timers and sound slot, its starting position and a joint layer, then enters state 1. */
void searchlight_drone_init(struct Moby *moby) {
    SearchlightInitVars *pvars = moby->pvar;
    s32 seven;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.light_hit_key = 0;
    seven = 7;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.behavior = 3;
    pvars->reaction.death_key = 0;
    pvars->unk_9C = 0;
    pvars->reaction.state = seven;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.finish_frame = 0xFF;
    pvars->walker_radius = 0.7f;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->clearance = 0.5f;
    pvars->step_up = 0.5f;
    pvars->step_down = 1.0f;
    pvars->max_slope = 1.5707964f;
    pvars->turn_limit = 0.34906584f;
    walker_set_params(moby, 0.0024f, 0.060000002f, 0.0033510325f, 0.12566371f);
    pvars->damage.look_distance = 20;
    pvars->damage.look_height = 14;
    if (pvars->damage.max_health == 0) {
      pvars->damage.max_health = 100;
      pvars->damage.health = 100.0f;
    }
    pvars->damage.life_state = 1;
    pvars->damage.aim_height = 2.0f;
    pvars->damage.hit_sound = 0;
    moby->mode_flags |= 0x10;
    pvars->unk_278 = -1;
    pvars->map_path_index = 0;
    pvars->unk_248 = 0;
    pvars->unk_250 = 0;
    pvars->unk_254 = 0;
    pvars->unk_274 = 0;
    pvars->unk_24C = 0;
    pvars->unk_264 = 0;
    pvars->unk_26C = 0;
    pvars->unk_268 = 0;
    pvars->unk_27C = 0;
    pvars->unk_290 = *(vu0_q *)&moby->position;
    joint_layer_hook(moby, 0, pvars->layer);
    moby_set_state(moby, 1, 1);
}
/* localdecomp:end func_L19_003AB928 */
