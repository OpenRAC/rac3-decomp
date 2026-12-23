#include "common.h"

/* localdecomp:start func_L01_00310538 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { s32 v[2]; } Pair8;
extern void func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_00382538(void);
extern void func_0038D890(void *, void *, void *, f32);
extern s32 func_0013D3E0(void);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_00382498(s32, s32);
extern void *func_L01_00472238(void *, void *, s32, s32, f32);
extern s32 func_L01_00472560(void *, void *, s32, f32, s32);
extern Pair8 D_L01_001DC698[];

/* Impact burst at `pos` on a surface with normal `dir`: plays the moby's sound 0, throws 24
   particles in a ring around the normal and 24 more along it, and stores a tiny copy of the
   normal at the start of the moby's pvars. */
void func_L01_00310538(u8 *moby, s32 unused, void *pos, void *dir) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 ahead;
    vu0_v4 origin;
    vu0_v4 small_normal;
    vu0_v4 tangent;
    Pair8 colors;
    vu0_v4 ring_velocity;
    s32 i;
    f32 ring_angle;

    func_003A52A0(0, 0, moby);
    func_0038CF68(&ahead, dir, 2.0f);
    vec_add_ab(&ahead, &ahead, pos);
    func_0038CE90(&tangent, pos, &ahead);
    func_0038CF68(&origin, dir, 0.15f);
    vec_add_ba(&origin, pos, &origin);
    func_0038CF68(&tangent, &tangent, 1.0f);
    func_0038CE20(&small_normal, dir, 0.0009765625f);
    func_0038CF68(&small_normal, &small_normal, 1.0f);
    colors = D_L01_001DC698[0];
    ring_angle = func_00382538();
    for (i = 23; i >= 0; i--) {
        func_0038D890(&ring_velocity, &tangent, dir, ring_angle);
        func_L01_00472238(&origin, &ring_velocity, colors.v[func_0013D3E0() % 2], 17, 0.050000004f);
        ring_angle = func_0038DAB8(ring_angle, 0.27318197f);
    }
    for (i = 0; i < 24; i++) {
        f32 t = (f32)i / 23.0f * 1.5f;
        func_L01_00472560(pos, &small_normal, colors.v[func_0013D3E0() % 2], t, func_00382498(25, 42));
    }
    *(u128_t *)pvars = *(u128_t *)&small_normal;
}
/* localdecomp:end func_L01_00310538 */
