#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_00335408 */
extern f32 D_L19_001DCD10;
__asm__(".extern D_L19_001DCD10, 4");
extern void func_0038CE20(void *, void *, f32);

/* Writes the point at a fixed distance (D_L19_001DCD10) along the moby's forward row from its
   position. */
void func_L19_00335408(u8 *moby, void *out) {
    func_0038CE20(out, moby + 0xC0, D_L19_001DCD10);
    vec_add_ba(out, out, moby + 0x10);
}
/* localdecomp:end func_L19_00335408 */
