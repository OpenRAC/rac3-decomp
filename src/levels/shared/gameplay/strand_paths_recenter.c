#include "common.h"

/* localdecomp:start func_L19_00336100 */
#include "vu0.h"

typedef struct {
    s32 n;
    s32 pad[3];
    vu0_v4 pt[1];
} P_00336100;

typedef struct {
    u8 p0[0x28];
    s32 path[4];
    s32 count;
    u8 p3C[0xA4];
    vu0_v4 offset;
} V_00336100;

extern P_00336100 *D_L19_0021D500[];
extern void func_L19_00336008(void *, void *, s32);

/* Moves each of the obstacle's four paths so that its center sits at the offset stored in pvars. */
void func_L19_00336100(u8 *moby) {
    V_00336100 *pvars = *(V_00336100 **)(moby + 0x68);
    vu0_v4 center;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        P_00336100 *path = D_L19_0021D500[pvars->path[i]];
        if (path != 0) {
            func_L19_00336008(&center, path, pvars->count);
            for (j = 0; j < pvars->count; j++) {
                vec_sub_ab(&path->pt[j], &path->pt[j], &center);
                vec_add_ab(&path->pt[j], &path->pt[j], &pvars->offset);
            }
        }
    }
}
/* localdecomp:end func_L19_00336100 */
