#include "common.h"

/* localdecomp:start func_L08_0034B508 */
#include "vu0.h"
typedef int Q_0034B508 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x20]; vu0_v4 x20; vu0_v4 x30; vu0_v4 x40; } G_0034B508;
extern G_0034B508 D_L08_001E8A80;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_L01_0040E790(f32 *, f32 *, f32 *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C2880(void *);

/* Updates a falling, bouncing moby that carries another moby along. It moves by the velocity at
   the start of its pvars, bounces off the world at 0.75 of the speed, then applies gravity and
   tumbles. It removes itself once it nearly stops after a bounce, when the carried moby (class
   0x326) is gone, or when it leaves the level bounds. */
void func_L08_0034B508(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 next_pos;
    s32 hit;
    u8 *carried_moby;

    vec_add_ab(&next_pos, moby + 0x10, pvars);
    hit = func_003D3CB0(moby + 0x10, &next_pos, 0, *(void **)(pvars + 0x18), 0);
    if (hit == 0) {
        next_pos.z += 0.3f;
        hit = func_L01_003FB640(&next_pos, 0, *(u8 **)(pvars + 0x18), 0.3f);
        next_pos.z -= 0.3f;
    } else {
        *(Q_0034B508 *)&D_L08_001E8A80.x30 = *(Q_0034B508 *)&D_L08_001E8A80.x20;
        D_L08_001E8A80.x30.z += 0.3f;
    }
    if (hit != 0) {
        *(Q_0034B508 *)(moby + 0x10) = *(Q_0034B508 *)&D_L08_001E8A80.x30;
        *(f32 *)(moby + 0x18) -= 0.3f;
        func_L01_0040E790((f32 *)pvars, (f32 *)pvars, (f32 *)&D_L08_001E8A80.x40);
        func_0038CE20(pvars, pvars, 0.75f);
        if (func_0038CEA8(pvars) < 0.01f) {
            func_003C2880(moby);
            return;
        }
    } else {
        *(vu0_v4 *)(moby + 0x10) = next_pos;
    }
    *(f32 *)(pvars + 0x8) -= *(f32 *)(pvars + 0x10);
    *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x14));
    carried_moby = *(u8 **)(pvars + 0x1C);
    if (carried_moby == 0 || *(s16 *)(carried_moby + 0xAA) != 0x326 || carried_moby[0x20] == 0xFE || carried_moby[0x20] == 0xFD
        || *(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10)
        || *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14)
        || *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        func_003C2880(moby);
    } else {
        *(Q_0034B508 *)(carried_moby + 0x10) = *(Q_0034B508 *)(moby + 0x10);
        *(Q_0034B508 *)(*(u8 **)(pvars + 0x1C) + 0xF0) = *(Q_0034B508 *)(moby + 0xF0);
    }
}
/* localdecomp:end func_L08_0034B508 */
