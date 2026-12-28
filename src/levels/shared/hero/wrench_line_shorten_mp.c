#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_0055B418 */
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
/* Shortens a wrench hit vector by its angle off the hero's facing: full length straight ahead,
   falling evenly to 70% at 105 degrees and beyond. */
void wrench_line_shorten_mp(struct MpHero *ratchet, f32 *offset) {
    f32 angle_off = angle_between(ratchet->rotation.z, fast_atan2(offset[0], offset[1]));
    if (DEG_TO_RAD(105.0f) < angle_off) {
        angle_off = DEG_TO_RAD(105.0f);
    }
    vec_set_length(offset, offset, vec_length(offset) * ((DEG_TO_RAD(105.0f) - angle_off) / DEG_TO_RAD(105.0f) * 0.3f + 0.7f));
}
/* localdecomp:end func_L39_0055B418 */
