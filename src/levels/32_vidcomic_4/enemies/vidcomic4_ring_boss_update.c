#include "common.h"
#include "names/levels/level_32.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_ring_boss_update.h"

/* localdecomp:start func_L32_003A0228 */
extern void vidcomic4_ring_boss_state_spin_up(u8 *);
extern void vidcomic4_ring_boss_state_beam(u8 *);
extern void vidcomic4_ring_boss_state_wind_up(u8 *);
extern void vidcomic4_ring_boss_state_slow_spin(u8 *);
extern void vidcomic4_ring_boss_state_orbit(u8 *);
extern void vidcomic4_ring_boss_update_common(u8 *);
extern void vidcomic4_ring_boss_init(u8 *);
extern void vidcomic4_ring_boss_set_state(u8 *, s32);
extern void vidcomic4_ring_boss_state_die(u8 *);
extern void vidcomic4_ring_boss_state_brake(u8 *);
extern void vidcomic4_ring_boss_state_fly(u8 *);
extern void vidcomic4_ring_boss_state_wait_for_hero(u8 *);

/* Update of the boss with six orbiting mobys: runs the handler for its moby state, then the one
   for its ring state (pvars +0x21C), then the part common to all. */
void vidcomic4_ring_boss_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 ring_state;

    switch (moby[0x20]) {
    case 0x42:
        vidcomic4_ring_boss_state_die(moby);
        break;
    case 1:
        vidcomic4_ring_boss_state_brake(moby);
        break;
    case 0:
        vidcomic4_ring_boss_init(moby);
        if (moby[0x20] < 0xFD) {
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

    ring_state = *(s32 *)(pvars + 0x21C);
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
