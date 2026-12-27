#include "common.h"
#include "names/levels/level_39.h"
#include "structs/globals_ui.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */

/* localdecomp:start func_L39_006E0CF0 */
f32 mp_skill_log_factor();

/* Return the square of the rating scale factor used by the deviation and variance calculations. */
f32 mp_skill_log_factor_squared(void) {
    f32 factor;

    factor = mp_skill_log_factor();
    return factor * factor;
}
/* localdecomp:end func_L39_006E0CF0 */
