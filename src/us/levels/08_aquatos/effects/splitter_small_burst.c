#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L08_0039F590 */
#include "vu0.h"


extern s32 D_L08_001DE1B0_0039F590;
__asm__(".extern D_L08_001DE1B0_0039F590, 4");
extern s32 D_L08_001DE1B4_0039F590;
__asm__(".extern D_L08_001DE1B4_0039F590, 4");
extern s32 D_L08_001DE1B8_0039F590;
__asm__(".extern D_L08_001DE1B8_0039F590, 4");
extern f32 D_L08_001DE1BC_0039F590;
__asm__(".extern D_L08_001DE1BC_0039F590, 4");
extern f32 D_L08_001DE1C0_0039F590;
__asm__(".extern D_L08_001DE1C0_0039F590, 4");
extern f32 D_L08_001DE1C4_0039F590;
__asm__(".extern D_L08_001DE1C4_0039F590, 4");
extern f32 D_L08_001DE1C8_0039F590;
__asm__(".extern D_L08_001DE1C8_0039F590, 4");
extern f32 D_L08_001DE1CC_0039F590;
__asm__(".extern D_L08_001DE1CC_0039F590, 4");
extern s32 D_L08_001DE1D0_0039F590;
__asm__(".extern D_L08_001DE1D0_0039F590, 4");
extern f32 D_L08_001DE1D4_0039F590;
__asm__(".extern D_L08_001DE1D4_0039F590, 4");
extern f32 D_L08_001DE1D8_0039F590;
__asm__(".extern D_L08_001DE1D8_0039F590, 4");
extern f32 D_L08_001DE1DC_0039F590;
__asm__(".extern D_L08_001DE1DC_0039F590, 4");
extern f32 D_L08_001DE1E0_0039F590;
__asm__(".extern D_L08_001DE1E0_0039F590, 4");
extern f32 splitter_small_burst_end_size_us;
__asm__(".extern D_L08_001DE1E4, 4");
extern s32 D_L08_001DE1E8_0039F590;
__asm__(".extern D_L08_001DE1E8_0039F590, 4");
extern s32 splitter_small_burst_end_colour_a_us;
__asm__(".extern D_L08_001DE1EC, 4");
extern s32 D_L08_001DE1F0_0039F590;
__asm__(".extern D_L08_001DE1F0_0039F590, 4");
extern s32 splitter_small_burst_end_colour_b_us;
__asm__(".extern D_L08_001DE1F4, 4");
extern s32 splitter_small_burst_fade_in_frames_us;
__asm__(".extern D_L08_001DE1F8, 4");
extern s32 splitter_small_burst_splash_count_us;
__asm__(".extern D_L08_001DE1FC, 4");
extern f32 D_L08_001DE200_0039F590;
__asm__(".extern D_L08_001DE200_0039F590, 4");
extern s32 splitter_small_burst_splash_start_colour_us;
__asm__(".extern D_L08_001DE204, 4");
extern s32 splitter_small_burst_splash_end_colour_us;
__asm__(".extern D_L08_001DE208, 4");
extern f32 splitter_small_burst_splash_speed_min_us;
__asm__(".extern D_L08_001DE20C, 4");
extern f32 splitter_small_burst_splash_speed_max_us;
__asm__(".extern D_L08_001DE210, 4");
extern f32 splitter_small_burst_splash_size_min_us;
__asm__(".extern D_L08_001DE214, 4");
extern f32 splitter_small_burst_splash_size_max_us;
__asm__(".extern D_L08_001DE218, 4");
extern f32 splitter_small_burst_splash_origin_jitter_us;
__asm__(".extern D_L08_001DE21C, 4");
extern f32 D_L08_001DE220_0039F590;
__asm__(".extern D_L08_001DE220_0039F590, 4");

extern s32 rand_int_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void particle_spawn_cold_splash(void *, void *, s32, s32, s16, u8, f32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Death burst of the small splitting enemy: splash particles sent along its up axis, then sprays
   of three-phase particles that fall. */
void splitter_small_burst_us(struct Moby *m) {
    vu0_v4 rot;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    s32 i, j, k;
    f32 f, ang, r, z, t, g, s;
    s32 c1, c2;

    rot = m->matrix[2];
    for (i = 0; i < splitter_small_burst_splash_count_us; i++) {
        vec_set_length_us(&a, &rot, rand_range_us(splitter_small_burst_splash_speed_min_us, splitter_small_burst_splash_speed_max_us) * 0.0166666675f);
        vec_jitter_us(&a, D_L08_001DE220_0039F590 * 0.0166666675f);
        vec_set_length_us(&b, &rot, D_L08_001DE200_0039F590);
        vec_add_ab(&b, &b, &m->position);
        vec_jitter_us(&b, splitter_small_burst_splash_origin_jitter_us);
        f = rand_range_us(splitter_small_burst_splash_size_min_us, splitter_small_burst_splash_size_max_us) * 210000.0f;
        particle_spawn_cold_splash(&b, &a, splitter_small_burst_splash_start_colour_us, splitter_small_burst_splash_end_colour_us, rand_int_us(0x78, 0xF0), 0, f);
    }
    for (j = 0; j < D_L08_001DE1B0_0039F590; j++) {
        a = m->position;
        vec_jitter_us(&a, D_L08_001DE1CC_0039F590);
        a.z += 0.5f;
        ang = rand_angle_us();
        r = rand_range_us(D_L08_001DE1DC_0039F590, D_L08_001DE1C0_0039F590);
        z = rand_range_us(D_L08_001DE1C4_0039F590, D_L08_001DE1C8_0039F590);
        qzero(&b);
        b.x += fast_cos_us(ang) * (r * 0.0166666675f);
        b.y += fast_sin_us(ang) * (r * 0.0166666675f);
        b.z += z * 0.0166666675f;
        c = b;
        t = rand_range_us(D_L08_001DE1BC_0039F590 * 0.7f, D_L08_001DE1BC_0039F590 * 1.3f);
        c.z -= t * 0.000277777785f * (f32)(D_L08_001DE1B4_0039F590);
        for (k = 0; k < D_L08_001DE1D0_0039F590; k++) {
            s = rand_range_us(0.5f, 1.5f);
            b.w = s * D_L08_001DE1E0_0039F590;
            c.w = s * splitter_small_burst_end_size_us;
            vec_jitter_us(&a, D_L08_001DE1D4_0039F590);
            vec_jitter_us(&c, D_L08_001DE1D8_0039F590 * 0.0166666675f);
            c1 = colour_lerp_us(D_L08_001DE1E8_0039F590, D_L08_001DE1F0_0039F590, rand_range_us(0.0f, 1.0f));
            c2 = colour_lerp_us(splitter_small_burst_end_colour_a_us, splitter_small_burst_end_colour_b_us, rand_range_us(0.0f, 1.0f));
            g = (f32)D_L08_001DE1B8_0039F590;
            g = rand_range_us(g * 0.5f, g * 2.5f);
            particle_spawn_three_phase_us(&a, &b, &c, c1, c2, splitter_small_burst_fade_in_frames_us, D_L08_001DE1B4_0039F590,
                (s32)g, -1);
        }
    }
}
/* localdecomp:end func_L08_0039F590 */
