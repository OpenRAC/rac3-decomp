#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

extern void searchlight_drone_init_us(struct Moby *);

/* localdecomp:start func_L19_003A9D50 */

extern void walker_set_params(void *, f32, f32, f32, f32);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);

/* Initializes the searchlight enemy's pvars: walker speeds, health (100 unless preset), cleared
   timers and sound slot, its starting position and a joint layer, then enters state 1. */
void searchlight_drone_init_us(struct Moby *m) {
    SearchlightInitVars *v = m->pvar;
    s32 seven;
    v->reaction.no_flinch = 1;
    v->reaction.light_hit_key = 0;
    seven = 7;
    v->reaction.heavy_hit_key = 0;
    v->reaction.behavior = 3;
    v->reaction.death_key = 0;
    v->unk_9C = 0;
    v->reaction.state = seven;
    v->reaction.repel = 0.15f;
    v->reaction.finish_frame = 0xFF;
    v->walker_radius = 0.7f;
    v->reaction.probe_range = 0.5f;
    v->reaction.probe_offset = 0.5f;
    v->clearance = 0.5f;
    v->step_up = 0.5f;
    v->step_down = 1.0f;
    v->max_slope = DEG_TO_RAD(90.0f);
    v->turn_limit = DEG_TO_RAD(20.0f);
    walker_set_params(m, 0.00166666671f, 0.0500000045f, DEG_TO_RAD(8.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    v->damage.look_distance = 20;
    v->damage.look_height = 14;
    if (v->damage.max_health == 0) {
      v->damage.max_health = 100;
      v->damage.health = 100.0f;
    }
    v->damage.life_state = 1;
    v->damage.aim_height = 2.0f;
    v->damage.hit_sound = 0;
    m->mode_flags |= 0x10;
    v->unk_278 = -1;
    v->map_path_index = 0;
    v->unk_248 = 0;
    v->unk_250 = 0;
    v->unk_254 = 0;
    v->unk_274 = 0;
    v->unk_24C = 0;
    v->unk_264 = 0;
    v->unk_26C = 0;
    v->unk_268 = 0;
    v->unk_27C = 0;
    v->unk_290 = *(vu0_q *)&m->position;
    joint_layer_hook(m, 0, v->layer);
    moby_set_state(m, 1, 1);
}
/* localdecomp:end func_L19_003A9D50 */
