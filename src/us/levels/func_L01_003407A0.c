/* NTSC-U counterpart of func_L01_00340FB0 (src/levels/shared/L01_00340670.c). */
#include "common.h"
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
extern void func_L01_003407A0(char *);


/* localdecomp:start func_L01_003407A0 */
#include "vu0.h"
typedef struct { f32 lo, hi; } PairF_00340FB0;
typedef struct { s32 lo, hi; } PairI_00340FB0;
__asm__(".extern D_L01_001DD1C8, 8");
__asm__(".extern D_L01_001DD1D0, 8");
__asm__(".extern D_L01_001DD1D8, 8");
__asm__(".extern D_L01_001DD1E0_003407A0, 8");
extern PairF_00340FB0 D_L01_001DD1C8;
extern PairI_00340FB0 D_L01_001DD1D0;
extern PairI_00340FB0 D_L01_001DD1D8;
extern PairF_00340FB0 D_L01_001DD1E0_003407A0;
extern PairF_00340FB0 D_L01_001DD1E8[];
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern s32 func_003894A0(s32, s32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00389380(f32, f32);
extern s32 func_0037E1D8(s32);
extern void func_L01_00468DC0(void *, void *, s32, s32, u8, s32, s32, s32, f32);
extern void func_003886E8(void *, void *, f32);
void func_L01_003407A0(char *obj) {
    vu0_v4 pos;
    s32 i;
    s32 lifetime, color;
    f32 angle = 0.0f;
    f32 r;
    pos = *(vu0_v4 *)(obj + 0x10);
    pos.z += 0.5f;
    {
    PairF_00340FB0 radius = { D_L01_001DD1C8.lo * 0.0166666675f, D_L01_001DD1C8.hi * 0.0166666675f };
    PairF_00340FB0 angleRange = D_L01_001DD1E8[0];
    vu0_v4 vel;
    i = 31;
    do {
        i--;
        lifetime = (func_0037E208(D_L01_001DD1D0.lo, D_L01_001DD1D0.hi));
        color = func_003894A0(D_L01_001DD1D8.lo, D_L01_001DD1D8.hi, func_0037E250(0.0f, 1.0f));
        r = func_0037E250(radius.lo, radius.hi);
        vel.x = func_00388960(angle) * r;
        vel.y = func_00388978(angle) * r;
        vel.z = 0.0f;
        angle = func_00389380(angle, func_0037E250(angleRange.lo, angleRange.hi));
        func_L01_00468DC0(&pos, &vel, color, lifetime, func_0037E1D8(255), 0, 64, 0, D_L01_001DD1E0_003407A0.lo);
        func_003886E8(&vel, &vel, 0.8f);
        func_L01_00468DC0(&pos, &vel, color, lifetime, func_0037E1D8(255), 0, 64, 0, D_L01_001DD1E0_003407A0.hi);
    } while (i >= 0);
    }
}
/* localdecomp:end func_L01_003407A0 */
