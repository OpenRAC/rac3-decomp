#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/veldin_records.h"
#include "vu0.h"

/* localdecomp:start func_L01_0046C260 */
extern s32 rand_below_us(s32);
extern void particle_spawn_ripple(u8 *, s32, s32, f32, f32);
extern void particle_spawn_falling_us(u8 *, struct ClassL01_0046c260Puff *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void particle_free_us(struct ClassL01_0046c260Record *);

/*
 * Update of particle type 0x53, probably a water spray: grows it and moves it under gravity, now
 * and then leaving a ripple below the water height and, after 50 frames, shedding falling drops.
 */
void particle_water_spray_update_us(struct ClassL01_0046c260Record *p) {
    struct ClassL01_0046c260Puff *puff = &p->puff;
    puff->growth_time = puff->growth_time + 0.0075f;
    puff->unk_08 = puff->unk_08 - puff->unk_0C;
    p->size = puff->growth_rate * puff->growth_time * 210000.0f;
    p->spin = p->spin + puff->spin;
    vec_add_ab(&p->pos, &p->pos, &p->puff);
    if (p->pos.z <= puff->water_height) {
        if (rand_below_us(6) == 1) {
            particle_spawn_ripple(&p->pos, 0, -1, 0.4f, 31500.002f);
        }
    }
    if (rand_below_us(6) == 1 && (s16)puff->age >= 0x32) {
        particle_spawn_falling_us(&p->pos, puff, 1, 0x14);
    }
    puff->age = puff->age + 1;
    if (timer_tick_short_us(p->unk_0A)) {
        particle_free_us(p);
    }
}
/* localdecomp:end func_L01_0046C260 */
