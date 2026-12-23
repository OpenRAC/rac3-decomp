#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_003293B0 (src/levels/shared/L05_00328BF8.c). */
#include "common.h"

/* localdecomp:start func_L05_00328AA0 */
#include "vu0.h"

extern void func_003888C8(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern u8 *particle_spawn_smoke_us(void *, s32, void *, u32, s32, f32, f32, f32, f32);
extern void particle_spawn_growing_puff(void *, void *, s32, s32, f32, s32);
extern vu0_v4 D_L05_001DC930_00328AA0[2] __attribute__((section(".sdata")));
__asm__(".extern D_L05_001DC930_00328AA0, 8");
extern f32 D_L05_001DC95C_00328AA0;
__asm__(".extern D_L05_001DC95C_00328AA0, 4");

void hover_ride_exhaust(u8 *m, u8 *v, vu0_v4 src) {
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 off;
    s32 i;
    s32 c;
    s32 n;
    f32 sz;
    u32 color;

    if (m[0x20] == 3 && *(f32 *)(v + 0x168) > 0.0f) {
        for (i = 0; i < 2; i++) {
            pos = *(vu0_v4 *)(m + 0x10);
            func_003888C8(&off, &D_L05_001DC930_00328AA0[i], m + 0xC0);
            vec_add_ab(&pos, &pos, &off);
            func_003886E8(&vel, m + 0xC0, *(f32 *)(v + 0x168) * D_L05_001DC95C_00328AA0);
            c = func_0037E208(0x10, 0x20);
            color = 0x7F000000 | ((c + 8) << 16) | (c << 8) | c;
            n = func_0037E208(0, 2) - 1;
            particle_spawn_smoke_us(&pos, n, &vel, color, 0, 0.25f, 0.8f, 1.01f, func_0037E250(0.5f, 0.75f) * 210000.0f);
            vec_sub_ba(&off, &src, m + 0x10);
            func_003886E8(&off, &off, 0.5f);
            vec_add_ab(&pos, &pos, &off);
            c = func_0037E208(0x20, 0x40);
            color = 0x40000000 | (c << 16) | (c << 8) | c;
            sz = func_0037E250(1.0f, 1.5f) * 210000.0f;
            particle_spawn_growing_puff(&pos, &vel, color, 0x101010, sz, func_0037E208(0xF, 0x14));
        }
    }
}
/* localdecomp:end func_L05_00328AA0 */
