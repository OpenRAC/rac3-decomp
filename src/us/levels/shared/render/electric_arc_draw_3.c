#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0033EF90 (src/levels/shared/L01_0033E0C8.c). */
#include "common.h"

/* localdecomp:start func_L01_0033E828 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0033EF90;
extern V4_0033EF90 D_L01_001E2A40_0033E828;
extern u8 D_L01_001D66B0_0033E828[8];
__asm__(".extern D_L01_001D66B0_0033E828, 16");
extern f32 charge_orb_gather_smoke_size_us;
extern s32 charge_orb_gather_smoke_color_us;
extern s32 charge_orb_gather_smoke_frames_us;
extern f32 charge_orb_smoke_radius_us;
extern f32 charge_orb_still_smoke_size_us;
extern u32 charge_orb_still_smoke_color_us;
extern u32 charge_orb_still_smoke_alpha_us;
__asm__(".extern D_L01_001DD09C, 4");
__asm__(".extern D_L01_001DD0A0, 4");
__asm__(".extern D_L01_001DD0A4, 4");
__asm__(".extern D_L01_001DD0A8, 4");
__asm__(".extern D_L01_001DD0AC, 4");
__asm__(".extern D_L01_001DD0B0, 4");
__asm__(".extern D_L01_001DD0B4, 4");
extern f32 func_0037E2A8(void);
extern void func_00389158(void *, void *, void *, f32);
extern s32 func_0037E1D8(s32);
extern void func_00388830(void *, void *, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);

void charge_orb_spawn_gather_smoke_us(u8 *m) {
    V4_0033EF90 axis;
    V4_0033EF90 delta;
    V4_0033EF90 rotated;
    V4_0033EF90 at;
    V4_0033EF90 velocity;
    s32 spin;
    s32 life;
    u8 *p;
    u8 *q;
    u8 *q2;

    *(vu0_q *)&axis = 0;
    axis.z = charge_orb_smoke_radius_us;
    vec_sub_ab(&delta, &D_L01_001E2A40_0033E828, m + 0x10);
    func_00389158(&rotated, &axis, &delta, func_0037E2A8());
    vec_add_ba(&at, m + 0x10, &rotated);
    spin = func_0037E1D8(16);
    if (func_0037E1D8(2)) {
        spin = -spin;
    }
    life = charge_orb_gather_smoke_frames_us;
    func_00388830(&velocity, &rotated, -(charge_orb_smoke_radius_us / (f32)life));
    p = particle_spawn_smoke_us(&at, 0.5f, 1.0f, 0.99f, charge_orb_gather_smoke_size_us * 210000.0f, spin, &velocity, charge_orb_gather_smoke_color_us, 0);
    if (p != 0) {
        *(s16 *)(p + 0xA) = life;
        q2 = p + 0x20;
        *(s32 *)(q2 + 4) = 3;
        q2[0xA] = 0x7F;
        q2[0xB] = p[0xA];
    }
    if (func_0037E1D8(3) == 0) {
        func_00388830(&delta, &delta, -0.5f);
        vec_add_ab(&at, m + 0x10, &delta);
        p = particle_spawn_smoke_us(&at, 0.1f, 1.0f, 0.8f, charge_orb_still_smoke_size_us * 210000.0f, spin, D_L01_001D66B0_0033E828, (charge_orb_still_smoke_color_us & 0xFFFFFF) | (charge_orb_still_smoke_alpha_us << 24), 0);
        if (p != 0) {
            *(s16 *)(p + 0xA) = 60;
            p[3] = 0x44;
            q = p + 0x20;
            *(s32 *)(q + 4) = 3;
            q[0xA] = (u8)charge_orb_still_smoke_alpha_us;
            q[0xB] = p[0xA];
        }
    }
}
/* localdecomp:end func_L01_0033E828 */
