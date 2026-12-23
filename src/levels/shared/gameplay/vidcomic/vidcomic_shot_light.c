#include "common.h"

/* localdecomp:start func_L31_003A0C88 */
extern s32 D_L31_001DE734;
__asm__(".extern D_L31_001DE734, 4");
extern s32 D_L31_001DF340 __attribute__((section(".data")));
extern f32 D_L31_001DE738;
__asm__(".extern D_L31_001DE738, 4");
extern f32 D_L31_001DE73C;
__asm__(".extern D_L31_001DE73C, 4");
extern f32 func_0038D098(f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern void func_L30_0034CF28(void *, void *, s32, f32, f32);

/* Keeps the light that travels with a shot at its position, pulsing its color between two of the
   shot's colors. */
void func_L31_003A0C88(char *moby) {
    char *vars = *(char **)(moby + 0x68);
    f32 wave = func_0038D098((f32)(D_L31_001DF340 % D_L31_001DE734) * 6.2831855f / (f32)D_L31_001DE734);
    s32 color = func_0038DBD8(wave * 0.5f + 0.5f, *(s32 *)(vars + 0x44), *(s32 *)(vars + 0x4C));
    func_L30_0034CF28(moby + 0x10, vars + 0x54, color, D_L31_001DE738, D_L31_001DE73C);
}
/* localdecomp:end func_L31_003A0C88 */
