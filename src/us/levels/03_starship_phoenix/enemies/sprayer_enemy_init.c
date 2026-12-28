#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

extern void sprayer_enemy_init_us(struct Moby *);

/* localdecomp:start func_L03_0039CF70 */
extern void sprayer_enemy_activate();
extern void sprayer_enemy_reset(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
/* On the moby's first frame (state 0), fills in the enemy's pvars: walker settings, activate and
   reset callbacks and movement limits. */
void sprayer_enemy_init_us(struct Moby *a) {
    struct SprayerEnemyVars *p;
    if (a->state == 0) {
        p = a->pvar;
        p->reaction.behavior = 0xFF;
        p->unk_39 = 0;
        p->unk_23C = 0;
        p->unk_26D = 0;
        p->reaction.state = 4;
        p->reaction.light_hit_sequence = 3;
        p->reaction.heavy_hit_sequence = 3;
        p->reaction.light_hit_key = 5;
        p->reaction.heavy_hit_key = 5;
        p->reaction.repel = 0.150000006f;
        p->reaction.finish_frame = 0xFF;
        p->reaction.death_sequence = 0xFF;
        p->reaction.hit_speed = 0.25f;
        p->reaction.hit_up_speed = NTSC_FRAME_TIME;
        p->reaction.hit_acceleration = 0.0069444444961845875f;
        p->reaction.hit_fall_acceleration = 0.009722222574055195f;
        p->reaction.damping = 0.0005555555690079927f;
        p->look_distance = 0x14;
        p->look_height = 0xE;
        p->aim_height = 1.0f;
        p->max_slope = DEG_TO_RAD(90.0f);
        p->turn_limit = DEG_TO_RAD(14.0f);
        p->gravity = 0.16333334147930145f;
        p->reaction.probe_range = 0.5f;
        p->reaction.probe_offset = 0.5f;
        p->walker_radius = 0.5f;
        p->clearance = 0.5f;
        p->step_up = 0.5f;
        p->step_down = 0.5f;
        p->stop_distance = 0.5f;
        p->unk_254 = sprayer_enemy_activate;
        p->unk_258 = sprayer_enemy_reset;
        walker_set_params(a, 0.0008333333535119891f, 0.05000000447034836f, DEG_TO_RAD(3.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        p->walker_flags |= 0x10;
        sprayer_enemy_reset(a);
        p->weapon = 0;
    }
}
/* localdecomp:end func_L03_0039CF70 */
