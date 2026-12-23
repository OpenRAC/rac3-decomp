#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00301C38 (src/levels/shared/L01_00301B10.c). */
#include "common.h"

/* localdecomp:start func_L01_00301A90 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00301A90;
extern u8 *particle_type_textures_us[];
extern f32 D_L01_001DC570[4] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DC570, 4");
extern f32 D_L01_001DC580_00301A90[4] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DC580_00301A90, 4");
extern f32 D_L01_001DC590_00301A90[4] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DC590_00301A90, 4");
extern s32 nanotech_glow_color_start_us;
__asm__(".extern D_L01_001DC558, 4");
extern s32 nanotech_glow_color_end_us;
__asm__(".extern D_L01_001DC55C, 4");
extern s32 D_L01_001DC560_00301A90;
__asm__(".extern D_L01_001DC560_00301A90, 4");
extern s32 nanotech_glow_alt_color_end_us;
__asm__(".extern D_L01_001DC564, 4");
extern s32 nanotech_glow_core_blend_flag_us;
__asm__(".extern D_L01_001DC568, 4");
extern s32 nanotech_glow_texture_entry_us;
__asm__(".extern D_L01_001DC56C, 4");
extern s32 nanotech_glow_frames_us;
__asm__(".extern D_L01_001DC50C, 4");

extern void func_00388830(void *, void *, f32);
extern s32 func_003883C8(void *);
extern s32 func_003894A0(s32, s32, f32);
extern u8 *particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);

typedef struct {
    u8 pad[0x57];
    u8 flag;
    s16 h[4];
    f32 fa[4];
} St;

s32 nanotech_collect_glows(u8 *obj) {
    vu0_v4 va;
    vu0_v4 vb;
    s32 found;
    St *st;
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

    st = *(St **)(obj + 0x68);
    vec_sub_ab(&va, &D_L01_001E2A40_00301A90, obj + 0x10);
    func_00388830(&va, &va, -0.3f);
    found = 0;
    func_00388830(&vb, &va, 0.1f);
    vec_add_ba(&va, &va, obj + 0x10);
    z = va.z;
    for (i = 0; i < 4; i++) {
        if (func_003883C8(&st->h[i]) != 0) {
            continue;
        }
        f1 = st->fa[i] + D_L01_001DC570[i];
        if (st->h[i] >= 0x31) {
            found = 1;
        }
        st->fa[i] = f1;
        if (255.0f <= f1) {
            st->fa[i] = f1 - 255.0f;
        } else if (f1 <= 0.0f) {
            st->fa[i] = f1 + 255.0f;
        }
        keep = fabs_asm(0.5f - (f32)(0xFF - st->h[i]) / 255.0f);
        if (st->flag != 0) {
            col = func_003894A0(D_L01_001DC560_00301A90, nanotech_glow_alt_color_end_us, keep);
        } else {
            col = func_003894A0(nanotech_glow_color_start_us, nanotech_glow_color_end_us, keep);
        }
        x = nanotech_glow_texture_entry_us;
        d = 1.0f - (f32)st->h[i] / (f32)nanotech_glow_frames_us;
        al = col >> 24;
        va.z = z + D_L01_001DC590_00301A90[i];
        t = 1.0f - d;
        al = (s32)((f32)al * t);
        ah = (u32)al << 24;
        r = particle_spawn_still(&va, ah | (col & 0xFFFFFF),
                              (u8)(s32)st->fa[i], x, 0, 2, 1, 0,
                              D_L01_001DC580_00301A90[i] * d);
        if (r != 0) {
            r[2] = *particle_type_textures_us[0xF8 / 4];
        }
        r = particle_spawn_still(&va, ah | 0xFFFFFF,
                              (u8)(s32)st->fa[i], nanotech_glow_texture_entry_us, nanotech_glow_core_blend_flag_us, 2, 1, 0,
                              D_L01_001DC580_00301A90[i] * (d * 0.7f));
        if (r != 0) {
            r[2] = *particle_type_textures_us[0xF8 / 4];
        }
        vec_add_ab(&va, &va, &vb);
    }
    return found;
}
/* localdecomp:end func_L01_00301A90 */
