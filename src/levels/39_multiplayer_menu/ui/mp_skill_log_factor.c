#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */

/* localdecomp:start func_L39_006E0CC8 */
extern f32 mp_skill_rating_scale __attribute__((section(".data")));

/*
 * Return the natural logarithm of ten divided by the rating scale for the expected score
 * calculation.
 */
f32 mp_skill_log_factor(void) {
    return 2.3025851f / mp_skill_rating_scale;
}
/* localdecomp:end func_L39_006E0CC8 */
