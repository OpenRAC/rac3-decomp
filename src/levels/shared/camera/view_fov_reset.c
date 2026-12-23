#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* declared by functions of L24_00402798.c, which this file was cut from */
extern f32 view_half_fov_tangent[];
extern float view_half_fov_tangent[];
extern void view_projection_setup(void);

/* localdecomp:start func_L24_00402808 */
extern f32 view_half_fov_tangent[];
extern void view_projection_setup(void);

/* Sets the view's horizontal half-angle tangent back to the standard 0.62 and rebuilds the
   projection. */
void view_fov_reset(void) {
    view_half_fov_tangent[0] = 0.62f;
    view_projection_setup();
}
/* localdecomp:end func_L24_00402808 */

LINKER_REMNANT("asm/levels", func_L24_00402838);
