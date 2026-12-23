#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_003AC950 */
extern s32 D_L01_001DE4E0;
__asm__(".extern D_L01_001DE4E0, 4");
extern s32 D_L01_001DE4F0;
__asm__(".extern D_L01_001DE4F0, 4");
extern s32 D_L01_001DE4F4;
__asm__(".extern D_L01_001DE4F4, 4");
extern s32 func_00388398(void *);
extern void class_sound_play(s32, s32, void *, s32);
extern s32 func_003894A0(s32, s32, f32);

/* Counts down the moby's timer; when it runs out, reloads the timer and plays a class sound. Then
 * sets the moby's colour (offset 0x78) by blending two colours with the timer's fraction. */
void func_L01_003AC950(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x68);
    if (func_00388398(p + 0x10)) {
        *(s32 *)(p + 0x10) = D_L01_001DE4E0;
        class_sound_play(0, 0, a0, 0x1960);
    }
    *(s32 *)(a0 + 0x78) = func_003894A0(D_L01_001DE4F0, D_L01_001DE4F4,
                                        (f32)*(s32 *)(p + 0x10) / (f32)D_L01_001DE4E0);
}
/* localdecomp:end func_L01_003AC950 */
