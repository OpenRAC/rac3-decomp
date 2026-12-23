#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00591B38 */
void font_register(s32, void *, void *);
void font_select(s32);
extern u8 mp_first_font_glyphs[];
extern u8 mp_first_font_atlas[];
extern u8 mp_second_font_glyphs[];
extern u8 mp_second_font_atlas[];

/* Loads the two fonts into slots 0 and 1 and selects font 0. */
void fonts_init_mp(void) {
    font_register(0, mp_first_font_atlas, mp_first_font_glyphs);
    font_register(1, mp_second_font_atlas, mp_second_font_glyphs);
    font_select(0);
}
/* localdecomp:end func_L39_00591B38 */
