#include "common.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L14_0035D670 (src/levels/14_koros/L14_0035D670.c) */
/* localdecomp:start func_L14_0035C620 */
#include "vu0.h"
typedef struct {
    u8 pad[0x10];
    u8 *p10;
} KorosParticleTextureLists;
__asm__(".extern D_L14_001DD720, 4");
__asm__(".extern D_L14_001DD728, 4");
__asm__(".extern D_L14_001DD72C, 4");
__asm__(".extern D_L14_001DD730, 4");
__asm__(".extern D_L14_001DD734, 4");
__asm__(".extern D_L14_001DD738, 4");
__asm__(".extern D_L14_001DD73C, 4");
__asm__(".extern D_L14_001DD740, 4");
__asm__(".extern D_L14_001DD744, 4");
__asm__(".extern D_L14_001DD748, 4");
__asm__(".extern D_L14_001DD74C, 4");
__asm__(".extern D_L14_001DD750, 4");
__asm__(".extern D_L14_001DD754, 4");
__asm__(".extern D_L14_001DD758, 4");
extern s32 koros_vent_jet_sprite_count_us;
extern s32 koros_vent_jet_sprite_life_frames_us;
extern s32 koros_vent_jet_glare_life_frames_us;
extern s32 koros_vent_jet_color_rare_us;
extern s32 koros_vent_jet_end_color_us;
extern s32 koros_vent_jet_color_main_us;
extern f32 koros_vent_jet_start_size_us;
extern f32 koros_vent_jet_end_size_us;
extern f32 koros_vent_nozzle_height_us;
extern f32 koros_vent_nozzle_radius_us;
extern f32 koros_vent_reference_scale_us;
extern f32 koros_vent_jet_spread_us;
extern f32 koros_vent_jet_speed_us;
extern f32 koros_vent_jet_gravity_us;
extern KorosParticleTextureLists D_L14_0021F958_0035C620;
extern void func_003886E8(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern void func_0037E2F0(void *, f32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);
void koros_vent_jet_emit_us(u8 *a0, s32 dir) {
    vu0_v4 v;
    vu0_v4 r;
    vu0_v4 d0 = { koros_vent_nozzle_radius_us, 0.0f, koros_vent_nozzle_height_us };
    vu0_v4 d1 = { 0.0f, koros_vent_nozzle_radius_us, koros_vent_nozzle_height_us };
    vu0_v4 d2 = { -koros_vent_nozzle_radius_us, 0.0f, koros_vent_nozzle_height_us };
    vu0_v4 d3 = { 0.0f, -koros_vent_nozzle_radius_us, koros_vent_nozzle_height_us };
    vu0_v4 w;
    vu0_v4 d;
    vu0_q qp1, qp2, qv, qw;
    u8 *s = *(u8 **)(a0 + 0x68);
    u8 *e;
    f32 t;
    f32 x;
    s32 i;
    s32 k;
    s32 n;
    s32 alpha;
    s32 col;
    switch (dir) {
    case 0:
        v = d0;
        break;
    case 1:
        v = d1;
        break;
    case 2:
        v = d2;
        break;
    case 3:
        v = d3;
        break;
    }
    t = *(f32 *)(a0 + 0x2C) / koros_vent_reference_scale_us;
    func_003886E8(&v, &v, t);
    func_003888C8(&v, &v, a0 + 0xC0);
    __asm__("lqc2 %0, %1" : "=j"(qp1) : "m"(*(vu0_v4 *)(a0 + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(qp2) : "m"(*(vu0_v4 *)(a0 + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(v));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp1));
    __asm__("sqc2 %1, %0" : "=m"(v) : "j"(qv));
    *(vu0_q *)&d = 0;
    d.z = koros_vent_nozzle_height_us * t;
    w = d;
    __asm__("lqc2 %0, %1" : "=j"(qw) : "m"(w));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qw) : "j"(qw), "j"(qp2));
    __asm__("sqc2 %1, %0" : "=m"(w) : "j"(qw));
    n = *(s32 *)(s + 0x44);
    if (n < 50) {
        alpha = (u8)(s32)((f32)n * 127.0f / 50.0f);
    } else {
        alpha = 0x7F;
    }
    for (i = 0; i < koros_vent_jet_sprite_count_us; i++) {
        vec_sub_ba(&d, &v, &w);
        x = koros_vent_jet_spread_us * t;
        func_0037E2F0(&r, x * 0.5f, x);
        vec_add_ab(&r, &r, &d);
        func_00388830(&r, &r, func_0037E250(koros_vent_jet_speed_us * 0.5f, koros_vent_jet_speed_us) * 0.016666668f);
        col = func_0037E1D8(4) ? koros_vent_jet_color_main_us : koros_vent_jet_color_rare_us;
        col |= alpha << 24;
        k = func_0037E208(-2, 2);
        e = particle_spawn_spinning_sprite(&v, &r, koros_vent_jet_sprite_life_frames_us, k, col, koros_vent_jet_end_color_us, 0, koros_vent_jet_start_size_us * 210000.0f, koros_vent_jet_end_size_us * 210000.0f,
                              func_0037E250(koros_vent_jet_gravity_us * 0.3f, koros_vent_jet_gravity_us));
        if (e != 0) {
            e[2] = D_L14_0021F958_0035C620.p10[0];
            e[3] = func_0037E1D8(2) ? 0x48 : 0x44;
        }
    }
    if (func_0037E1D8(6) == 0) {
        particle_spawn_glare_us(&v, &r, func_0037E208(koros_vent_jet_glare_life_frames_us - 5, koros_vent_jet_glare_life_frames_us), func_0037E250(40.0f, 80.0f) * 0.00027777778f);
    }
}
/* localdecomp:end func_L14_0035C620 */
