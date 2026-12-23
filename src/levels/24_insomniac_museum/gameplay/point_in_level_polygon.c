#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_00432C00 */
typedef unsigned char BatchA_A18_u8;
typedef int BatchA_A18_s32;
extern BatchA_A18_s32 point_in_polygon_xy(BatchA_A18_s32 a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2);
extern BatchA_A18_s32 map_path_table[];

/* from rac2-decomp's func_L18_0033B628, renamed */
/* Tests a point against polygon number a1 of the level's list, in x and y. Returns the default
   in a2 when there is no such polygon or it is empty. */
BatchA_A18_s32 point_in_level_polygon(BatchA_A18_s32 point, BatchA_A18_s32 index, BatchA_A18_s32 fallback) {
    BatchA_A18_u8 *polygon;
    if (index != -1) {
        polygon = (BatchA_A18_u8 *)map_path_table[index];
        if (polygon != 0) {
            if (*(BatchA_A18_s32 *)polygon != 0) {
                return point_in_polygon_xy(point, (BatchA_A18_s32)(polygon + 0x10), *(BatchA_A18_s32 *)polygon);
            }
        }
    }
    return fallback;
}
/* localdecomp:end func_L24_00432C00 */
