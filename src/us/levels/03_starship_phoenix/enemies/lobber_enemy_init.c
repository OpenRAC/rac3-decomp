#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"

#include "vu0.h"
#include "vu0.h"
extern void walker_set_params(u8*a0, f32 a, f32 b, f32 c, f32 d);
#include "vu0.h"
#include "structs/moby.h"
extern void lobber_enemy_init_us(struct Moby *);

/* localdecomp:start func_L03_0039F410 */
void lobber_enemy_reset(void *);
void lobber_enemy_activate(void *);
/* On the moby's first frame (state 0), fills in the lobber's pvars: walker settings, activate and
   reset callbacks and movement limits. */
void lobber_enemy_init_us(struct Moby *a) {
    struct LobberEnemyVars *p;
    if (a->state == 0) {
        p = a->pvar;
        p->reaction.behavior = 0xFF;
        p->damage.hit_sound = 0;
        p->unk_23C = 0;
        p->reaction.state = 4;
        p->reaction.light_hit_sequence = 7;
        p->reaction.heavy_hit_sequence = 7;
        p->reaction.light_hit_key = 5;
        p->reaction.heavy_hit_key = 5;
        p->reaction.repel = 0.150000006f;
        p->reaction.finish_frame = 0xFF;
        p->reaction.death_sequence = 0xFF;
        p->reaction.hit_speed = 0.25f;
        p->reaction.hit_up_speed = 0.01666666753590107f;
        p->reaction.hit_acceleration = 0.0069444444961845875f;
        p->reaction.hit_fall_acceleration = 0.009722222574055195f;
        p->reaction.damping = 0.0005555555690079927f;
        p->damage.look_distance = 0x14;
        p->damage.look_height = 0xE;
        p->damage.aim_height = 1.0f;
        p->max_slope = 1.57079637f;
        p->turn_limit = 0.244346097f;
        p->gravity = 0.16333334147930145f;
        p->reaction.probe_range = 0.5f;
        p->reaction.probe_offset = 0.5f;
        p->walker_radius = 0.5f;
        p->clearance = 0.5f;
        p->step_up = 0.5f;
        p->step_down = 0.5f;
        p->stop_distance = 0.5f;
        p->unk_254 = lobber_enemy_activate;
        p->unk_258 = lobber_enemy_reset;
        p->unk_26D = 2;
        walker_set_params(a, 0.0008333333535119891f, 0.05000000447034836f, 0.0008726646774448454f, 0.05235988274216652f);
        p->unk_26A = -1;
        lobber_enemy_reset(a);
        p->weapon = 0;
    }
}
/* localdecomp:end func_L03_0039F410 */
