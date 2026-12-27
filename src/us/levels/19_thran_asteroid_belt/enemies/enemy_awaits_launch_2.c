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

    p->damage.unk_28 = 10;
    p->damage.unk_2A = 2;
    p->damage.aim_height = 0.3f;
    p->damage.unk_09 = 1;
    p->damage.life_state = 1;
    p->damage.unk_0F = 1;
    p->damage.unk_30 = 0;
    if (p->damage.max_health == 0) {
        p->damage.health = 1.0f;
        p->damage.max_health = 1;
    }
    b = D_L19_001DE87C_003C0500;
    a = D_L19_001DE878_003C0500;
    p->unk_170 = 16;
    p->unk_70 = a;
    p->unk_74 = a;
    p->unk_A4 = b;
    p->unk_78 = 0.5f;
    p->unk_7C = 1.0f;
    p->unk_80 = 1.553343f;
    p->unk_A0 = 0.17453292f;
    p->unk_9C = 0.00272222236f;
    p->probe_range = a;
    p->probe_offset = a;
    p->unk_19C = 0.15f;
    p->unk_1D7 = 1;
    if (rand_below_us(3)) {
        p->unk_176 = 17;
        p->unk_1D3 = 14;
        p->unk_1D2 = 7;
    } else {
        p->unk_176 = 18;
        p->unk_1D3 = 16;
        p->unk_1D2 = 7;
    }
    p->unk_171 = 16;
    p->unk_1CC = 8;
    p->unk_1CD = 17;
    p->unk_1DB = 22;
    p->unk_1B8 = 0.1f;
    p->unk_1BC = 1.0f;
    p->unk_17C = 0.25f;
    p->unk_180 = 0.020833334f;
    p->unk_184 = 0.00416666688f;
    p->unk_188 = 0.0069444445f;
    p->unk_18C = 0.000555555569f;
    p->unk_1A9 = 1;
    p->unk_1DA = 0;
    p->unk_1D8 = 0;
    p->unk_1A0 = m->position.z - 10.0f;
    p->timer = 0;
    p->unk_416 = 0;
    p->unk_418 = 0;
    p->attack_stage = 0;
    *(s32 *)&p->vertical_velocity = 0;
    p->unk_44C = 0;
    p->patrol_point = 0;
    p->goal = m->position;
    p->unk_470 = m->position;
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
