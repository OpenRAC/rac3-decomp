#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_003C5BA0 (src/levels/13_holostar_studios_ratchet/L13_003C5BA0.c) */
#include "vu0.h"

/* localdecomp:start func_L13_003C39D8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C5BA0;
typedef struct {
    char _p0[0x24];
    f32 f24;
} C_3C5BA0;
typedef struct {
    char _p0[0x10];
    V4_3C5BA0 v10;
    char _p20[4];
    C_3C5BA0 *f24;
    char _p28[4];
    f32 f2C;
    char _p30[0xC0 - 0x30];
    V4_3C5BA0 vC0;
} M_3C5BA0;

extern s32 damage_queue_get(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L01_0044ED60(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003886E8(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void func_003888C8(void *, void *, void *);
extern s32 func_L01_0032FE90_003C39D8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044EBF8(void *, s32, f32);
extern void func_003BD360(void *);
extern u8 D_L13_001D66B0_003C39D8[8];
__asm__(".extern D_L13_001DEBD4, 4");
__asm__(".extern D_L13_001DEBD0_003C39D8, 4");
extern f32 holostar_breakable_b_spray_size_us;
extern f32 D_L13_001DEBD0_003C39D8;

void holostar_breakable_update_b_us(M_3C5BA0 *m) {
    V4_3C5BA0 v;
    V4_3C5BA0 w;
    f32 inv;

    if (damage_queue_get(m, -1, 0) == 0) {
        return;
    }
    func_0039FE80(0, 0, m);
    func_L01_0044ED60(m, 0xF, D_L13_001D66B0_003C39D8, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    inv = 1.0f / m->f24->f24;
    *(vu0_q *)&v = 0;
    v.x = -2.2f;
    v.y = -0.64f;
    v.z = 15.1f;
    func_003886E8(&v, &v, inv);
    *(vu0_q *)&w = 0;
    w.z = -0.116666675f;
    moby_particle_spray_us(m, &v, 0.1f, &w, 0x14, 0, 0, 0.15f, holostar_breakable_b_spray_size_us * inv * m->f2C, 20.0f, 1.0f);
    func_003886E8(&v, &v, m->f2C);
    func_003888C8(&v, &v, &m->vC0);
    vec_add_ab(&v, &v, &m->v10);
    func_L01_0032FE90_003C39D8((u8 *)&v, 0, 0, 0, 0, 2, 5, 0, D_L13_001DEBD0_003C39D8 * inv * m->f2C, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
    func_L01_0044EBF8(m, 1, 0.0f);
    func_003BD360(m);
}
/* localdecomp:end func_L13_003C39D8 */
