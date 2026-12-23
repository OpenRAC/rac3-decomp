#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L04_003D37F8 (src/levels/shared/L04_003D3520.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003D1920 */
typedef int Q_003D37F8 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003D37F8;
extern s32 frame_counter_marcadia_us;
extern f32 rand_range_signed(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_003886E8(void *, void *, f32);
extern void particle_spawn_growing_puff(void *, void *, s32, s32, f32, s32);

void turret_wreck_smoke(u8 *self, u8 *p) {
    V_003D37F8 pos, vel, tmp;
    s32 c, color;
    f32 size;
    V_003D37F8 *vp;
    if (!(frame_counter_marcadia_us & 1)) {
        *(f32 *)(p + 0x9C) = func_00389380(*(f32 *)(p + 0x9C), rand_range_signed(0.052359879f, 0.104719758f));
        *(Q_003D37F8 *)&pos = *(Q_003D37F8 *)(self + 0x10);
        pos.z += 1.0f;
        pos.x += func_00388960(*(f32 *)(p + 0x9C)) * rand_range_signed(0.5f, 1.0f);
        pos.y += func_00388978(*(f32 *)(p + 0x9C)) * rand_range_signed(0.5f, 1.0f);
        if (*(s32 *)(p + 0x90)) {
            func_003886E8(&tmp, self + 0xC0, 3.0f);
            vec_add_ab(&pos, &tmp, &pos);
        }
        vel.x = func_00388960(*(f32 *)(p + 0x9C)) * (func_0037E250(0.5f, 2.0f) * 0.016666668f);
        vel.y = func_00388978(*(f32 *)(p + 0x9C)) * (func_0037E250(0.5f, 2.0f) * 0.016666668f);
        vel.z = 0.0f;
        vel.z = func_0037E250(0.033333335f, 0.083333336f);
        c = func_0037E208(0x10, 0x20);
        color = (c << 16) | 0x80000000 | (c << 8) | c;
        vp = &vel;
        size = func_0037E250(3.0f, 5.0f) * 210000.0f;
        particle_spawn_growing_puff(&pos, vp, color, 0x101010, size, func_0037E208(0x50, 0x78));
    }
}
/* localdecomp:end func_L04_003D1920 */
