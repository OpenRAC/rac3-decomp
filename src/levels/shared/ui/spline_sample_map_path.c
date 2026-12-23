#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_004657D0 */
extern s32 map_path_table[];
extern void spline_sample(s32);
/* Passes spline i to the spline sampler `spline_sample` and returns 0; returns -1 when i is -1
   or has no spline. The sampler's other arguments are whatever the caller left in registers. */
s32 spline_sample_map_path(s32 index) {
    if (index != -1 && map_path_table[index] != 0) {
        spline_sample(map_path_table[index]);
        return 0;
    }
    return -1;
}
/* localdecomp:end func_L03_004657D0 */
