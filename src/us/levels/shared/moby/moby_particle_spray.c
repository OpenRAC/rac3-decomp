#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L02_003E0520 */
#include "vu0.h"



extern s32 D_L02_001D673C_003E0520;
extern void vec_random_direction_length(void *, f32, f32);
extern void moby_scaled_point_world(void *, void *, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 rand_range_us(f32, f32);
extern s32 colour_lerp_us(f32, s32, s32);
extern void particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern u8 *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Sprays count particles from a point on the moby (or a world point), scattered by spread, with
   the moby's frame applied to the velocity and a downward pull; color_set picks the color range.
   */
void moby_particle_spray_us(u8 *self, u8 *pos, f32 a, u8 *vel, s32 count, u8 mode, s32 flag, f32 b, f32 c, f32 d, f32 e) {
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    f32 r;
    f32 r2;
    s32 n1;
    s32 n2;
    u32 c0;
    u32 c1;
    s32 i;
    f32 k = d * 0.00027777778f;
    s32 fl = 0x1003C;

    for (i = 0; i < count; i++) {
        if (flag == 0) {
            vec_random_direction_length(&v10, 0.0f, a);
            vec_add_ab(&v10, &v10, pos);
            moby_scaled_point_world(self, &v10, v10.x, v10.y, v10.z);
        } else {
            *(vu0_q *)&v10 = *(vu0_q *)pos;
        }
        vec_random_direction_length(&v20, 0.0f, b);
        vec_add_ab(&v20, &v20, vel);
        vec_rotate_by_matrix_us(&v20, &v20, self + 0xC0);
        r = e * rand_range_us(0.5f, 1.5f);
        n2 = (s32)(r * 10.0f);
        n1 = (s32)(r * 40.0f);
        r2 = rand_range_us(0.1f, 0.4f);
        qzero(&v30);
        v20.w = c * r2;
        v30.z = -k * (f32)(n2 + n1 + n2);
        vec_add_ab(&v30, &v30, &v20);
        switch (mode) {
        case 1:
            c0 = colour_lerp_us(rand_range_us(0.0f, 1.0f), 0x80102040, 0x801010A0);
            c1 = colour_lerp_us(rand_range_us(0.0f, 1.0f), 0x00102040, 0x001010A0);
            break;
        case 3:
            c0 = colour_lerp_us(rand_range_us(0.0f, 1.0f), 0x80201608, 0x80402510);
            c1 = colour_lerp_us(rand_range_us(0.0f, 1.0f), 0x00201608, 0x00402510);
            break;
        case 2:
            c0 = colour_lerp_us(rand_range_us(0.0f, 1.0f), 0x80104010, 0x8020A020);
            c1 = colour_lerp_us(rand_range_us(0.0f, 1.0f), 0x00104010, 0x0020A020);
            break;
        case 0:
        default:
            c0 = colour_lerp_us(rand_range_us(0.0f, 1.0f), 0x80004080, 0x80408080);
            c1 = colour_lerp_us(rand_range_us(0.0f, 1.0f), 0x00004080, 0x00408080);
            break;
        }
        if (D_L02_001D673C_003E0520 == 0) {
            particle_spawn_three_phase_us(&v10, &v20, &v30, c0, c1, n2, n1, n2, fl);
        } else {
            u32 a0 = c0 >> 24;
            u32 a1 = c1 >> 24;
            c0 &= 0xFFFFFF;
            particle_spawn_sprite_us(&v10, &v20, n2, c0, 0, a0, a1, 210000.0f, 0.0f, 0.0013888889f, 0x1003C);
        }
    }
}
/* localdecomp:end func_L02_003E0520 */
