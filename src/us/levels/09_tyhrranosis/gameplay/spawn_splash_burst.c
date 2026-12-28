#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

#include "vu0.h"

/* localdecomp:start func_L09_0043A1F8 */
extern s32 D_001D6BFC_sda;
__asm__(".extern D_001D6BFC_sda, 4");
extern f32 D_001D6C0C_sda;
__asm__(".extern D_001D6C0C_sda, 4");
extern f32 D_001D6C10_sda;
__asm__(".extern D_001D6C10_sda, 4");
extern f32 D_001D6C20_sda;
__asm__(".extern D_001D6C20_sda, 4");
extern f32 D_001D6C00_sda;
__asm__(".extern D_001D6C00_sda, 4");
extern f32 D_001D6C1C_sda;
__asm__(".extern D_001D6C1C_sda, 4");
extern f32 D_001D6C14_sda;
__asm__(".extern D_001D6C14_sda, 4");
extern f32 D_001D6C18_sda;
__asm__(".extern D_001D6C18_sda, 4");
extern s32 D_001D6C04_sda;
__asm__(".extern D_001D6C04_sda, 4");
extern s32 D_001D6C08_sda;
__asm__(".extern D_001D6C08_sda, 4");
extern s32 D_001D6BB0_sda;
__asm__(".extern D_001D6BB0_sda, 4");
extern f32 D_001D6BCC_sda;
__asm__(".extern D_001D6BCC_sda, 4");
extern f32 D_001D6BDC_sda;
__asm__(".extern D_001D6BDC_sda, 4");
extern f32 D_001D6BC0_sda;
__asm__(".extern D_001D6BC0_sda, 4");
extern f32 D_001D6BC8_sda;
__asm__(".extern D_001D6BC8_sda, 4");
extern f32 D_001D6BC4_sda;
__asm__(".extern D_001D6BC4_sda, 4");
extern f32 D_001D6BBC_sda;
__asm__(".extern D_001D6BBC_sda, 4");
extern s32 D_001D6BB4_sda;
__asm__(".extern D_001D6BB4_sda, 4");
extern s32 D_001D6BD0_sda;
__asm__(".extern D_001D6BD0_sda, 4");
extern f32 D_001D6BE0_sda;
__asm__(".extern D_001D6BE0_sda, 4");
extern f32 D_001D6BE4_sda;
__asm__(".extern D_001D6BE4_sda, 4");
extern f32 D_001D6BD4_sda;
__asm__(".extern D_001D6BD4_sda, 4");
extern f32 D_001D6BD8_sda;
__asm__(".extern D_001D6BD8_sda, 4");
extern s32 D_001D6BE8_sda;
__asm__(".extern D_001D6BE8_sda, 4");
extern s32 D_001D6BF0_sda;
__asm__(".extern D_001D6BF0_sda, 4");
extern s32 D_001D6BEC_sda;
__asm__(".extern D_001D6BEC_sda, 4");
extern s32 D_001D6BF4_sda;
__asm__(".extern D_001D6BF4_sda, 4");
extern s32 D_001D6BB8_sda;
__asm__(".extern D_001D6BB8_sda, 4");
extern s32 D_001D6BF8_sda;
__asm__(".extern D_001D6BF8_sda, 4");
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_angle_us(void);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void particle_spawn_cold_splash(void *, void *, s32, s32, s32, s32, f32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Emits an effect burst at the vector a0: a first group of particles with random velocity and a
 * second group of coloured multi-particle sprays, with counts and ranges taken from global tuning
 * values. */
void spawn_splash_burst_us(vu0_q *a0) {
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 *pv;
    s32 i;
    s32 j;
    s32 k;
    s32 c1;
    s32 c2;
    f32 ang;
#ifdef VERSION_KR
    f32 way_x, way_y;
#endif
    f32 f19;
    f32 f20;
    f32 f21;

    pv = &v10;
    *(vu0_q *)pv = *a0;
    *(vu0_q *)&v20 = 0;
    v20.z = 1.0f;
    for (i = 0; i < D_001D6BFC_sda; i++) {
        vec_set_length_us(&v30, &v20, rand_range_us(D_001D6C0C_sda, D_001D6C10_sda) * NTSC_FRAME_TIME);
        vec_jitter_us(&v30, D_001D6C20_sda * NTSC_FRAME_TIME);
        vec_set_length_us(&v40, &v20, D_001D6C00_sda);
        vec_add_ab(&v40, &v40, pv);
        vec_jitter_us(&v40, D_001D6C1C_sda);
        f19 = rand_range_us(D_001D6C14_sda, D_001D6C18_sda) * 210000.0f;
        particle_spawn_cold_splash(&v40, &v30, D_001D6C04_sda, D_001D6C08_sda, (s16)rand_int_us(0x78, 0xF0), 0, f19);
    }
    for (j = 0; j < D_001D6BB0_sda; j++) {
        v30 = *pv;
        vec_jitter_us(&v30, D_001D6BCC_sda);
        v30.z += 0.5f;
        ang = rand_angle_us();
        f20 = rand_range_us(D_001D6BDC_sda, D_001D6BC0_sda);
        f21 = rand_range_us(D_001D6BC4_sda, D_001D6BC8_sda);
#ifdef VERSION_KR
        qzero(&v40);
        way_x = fast_cos_us(ang) * NTSC_FRAME_TIME;
        v40.x += way_x * f20;
        way_y = fast_sin_us(ang) * NTSC_FRAME_TIME;
        v40.y += way_y * f20;
#else
        f20 = f20 * NTSC_FRAME_TIME;
        qzero(&v40);
        v40.x += fast_cos_us(ang) * f20;
        v40.y += fast_sin_us(ang) * f20;
#endif
        v40.z += f21 * NTSC_FRAME_TIME;
        v50 = v40;
        v50.z -= rand_range_us(D_001D6BBC_sda * 0.7f, D_001D6BBC_sda * 1.3f) * 0.000277777778f * (f32)D_001D6BB4_sda;
        for (k = 0; k < D_001D6BD0_sda; k++) {
            f32 r = rand_range_us(0.5f, 1.5f);
            v40.w = r * D_001D6BE0_sda;
            v50.w = r * D_001D6BE4_sda;
            vec_jitter_us(&v30, D_001D6BD4_sda);
            vec_jitter_us(&v50, D_001D6BD8_sda * NTSC_FRAME_TIME);
            c1 = colour_lerp_us(D_001D6BE8_sda, D_001D6BF0_sda, rand_range_us(0.0f, 1.0f));
            c2 = colour_lerp_us(D_001D6BEC_sda, D_001D6BF4_sda, rand_range_us(0.0f, 1.0f));
            particle_spawn_three_phase_us(&v30, &v40, &v50, c1, c2, D_001D6BF8_sda, D_001D6BB4_sda,
                              (s32)rand_range_us((f32)D_001D6BB8_sda * 0.5f, (f32)D_001D6BB8_sda * 2.5f), -1);
        }
    }
}
/* localdecomp:end func_L09_0043A1F8 */
