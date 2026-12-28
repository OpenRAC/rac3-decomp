#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/math_types.h"
#include "structs/moby.h"


extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L23_003B4CA0 */
extern f32 D_L23_001DE4B4;
__asm__(".extern D_L23_001DE4B4, 4");
extern f32 enemy_1be3_arrive_radius_us;
__asm__(".extern D_L23_001DE4B8, 4");

/* Initializes the class 0x1BE3 enemy's pvars (default health 2, movement settings, home position)
   and starts it in state 4. */
void enemy_1be3_init_us(void *obj)
{
    struct Moby *m = obj;
    Enemy1be3VarsUs *v = *(Enemy1be3VarsUs **)&m->pvar;
    f32 g;
    f32 h;

    v->unk_58 = 10;
    v->unk_5A = 2;
    v->unk_40 = 0.3f;
    v->unk_39 = 1;
    if (v->unk_34 == 0) {
        v->unk_34 = 2;
        v->unk_30 = 2.0f;
    }
    g = D_L23_001DE4B4;
    h = enemy_1be3_arrive_radius_us;
    v->unk_70 = g;
    v->unk_78 = 0.5f;
    v->unk_A4 = h;
    v->unk_80 = DEG_TO_RAD(89.0f);
    v->unk_A0 = DEG_TO_RAD(10.0f);
    v->unk_9C = 0.0027222224f;
    v->unk_74 = g;
    v->unk_170 = 11;
    v->unk_7C = 1.0f;
    v->unk_190 = g;
    v->unk_194 = g;
    v->unk_19C = 0.15f;
    v->unk_1D7 = 1;
    v->unk_171 = 7;
    v->unk_1CC = 7;
    v->unk_1D8 = 0;
    v->unk_1B8 = 0.1f;
    v->unk_1BC = 1.0f;
    v->unk_1CD = 14;
    v->unk_1DB = 20;
    v->unk_184 = 0.0069444445f;
    v->unk_17C = 0.25f;
    v->unk_180 = 0.025000002f;
    v->unk_1A9 = 0;
    v->unk_188 = 0.0069444445f;
    v->unk_18C = 0.00055555557f;
    v->unk_1A0 = m->position.z - 10.0f;
    v->unk_2C0 = 0;
    v->unk_2C4 = 0;
    v->unk_2C8 = 0;
    v->unk_2CC = 0;
    v->unk_2F0 = 0;
    v->unk_2F4 = 0;
    v->unk_2E8 = 0;
    v->pos = m->position;
    v->pos2 = m->position;
    if (v->unk_308 != 0)
        moby_set_state(m, 4, 1);
    else
        moby_set_state(m, 4, 2);
}
/* localdecomp:end func_L23_003B4CA0 */
