#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0034C460 */
/* Sets an effect quad's four corner colors; when the second argument is negative all four take
   the first. */
void fx_quad_set_colors(u8 *quad, s32 color0, s32 color1, s32 color2, s32 color3) {
    *(s32 *)(quad + 0x40) = color0;
    *(s32 *)(quad + 0x44) = color1 < 0 ? color0 : color1;
    *(s32 *)(quad + 0x48) = color1 < 0 ? color0 : color2;
    *(s32 *)(quad + 0x4C) = color1 < 0 ? color0 : color3;
}
/* localdecomp:end func_L30_0034C460 */
