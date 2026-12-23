#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_00402798 */
extern u8 view_fov_saved_flag;
extern f32 view_fov_saved_tangent;
extern f32 view_half_fov_tangent[];

/* Saves the view's horizontal half-angle tangent (`view_half_fov_tangent`) once, so it can be restored
   later. Returns 1 if it saved it, 0 if a value was already saved. */
s32 view_fov_save(void) {
    if (view_fov_saved_flag != 0) {
        return 0;
    }
    view_fov_saved_flag = 1;
    view_fov_saved_tangent = view_half_fov_tangent[0];
    return 1;
}
/* localdecomp:end func_L24_00402798 */

/* localdecomp:start func_L24_004027C8 */
extern unsigned char view_fov_saved_flag;
extern float view_fov_saved_tangent;
extern float view_half_fov_tangent[];
extern void view_projection_setup(void);
/* Restores the saved view half-angle tangent and rebuilds the projection. Returns 1 if there was
   a saved value. */
int view_fov_restore(void)
{
    int restored;
    if (view_fov_saved_flag != 0) {
        view_half_fov_tangent[0] = view_fov_saved_tangent;
        view_projection_setup();
        view_fov_saved_flag = 0;
        restored = 1;
    } else {
        restored = 0;
    }
    return restored;
}
/* localdecomp:end func_L24_004027C8 */
