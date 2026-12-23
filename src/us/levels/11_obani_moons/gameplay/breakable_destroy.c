#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L11_003BDA60 (src/levels/11_obani_moons/L11_003BDA60.c): 0.03 -> 0.025; 0.16 -> 0.133333; 58 -> 70; 0.02 -> 0.0166667 */
#include "vu0.h"

/* localdecomp:start func_L11_003BB9C0 */
extern u8 D_L11_001D66B0_003BB9C0[8];
extern void func_0039FE80(s32, s32, void *);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_spawn_copy(void *, s32);
extern void func_00388830(void *, void *, f32);
extern void func_L02_00426140_003BB9C0(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_particle_spray_us(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_0032FE90_003BB9C0(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void func_L01_0044EBF8(void *, s32, f32);
extern void func_003BD360(void *);

void breakable_destroy(void *self, s32 id, void *direction, s32 unused, s32 sound, s32 sparks, s32 smoke, s32 burst, u32 color, f32 scale, f32 radius) {
    vu0_v4 dir, pos, offset, velocity;
    u8 *m = self;
    vu0_v4 *dirp = &dir;
    *(vu0_q *)dirp = *(vu0_q *)direction;
    func_0039FE80(0, 0, self);
    func_L01_0044ED60(self, id, D_L11_001D66B0_003BB9C0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (sound) moby_spawn_copy(self, sound);
    *(vu0_q *)&pos = *(vu0_q *)(m + 0x10);
    *(vu0_q *)&offset = *(vu0_q *)dirp;
    func_00388830(&offset, &offset, (*(f32 *)(m + 0x2C) / *(f32 *)(*(u8 **)(m + 0x24) + 0x24)) * scale);
    vec_add_ab(&pos, &pos, &offset);
    func_00388830(&velocity, dirp, 0.0250000022f);
    if (sparks) func_L02_00426140_003BB9C0(self, &pos, 1.0f, 15, 0, &velocity, 0.13333334f, 0.5f, 1.0f, color, 0, 70);
    if (smoke) moby_particle_spray_us(self, &pos, &velocity, 15, 0, 1, 1.5f, 0.0166666675f, 2.0f, 6.0f, 1.0f);
    if (burst) func_L01_0032FE90_003BB9C0(&pos, 0, 0, 0, 0, 2, 5, 0, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0, radius, 0.0f, 0.0f, 0.0f);
    func_L01_0044EBF8(self, 1, 0.0f);
    func_003BD360(self);
}
/* localdecomp:end func_L11_003BB9C0 */
