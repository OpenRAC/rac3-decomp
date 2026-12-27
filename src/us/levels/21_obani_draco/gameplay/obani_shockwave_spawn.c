#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
void obani_shockwave_damage_us(void *, void *);

/* localdecomp:start func_L21_003AFE48 */
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 rand_range_us(f32, f32);

typedef unsigned long u_long_003B1A00;


/* Spawns an arc shock wave (class 0x1C6D) for owner at pos, heading a radians and doing b damage,
   with random jitter values for its 28 segments, and applies its first damage. Returns it, or 0.
   */
struct Moby *obani_shockwave_spawn_us(u8 *moby, vu0_v4 *pos, f32 a, f32 b) {
    vu0_v4 v;
    struct Moby *m;
    struct ObaniShockwaveVars *s;
    s32 i;

    v = *pos;
    m = moby_spawn_us(0x1C6D, 0x80);
    if (m != 0) {
        m->update_dist = 0x7F;
        m->draw_dist = 0x7F;
        m->in_view = 1;
        s = m->pvar;
        m->light = ((struct Moby *)moby)->light;
        m->position = v;
        qzero(&m->rotation);
        m->rotation.z = a;
        s->growth = 0.1666666716f;
        s->owner = moby;
        s->damage = b;
        s->fade_timer = 0;
        s->age = 0;
        for (i = 0; i < 0x1C; i++) {
            ((ObaniShockwave *)s)->w[i] = rand_range_us(-4.0f, 4.0f) * 0.4f / 120.0f;
            if (i == 0 || i == 0x1B) {
                ((ObaniShockwave *)s)->w[i] = 0.0f;
            }
        }
        obani_shockwave_damage_us(m, s);
    }
    return m;
}
/* localdecomp:end func_L21_003AFE48 */
