/* NTSC-U near miss for daxx smoke particles, based on func_L05_003293B0 in
 * src/levels/shared/L05_00328BF8.c.
 *
 * Check using the PAL function name for its source file context and flags.
 * python3 tools/check.py --version us nonmatching/levels/func_U_L05_00328AA0.c func_L05_003293B0
 *
 * 2 instructions differ at offsets 0x1F8 and 0x1FC. The spawner loads
 * lifetime and size in the reverse order.
 * The PAL comparison can also print words past the shorter NTSC-U function.
 */
/* localdecomp:start func_L05_003293B0 */
#include "vu0.h"

extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_004669B0_003293B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void func_L01_004668A0_003293B0(void *, void *, s32, s32, s32, f32);
extern u8 D_L05_001DC8F0_003293B0[8];
__asm__(".extern D_L05_001DC8F0_003293B0, 8");
extern f32 D_L05_001DC91C_003293B0;
__asm__(".extern D_L05_001DC91C_003293B0, 4");

void func_L05_003293B0(u8 *m, u8 *v, vu0_v4 src) {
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
            func_0038D000(&off, (vu0_v4 *)D_L05_001DC8F0_003293B0 + i, m + 0xC0);
            vec_add_ab(&pos, &pos, &off);
            func_0038CE20(&vel, m + 0xC0, *(f32 *)(v + 0x168) * D_L05_001DC91C_003293B0);
            c = func_00382498(0x10, 0x20);
            color = 0x7F000000 | ((c + 8) << 16) | (c << 8) | c;
            n = func_00382498(0, 2) - 1;
            func_L01_004669B0_003293B0(&pos, 0.25f, 0.8f, 1.01f, func_003824E0(0.5f, 0.75f) * 210000.0f, n, &vel, color, 0);
            vec_sub_ba(&off, &src, m + 0x10);
            func_0038CE20(&off, &off, 0.5f);
            vec_add_ab(&pos, &pos, &off);
            c = func_00382498(0x20, 0x40);
            color = 0x40000000 | (c << 16) | (c << 8) | c;
            sz = func_003824E0(1.0f, 1.5f) * 210000.0f;
            func_L01_004668A0_003293B0(&pos, &vel, color, 0x101010, func_00382498(0xF, 0x14), sz);
        }
    }
}
/* localdecomp:end func_L05_003293B0 */
