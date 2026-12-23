#include "common.h"

typedef struct Obj_003A2C98 {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0xC];
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    u8 pad34[0x20];
    f32 f54;
    f32 f58;
    u8 pad5C[4];
    f32 f60[1];
} Obj_003A2C98;

/* localdecomp:start func_L02_003A3898 */
extern f32 D_L02_001DDD18;
__asm__(".extern D_L02_001DDD18, 4");
extern f32 D_L02_001DDD1C;
__asm__(".extern D_L02_001DDD1C, 4");
extern f32 D_L02_001DDD20;
__asm__(".extern D_L02_001DDD20, 4");
extern f32 func_0038CE68(void *, void *);

/* Banks a moby into its sideways motion: moves its x angle (+0xF0) toward a lean proportional to
   the velocity along its left axis (+0xD0), full lean at 0.12 units a frame, after first pushing
   it against the turn rate. */
void func_L02_003A3898(u8 *moby, void *velocity, f32 turn_rate) {
    f32 max_bank;
    f32 side_ratio;
    f32 target_bank;

    max_bank = D_L02_001DDD18 * 0.017453292f;
    *(f32 *)(moby + 0xF0) = *(f32 *)(moby + 0xF0) - turn_rate * D_L02_001DDD1C * D_L02_001DDD20;
    side_ratio = func_0038CE68(velocity, moby + 0xD0) / 0.120000005f;
    if (side_ratio < 1.0f) {
        target_bank = max_bank * (func_0038CE68(velocity, moby + 0xD0) / 0.120000005f);
    } else {
        target_bank = max_bank;
    }
    *(f32 *)(moby + 0xF0) = *(f32 *)(moby + 0xF0) * (1.0f - D_L02_001DDD20) + target_bank * D_L02_001DDD20;
}
/* localdecomp:end func_L02_003A3898 */
