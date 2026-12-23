#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0039DCB8 (src/levels/shared/L01_00396B78.c). */
#include "common.h"

/* localdecomp:start func_L01_0039C798 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4_0039DCB8;
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0039C798;
extern f32 nanotech_glow_spin_steps_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE218, 4");
extern f32 nanotech_glow_ring_sizes_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE228, 4");
extern f32 nanotech_glow_ring_heights_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE238, 4");
extern s32 nanotech_glow_color_from_us, nanotech_glow_color_to_us;
extern s32 nanotech_glow_color_from_alt_us, nanotech_glow_color_to_alt_us;
extern s32 D_L01_001DE20C, D_L01_001DE210;
extern s32 nanotech_pickup_glow_frames_us;
extern u8 *D_L01_00221118_0039C798[];
__asm__(".extern D_L01_001DE1FC, 4");
__asm__(".extern D_L01_001DE200, 4");
__asm__(".extern D_L01_001DE204, 4");
__asm__(".extern D_L01_001DE208, 4");
__asm__(".extern D_L01_001DE20C, 4");
__asm__(".extern D_L01_001DE210, 4");
__asm__(".extern D_L01_001DE1AC, 4");
typedef struct {
    u8 pad[0x47];
    u8 flag;
    s16 time[4];
    f32 angle[4];
} NanotechGlowVars;

s32 nanotech_heal_glow_draw(u8 *obj) {
    extern void func_00388830(void *, void *, f32);
    extern s32 func_003883C8(void *);
    extern s32 func_003894A0(s32, s32, f32);
    extern u8 *particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);
    Vec4_0039DCB8 va;
    Vec4_0039DCB8 vb;
    s32 found;
    NanotechGlowVars *st;
    s32 i;
    s32 x;
    s32 col;
    s32 al;
    s32 ah;
    f32 f1;
    f32 z;
    f32 d;
    f32 t;
    f32 keep;
    u8 *r;

    st = *(NanotechGlowVars **)(obj + 0x68);
    vec_sub_ab(&va, &D_L01_001E2A40_0039C798, obj + 0x10);
    func_00388830(&va, &va, -0.3f);
    found = 0;
    func_00388830(&vb, &va, 0.1f);
    vec_add_ba(&va, &va, obj + 0x10);
    z = va.v[2];
    for (i = 0; i < 4; i++) {
        if (func_003883C8(&st->time[i]) != 0) {
            continue;
        }
        f1 = st->angle[i] + nanotech_glow_spin_steps_us[i];
        if (st->time[i] >= 0x31) {
            found = 1;
        }
        st->angle[i] = f1;
        if (255.0f <= f1) {
            st->angle[i] = f1 - 255.0f;
        } else if (f1 <= 0.0f) {
            st->angle[i] = f1 + 255.0f;
        }
        keep = fabs_asm(0.5f - (f32)(0xFF - st->time[i]) / 255.0f);
        if (st->flag != 0) {
            col = func_003894A0(nanotech_glow_color_from_alt_us, nanotech_glow_color_to_alt_us, keep);
        } else {
            col = func_003894A0(nanotech_glow_color_from_us, nanotech_glow_color_to_us, keep);
        }
        x = D_L01_001DE210;
        d = 1.0f - (f32)st->time[i] / (f32)nanotech_pickup_glow_frames_us;
        al = col >> 24;
        va.v[2] = z + nanotech_glow_ring_heights_us[i];
        t = 1.0f - d;
        al = (s32)((f32)al * t);
        ah = (u32)al << 24;
        r = particle_spawn_still(&va, ah | (col & 0xFFFFFF),
                              (u8)(s32)st->angle[i], x, 0, 2, 1, 0,
                              nanotech_glow_ring_sizes_us[i] * d);
        if (r != 0) {
            r[2] = *D_L01_00221118_0039C798[0xF8 / 4];
        }
        r = particle_spawn_still(&va, ah | 0xFFFFFF,
                              (u8)(s32)st->angle[i], D_L01_001DE210, D_L01_001DE20C, 2, 1, 0,
                              nanotech_glow_ring_sizes_us[i] * (d * 0.7f));
        if (r != 0) {
            r[2] = *D_L01_00221118_0039C798[0xF8 / 4];
        }
        vec_add_ab(&va, &va, &vb);
    }
    return found;
}
/* localdecomp:end func_L01_0039C798 */
