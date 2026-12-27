#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U version of `camera_roll_by_input` in src/frontbin/render/overlay_draw.c: (frontbin). */
#include "vu0.h"
extern void camera_roll_by_input_us(f32 *);

/* localdecomp:start func_U_003DE3A8 */
/* Not carried: differs: did not build, or built to other bytes, in PAL. */


__asm__(".extern D_U_001D950C_003DE3A8, 4");
extern f32 D_U_001D950C_003DE3A8;
extern f32 D_U_002224A0_003DE3A8[];
extern void func_U_003BF778_003DE3A8();
extern void func_U_003890D8_003DE3A8();
extern void func_U_00388EB8_003DE3A8();
/* Rotates the camera matrix at `camera_matrix` about its own first axis by the value in arg0
   times `camera_roll_speed` degrees times 0.01667. */
void camera_roll_by_input_us(f32 *arg0) {
    f32 a[4];
    f32 b[12];
    ((void (*)(f32 *, f32 *, f32))func_U_003BF778_003DE3A8)(a, D_U_002224A0_003DE3A8, *arg0 * (D_U_001D950C_003DE3A8 * 0.017453292f * 0.01666666753590107f));
    func_U_003890D8_003DE3A8(a, b);
    func_U_00388EB8_003DE3A8(D_U_002224A0_003DE3A8, b, D_U_002224A0_003DE3A8);
}
/* localdecomp:end func_U_003DE3A8 */
