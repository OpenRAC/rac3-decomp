#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00340FB0 (src/levels/shared/L01_00340670.c). */
#include "common.h"
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
extern void materialize_burst(char *);


/* localdecomp:start func_L01_003407A0 */
#include "vu0.h"
typedef struct { f32 lo, hi; } MaterializeFloatRange;
typedef struct { s32 lo, hi; } MaterializeIntRange;
__asm__(".extern D_L01_001DD1C8, 8");
__asm__(".extern D_L01_001DD1D0, 8");
__asm__(".extern D_L01_001DD1D8, 8");
__asm__(".extern D_L01_001DD1E0_003407A0, 8");
extern MaterializeFloatRange materialize_burst_speed_range_us;
extern MaterializeIntRange materialize_burst_life_range_us;
extern MaterializeIntRange materialize_burst_color_range_us;
extern MaterializeFloatRange D_L01_001DD1E0_003407A0;
extern MaterializeFloatRange materialize_burst_angle_step_range_us[];
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern s32 func_003894A0(s32, s32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00389380(f32, f32);
extern s32 func_0037E1D8(s32);
extern void particle_spawn_drift(void *, void *, s32, s32, u8, s32, s32, s32, f32);
extern void func_003886E8(void *, void *, f32);
void materialize_burst(char *obj) {
    vu0_v4 pos;
    s32 i;
    s32 lifetime, color;
    f32 angle = 0.0f;
    f32 r;
    pos = *(vu0_v4 *)(obj + 0x10);
    pos.z += 0.5f;
    {
    MaterializeFloatRange radius = { materialize_burst_speed_range_us.lo * 0.0166666675f, materialize_burst_speed_range_us.hi * 0.0166666675f };
    MaterializeFloatRange angleRange = materialize_burst_angle_step_range_us[0];
    vu0_v4 vel;
    i = 31;
    do {
        i--;
        lifetime = (func_0037E208(materialize_burst_life_range_us.lo, materialize_burst_life_range_us.hi));
        color = func_003894A0(materialize_burst_color_range_us.lo, materialize_burst_color_range_us.hi, func_0037E250(0.0f, 1.0f));
        r = func_0037E250(radius.lo, radius.hi);
        vel.x = func_00388960(angle) * r;
        vel.y = func_00388978(angle) * r;
        vel.z = 0.0f;
        angle = func_00389380(angle, func_0037E250(angleRange.lo, angleRange.hi));
        particle_spawn_drift(&pos, &vel, color, lifetime, func_0037E1D8(255), 0, 64, 0, D_L01_001DD1E0_003407A0.lo);
        func_003886E8(&vel, &vel, 0.8f);
        particle_spawn_drift(&pos, &vel, color, lifetime, func_0037E1D8(255), 0, 64, 0, D_L01_001DD1E0_003407A0.hi);
    } while (i >= 0);
    }
}
/* localdecomp:end func_L01_003407A0 */
