#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/*
 * NTSC-U version of `spin_add_turn` in src/levels/shared/effects/debris_init.c. Constants changed
 * from PAL to NTSC-U: 0.015708 -> 0.01309; 0.0314159 -> 0.0261799.
 */
extern void spin_add_turn_us(u8 *self, void *a, void *b);

/* localdecomp:start func_L01_003F6CD0 */
extern f32 func_0038CEA8_003F6CD0(f32 *);
extern void func_003C4CE8_003F6CD0(u8 *a0, void *a1, f32 f12);
extern f32 func_0038D0B0_003F6CD0(f32);
extern void func_0038D688_003F6CD0(void *, void *, void *);

/* Limits two vectors: scales the vector b down to at most half-length 0.013 (a trig-table value),
 * adds it to a, and caps the length of a at the second value 0.026. */
void spin_add_turn_us(u8 *self, void *a, void *b)
{
    vu0_q vec;
    f32 half;
    f32 lo;
    f32 hi;

    vec = *(vu0_q *)b;
    half = func_0038CEA8_003F6CD0((f32 *)&vec) * 0.5f;
    lo = func_0038D0B0_003F6CD0(DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
    hi = func_0038D0B0_003F6CD0(DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
    if (lo < half)
        half = lo;
    func_003C4CE8_003F6CD0((u8 *)&vec, &vec, half);
    func_0038D688_003F6CD0(a, a, &vec);
    if (hi < func_0038CEA8_003F6CD0(a))
        func_003C4CE8_003F6CD0(a, a, hi);
}
/* localdecomp:end func_L01_003F6CD0 */
