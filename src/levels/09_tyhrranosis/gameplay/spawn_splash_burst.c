#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int s128_0043A1F8 __attribute__((mode(TI)));

/* localdecomp:start func_L09_0043D158 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_0043A1F8.c */
#include "vu0.h"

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
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void func_L01_004739D8(void *, void *, s32, s32, s32, s32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Burst effect at a point: a set of cold splash particles, then groups of three-phase particles
   thrown out in random directions that fall under gravity. Counts, speeds, colors and lifetimes
   come from tuning globals. */
void spawn_splash_burst(s128_0043A1F8 *position) {
    vu0_v4 origin;
    vu0_v4 up;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 *pv;
    s32 i;
    s32 j;
    s32 k;
    s32 c1;
    s32 c2;
    f32 angle;
    f32 f19;
    f32 f20;
    f32 f21;

    pv = &origin;
    *(s128_0043A1F8 *)pv = *position;
    *(s128_0043A1F8 *)&up = 0;
    up.z = 1.0f;
    for (i = 0; i < D_001D6BFC_sda; i++) {
        vec_set_length(&v30, &up, rand_range(D_001D6C0C_sda, D_001D6C10_sda) * 0.020000001f);
        vec_jitter(&v30, D_001D6C20_sda * 0.020000001f);
        vec_set_length(&v40, &up, D_001D6C00_sda);
        vec_add_ab(&v40, &v40, pv);
        vec_jitter(&v40, D_001D6C1C_sda);
        f19 = rand_range(D_001D6C14_sda, D_001D6C18_sda) * 210000.0f;
        func_L01_004739D8(&v40, &v30, D_001D6C04_sda, D_001D6C08_sda, (s16)((rand_int(0x78, 0xF0) * 5 + 2) / 6), 0, f19);
    }
    for (j = 0; j < D_001D6BB0_sda; j++) {
        *(s128_0043A1F8 *)&v30 = *(s128_0043A1F8 *)pv;
        vec_jitter(&v30, D_001D6BCC_sda);
        v30.z += 0.5f;
        angle = rand_angle();
        f20 = rand_range(D_001D6BDC_sda, D_001D6BC0_sda);
        f21 = rand_range(D_001D6BC4_sda, D_001D6BC8_sda);
        f20 = f20 * 0.020000001f;
        qzero(&v40);
        v40.x += fast_cos(angle) * f20;
        v40.y += fast_sin(angle) * f20;
        v40.z += f21 * 0.020000001f;
        *(s128_0043A1F8 *)&v50 = *(s128_0043A1F8 *)&v40;
        v50.z -= rand_range(D_001D6BBC_sda * 0.7f, D_001D6BBC_sda * 1.3f) * 0.00040000002f * (f32)((D_001D6BB4_sda * 5 + 2) / 6);
        for (k = 0; k < D_001D6BD0_sda; k++) {
            f32 r = rand_range(0.5f, 1.5f);
            v40.w = r * D_001D6BE0_sda;
            v50.w = r * D_001D6BE4_sda;
            vec_jitter(&v30, D_001D6BD4_sda);
            vec_jitter(&v50, D_001D6BD8_sda * 0.020000001f);
            c1 = colour_lerp(D_001D6BE8_sda, D_001D6BF0_sda, rand_range(0.0f, 1.0f));
            c2 = colour_lerp(D_001D6BEC_sda, D_001D6BF4_sda, rand_range(0.0f, 1.0f));
            particle_spawn_three_phase(&v30, &v40, &v50, c1, c2, (D_001D6BF8_sda * 5 + 2) / 6, (D_001D6BB4_sda * 5 + 2) / 6,
                              (s32)((rand_range((f32)D_001D6BB8_sda * 0.5f, (f32)D_001D6BB8_sda * 2.5f) * 5.0f + 2.0f) / 6.0f), -1);
        }
    }
}
/* localdecomp:end func_L09_0043D158 */

/* localdecomp:start func_L09_0043D590 */
extern f32 gas_cloud_spawn_radius_tyhrranosis;
extern f32 gas_cloud_size_split_tyhrranosis;
extern f32 gas_cloud_end_size_max_tyhrranosis;
extern s32 flicker_quad_scroll_offset_near;
extern s32 flicker_quad_scroll_offset_far;
extern s32 gas_cloud_life_min_tyhrranosis;
extern s32 gas_cloud_life_max_tyhrranosis;
__asm__(".extern D_L09_001D6C3C, 4");
__asm__(".extern D_L09_001D6C2C, 4");
__asm__(".extern D_L09_001D6C30, 4");
__asm__(".extern D_001D6C24, 4");
__asm__(".extern D_001D6C28, 4");
__asm__(".extern D_L09_001D6C34, 4");
__asm__(".extern D_L09_001D6C38, 4");
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_gas_cloud(f32, f32, void *, s32, s32, s32);

/* Spawns one gas cloud at a random point within a tuned radius of the given point, slightly
   raised. */
void spawn_random_gas_cloud(u8 *centre) {
    f32 position[4];
    f32 angle;
    f32 radius;
    f32 c;
    f32 d;
    s32 n;
    angle = rand_angle();
    radius = rand_range(0.0f, gas_cloud_spawn_radius_tyhrranosis);
    c = rand_range(0.0f, gas_cloud_size_split_tyhrranosis);
    d = rand_range(gas_cloud_size_split_tyhrranosis, gas_cloud_end_size_max_tyhrranosis);
    n = rand_int(gas_cloud_life_min_tyhrranosis, gas_cloud_life_max_tyhrranosis);
    position[0] = fast_cos(angle) * radius;
    position[1] = fast_sin(angle) * radius;
    position[2] = 0.0f;
    vec_add_ab(position, position, centre);
    position[2] = position[2] + 0.025f;
    particle_spawn_gas_cloud(c, d, position, flicker_quad_scroll_offset_near, flicker_quad_scroll_offset_far, n);
}
/* localdecomp:end func_L09_0043D590 */
