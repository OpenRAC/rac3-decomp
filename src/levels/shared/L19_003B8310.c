#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L19_003B8260.c, which this file was cut from */
extern s32 D_L19_001DF240;

/* localdecomp:start func_L19_003B8310 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B8310;
typedef struct {
    V4_003B8310 v0;
    u8 pad10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[4];
    s32 w20;
    u8 pad24[0xC];
} H_003B8310;
typedef struct M_003B8310 M_003B8310;
typedef struct {
    u8 pad0[0x10];
    V4_003B8310 velocity;
    M_003B8310 *target;
    s32 expiry_frame;
    void *owner;
    s32 kind;
} P_003B8310;
struct M_003B8310 {
    u8 pad0[0x10];
    V4_003B8310 pos;
    u8 pad20[0x48];
    P_003B8310 *p68;
    u8 pad6C[0x3E];
    u16 hAA;
};

extern V4_003B8310 D_L19_001E8E60;
extern s32 D_L19_001DF240;
__asm__(".extern D_L19_001DF240, 16");
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446748(void *, void *, s32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_003D4D00(void *, s32, f32, void *, void *);
extern void func_L01_0044AF78(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L19_003B86E8(void *);

/* Update of the enemy shot. Kind 1 steers toward a point just past its target, kind 2 toward the
   target's near side, keeping its speed. It explodes and is removed on hitting something,
   expiring or leaving the level bounds. */
void func_L19_003B8310(M_003B8310 *moby) {
    P_003B8310 *pvars = moby->p68;
    V4_003B8310 offset;
    V4_003B8310 next_pos;
    H_003B8310 hit_info;

    switch (pvars->kind) {
    case 0:
        break;
    case 1:
        vec_sub_ba(&offset, &pvars->target->pos, &moby->pos);
        func_0038CE20(&offset, &offset, 1.1f);
        vec_add_ba(&next_pos, &moby->pos, &offset);
        next_pos.z += 0.3f;
        vec_sub_ba(&offset, &next_pos, &moby->pos);
        func_0038CF68(&pvars->velocity, &offset, func_0038CEA8(&pvars->velocity));
        break;
    case 2:
        vec_sub_ab(&offset, &moby->pos, &pvars->target->pos);
        offset.z = 0.0f;
        func_0038CF68(&offset, &offset, 1.0f);
        vec_add_ba(&next_pos, &pvars->target->pos, &offset);
        vec_sub_ba(&offset, &next_pos, &moby->pos);
        func_0038CF68(&pvars->velocity, &offset, func_0038CEA8(&pvars->velocity));
        break;
    }
    *(vu0_q *)&offset = *(vu0_q *)&moby->pos;
    vec_add_ab(&next_pos, &offset, &pvars->velocity);
    func_L01_00446748(&hit_info, moby, 0x10001, 10.0f);
    hit_info.b18 = 1;
    hit_info.b19 = 1;
    hit_info.h1A = moby->hAA;
    hit_info.w20 = 1;
    func_0038CF68(&hit_info, &pvars->velocity, 1.0f);
    if (func_003D3CB0(&offset, &next_pos, 0, pvars->owner, &hit_info) != 0 || func_003D4D00(&next_pos, 0, 0.2f, pvars->owner, &hit_info) != 0) {
        *(vu0_q *)&moby->pos = *(vu0_q *)&D_L19_001E8E60;
        func_L01_0044AF78(moby, &pvars->velocity, 0, 0.0f, 0.0f, 1, 1, 3, 0.0f, 0.0f, 9.0f, 0.3f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
        func_003C2880(moby);
    } else {
        *(vu0_q *)&moby->pos = *(vu0_q *)&next_pos;
        if (pvars->expiry_frame < D_L19_001DF240
            || moby->pos.x < 2.0f || 1021.0f < moby->pos.x
            || moby->pos.y < 2.0f || 1021.0f < moby->pos.y
            || moby->pos.z < 2.0f || 1021.0f < moby->pos.z) {
            func_L01_0044AF78(moby, &pvars->velocity, 0, 0.0f, 0.0f, 1, 1, 3, 0.0f, 0.0f, 9.0f, 0.3f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            func_003C2880(moby);
        } else {
            func_L01_00404808(func_L19_003B86E8, moby);
        }
    }
}
/* localdecomp:end func_L19_003B8310 */
