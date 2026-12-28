#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/globals_camera.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `flame_enemy_upkeep` in src/levels/shared/gameplay/flame_enemy_update.c.
 * Constants changed from PAL to NTSC-U: 0.0004 -> 0.000277778; 0.02 -> 0.0166667; 0.000628319 ->
 * 0.000436332; 0.0418879 -> 0.0349066.
 */
#include "vu0.h"
#include "structs/hero.h"
extern s32 level_current_us;
extern struct CameraTransform D_L07_001E1EC0_00350120;
extern void flame_enemy_upkeep_us(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_killed_us(void *, s32, s32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L07_00350120 */
/* from rac2-decomp's func_L16_0040CD88 (store order) */

extern void walker_set_params(void *, f32, f32, f32, f32);
extern void enemy_reset_to_start(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern void enemy_group_alert(void *);
extern s32 enemy_find_target(void *, s32, f32, f32, void *, s32, s32, s32, s32, f32, s32, s32, s32);

/* Common per-frame work of this enemy: sets up its pvars on the first frame, probes the ground
   when near the camera, removes it once killed, alerts its group when hit and searches for
   targets. */
void flame_enemy_upkeep_us(void *self) {
    struct Moby *a0 = self;
    struct FlameEnemyUpkeepVars *st;
    f32 f;

    st = a0->pvar;
    if (a0->state == 0) {
        f = st->unk_440;
        st->unk_74 = 0;
        st->unk_9C = 0;
        st->reaction.state = 6;
        st->reaction.behavior = 3;
        st->reaction.repel = 0.15f;
        st->walker_radius = 1.868f;
        st->reaction.probe_range = 0.5f;
        st->reaction.probe_offset = 0.5f;
        st->step_up = 0.5f;
        st->step_down = 0.5f;
        st->max_slope = DEG_TO_RAD(180.0f);
        st->turn_limit = DEG_TO_RAD(30.0f);
        walker_set_params(a0, (f + f) * 0.000277777785f, f * NTSC_FRAME_TIME, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        st->walker_flags |= 2;
        if (st->damage.max_health == 0) {
            st->damage.max_health = 1;
            st->damage.health = 1.0f;
        }
        st->damage.suckable = 0;
        st->damage.life_state = 1;
        st->damage.riftable = 0;
        a0->scale = a0->pclass->scale * 1.3f;
        st->damage.look_distance = 0x12;
        st->damage.look_height = 0x10;
        st->position_z = a0->position.z;
        st->unk_260 = a0->position;
        *(vu0_q *)&st->unk_270 = *(vu0_q *)&a0->rotation;
        if (level_current_us != 0x10) {
            enemy_reset_to_start(a0);
        } else {
            moby_set_state(a0, 1, 0);
        }
    }
    if (a0->in_view != 0) {
        if (vec_distance_squared(&D_L07_001E1EC0_00350120, &a0->position) < 1024.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 0x1E;
        }
    }
    if (st->damage.life_state == 2) {
        moby_play_sound_us(4, 0, a0);
        moby_killed_us(a0, 0, 3);
        moby_remove_us(a0);
        return;
    }
    if (enemy_take_hit_us(a0, &st->reaction, 0, 0, 0) != 0) {
        enemy_group_alert(a0);
    }
    st->unk_2A0 = enemy_find_target(a0, st->zone_290, st->position, 10.0f, 0, 0, 0, 0, 1, 1.0f, 0, 0, 0);
    st->unk_3B4 = enemy_find_target(a0, st->zone_3B0, 0.0f, 10.0f, 0, 0, 0, 0, 1, 1.0f, 0, 0, 0);
    a0->position.z = st->position_z;
}
/* localdecomp:end func_L07_00350120 */
