#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/font_colour_codes_enable_default.h"

/* localdecomp:start func_L03_003FFB18 */
extern void font_colour_codes_enable(s32);

/* from rac2-decomp's func_0034F3B8, renamed */
void font_colour_codes_enable_default(void) {
    font_colour_codes_enable(1);
}
/* localdecomp:end func_L03_003FFB18 */
