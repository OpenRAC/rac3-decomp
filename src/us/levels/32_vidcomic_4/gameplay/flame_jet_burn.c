#include "common.h"
#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L32_003BE960 (src/levels/32_vidcomic_4/L32_003BE960.c) */
/* The PAL code carried from func_L32_003BE098 binds the unsuffixed 1DF200, 1DF268
 * and 1DF280 names 0x40 bytes higher on this disc. */
/* localdecomp:start func_L32_003BCCF8 */
#include "vu0.h"
extern s32 moby_state_entered(void *);
extern void func_0039FB08(s32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void particle_emitter_update(void *, void *);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern f32 func_0037E250(f32, f32);
extern void func_003BF6A8(void *, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_003894A0(s32, s32, f32);
extern void particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_00389380(f32, f32);
extern s32 func_00388398(void *);
extern void func_003BD360(void *);
extern u8 sound_slots_base_us[];
extern u8 D_L32_001E2590_003BCCF8[] __attribute__((section(".sdata")));
extern u8 D_L32_001D66B0_003BCCF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L32_001DF1F4, 4");
extern f32 flame_jet_fire_rate_us;
__asm__(".extern D_L32_001DF1F8, 4");
extern f32 flame_jet_damage_us;
__asm__(".extern D_L32_001DF200_003BCCF8, 4");
extern f32 D_L32_001DF200_003BCCF8;
__asm__(".extern D_L32_001DF204, 4");
extern f32 flame_jet_column_half_width_us;
__asm__(".extern D_L32_001DF208, 4");
extern s32 flame_jet_burn_frames_us;
__asm__(".extern D_L32_001DF20C, 4");
extern s32 flame_jet_damage_frames_us;
__asm__(".extern D_L32_001DF214_003BCCF8, 4");
extern s32 D_L32_001DF214_003BCCF8;
__asm__(".extern D_L32_001DF220_003BCCF8, 4");
extern f32 D_L32_001DF220_003BCCF8;
__asm__(".extern D_L32_001DF224_003BCCF8, 4");
extern f32 D_L32_001DF224_003BCCF8;
__asm__(".extern D_L32_001DF254, 4");
extern s32 flame_jet_fire_alpha_us;
__asm__(".extern D_L32_001DF258, 4");
extern s32 flame_jet_fire_color_a_us;
__asm__(".extern D_L32_001DF25C, 4");
extern s32 flame_jet_fire_color_b_us;
__asm__(".extern D_L32_001DF260, 4");
extern f32 flame_jet_fire_gravity_us;
__asm__(".extern D_L32_001DF264, 4");
extern s32 flame_jet_fire_life_max_us;
__asm__(".extern D_L32_001DF268_003BCCF8, 4");
extern s32 D_L32_001DF268_003BCCF8;
__asm__(".extern D_L32_001DF26C, 4");
extern f32 flame_jet_fire_jitter_us;
__asm__(".extern D_L32_001DF270, 4");
extern f32 flame_jet_fire_size_max_us;
__asm__(".extern D_L32_001DF274, 4");
extern f32 flame_jet_fire_size_min_us;
__asm__(".extern D_L32_001DF278, 4");
extern f32 flame_jet_fire_end_size_scale_us;
__asm__(".extern D_L32_001DF27C, 4");
extern f32 flame_jet_fire_speed_x_max_us;
__asm__(".extern D_L32_001DF280_003BCCF8, 4");
extern f32 D_L32_001DF280_003BCCF8;
__asm__(".extern D_L32_001DF284, 4");
extern f32 flame_jet_fire_speed_z_max_us;
__asm__(".extern D_L32_001DF288, 4");
extern f32 flame_jet_fire_speed_z_min_us;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BE960;
typedef struct { u8 pad[0x14]; s32 flags; u8 pad2[0x18]; } FlameJetDamage;
typedef struct {
    f32 f00;
    s32 f04;
    s32 f08;
    f32 f0C;
    f32 f10;
    u8 pad14[0x28];
    s32 f3C;
} FlameJetBurnVars;

void flame_jet_burn_us(u8 *o) {
    FlameJetBurnVars *v = *(FlameJetBurnVars **)(o + 0x68);
    f32 scale;
    f32 h;
    s32 i;
    V4_003BE960 p;
    V4_003BE960 q;
    FlameJetDamage s;

    if (moby_state_entered(o) != 0) {
        v->f04 = flame_jet_burn_frames_us;
        if (v->f3C != -1) {
            u8 *t = sound_slots_base_us + v->f3C * 0x80;
            if (*(u8 **)(t + 0xDC) == o && t[0xD0] != 0) {
                func_0039FB08(v->f3C);
            }
        }
        v->f3C = -1;
        class_sound_play(0xC, 0, (s32)o, 0x19D1);
    }
    if (v->f04 >= flame_jet_burn_frames_us - D_L32_001DF214_003BCCF8) {
        particle_emitter_update(D_L32_001E2590_003BCCF8, o);
    }
    if (flame_jet_burn_frames_us - D_L32_001DF214_003BCCF8 < v->f04) {
        scale = cycle_phase_curve(1, 0, 4, (f32)(v->f04 - flame_jet_burn_frames_us + D_L32_001DF214_003BCCF8),
                                  (f32)(D_L32_001DF214_003BCCF8 + 1), 1.0f);
    } else {
        scale = 1.0f;
    }
    h = D_L32_001DF200_003BCCF8 * scale;
    if (flame_jet_burn_frames_us - flame_jet_damage_frames_us < v->f04) {
        for (i = 0; i < 3; i++) {
            p = *(V4_003BE960 *)(o + 0x10);
            p.x += flame_jet_column_half_width_us * (f32)(i - 1);
            q = p;
            q.z += h;
            damage_record_init(&s, o, D_L32_001D66B0_003BCCF8, 1, 0, flame_jet_damage_us);
            s.flags |= 0x30000;
            func_003CE740(&p, &q, 1, o, &s);
        }
    }
    v->f00 += flame_jet_fire_rate_us;
    while (v->f00 > 1.0f) {
        f32 z;
        f32 w;
        f32 r;
        s32 n1, n2, c;

        v->f00 -= 1.0f;
        p = *(V4_003BE960 *)(o + 0x10);
        z = func_0037E250(0.0f, h);
        p.z += z;
        if (h - flame_jet_column_half_width_us < z && flame_jet_column_half_width_us < z) {
            f32 d = z - h + flame_jet_column_half_width_us;
            w = flame_jet_column_half_width_us * flame_jet_column_half_width_us;
            w -= d * d;
            w = sqrt_asm(w);
            p.x += func_0037E250(-w, w);
        } else {
            p.x += func_0037E250(-flame_jet_column_half_width_us, flame_jet_column_half_width_us);
        }
        func_003BF6A8(&p, flame_jet_fire_jitter_us);
        q.x = func_0037E250(D_L32_001DF280_003BCCF8, flame_jet_fire_speed_x_max_us);
        q.y = func_0037E250(0.0f, 0.0166666675f);
        q.z = func_0037E250(flame_jet_fire_speed_z_min_us, flame_jet_fire_speed_z_max_us);
        n2 = func_0037E208(0, 2) - 1;
        n1 = func_0037E208(D_L32_001DF268_003BCCF8, flame_jet_fire_life_max_us);
        c = func_003894A0(flame_jet_fire_color_a_us, flame_jet_fire_color_b_us, func_0037E250(0.0f, 1.0f));
        r = func_0037E250(flame_jet_fire_size_min_us, flame_jet_fire_size_max_us);
        particle_spawn_flame(&p, &q, n1, c, n2, flame_jet_fire_alpha_us, 0, 0, r, flame_jet_fire_end_size_scale_us * r, flame_jet_fire_gravity_us);
    }
    v->f0C = func_00389380(v->f0C, D_L32_001DF220_003BCCF8);
    v->f10 = func_00389380(v->f10, D_L32_001DF224_003BCCF8);
    if (func_00388398(&v->f04) != 0) {
        func_003BD360(o);
    }
}
/* localdecomp:end func_L32_003BCCF8 */
