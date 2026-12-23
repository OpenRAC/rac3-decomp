#include "common.h"

/* localdecomp:start func_L09_003CD268 */
#include "vu0.h"

typedef struct {
    s16 other_side;
    s16 stay_put;
    s32 timer;
    f32 rate;
    s32 watched_index;
    vu0_v4 to;
    vu0_v4 from;
} S_003CD268;

extern u8 *D_L09_001E009C;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00456250(void *);
extern void func_L01_00456230(u8 *, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_00445438(void *, void *, void *, f32);

/* Update of a moby that starts 20 units to one side of its placed position and, once the moby it
   watches is triggered, eases back into place over 180 ticks. */
void func_L09_003CD268(u8 *moby) {
    S_003CD268 *pvars;
    vu0_v4 offset;
    f32 angle;

    pvars = *(S_003CD268 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (pvars->stay_put != 0) {
            func_L01_004450F0(moby, 3, -1);
            break;
        }
        *(vu0_q *)&pvars->from = *(vu0_q *)(moby + 0x10);
        angle = func_0038DAB8(*(f32 *)(moby + 0xF8), pvars->other_side != 0 ? 4.712389f : 1.5707964f);
        offset.x = func_0038D098(angle) * 20.0f;
        offset.y = func_0038D0B0(angle) * 20.0f;
        offset.z = 0.0f;
        vec_add_ab(moby + 0x10, moby + 0x10, &offset);
        *(vu0_q *)&pvars->to = *(vu0_q *)(moby + 0x10);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (pvars->watched_index != -1 && func_L01_00456250(D_L09_001E009C + (pvars->watched_index << 8)) != 0) {
            func_L01_00456230(moby, 1);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            pvars->timer = 0xB4;
            pvars->rate = 0.0055555557f;
        }
        if (func_0038CAD0(&pvars->timer) != 0) {
            func_L01_004450F0(moby, 3, -1);
        } else {
            func_L01_00445438(moby + 0x10, &pvars->from, &pvars->to, (f32)pvars->timer * pvars->rate);
        }
        break;
    }
}
/* localdecomp:end func_L09_003CD268 */
