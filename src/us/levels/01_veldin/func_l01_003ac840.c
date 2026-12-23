#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_003AC840 */
typedef int Quad_3AC840 __attribute__((mode(TI)));
extern f32 D_L01_001DE4E8;
__asm__(".extern D_L01_001DE4E8, 4");
extern f32 D_L01_001DE4EC;
__asm__(".extern D_L01_001DE4EC, 4");
extern s32 D_L01_001DE4E4;
__asm__(".extern D_L01_001DE4E4, 4");
extern f32 func_00389380(f32, f32);
extern s32 func_00388398(void *);
extern s32 func_003CE740(void *, void *, s32, s32, s32);
extern void func_L01_003AC9D0(u8 *);
extern void moby_set_state(u8 *, s32, s32);

void func_L01_003AC840(u8 *p) {
    Quad_3AC840 old;
    u8 *s = *(u8 **)(p + 0x68);
    f32 step;
    f32 step2;
    f32 r;

    old = *(Quad_3AC840 *)(p + 0x10);
    vec_add_ba(p + 0x10, s, p + 0x10);
    step = D_L01_001DE4E8 * 0.017453292f * 0.016666668f;
    *(f32 *)(s + 8) = *(f32 *)(s + 8) - 0.0027222223f;
    r = func_00389380(*(f32 *)(p + 0xF4), step);
    step2 = D_L01_001DE4EC * 0.017453292f * 0.016666668f;
    *(f32 *)(p + 0xF4) = r;
    *(f32 *)(p + 0xF8) = func_00389380(*(f32 *)(p + 0xF8), step2);
    if (func_00388398(s + 0x14) != 0 || func_003CE740(&old, p + 0x10, 0, 0, 0) != 0) {
        func_L01_003AC9D0(p);
        *(s32 *)(s + 0x14) = D_L01_001DE4E4;
        moby_set_state(p, 2, -1);
    }
}
/* localdecomp:end func_L01_003AC840 */
