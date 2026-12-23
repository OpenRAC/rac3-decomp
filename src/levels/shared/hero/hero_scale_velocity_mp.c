#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006387D0 */
extern void vec_scale(void *, void *, f32);

/* Scales the hero's motion by factor: the four velocity vectors and the speed at +0xFB4. A
   factor of 0 stops him. */
void hero_scale_velocity_mp(u8 *ratchet, f32 factor) {
    vec_scale(ratchet + 320, ratchet + 320, factor);
    vec_scale(ratchet + 336, ratchet + 336, factor);
    vec_scale(ratchet + 288, ratchet + 288, factor);
    vec_scale(ratchet + 400, ratchet + 400, factor);
    *(f32 *)(ratchet + 4020) *= factor;
}
/* localdecomp:end func_L39_006387D0 */
