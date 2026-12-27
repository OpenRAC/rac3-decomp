#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"

#include "vu0.h"
void mat4_scale_uniform_us(void *, float);
void fx_ring_fan_us(void *, int, int, int, int, float);
void lunger_enemy_draw_ring_us(void *);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/starship_phoenix_records.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L03_0039ECE8 */

/*
 * Draws a ring fan effect (fx_ring_fan) above the moby, scrolling a phase value in its data each
 * frame and tinting the alpha from the byte.
 */
void lunger_enemy_draw_ring_us(void *moby) {
    LungerGroundRing s;
    struct LungerEnemyDrawRingRecord *p = ((struct Moby *)moby)->pvar;
    f32 t;
    mat4_scale_uniform_us(&s, 0.75f);
    s.position = ((struct Moby *)moby)->position;
    s.unk_28 = -0.85f;
    s.position.z += 0.85f;
    t = p->unk_454 + 0.08f;
    p->unk_454 = t;
    if (1.0f < t) {
        p->unk_454 = t - 1.0f;
    }
    fx_ring_fan_us(&s, 0x28,
                  ((s32)((p->unk_45B / 15.0f) * 255.0f) << 24) | 0xFF4040, 5, 1, p->unk_454);
}
/* localdecomp:end func_L03_0039ECE8 */
