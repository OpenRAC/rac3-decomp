#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00392A90 (src/levels/shared/L01_00391F98.c). */
#include "common.h"
#include "vu0.h"
extern void func_00388830(void *dst, void *src, f32 scale);
extern void func_00388830(void *, void *, f32);
extern void func_00388830(void *out, void *in, f32 length);

/* localdecomp:start func_L01_00391648 */
#include "vu0.h"
extern vu0_v4 camera_transform_us;
void func_L01_00391648(u8 *obj, vu0_v4 *position) {
    extern f32 func_00388770(void *);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern void clamp_vector_length(void *, void *, f32);
    extern s32 func_0037E208(s32, s32);
    extern void debris_spawn_us(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
    extern f32 func_0037E2A8(void);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern s32 func_0013D3E0(void);
    extern void func_003888C8(void *, void *, void *);
    vu0_v4 direction, velocity, random;
    f32 distance;
    s32 i;
    s32 kind;
    f32 a, b;
    vu0_v4 *d = &direction;
    vec_sub_ab(&direction, &camera_transform_us, position);
    distance = func_00388770(d);
    *(vu0_q *)&random = 0;
    random.x = func_0037E250(-1.0f, 1.0f);
    random.y = func_0037E250(-1.0f, 1.0f);
    random.z = func_0037E250(-1.0f, 1.0f);
    direction.z += distance * 0.5f;
    velocity = random;
    func_00388830(&velocity, &velocity, distance / 5.0f * 0.01666666753590107f);
    func_00388830(d, d, distance * 2.0f * 0.01666666753590107f);
    vec_add_ab(&velocity, &velocity, &direction);
    clamp_vector_length(&velocity, &velocity, 0.1666666716337204f);
    debris_spawn_us(position, &velocity, func_0037E208(60,90), 3, 0, 0x80808080, 0, 1, 50, 120, 1.6f, 14.6f);
    for (i = 6; i >= 0; --i) {
        a = func_0037E250(0.2617993950843811f, 1.3089969158172607f);
        b = func_0037E2A8();
        func_0037E4B8(&random, func_0037E250(8.0f, 12.0f) * 0.01666666753590107f, b, a);
        random.z += 0.05000000447034836f;
        if (func_0013D3E0() % 3 == 0) {
            kind = 1;
        } else {
            kind = 0;
        }
        func_003888C8(&random, &random, obj + 0xC0);
        debris_spawn_us(position, &random, func_0037E208(60,90), kind, 0, 0x80808080, 0, 1, 50, 120, 1.6f, 14.6f);
    }
}
/* localdecomp:end func_L01_00391648 */
