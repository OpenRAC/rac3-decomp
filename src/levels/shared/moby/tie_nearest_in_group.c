#include "common.h"

/* localdecomp:start func_L40_00489900 */
extern s16 **D_L40_002429E4[];
extern u8 *D_L40_00248EFC[];
extern f32 func_0038CF00(void *, void *);

/* light_group_nearest: finds the nearest light of a light group to the moby: the group (table D_L40_002429E4) is a list of light ids ending at a negative entry; each light (64 bytes in D_L40_00248EFC, position at +0x30) is measured in 3D.
 * @param moby the moby
 * @param group the group index, or -1
 * @return the light id, or -1 */
s32 func_L40_00489900(u8 *moby, s32 group) {
    s32 nearest_id = -1;
    f32 best;
    s16 *p;
    u8 *light;
    f32 dist;

    if (group != -1) {
        best = 9999.0f;
        p = D_L40_002429E4[0][group];
        while (p != 0) {
            if (p[-1] < 0 && p != D_L40_002429E4[0][group]) {
                break;
            }
            light = D_L40_00248EFC[0] + ((*(u16 *)p & 0x7FFF) << 6);
            if (light == 0) {
                break;
            }
            dist = func_0038CF00(light + 0x30, moby + 0x10);
            if (dist < best) {
                best = dist;
                nearest_id = *(u16 *)p & 0x7FFF;
            }
            p++;
        }
    }
    return nearest_id;
}
/* localdecomp:end func_L40_00489900 */
