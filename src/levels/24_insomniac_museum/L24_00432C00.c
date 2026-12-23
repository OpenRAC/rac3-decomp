#include "common.h"

/* localdecomp:start func_L24_00432C00 */
typedef unsigned char BatchA_A18_u8;
typedef int BatchA_A18_s32;
extern BatchA_A18_s32 func_L01_004463F8(BatchA_A18_s32 a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2);
extern BatchA_A18_s32 D_L24_0021D600[];

/* from rac2-decomp's func_L18_0033B628, renamed */
/* Tests a point against polygon number a1 of the level's list, in x and y. Returns the default
   in a2 when there is no such polygon or it is empty. */
BatchA_A18_s32 func_L24_00432C00(BatchA_A18_s32 point, BatchA_A18_s32 index, BatchA_A18_s32 fallback) {
    BatchA_A18_u8 *polygon;
    if (index != -1) {
        polygon = (BatchA_A18_u8 *)D_L24_0021D600[index];
        if (polygon != 0) {
            if (*(BatchA_A18_s32 *)polygon != 0) {
                return func_L01_004463F8(point, (BatchA_A18_s32)(polygon + 0x10), *(BatchA_A18_s32 *)polygon);
            }
        }
    }
    return fallback;
}
/* localdecomp:end func_L24_00432C00 */
