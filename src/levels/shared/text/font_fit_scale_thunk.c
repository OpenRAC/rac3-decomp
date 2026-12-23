#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/font_fit_scale_thunk.h"

/* localdecomp:start func_L01_00412E30 */
extern void font_textures_upload();

/* Calls `font_textures_upload`, which uploads the font textures if they are stale. */
void font_textures_upload_thunk(void) {
    font_textures_upload();
}
/* localdecomp:end func_L01_00412E30 */

/* localdecomp:start func_L01_00412E50 */
extern void font_fit_scale();

/* Forwards its arguments unchanged to `font_fit_scale`, which returns the scale that fits a string
   into a width. */
void font_fit_scale_thunk(void) {
    font_fit_scale();
}
/* localdecomp:end func_L01_00412E50 */
