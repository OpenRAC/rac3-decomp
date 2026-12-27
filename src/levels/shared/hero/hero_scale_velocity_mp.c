#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_006387D0 */
extern void vec_scale(void *, void *, f32);

/*
 * Scales the hero's motion by factor: the four velocity vectors and the speed. A factor of 0 stops
 * him.
 */
void hero_scale_velocity_mp(struct MpHero *ratchet, f32 factor) {
    vec_scale(&ratchet->outside_push, &ratchet->outside_push, factor);
    vec_scale(&ratchet->resolved_velocity, &ratchet->resolved_velocity, factor);
    vec_scale(&ratchet->velocity, &ratchet->velocity, factor);
    vec_scale(&ratchet->momentum, &ratchet->momentum, factor);
    ratchet->ground_speed *= factor;
}
/* localdecomp:end func_L39_006387D0 */
