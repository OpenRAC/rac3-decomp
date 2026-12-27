#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"



/* localdecomp:start func_L01_00310A20 */
extern void vec_scale(f32 *, f32 *, f32);
/* Scales the four consecutive vectors at `corners` (a quad's corners) by `scale`, in place. */
void fx_quad_scale(f32 *corners, f32 scale) {
    vec_scale(corners, corners, scale);
    vec_scale(corners + 4, corners + 4, scale);
    vec_scale(corners + 8, corners + 8, scale);
    vec_scale(corners + 12, corners + 12, scale);
}
/* localdecomp:end func_L01_00310A20 */
