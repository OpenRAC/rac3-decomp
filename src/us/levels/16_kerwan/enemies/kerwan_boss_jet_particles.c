#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L16_003CA820 */

extern s32 kerwan_boss_jet_particle_count_us; __asm__(".extern D_L16_001DE9B4, 4");
extern f32 kerwan_boss_jet_spawn_radius_us; __asm__(".extern D_L16_001DE9B8, 4");
extern f32 kerwan_boss_jet_spread_us; __asm__(".extern D_L16_001DE9BC, 4");
extern f32 kerwan_boss_jet_min_speed_us; __asm__(".extern D_L16_001DE9C0, 4");
extern f32 kerwan_boss_jet_max_speed_us; __asm__(".extern D_L16_001DE9C4, 4");
extern f32 kerwan_boss_jet_end_speed_scale_us; __asm__(".extern D_L16_001DE9C8, 4");
extern f32 kerwan_boss_jet_start_size_us; __asm__(".extern D_L16_001DE9CC, 4");
extern f32 kerwan_boss_jet_end_size_us; __asm__(".extern D_L16_001DE9D0, 4");
extern f32 kerwan_boss_jet_size_jitter_us; __asm__(".extern D_L16_001DE9D4, 4");
extern s32 kerwan_boss_jet_start_color_a_us; __asm__(".extern D_L16_001DE9D8, 4");
extern s32 kerwan_boss_jet_start_color_b_us; __asm__(".extern D_L16_001DE9DC, 4");
extern s32 kerwan_boss_jet_end_color_us; __asm__(".extern D_L16_001DE9E0, 4");
extern s32 kerwan_boss_jet_frames_min_us[3] __attribute__((section(".sdata"))); __asm__(".extern D_L16_001DE9E8, 4");
extern s32 kerwan_boss_jet_frames_max_us[3] __attribute__((section(".sdata"))); __asm__(".extern D_L16_001DE9F8, 4");
extern s32 kerwan_boss_jet_texture_us; __asm__(".extern D_L16_001DEA04, 4");
extern s32 kerwan_boss_jet_blend_chance_us; __asm__(".extern D_L16_001DEA08, 4");
extern s32 kerwan_boss_dust_max_count_us; __asm__(".extern D_L16_001DEA0C, 4");
extern f32 kerwan_boss_dust_max_height_us; __asm__(".extern D_L16_001DEA10, 4");
extern f32 kerwan_boss_dust_far_speed_us; __asm__(".extern D_L16_001DEA14, 4");
extern f32 kerwan_boss_dust_near_speed_us; __asm__(".extern D_L16_001DEA18, 4");
extern f32 kerwan_boss_dust_end_speed_scale_us; __asm__(".extern D_L16_001DEA1C, 4");
extern f32 kerwan_boss_dust_rise_per_frame_us; __asm__(".extern D_L16_001DEA20, 4");
extern f32 kerwan_boss_dust_start_size_us; __asm__(".extern D_L16_001DEA24, 4");
extern f32 kerwan_boss_dust_end_size_us; __asm__(".extern D_L16_001DEA28, 4");
extern f32 kerwan_boss_dust_size_jitter_us; __asm__(".extern D_L16_001DEA2C, 4");
extern s32 kerwan_boss_dust_start_color_us; __asm__(".extern D_L16_001DEA30, 4");
extern s32 kerwan_boss_dust_end_color_us; __asm__(".extern D_L16_001DEA34, 4");
extern s32 kerwan_boss_dust_frames_min_us[3] __attribute__((section(".sdata"))); __asm__(".extern D_L16_001DEA38, 4");
extern s32 kerwan_boss_dust_frames_max_us[3] __attribute__((section(".sdata"))); __asm__(".extern D_L16_001DEA48, 4");
extern s32 kerwan_boss_dust_texture_us; __asm__(".extern D_L16_001DEA54, 4");

extern void moby_point_position_us(void *, s32, void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 rand_below_us(s32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_00444F38_003CA820(s32, s32, f32);
extern f32 lerp_us(f32, f32, f32);

/* from an angle and a radius: the point on the circle round the origin, z cleared */
static __inline__ void polar_003CC1A8(vu0_v4 *v, f32 ang, f32 r) {
    v->x = fast_cos_us(ang) * r;
    v->y = fast_sin_us(ang) * r;
    v->z = 0.0f;
}

/* While the boss hovers (movement mode 2), emits jet particles from two of its joints and, scaled
   by how close each joint is to the ground, a ring of dust on the ground below. */
void kerwan_boss_jet_particles_us(struct Moby *m) {
    struct KerwanBossVars *s = m->pvar;
    vu0_v4 pos;
    vu0_v4 top;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    s32 i, j, n, k;
    vu0_v4 *pp;
    f32 f;

    if (s->unk_1BC != 2)
        return;
    for (i = 0; i < 2; i++) {
        moby_point_position_us(m, i, &pos);
        top = pos;
        pp = &pos;
        top.z = raycast_down_height_us(pp, 0, 0, 0.5f);
        for (j = 0; j < kerwan_boss_jet_particle_count_us; j++) {
            s32 k1, k2, k3, col, fl;
            f32 ang, r;

            k1 = rand_int_us(kerwan_boss_jet_frames_min_us[0], kerwan_boss_jet_frames_max_us[0]);
            k2 = rand_int_us(kerwan_boss_jet_frames_min_us[1], kerwan_boss_jet_frames_max_us[1]);
            k3 = rand_int_us(kerwan_boss_jet_frames_min_us[2], kerwan_boss_jet_frames_max_us[2]);
            ang = rand_angle_us();
            r = rand_range_us(0.0f, kerwan_boss_jet_spawn_radius_us);
            polar_003CC1A8(&a, ang, r);
            vec_add_ba(&a, &a, &pos);
            ang = rand_angle_us();
            r = rand_range_us(0.0f, kerwan_boss_jet_spread_us);
            polar_003CC1A8(&b, ang, r);
            b.z = -rand_range_us(kerwan_boss_jet_min_speed_us, kerwan_boss_jet_max_speed_us);
            b.w = kerwan_boss_jet_start_size_us + rand_range_us(0.0f, kerwan_boss_jet_size_jitter_us);
            vec_add_ab(&b, &b, &s->drift);
            vec_scale_us(&c, &b, kerwan_boss_jet_end_speed_scale_us);
            c.w = kerwan_boss_jet_end_size_us + rand_range_us(0.0f, kerwan_boss_jet_size_jitter_us);
            vec_add_ab(&c, &c, &s->drift);
            col = colour_lerp_us(kerwan_boss_jet_start_color_a_us, kerwan_boss_jet_start_color_b_us, rand_range_us(0.0f, 1.0f));
            if (rand_below_us(kerwan_boss_jet_blend_chance_us))
                fl = kerwan_boss_jet_texture_us;
            else
                fl = kerwan_boss_jet_texture_us | 0x10000;
            particle_spawn_three_phase_us(&a, &b, &c, col, kerwan_boss_jet_end_color_us, k1, k2, k3, fl);
        }
        f = 1.0f - fabs_asm(pos.z - top.z) / kerwan_boss_dust_max_height_us;
        n = func_L01_00444F38_003CA820(0, kerwan_boss_dust_max_count_us, f);
        for (k = 0; k < n; k++) {
            s32 k1, k2, k3;
            f32 ang, r;

            k1 = rand_int_us(kerwan_boss_dust_frames_min_us[0], kerwan_boss_dust_frames_max_us[0]);
            k2 = (s32)(rand_range_us((f32)kerwan_boss_dust_frames_min_us[1], (f32)kerwan_boss_dust_frames_max_us[1]) * f) + 1;
            k3 = rand_int_us(kerwan_boss_dust_frames_min_us[2], kerwan_boss_dust_frames_max_us[2]);
            a = top;
            ang = rand_angle_us();
            r = lerp_us(kerwan_boss_dust_far_speed_us, kerwan_boss_dust_near_speed_us, f + rand_range_us(-0.1f, 0.1f));
            polar_003CC1A8(&b, ang, r);
            b.w = lerp_us(0.0f, kerwan_boss_dust_start_size_us, f) + rand_range_us(0.0f, kerwan_boss_dust_size_jitter_us);
            vec_add_ba(&b, &b, &s->drift);
            vec_scale_us(&c, &b, kerwan_boss_dust_end_speed_scale_us);
            c.z += kerwan_boss_dust_rise_per_frame_us * (f32)(k1 + k2 + k3);
            c.w = lerp_us(0.0f, kerwan_boss_dust_end_size_us, f) + rand_range_us(0.0f, kerwan_boss_dust_size_jitter_us);
            vec_add_ba(&c, &c, &s->drift);
            particle_spawn_three_phase_us(&a, &b, &c, kerwan_boss_dust_start_color_us, kerwan_boss_dust_end_color_us, k1, k2, k3, kerwan_boss_dust_texture_us);
        }
    }
}
/* localdecomp:end func_L16_003CA820 */
