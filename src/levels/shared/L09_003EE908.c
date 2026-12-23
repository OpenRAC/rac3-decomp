#include "common.h"

/* localdecomp:start func_L09_003EE908 */
#include "vu0.h"

/* func_L09_003EE908 log:
   - first draft (switch on state, vec_add_ab, 0.02f): 3 diff; 0.020000001f fixes the constant.
   - needs -mvu0-use-vf0-vf2 --as ps2as (vec_add_ab helper; without ps2as the global goes through $gp).
   - left: move $a3 / mov.s $f12 swapped. Temporaries, inline args: no change.
   - callee prototype with the float third (pos, vel, size, life, a3, color): MATCH. EABI gives the
     same registers either way; the L03 definition with that order still matches (checked).
*/

typedef int u128_003EE908 __attribute__((mode(TI)));
typedef struct {
    s32 i0;
    s32 i4;
    f32 f8;
    f32 fC;
    s32 i10;
} S_003EE908;

extern s32 D_001D545C;
extern u8 D_001426E0[];
extern void func_0038D308(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_0038CAD0(void *);
extern s32 func_00382498(s32, s32);
extern s32 func_0038DC20(void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00443B88(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L03_00458A70(u128_003EE908 *, u128_003EE908 *, f32, s32, s32, s32);

/* Update of an emitter moby: in state 1 it releases drifting particles along its axis while in
   view and plays a sound at random intervals; in state 2 it only plays a sound at random
   intervals. */
void func_L09_003EE908(u8 *moby) {
    S_003EE908 *pvars = *(S_003EE908 **)(moby + 0x68);

    if (D_001D545C == 10 && (D_001426E0[2] == 0 || D_001426E0[0x7A] != 0)) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        func_0038D308(moby + 0xC0, moby + 0xF0);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1: {
        vu0_v4 pos;
        vu0_v4 a;
        vu0_v4 b;
        u128_003EE908 *p;
        if (func_L01_004561B8(moby)) {
            func_003A52A0(0, 0, moby);
        }
        if (func_0038CAD0(&pvars->i10)) {
            pvars->i10 = (func_00382498(pvars->i4 >> 1, pvars->i4 << 1) * 5 + 2) / 6;
            if (pvars->i10 < 50) {
                pvars->i10 = 50;
            }
            func_L01_004450F0(moby, 2, -1);
        }
        p = (u128_003EE908 *)(moby + 0x10);
        *(u128_003EE908 *)&pos = *p;
        pos.w = 0.3f;
        if (func_0038DC20(&pos, 5.0f)) {
            f32 size;
            s32 life;
            func_0038CF68(&a, moby + 0xC0, -(pvars->f8 * 0.020000001f));
            func_L01_00443B88(&b, 0.0f, pvars->f8 * 0.2f * 0.020000001f);
            vec_add_ab(&a, &b, &a);
            size = pvars->fC * func_003824E0(0.6f, 1.3f);
            life = (func_00382498(40, 80) * 5 + 2) / 6;
            func_L03_00458A70(p, (u128_003EE908 *)&a, size, life, func_00382498(-4, 4), 0x30FFFFFF);
        }
        break;
    }
    case 2:
        if (func_0038CAD0(&pvars->i10)) {
            pvars->i10 = (func_00382498(pvars->i0 >> 1, pvars->i0 << 1) * 5 + 2) / 6;
            if (pvars->i10 < 50) {
                pvars->i10 = 50;
            }
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L09_003EE908 */
