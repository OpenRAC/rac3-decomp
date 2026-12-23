#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D3CF8 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern f32 func_0037E250(f32, f32);
extern void qwack_duck_egg_lay_us(u8 *);
extern f32 func_00389380(f32, f32);
extern s32 func_0037E208(s32, s32);


/* localdecomp:start func_L01_003D22B0 */
#include "vu0.h"
void qwack_duck_egg_lay_us(u8 *obj)
{
    extern void gravity_up(u8 *, f32 *);
    extern void func_00388830(vu0_v4 *, vu0_v4 *, f32);
    extern void func_00388758(void *, void *, void *);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern void func_003888C8(void *, void *, void *);
    extern s32 func_0037E208(s32, s32);
    extern u8 *func_L01_003D4768(void *, void *, s32, s32, s32);
    vu0_v4 basis[3], perp, velocity, pos;
    u8 *state = *(u8 **)(obj + 0x68);
    f32 heading, elevation, speed;
    u8 *spawn;
    gravity_up(obj + 0x10, (f32 *)&basis[2]);
    perp.x = basis[2].z;
    perp.y = basis[2].z;
    perp.z = -(basis[2].x + basis[2].y);
    func_00388830(&basis[0], &perp, 1.0f);
    func_00388758(&basis[1], &basis[0], &basis[2]);
    basis[0].w = basis[1].w = basis[2].w = 0.0f;
    speed = func_0037E250(160.0f, 200.0f);
    heading = func_00389380(*(f32 *)(obj + 0xF8), speed * 0.017453292f);
    elevation = func_0037E250(0.17453292f, 0.87266463f);
    speed = func_0037E250(2.0f, 5.0f);
    func_0037E4B8(&velocity, speed * 0.0166666675f, heading, elevation);
    velocity.w = 0.0f;
    func_003888C8(&velocity, &velocity, basis);
    *(s32 *)(state + 0x18C) = (func_0037E208(60, 120));
    gravity_up(obj + 0x10, (f32 *)&pos);
    func_00388830(&pos, &pos, 0.75f);
    vec_add_ba(&pos, obj + 0x10, &pos);
    spawn = func_L01_003D4768(&pos, &velocity, 0, 0, 0);
    if (spawn != 0) *(s32 *)(spawn + 0xB8) = *(s32 *)(obj + 0xB8);
}
/* localdecomp:end func_L01_003D22B0 */
