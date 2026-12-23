#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L17_003BE8C8 (src/levels/17_crash_site/L17_003BE8C8.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L17_003BCB88 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BE8C8;
extern s32 zero_vector_crash_site_us[2];
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L01_0044ED60(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void moby_spawn_copy(void *, s32);
extern void func_00388830(void *, void *, f32);
extern void func_L02_00426140(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_0032FE90(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044EBF8(void *, s32, f32);
extern void func_003BD360(void *);

void moby_explode_and_drop_bolts(u8 *self, s32 id, s32 snd, f32 speed, f32 scale, s32 fx1, s32 fx2, s32 fx3, s32 col1, s32 col2, s32 col3, s32 col4, s32 col5, u8 flag) {
    V4_3BE8C8 pos, vel;
    V4_3BE8C8 *pt;

    func_0039FE80(0, 0, self);
    func_L01_0044ED60(self, id, zero_vector_crash_site_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (snd != 0) moby_spawn_copy(self, snd);
    pt = &pos;
    pos = *(V4_3BE8C8 *)(self + 0x10);
    vel = *(V4_3BE8C8 *)(self + 0xE0);
    func_00388830(&vel, &vel, *(f32 *)(self + 0x2C) / *(f32 *)(*(u8 **)(self + 0x24) + 0x24) * speed);
    vec_add_ab(&pos, &pos, &vel);
    if (fx1 != 0) {
        func_L02_00426140(self, pt, *(f32 *)(self + 0x2C) / *(f32 *)(*(u8 **)(self + 0x24) + 0x24) * 4.0f, 0x14, 0,
                          zero_vector_crash_site_us, 0.166666672f, 1.0f, 1.5f, col1, 0, 0x5A);
    }
    if (fx2 != 0) {
        moby_particle_spray_us(self, pt, 1.0f, zero_vector_crash_site_us, 0xF, 0, 0.0416666679f, 2.5f, 5.0f, 1.0f, 1);
    }
    if (fx3 != 0) {
        func_L01_0032FE90((u8 *)pt, 0, 0, 0, 0, 4, 5, 0,
                          *(f32 *)(self + 0x2C) / *(f32 *)(*(u8 **)(self + 0x24) + 0x24) * scale, 0.0f, 0.0f, 0.0f,
                          flag, 1, 0, 0, 0, 0, 0x1000000, 0, col2, col3, 0, 0, 0, 0, col4, col5, 0, 0);
    }
    func_L01_0044EBF8(self, 1, 0.0f);
    func_003BD360(self);
}
/* localdecomp:end func_L17_003BCB88 */
