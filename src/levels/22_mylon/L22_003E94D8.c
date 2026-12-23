#include "common.h"

/* localdecomp:start func_L22_003E94D8 */
#include "vu0.h"
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4DA8(void *, void *, void *, void *);
/* Takes a point 0.12 units behind the moby along its matrix row at +0xD0 and passes that offset
   and the moby's rotation to func_003C4DA8 on pvars +0x30. */
void func_L22_003E94D8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 point[4];
    f32 offset[4];
    func_0038CF68(point, moby + 0xD0, -0.120000005f);
    vec_add_ba(point, point, moby + 0x10);
    vec_sub_ba(offset, point, moby + 0x10);
    func_003C4DA8(pvars + 0x30, offset, moby + 0xF0, moby + 0xF0);
}
/* localdecomp:end func_L22_003E94D8 */
