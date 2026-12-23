#include "common.h"

typedef struct Obj_003A88E8 {
    u8 pad0[0x94C];
    s16 f94C;
    u8 pad94E[0x0E];
    s32 f95C;
    u8 pad960[0x20];
    s32 f980;
    s32 f984;
} Obj_003A88E8;

/* localdecomp:start func_L24_003A85F0 */
/* m2c3 */
void func_L24_003A8530(f32);                         /* extern */

/* Draw callback: draws the three rings with a height factor that rises from 1 while the timer is
   up to 90 and falls towards 0 after that. */
void func_L24_003A85F0(void *moby) {
    f32 timer;
    f32 height;

    timer = (f32) (*(u16 *)((u8 *)(moby) + 0x96));
    if (timer > 90.0f) {
        height = (180.0f - timer) / 180.0f;
    } else {
        height = (timer / 180.0f) + 1.0f;
    }
    func_L24_003A8530(height);
}
/* localdecomp:end func_L24_003A85F0 */
