#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L19_0030D928 */
#include "vu0.h"

extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 D_L19_001DC610;
__asm__(".extern D_L19_001DC610, 4");

/* Writes two points on either side of the moby along its forward row, at the distance in
   D_L19_001DC610. */
void func_L19_0030D928(u8 *moby, void *front, void *back) {
    vu0_v4 offset;
    vu0_v4 back_offset;

    func_0038CF68(&offset, moby + 0xC0, D_L19_001DC610);
    func_0038CE20(&back_offset, &offset, -1.0f);
    vec_add_ba(front, &offset, moby + 0x10);
    vec_add_ab(back, &back_offset, moby + 0x10);
}
/* localdecomp:end func_L19_0030D928 */
