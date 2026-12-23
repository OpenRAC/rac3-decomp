#include "common.h"

/* localdecomp:start func_L31_00349E10 */
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[4];
    f32 f18;
    u8 pad1C[0x38];
    f32 f54;
} V_00349E10;
typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 y14;
    f32 z18;
    u8 pad1C[0x4C];
    V_00349E10 *w68;
} O_00349E10;
typedef struct {
    O_00349E10 *owner;
    s32 w4;
    s16 h8;
    u16 hA;
    u8 padC[2];
    u16 hE;
    f32 f10;
    f32 f14;
} P_00349E10;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    f32 v10[4];
} M_00349E10;
__asm__(".extern D_L31_001DD0F8, 4");
__asm__(".extern D_L31_001DD0FC, 4");
__asm__(".extern D_L31_001DD100, 4");
__asm__(".extern D_L31_001DD104, 4");
__asm__(".extern D_L31_001DD108, 4");
__asm__(".extern D_L31_001DD10C, 4");
__asm__(".extern D_L31_001DD110, 4");
__asm__(".extern D_L31_001DD114, 4");
extern f32 D_L31_001DD0F8;
extern f32 D_L31_001DD0FC;
extern f32 D_L31_001DD100;
extern f32 D_L31_001DD104;
extern f32 D_L31_001DD108;
extern f32 D_L31_001DD10C;
extern s32 D_L31_001DD110;
extern s32 D_L31_001DD114;
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern void func_L31_00349D18(void *, f32 *, f32 *, f32);

/* Particle update for the hazard's emitter: a new particle starts at a random spot round the
   hazard and drifts towards an older point of the arc; every tick it moves, fades, spins and
   changes size. */
void func_L31_00349E10(M_00349E10 *particle, P_00349E10 *data) {
    O_00349E10 *owner;
    V_00349E10 *owner_vars;
    f32 offset[4] __attribute__((aligned(16)));
    f32 tail_pos[4] __attribute__((aligned(16)));
    f32 tail_rot[4] __attribute__((aligned(16)));
    f32 zero;
    f32 one;
    f32 angle;
    f32 radius;
    f32 t;
    f32 dx;
    f32 dz;
    f32 lo;
    f32 hi;
    s32 live;

    if (data == 0) {
        return;
    }
    owner = data->owner;
    live = data->w4;
    owner_vars = owner->w68;
    if (owner == 0) {
        return;
    }
    if (live == 0) {
        return;
    }
    if (data->hA & 1) {
        zero = 0.0f;
        one = 1.0f;
        angle = func_0038DB48(func_003824E0(zero, 6.2831855f));
        radius = D_L31_001DD0F8 * func_003824E0(zero, one);
        *(vu0_q *)particle->v10 = *(vu0_q *)&owner->x10;
        offset[0] = func_0038D098(angle) * radius;
        offset[2] = func_0038D0B0(angle) * radius;
        offset[1] = zero;
        vec_add_ab(particle->v10, particle->v10, offset);
        func_L31_00349D18(owner, tail_pos, tail_rot, owner_vars->f54);
        dx = owner->x10 - tail_pos[0];
        data->f10 = dx * D_L31_001DD104;
        dz = owner->z18 - tail_pos[2];
        data->f14 = dz * D_L31_001DD104;
        t = D_L31_001DD108 * radius;
        t = t / D_L31_001DD0F8;
        one = one - t;
        data->h8 = (s32)((f32)data->h8 * one);
        particle->hA = (s32)((f32)particle->hA * one);
        radius = radius / D_L31_001DD0F8;
        particle->w4 = func_0038DBD8(D_L31_001DD110, D_L31_001DD114, sqrt_asm(radius));
    }
    particle->v10[0] += data->f10;
    particle->v10[2] += data->f14;
    particle->w4 = (particle->w4 & 0xFFFFFF) | ((s32)((f32)particle->hA * 128.0f / (f32)data->h8) << 24);
    lo = (f32)(data->hE & 0xFF);
    hi = lo + D_L31_001DD10C * (f32)data->h8 * (f32)(data->hE >> 8) * 0.00390625f;
    particle->b8 = (s32)func_003C4088(lo, hi, func_L03_0034B148(particle->hA, data->h8, 0.0f)) % 256;
    particle->fC = func_003C4088(D_L31_001DD100, D_L31_001DD0FC, (f32)particle->hA / (f32)data->h8);
}
/* localdecomp:end func_L31_00349E10 */
