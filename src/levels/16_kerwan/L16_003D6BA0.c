#include "common.h"

/* localdecomp:start func_L16_003D6BA0 */
#include "vu0.h"
extern f32 D_L16_001DEC98;
extern f32 D_L16_001DEC9C;
extern f32 D_L16_001DECA0;
__asm__(".extern D_L16_001DEC98, 4");
__asm__(".extern D_L16_001DEC9C, 4");
__asm__(".extern D_L16_001DECA0, 4");
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);

/* Takes the offset from a point to the moby, capped in length, and writes its scaled components
   along the moby's left (+0xD0) and forward (+0xC0) axes. */
void func_L16_003D6BA0(u8 *moby, s32 unused, vu0_v4 *point, f32 *out_left, f32 *out_forward) {
    vu0_v4 p = *point;
    vu0_v4 offset;
    vec_sub_ab(&offset, moby + 0x10, &p);
    if (D_L16_001DEC98 < func_0038CEA8(&offset)) {
        func_0038CF68(&offset, &offset, D_L16_001DEC98);
    }
    *out_left = func_0038CE68(&offset, moby + 0xD0) * D_L16_001DEC9C;
    *out_forward = func_0038CE68(&offset, moby + 0xC0) * D_L16_001DECA0;
}
/* localdecomp:end func_L16_003D6BA0 */
