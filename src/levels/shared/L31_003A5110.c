#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A5110 */
typedef int u128_3A3890 __attribute__((mode(TI)));
extern f32 func_0038CF00(void *, void *);
/* Retargets the enemy to whichever of its two patrol end points is farther from its current
   target. */
void func_L31_003A5110(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    f32 left_distance = func_0038CF00(vars + 384, vars + 400);
    if (left_distance < func_0038CF00(vars + 384, vars + 416)) {
        *(u128_3A3890 *)(vars + 384) = *(u128_3A3890 *)(vars + 416);
    } else {
        *(u128_3A3890 *)(vars + 384) = *(u128_3A3890 *)(vars + 400);
    }
}
/* localdecomp:end func_L31_003A5110 */

/* localdecomp:start func_L31_003A5178 */
/* func_L31_003A5178: from the staged near miss. The fabs is include/vu0.h's fabs_asm: retail loads
   the gp float before abs.s, which __builtin_fabsf schedules first. */
extern f32 D_L31_001DE960;
extern f32 func_L31_003A5B00(void *, f32 *);
extern f32 func_0038DB00(f32, f32);

/* Returns 1 if the moby's heading is within a tolerance of the side on which pos lies, that is,
   it is facing that way. */
int func_L31_003A5178(void *moby, f32 *pos) {
    f32 heading = func_L31_003A5B00(moby, pos);
    f32 error = func_0038DB00(*(f32 *)((u8 *)moby + 0xF8), heading);

    if (fabs_asm(error) > D_L31_001DE960) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L31_003A5178 */
