#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006E0D90 (src/levels/39_multiplayer_menu/L39_006E0D90.c) */
/* localdecomp:start func_L39_006DE230 */
__asm__(".extern D_L39_0024A1D0, 16");
extern void *mp_skill_deviation_callback_us;
extern f32 D_001A6BC4[];

/* Returns -f(arg2) * (arg0 - arg1) / D_001A6BC4[0], where f is the function pointer stored in
 * `mp_skill_deviation_callback_us`. */
f32 mp_skill_expected_exponent_us(f32 arg0, f32 arg1, f32 arg2) {
    f32 (*temp_v0)(f32) = (f32 (*)(f32))mp_skill_deviation_callback_us;
    f32 temp_f0;

    temp_f0 = temp_v0(arg2);
    return (-temp_f0) * (arg0 - arg1) / D_001A6BC4[0];
}
/* localdecomp:end func_L39_006DE230 */
