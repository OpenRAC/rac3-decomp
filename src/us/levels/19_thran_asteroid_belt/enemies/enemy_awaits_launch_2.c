#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "common.h"

#include "vu0.h"

/* localdecomp:start func_L19_003C0500 */
extern s32 rand_below_us(s32);
extern void moby_set_state(void *, s32, s32);
extern f32 D_L19_001DE878_003C0500;
__asm__(".extern D_L19_001DE878_003C0500, 4");
extern f32 D_L19_001DE87C_003C0500;
__asm__(".extern D_L19_001DE87C_003C0500, 4");

/* Initializes a class 0x1C13 enemy: movement and reaction values, default health of 1, saved
   start and home positions, and a starting state chosen from the flags in its pvars. */
void launched_enemy_init_us(struct Moby *m) {
    struct LaunchedEnemyVars *p = m->pvar;
    f32 a, b;

    p->damage.look_distance = 10;
    p->damage.look_height = 2;
    p->damage.aim_height = 0.3f;
    p->damage.hit_sound = 1;
    p->damage.life_state = 1;
    p->damage.suckable = 1;
    p->damage.sucked_in = 0;
    if (p->damage.max_health == 0) {
        p->damage.health = 1.0f;
        p->damage.max_health = 1;
    }
    b = D_L19_001DE87C_003C0500;
    a = D_L19_001DE878_003C0500;
    p->state = 16;
    p->walker.radius = a;
    p->walker.clearance = a;
    p->walker.stop_distance = b;
    p->walker.step_up = 0.5f;
    p->walker.step_down = 1.0f;
    p->walker.max_slope = DEG_TO_RAD(89.0f);
    p->walker.turn_limit = DEG_TO_RAD(10.0f);
    p->walker.gravity = 0.00272222236f;
    p->probe_range = a;
    p->probe_offset = a;
    p->repel = 0.15f;
    p->no_flinch = 1;
    if (rand_below_us(3)) {
        p->death_sequence = 17;
        p->death_end_frame = 14;
        p->death_stop_frame = 7;
    } else {
        p->death_sequence = 18;
        p->death_end_frame = 16;
        p->death_stop_frame = 7;
    }
    p->light_hit_sequence = 16;
    p->unk_1CC = 8;
    p->unk_1CD = 17;
    p->finish_frame = 22;
    p->light_hit_share = 0.1f;
    p->heavy_hit_share = 1.0f;
    p->hit_speed = 0.25f;
    p->hit_up_speed = 0.020833334f;
    p->hit_acceleration = 0.00416666688f;
    p->hit_fall_acceleration = 0.0069444445f;
    p->damping = 0.000555555569f;
    p->checks_ground = 1;
    p->death_key = 0;
    p->light_hit_key = 0;
    p->minimum_height = m->position.z - 10.0f;
    p->timer = 0;
    p->unk_416 = 0;
    p->unk_418 = 0;
    p->attack_stage = 0;
    *(s32 *)&p->vertical_velocity = 0;
    p->unk_44C = 0;
    p->patrol_point = 0;
    p->goal = m->position;
    p->start_position = m->position;
    if (!rand_below_us(3)) {
        m->mode_flags |= 0x8000;
    }
    if (p->unk_440) {
        moby_set_state(m, 2, 2);
    } else if (p->unk_444) {
        moby_set_state(m, 1, 1);
    } else if (p->unk_434) {
        moby_set_state(m, 7, 4);
    } else {
        moby_set_state(m, 6, 4);
    }
}
/* localdecomp:end func_L19_003C0500 */
