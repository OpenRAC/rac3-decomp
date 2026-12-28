#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"

extern void destructible_take_damage_us(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);

/* localdecomp:start func_L09_003D87A0 */
extern f32 hero_position_us[];
extern void moby_colour_pulse_update_us(void *, void *);
extern s32 timer_tick_short_us(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void func_003BF4F8(void *, void *);
/* Takes a pending hit on the destructible: ignores attackers of class 0xABC and 0x1A17 and hits
   while the object is 10 units or more above the hero, subtracts the damage, flashes it and moves
   it to state 2 when health runs out. */
void destructible_take_damage_us(struct Moby *a0) {
    struct DestructibleVars *q;
    struct MobyHit *hit;
    struct Moby *o;
    if (a0->state == 0) {
        return;
    }
    q = a0->pvar;
    moby_colour_pulse_update_us(a0, &q->pulse);
    if (timer_tick_short_us(&q->timer) != 0 && a0->position.z - hero_position_us[2] < 10.0f) {
        hit = damage_queue_get(a0, 0x30000, 0);
        if (hit != 0 && (o = hit->attacker) != 0 && o->oclass != 0xABC && o->oclass != 0x1A17) {
            f32 dmg = hit->damage;
            q->timer = 10;
            q->pulse.to[0] = 0xFF;
            q->health_8A -= (s32)dmg;
            func_003BF4F8(a0, &q->pulse);
            q->angle2 = DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME;
            if (q->health_8A <= 0) {
                moby_set_state(a0, 2, -1);
            } else {
                moby_play_sound_us(1, 0, a0);
            }
        }
    }
    a0->hit = 0xFF;
    q->damage.health = (f32)q->health_8A;
}
/* localdecomp:end func_L09_003D87A0 */
