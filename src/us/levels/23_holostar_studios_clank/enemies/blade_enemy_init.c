#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `blade_enemy_init` in
 * src/levels/23_holostar_studios_clank/enemies/blade_enemy_update.c. Constants changed from PAL to
 * NTSC-U: 0.00392 -> 0.00272222.
 */
extern f32 D_L23_001DE288_003AE0B8;
extern void blade_enemy_init_us(struct Moby *self);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L23_003AE0B8 */
__asm__(".extern D_L23_001DE284, 4");
__asm__(".extern D_L23_001DE288_003AE0B8, 4");
extern f32 blade_enemy_strong_health_scale_us;

/* Initialises a moby's state block: sets walker-style parameters, a hit-point count of 75 (scaled
 * by a global when v+0x220 is set), copies its position into two saved vectors, clears counters,
 * and enters state 1. */
void blade_enemy_init_us(struct Moby *self)
{
    struct BladeEnemyVars *v = self->pvar;

    v->damage.look_distance = 0x14;
    v->damage.look_height = 0xE;
    v->damage.aim_height = 1.0f;
    v->damage.hit_sound = 0;
    if (v->damage.max_health == 0) {
        v->damage.max_health = 0x4B;
        v->damage.health = 75.0f;
    }
    if (v->unk_220 != 0) {
        v->damage.health *= blade_enemy_strong_health_scale_us;
        v->damage.max_health = v->damage.health;
    }
    v->walker.radius = D_L23_001DE288_003AE0B8;
    v->walker.stop_distance = 0.5f;
    v->walker.clearance = v->walker.radius;
    v->walker.step_up = 1.0f;
    v->walker.step_down = 1.5f;
    v->walker.max_slope = DEG_TO_RAD(85.0f);
    v->walker.turn_limit = DEG_TO_RAD(20.0f);
    v->walker.gravity = 0.00272222236f;
    *(vu0_v4 *)&v->start_position = *(vu0_v4 *)&self->position;
    *(vu0_v4 *)&v->unk_290 = *(vu0_v4 *)&self->position;
    v->rotation_z = self->rotation.z;
    v->unk_218 = 0;
    v->unk_244 = 0;
    v->unk_21C = 0;
    v->unk_240 = 0;
    v->unk_228 = 0;
    v->unk_2BC = 0;
    v->unk_210 = 0;
    if (self->group != 0xFF)
        moby_set_state(self, 1, 0);
    else
        moby_set_state(self, 4, 2);
}
/* localdecomp:end func_L23_003AE0B8 */
