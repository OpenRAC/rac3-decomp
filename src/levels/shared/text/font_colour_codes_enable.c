#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0040FDE0 */
extern u8 font_colour_codes_enabled_level;
/* Stores a into the byte flag `font_colour_codes_enabled_level`. */
void font_colour_codes_enable(u8 value) { font_colour_codes_enabled_level = value; }
/* localdecomp:end func_L01_0040FDE0 */
