#include "common.h"

/* localdecomp:start func_L07_003C9280 */
#include "vu0.h"

typedef struct {
    u8 pad[0x18];
    u8 kind;
    u8 flags;
    u16 id;
    u8 rest[0x14];
} Hit_003C9280;

typedef struct {
    u8 pad[0x18];
    u8 *object;
    s32 result;
    vu0_v4 position;
} HitResult_003C9280;

extern HitResult_003C9280 D_L07_001E8C00;
extern u8 *D_001A71A0[];

/* Traces the current beam from its joint toward the aim point, damaging what it hits and
   shortening the beam to the hit. It also notes when the hero is hit. */
void func_L07_003C9280(void *moby_ptr) {
    extern void func_003C2F58(u8 *, s32, f32 *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern void func_L01_004CB320(void);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern void func_L01_004CB358(void);
    extern f32 func_0038CF00(void *, void *);
    vu0_v4 muzzle, tip, direction;
    Hit_003C9280 damage;
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 blocked;
    f32 hit_distance, full_distance;

    func_003C2F58(moby, vars[0x4DC], &muzzle.x);
    if (*(f32 *)(vars + 0x488) == 1.0f) {
        *(vu0_q *)&tip = *(vu0_q *)(vars + 0x470);
    } else {
        vec_sub_ba(&tip, vars + 0x470, &muzzle);
        func_0038CE20(&tip, &tip, *(f32 *)(vars + 0x488));
        vec_add_ab(&tip, &muzzle, &tip);
    }
    vec_sub_ab(&direction, &tip, &muzzle);
    direction.z = 0.0f;
    func_0038CF68(&direction, &direction, 1.0f);
    direction.z = 1.0f;
    direction.w = 5627.9248046875f;
    func_L01_00446760(&damage, moby, 0x10001, (f32)vars[0x44], &direction);
    damage.kind = 5;
    damage.id = *(u16 *)(moby + 0xAA);
    damage.flags = 2;
    func_L01_004CB320();
    blocked = func_003D3CB0(&muzzle, &tip, 0, moby, &damage);
    if (blocked != 0) {
        u8 *hit_moby = D_L07_001E8C00.object;
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (blocked != 0) {
        hit_distance = func_0038CF00(&muzzle, &D_L07_001E8C00.position);
        full_distance = func_0038CF00(&muzzle, vars + 0x470);
        hit_distance /= full_distance;
        *(f32 *)(vars + 0x488) = hit_distance;
        if (hit_distance > 1.0f) {
            *(f32 *)(vars + 0x488) = 1.0f;
        }
        if (D_L07_001E8C00.object == D_001A71A0[0]) {
            vars[0x4D7] = 1;
        }
    }
}
/* localdecomp:end func_L07_003C9280 */
