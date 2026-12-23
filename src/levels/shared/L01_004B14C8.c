#include "common.h"

/* localdecomp:start func_L01_004B14C8 */
extern f32 D_L01_001E7630_004B14C8[];
extern f32 D_L01_001E0E9C;
__asm__(".extern D_L01_001E0E9C, 16");
extern f32 D_L01_001E0EA0[];
extern void func_003CEDF8(s32);

/* Sets three distances (probably level-of-detail limits) from the zoom: 0.62 divided by the
   field of view, held between 1 and 4, or 1 when `ignore_zoom` is nonzero. */
void func_L01_004B14C8(s32 ignore_zoom) {
    f32 zoom = 0.62f / D_L01_001E7630_004B14C8[0];
    f32 base;

    if (zoom < 1.0f) {
        zoom = 1.0f;
    }
    if (4.0f < zoom) {
        zoom = 4.0f;
    }
    if (ignore_zoom != 0) {
        zoom = 1.0f;
    }
    base = D_L01_001E0E9C;
    D_L01_001E0EA0[1] = base * 4.0f * zoom;
    D_L01_001E0EA0[0] = base * 6.0f * zoom;
    D_L01_001E0EA0[2] = (base + base) * zoom;
    func_003CEDF8(ignore_zoom);
}
/* localdecomp:end func_L01_004B14C8 */
