#include "common.h"

/* localdecomp:start func_L03_003B8B28 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x1A];
    s16 h1A;
    u8 pad1C[0x14];
} Hit_003B8B28;
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446748_003B8B28(void *, void *, s32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_L01_003FB640_003B8B28(void *, s32, u8 *, f32);
extern void func_L03_003ADF38_003B8B28(void);
extern void func_L03_003ADF48_003B8B28(void);
extern void func_L03_003B8FA0_003B8B28(vu0_v4 *, s32, u32, u32);
extern s32 func_L01_004AAC98_003B8B28(s32, s32, s32, s32);
extern void func_L01_00446780_003B8B28(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_003C2880(void *);
extern void func_L03_003B8F10_003B8B28(u8 *);
extern u8 *D_L03_001E9218_003B8B28[];

/* Update of a player shot (class 0x1C16): flies it down its lane, bursting on a projectile
   (counting wrong hits on pickups and blockers for the hints) and vanishing at the end. */
void func_L03_003B8B28(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 path;
    vu0_v4 previous_pos;
    Hit_003B8B28 hit;
    u8 *target;
    s32 kind;
    u8 *owner;
    vu0_v4 burst_pos;

    func_003C2F58(*(void **)(vars + 0x28), *(s32 *)(vars + 0x2C), vars + 0x10);
    func_003C2F58(*(void **)(vars + 0x28), *(s32 *)(vars + 0x2C) - 0x20, vars);
    *(f32 *)(vars + 0x24) += *(f32 *)(vars + 0x20);
    previous_pos = *(vu0_v4 *)(moby + 0x10);
    vec_sub_ba(&path, vars, vars + 0x10);
    func_0038CF68(&path, &path, *(f32 *)(vars + 0x24));
    vec_add_ab(moby + 0x10, vars + 0x10, &path);
    func_L01_00446748_003B8B28(&hit, moby, 1, 1.0f);
    hit.h1A = *(s16 *)(moby + 0xAA);
    if (func_003D3CB0(&previous_pos, moby + 0x10, 0, moby, &hit) != 0 || func_L01_003FB640_003B8B28(moby + 0x10, 0, moby, 0.3f) != 0) {
        target = D_L03_001E9218_003B8B28[0];
        if (target != 0 && (*(s16 *)(target + 0xAA) == 0x1C04 || *(s16 *)(target + 0xAA) == 0x1C06)) {
            if (*(s16 *)(target + 0xAA) != 0x1C06) {
                if (*(s16 *)(target + 0xAA) == 0x1C04) {
                    kind = *(s32 *)(*(u8 **)(target + 0x68) + 0x24);
                    if (kind != 0 && kind != 3 && kind != 6) {
                        func_L03_003ADF48_003B8B28();
                        burst_pos = *(vu0_v4 *)(moby + 0x10);
                        func_L03_003B8FA0_003B8B28(&burst_pos, 100, 0x88202020, 0x88208020);
                        func_L01_004AAC98_003B8B28(0xB, 0, *(s32 *)(moby + 0xB8), 0x1AE0);
                    } else {
                        burst_pos = *(vu0_v4 *)(moby + 0x10);
                        func_L03_003B8FA0_003B8B28(&burst_pos, 100, 0xDD0044FF, 0xFF0010FF);
                        func_L01_004AAC98_003B8B28(4, 0, *(s32 *)(moby + 0xB8), 0x1AE0);
                    }
                }
                func_L01_00446780_003B8B28(moby, moby + 0x10, 0x10000, 0, 1, 0, 0.3f, 1.0f, 0.0f);
            } else {
                func_L03_003ADF38_003B8B28();
                burst_pos = *(vu0_v4 *)(moby + 0x10);
                func_L03_003B8FA0_003B8B28(&burst_pos, 0x14, 0xDD0044FF, 0xFF0010FF);
                owner = *(u8 **)(moby + 0xB8);
                if (owner != 0 && *(s16 *)(owner + 0xAA) == 0x1AE0) {
                    func_L01_004AAC98_003B8B28(0xA, 0, (s32)owner, 0x1AE0);
                }
            }
            func_003C2880(moby);
            return;
        }
    }
    if (func_0038CF38(moby + 0x10, vars) <= *(f32 *)(vars + 0x20) * 0.88f) {
        func_003C2880(moby);
    } else {
        func_L03_003B8F10_003B8B28(moby);
    }
}
/* localdecomp:end func_L03_003B8B28 */

/* localdecomp:start func_L03_003B8DF8 */
typedef int u128_3B8DF8 __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern void func_L03_003B9130(u8 *, void *);
__asm__(".extern D_L03_001DEA88, 4");
extern s32 D_L03_001DEA88;
extern u8 D_L03_001E1E08[8];

/* Fires a player shot (class 0x1C16) down the lane at the given joint and speed, creating its
   particle emitter on first use. */
u8 *func_L03_003B8DF8(u8 *owner, s32 joint, f32 speed) {
    u8 *shot = func_003C24B0(0x1C16, 0x80);
    u8 *vars;
    u8 *owner_vars;
    if (shot != 0) {
        vars = *(u8 **)(shot + 0x68);
        shot[0x30] = 0xFF;
        *(u16 *)(shot + 0x32) = 0x40;
        shot[0x31] = 1;
        *(u8 **)(shot + 0xB8) = owner;
        *(f32 *)(vars + 0x20) = speed * 0.020000001f;
        *(s32 *)(vars + 0x24) = 0;
        *(s32 *)(vars + 0x2C) = joint;
        owner_vars = *(u8 **)(owner + 0x68);
        func_003C2F58(*(void **)owner_vars, joint, vars + 0x10);
        func_003C2F58(*(void **)owner_vars, joint - 0x20, vars);
        *(s32 *)(vars + 0x28) = *(s32 *)owner_vars;
        *(u128_3B8DF8 *)(shot + 0x10) = *(u128_3B8DF8 *)(vars + 0x10);
    }
    if (D_L03_001DEA88 == 0) {
        D_L03_001DEA88 = 1;
        func_L03_0034B218(D_L03_001E1E08, 0x19, 0x11, 2.1f, 2, func_L03_003B9130);
    }
    return shot;
}
/* localdecomp:end func_L03_003B8DF8 */
