#include "common.h"

/* localdecomp:start func_L03_00433C70 */
typedef int u128_00433C70 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 pad1C[0x30 - 0x1C];
} R_00433C70;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);

/* Casts a collision line carrying a damage record. The push is along the moby's matrix or
   facing, scaled, with 1 upwards; returns the line test's result. */
s32 func_L03_00433C70(u8 *moby, void *from, void *to, s32 damage_type, f32 damage, f32 push_scale, s32 b0, s32 b1, s32 coll_flags) {
    f32 push[4];
    R_00433C70 record;
    if (*(u16 *)(moby + 0x34) & 0x100) {
        *(u128_00433C70 *)push = *(u128_00433C70 *)(moby + 0xC0);
    } else {
        push[0] = func_0038D098(*(f32 *)(moby + 0xF8));
        push[1] = func_0038D0B0(*(f32 *)(moby + 0xF8));
        push[2] = 0.0f;
    }
    func_0038CE20(push, push, push_scale);
    push[2] = 1.0f;
    push[3] = 5627.9248f;
    func_L01_00446760(&record, moby, damage_type, damage, push);
    record.b18 = b0;
    record.b19 = b1;
    record.h1A = *(s16 *)(moby + 0xAA);
    return func_003D3CB0(from, to, coll_flags | 9, moby, &record);
}
/* localdecomp:end func_L03_00433C70 */
