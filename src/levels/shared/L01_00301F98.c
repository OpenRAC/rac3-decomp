#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00301F98 */
extern vu0_v4 D_L01_0026EC90[];
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
/* Writes to out the position of nanotech orb idx: its shared offset turned about the holder's
   axis (and scaled to the orb's radius in state 2), added to the holder's anchor and raised by
   the bob height. */
void func_L01_00301F98(u8 *moby, u8 *out, s32 orb) {
    vu0_v4 offset;
    u8 *pvars;
    u8 *orb_point;
    pvars = *(u8 **)(moby + 104);
    func_0038D890(&offset, &D_L01_0026EC90[orb], pvars + 32, *(f32 *)(pvars + 44));
    orb_point = *(u8 **)(pvars + (orb << 2) + 48);

    if (orb_point != 0 && moby[32] == 2)
        func_0038CF68(&offset, &offset, *(f32 *)(orb_point + 40));
    vec_add_ba(out, pvars + 16, &offset);
    *(f32 *)(out + 8) += *(f32 *)pvars;
}
/* localdecomp:end func_L01_00301F98 */
