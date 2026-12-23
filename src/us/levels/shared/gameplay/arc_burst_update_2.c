#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_0036B5E0 (src/levels/shared/L05_0036B268.c). */
#include "common.h"
#include "vu0.h"
extern void arc_burst_spawn_effects_us(u8 *);

/* localdecomp:start func_L05_0036A0D0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0036B5E0;
typedef struct { u8 pad0[8]; s32 w8; } S_0036B5E0;

extern u8 *particle_texture_lists_l05_us[];
extern void func_003BFC18(void *, void *, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_glow_us(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32, s32);
extern void func_0037E2F0(void *, f32, f32);
extern void func_00388830(void *, void *, f32);
extern void particle_spawn_ray_us(void *, void *, s32, f32);

void arc_burst_spawn_effects_us(u8 *self) {
    S_0036B5E0 *s3;
    V4_0036B5E0 tmp;
    V4_0036B5E0 vel;
    V4_0036B5E0 pos;
    s32 i;
    s32 col;
    f32 el;
    f32 ang;
    f32 sz;
    u8 *o;

    s3 = *(S_0036B5E0 **)(self + 0x68);
    func_003BFC18(self + 0x10, &tmp, 1);
    for (i = 2; i >= 0; i--) {
        col = 0x4F808080;
        el = func_0037E250(-0.9599311f, -1.3962634f);
        ang = func_0037E2A8();
        func_0037E4B8(&vel, func_0037E250(0.0f, 0.5f) * 0.0166666675f, ang, el);
        sz = func_0037E250(0.65f, 0.85f) * 210000.0f;
        pos.x = *(f32 *)(self + 0x10) + rand_range_signed(0.0f, 0.3f);
        pos.y = *(f32 *)(self + 0x14) + rand_range_signed(0.0f, 0.3f);
        pos.z = *(f32 *)(self + 0x18) + rand_range_signed(0.0f, 0.3f);
        if (s3->w8 != 0) {
            col = 0x4F202080;
        }
        o = particle_spawn_glow_us(&pos, &vel, col, 0x08101010, sz, func_0037E208(20, 35), 1, 0.5f, 1, -1, 1);
        if (o != 0) {
            if (s3->w8 != 0) {
                o[2] = particle_texture_lists_l05_us[0x16C / 4][0];
            } else {
                o[2] = particle_texture_lists_l05_us[0x16C / 4][1];
            }
        }
    }
    func_0037E2F0(&vel, 0.0f, 0.025f);
    vec_add_ba(&vel, &vel, self + 0x10);
    vec_sub_ba(&pos, self + 0x10, &vel);
    func_00388830(&pos, &pos, -0.0125000011f);
    particle_spawn_ray_us(&vel, &pos, 0x14, 5.0f);
}
/* localdecomp:end func_L05_0036A0D0 */
