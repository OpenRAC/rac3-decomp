#include "common.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */

/* localdecomp:start func_L32_003A3E70 */
void vidcomic4_ring_boss_strike_draw(void *);
void vidcomic4_ring_boss_beam_draw(void *, s32);
extern s32 vidcomic4_ring_boss_beam_fire_frames;
extern s32 vidcomic4_ring_boss_beam_state_frames;

typedef struct {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ s32 unk_78;
} Vidcomic4RingBossDrawVars;


/* Draw callback of the ring boss: draws the beam ribbons once `vidcomic4_ring_boss_beam_state_frames` minus pvars +0x78
   is below `vidcomic4_ring_boss_beam_fire_frames`, then the strike effects. */
void vidcomic4_ring_boss_draw(struct Moby *moby) {
    if ((vidcomic4_ring_boss_beam_state_frames - (((Vidcomic4RingBossDrawVars *)moby->pvar)->unk_78)) < vidcomic4_ring_boss_beam_fire_frames) {
        vidcomic4_ring_boss_beam_draw(moby, vidcomic4_ring_boss_beam_fire_frames);
    }
    vidcomic4_ring_boss_strike_draw(moby);
}
/* localdecomp:end func_L32_003A3E70 */

/* localdecomp:start func_L32_003A3EC8 */
extern u8 vidcomic_level_request[];
extern void vidcomic4_boss_init(void);
extern void vidcomic4_boss_set_state(void *, s32);
extern void vidcomic4_boss_update_common(void *);
extern void vidcomic4_boss_iris_update(void *);
extern void vidcomic4_boss_state_wind_up(void *, s32);
extern void vidcomic4_boss_state_drop_object(void *);
extern void vidcomic4_boss_state_stand(void *);
extern void vidcomic4_boss_state_defeat(struct Moby *);
extern void vidcomic4_boss_state_leap_away(void *);
extern void vidcomic4_boss_state_knockback(void *);
extern void vidcomic4_boss_state_recover(void *);
extern void vidcomic4_boss_state_jump(void *);
extern void vidcomic4_boss_state_rise(void *);
extern void vidcomic4_boss_state_fall(void *);
extern void vidcomic4_boss_state_projectile_sweep(void *);
extern void vidcomic4_boss_state_walk(void *);
extern void vidcomic4_boss_state_chase(struct Moby *);
extern void vidcomic4_boss_state_melee(void *);
extern void vidcomic4_boss_state_taunt(struct Moby *);
extern void vidcomic4_boss_state_turn(void *);
extern void vidcomic4_boss_state_intro(struct Moby *);
extern void vidcomic4_boss_state_bomb_row(void *);

/* Update of the level's other boss, the one with a health bar and many attacks. On its first
   frame it initializes and waits in state 0x13; every frame it runs the shared hit and hero
   handling, then the current state. */
void vidcomic4_boss_update(struct Moby *moby) {
    if (moby->state == 0) {
        vidcomic4_boss_init();
        vidcomic4_boss_set_state(moby, 0x13);
    }
    vidcomic4_boss_update_common(moby);
    vidcomic4_boss_iris_update(moby);
    switch (moby->state) {
    case 0x42:
        vidcomic_level_request[0] = 1;
        break;
    case 1:
        vidcomic4_boss_state_drop_object(moby);
        break;
    case 2:
        vidcomic4_boss_state_stand(moby);
        break;
    case 3:
        vidcomic4_boss_state_defeat(moby);
        break;
    case 4:
        vidcomic4_boss_state_leap_away(moby);
        break;
    case 5:
        vidcomic4_boss_state_knockback(moby);
        break;
    case 6:
        vidcomic4_boss_state_recover(moby);
        break;
    case 7:
        vidcomic4_boss_state_jump(moby);
        break;
    case 8:
        vidcomic4_boss_state_rise(moby);
        break;
    case 9:
        vidcomic4_boss_state_fall(moby);
        break;
    case 10:
        vidcomic4_boss_state_wind_up(moby, 0xB);
        break;
    case 11:
        vidcomic4_boss_state_projectile_sweep(moby);
        break;
    case 12:
        vidcomic4_boss_state_wind_up(moby, 0x11);
        break;
    case 13:
        vidcomic4_boss_state_walk(moby);
        break;
    case 14:
        vidcomic4_boss_state_chase(moby);
        break;
    case 15:
    case 16:
        vidcomic4_boss_state_melee(moby);
        break;
    case 17:
        vidcomic4_boss_state_taunt(moby);
        break;
    case 18:
        vidcomic4_boss_state_turn(moby);
        break;
    case 19:
        vidcomic4_boss_state_intro(moby);
        break;
    case 20:
        vidcomic4_boss_state_wind_up(moby, 0x15);
        break;
    case 21:
        vidcomic4_boss_state_bomb_row(moby);
        break;
    case 22:
        vidcomic4_boss_state_wind_up(moby, 6);
        break;
    }
}
/* localdecomp:end func_L32_003A3EC8 */
