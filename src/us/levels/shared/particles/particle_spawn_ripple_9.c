#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0046D5A8 (src/levels/shared/L01_0046A938.c). */
#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct OrbitTrailParticle OrbitTrailParticle;
extern void func_003886E8(void *, void *, f32);
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(void *);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);

/* localdecomp:start func_L01_00469EF8 */
typedef struct {
    f32 f0, f4, f8;
    u8 *tgt;
    f32 f10, f14;
    s16 h18, h1A, h1C;
} OrbitTrailData;
extern s32 decrement_packed_countdown(u8 *, s32);
extern void func_00388BF0(void *, void *);
extern void func_003888F0(void *, void *, void *);
extern void func_003888C8(void *, void *, void *);
extern f32 func_00389380(f32, f32);

void particle_orbit_trail_update_us(u8 *obj)
{
    OrbitTrailData *st;
    extern OrbitTrailParticle *particle_spawn_orbit_trail(s32, void *, s32, f32, f32, s32, s32, f32 *);
    OrbitTrailParticle *r;
    vu0_v4 A;
    vu0_v4 B;
    vu0_v4 C;
    f32 M[16] __attribute__((aligned(16)));

    st = (OrbitTrailData *)(obj + 0x20);
    if (st->h1C == 0) {
        if (decrement_packed_countdown(obj + 4, st->h1A) != 0) {
            func_003C7CE0(obj);
            return;
        }
        if (st->tgt == 0) {
            return;
        }
        A.x = st->f0;
        A.y = st->f4;
        A.z = st->f8;
        func_003886E8(&A, &A, (f32)st->h18);
        vec_add_ba(obj + 0x10, st->tgt + 0x10, &A);
        return;
    }
    if (func_003883C8((s16 *)(obj + 0xA)) != 0 || (*(s16 *)(obj + 0xA) < 10 && decrement_packed_countdown(obj + 4, 0x10) != 0)) {
        func_003C7CE0(obj);
        return;
    }
    if (st->h1C == 1) {
        particle_spawn_orbit_trail(0, obj + 0x10, 10, 0.0f, 0.0f, 0, *(s8 *)(obj + 7), 0);
    } else {
        A.x = st->f0;
        A.y = st->f4;
        A.z = st->f8;
        r = particle_spawn_orbit_trail((s32)st->tgt, obj + 0x10, 10, 0.0f, 0.0f, 0, *(s8 *)(obj + 7), &A.x);
        if (r != 0) {
            *(u16 *)((u8 *)r + 0x38) = st->h18;
        }
    }
    if (st->h1C == 1) {
        *(u128_t *)(obj + 0x10) = *(u128_t *)(st->tgt + 0x10);
        A.x = func_00388960(st->f10) * 2.25f;
        A.y = func_00388978(st->f10) * 2.25f;
        A.z = A.x;
        A.x = 0.0f;
        B.x = func_00388960(st->f14) * 0.28f;
        B.y = func_00388978(st->f14) * 0.28f;
        B.z = B.x;
        B.x = 0.0f;
        qzero(&C);
        C.y = st->f10;
        func_00388BF0(M, &C);
        func_003888F0(&B, &B, M);
        vec_add_ba(&A, &A, &B);
        func_003888C8(&A, &A, st->tgt + 0xC0);
        vec_add_ba(obj + 0x10, obj + 0x10, &A);
        st->f10 = func_00389380(st->f10, 0.015998852f);
        st->f14 = func_00389380(st->f14, 0.072722055f);
    }
}
/* localdecomp:end func_L01_00469EF8 */
