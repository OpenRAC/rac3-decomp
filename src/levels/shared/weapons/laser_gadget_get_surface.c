#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_00377118 */
typedef int u128_00377118 __attribute__((mode(TI)));
extern s32 refractor_is_deployed(void);
extern void vec_scale(void *, void *, f32);
extern u128_00377118 laser_gadget_facing[];
extern u128_00377118 laser_gadget_position[];

/* Gets the beam-catching point of the held laser gadget (0.2 units in front of its origin) and
   its facing direction. Returns 0 when the gadget is not in play. Probably the Refractor. */
s32 laser_gadget_get_surface(u128_00377118 *point, u128_00377118 *direction) {
    if (refractor_is_deployed() == 0) {
        return 0;
    }
    vec_scale(point, laser_gadget_facing, 0.200000003f);
    vec_add_ab(point, point, laser_gadget_position);
    *direction = laser_gadget_position[1];
    return 1;
}
/* localdecomp:end func_L04_00377118 */
