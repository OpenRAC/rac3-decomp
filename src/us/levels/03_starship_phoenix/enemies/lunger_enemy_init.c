#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

#include "vu0.h"
extern void lunger_enemy_init_us(struct Moby *);

/* localdecomp:start func_L03_0039E188 */
void lunger_enemy_reset(void *);
void lunger_enemy_activate(void *);
void walker_set_params(struct Moby *a0, f32 a, f32 b, f32 c, f32 d);

/* On the moby's first frame (state 0), fills in the lunger's pvars: walker settings, activate and
   reset callbacks and movement limits. */
void lunger_enemy_init_us(struct Moby *moby) {
    struct LungerEnemyVars *s;
    if (moby->state == 0) {
        s = moby->pvar;
        s->reaction.state = 4;
        s->reaction.behavior = 255;
        s->reaction.light_hit_sequence = 9;
        s->reaction.light_hit_key = 5;
        s->reaction.heavy_hit_sequence = 9;
        s->reaction.finish_frame = 255;
        s->reaction.heavy_hit_key = 5;
        s->reaction.repel = 0.15f;
        s->reaction.death_sequence = 255;
        s->reaction.probe_range = 0.5f;
        s->reaction.probe_offset = 0.5f;
        s->reaction.hit_speed = 0.25f;
        s->reaction.hit_up_speed = NTSC_FRAME_TIME;
        s->reaction.hit_acceleration = 0.0069444444961845875f;
        s->reaction.hit_fall_acceleration = 0.009722222574055195f;
        s->reaction.damping = 0.0005555555690079927f;
        s->reaction.same_class_scale = 0.25f;
        s->look_distance = 20;
        s->walker_radius = 0.5f;
        s->look_height = 14;
        s->unk_39 = 0;
        s->aim_height = 1.0f;
        s->max_slope = DEG_TO_RAD(90.0f);
        s->unk_23C = 0;
        s->turn_limit = DEG_TO_RAD(14.0f);
        s->clearance = 0.5f;
        s->step_up = 0.5f;
        s->gravity = 0.16333334147930145f;
        s->step_down = 0.5f;
        s->stop_distance = 0.5f;
        s->unk_254 = lunger_enemy_activate;
        s->unk_258 = lunger_enemy_reset;
        s->unk_26D = 2;
        walker_set_params(moby, 0.0008333333535119891f, 0.05000000447034836f, DEG_TO_RAD(3.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        s->unk_26A = -1;
        lunger_enemy_reset(moby);
        s->weapon = 0;
    }
}
/* localdecomp:end func_L03_0039E188 */
