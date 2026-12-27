#include "common.h"
#include "names/levels/level_32.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_ring_boss_update.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"

/* localdecomp:start func_L32_003A0228 */
extern void vidcomic4_ring_boss_state_spin_up(struct Moby *);
extern void vidcomic4_ring_boss_state_beam(struct Moby *);
extern void vidcomic4_ring_boss_state_wind_up(struct Moby *);
extern void vidcomic4_ring_boss_state_slow_spin(struct Moby *);
extern void vidcomic4_ring_boss_state_orbit(struct Moby *);
extern void vidcomic4_ring_boss_update_common(struct Moby *);
extern void vidcomic4_ring_boss_init(struct Moby *);
extern void vidcomic4_ring_boss_set_state(struct Moby *, s32);
extern void vidcomic4_ring_boss_state_die(struct Moby *);
extern void vidcomic4_ring_boss_state_brake(struct Moby *);
extern void vidcomic4_ring_boss_state_fly(struct Moby *);
extern void vidcomic4_ring_boss_state_wait_for_hero(struct Moby *);

/* Update of the boss with six orbiting mobys: runs the handler for its moby state, then the one
   for its ring state (pvars +0x21C), then the part common to all. */
void vidcomic4_ring_boss_update(struct Moby *moby) {
    struct Vidcomic4RingBossVars *pvars = moby->pvar;
    s32 ring_state;

    switch (moby->state) {
    case 0x42:
        vidcomic4_ring_boss_state_die(moby);
        break;
    case 1:
        vidcomic4_ring_boss_state_brake(moby);
        break;
    case 0:
        vidcomic4_ring_boss_init(moby);
        if (moby->state < 0xFD) {
            vidcomic4_ring_boss_set_state(moby, 3);
        }
        break;
    case 2:
        vidcomic4_ring_boss_state_fly(moby);
        break;
    case 3:
        vidcomic4_ring_boss_state_wait_for_hero(moby);
        break;
    }

    ring_state = pvars->ring_state;
    switch (ring_state) {
    case 0:
        vidcomic4_ring_boss_state_spin_up(moby);
        break;
    case 2:
        vidcomic4_ring_boss_state_beam(moby);
        break;
    case 3:
        vidcomic4_ring_boss_state_wind_up(moby);
        break;
    case 1:
        vidcomic4_ring_boss_state_slow_spin(moby);
        break;
    case 4:
        vidcomic4_ring_boss_state_orbit(moby);
        break;
    }
    vidcomic4_ring_boss_update_common(moby);
}
/* localdecomp:end func_L32_003A0228 */
