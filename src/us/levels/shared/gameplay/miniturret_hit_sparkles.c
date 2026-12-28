#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "vu0.h"
extern u8 item_weapon_rows_us[];
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
#include "vu0.h"

/* localdecomp:start func_L01_0032DA38 */
extern vu0_v4 D_L01_001E2A40_0032DA38;
extern f32 miniturret_sparkle_speed_min_us;
__asm__(".extern D_L01_001DCED0, 4");
extern f32 miniturret_sparkle_speed_max_us;
__asm__(".extern D_L01_001DCED4, 4");
extern f32 miniturret_sparkle_rise_min_us;
__asm__(".extern D_L01_001DCED8, 4");
extern f32 miniturret_sparkle_rise_max_us;
__asm__(".extern D_L01_001DCEDC, 4");
extern f32 D_L01_001DCEE0;
__asm__(".extern D_L01_001DCEE0, 4");
extern f32 miniturret_sparkle_size_min_us;
__asm__(".extern D_L01_001DCEE4, 4");
extern f32 miniturret_sparkle_size_max_us;
__asm__(".extern D_L01_001DCEE8, 4");
extern u8 weapon_table_l01_us[];
extern void gravity_up(void *, void *);
extern s32 rand_below_us(s32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 random_next_us(void);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);

/* Spawns the given number of pairs of sparkle particles at a shot's impact point, thrown out
   around the surface's up direction. */
void miniturret_hit_sparkles_us(u8 *pos, s32 count) {
    vu0_v4 velocity, at, delta, axis, base, t50;
    f32 size, speed;
    s32 spin, i;
    u32 colour;
    struct Particle *p;
    u8 *r;

    vec_sub_ab(&delta, &D_L01_001E2A40_0032DA38, pos);
    gravity_up(pos, &axis);
    speed = vec3_dot_us(&axis, &delta);
    vec_scale_us(&base, &axis, speed);
    vec_sub_ab(&delta, &delta, &base);
    for (i = 0; i < count; i++) {
            colour = 0x7F000080;
            size = rand_range_us(miniturret_sparkle_size_min_us, miniturret_sparkle_size_max_us);
            spin = rand_below_us(2);
            if (spin == 0) spin--;
            vec_rotate_axis_us(&velocity, &delta, &axis, rand_range_us(-DEG_TO_RAD(60.0f), DEG_TO_RAD(60.0f)));
            speed = rand_range_us(miniturret_sparkle_speed_min_us, miniturret_sparkle_speed_max_us) * NTSC_FRAME_TIME;
            vec_set_length_us(&velocity, &velocity, speed);
            velocity.z = rand_range_us(miniturret_sparkle_rise_min_us, miniturret_sparkle_rise_max_us) * NTSC_FRAME_TIME;
            *(vu0_q *)&at = *(vu0_q *)pos;
            at.x += rand_range_signed_us(0.0f, 0.15f);
            at.y += rand_range_signed_us(0.0f, 0.15f);
            at.z += rand_range_signed_us(0.0f, 0.15f);
            r = weapon_table_l01_us + item_weapon_rows_us[0x15] * 0xF0;
            if (r[1] >= 2) colour = 0x7F806060;
            if ((random_next_us() & 1) == 0) {
                vec_scale_us(&velocity, &velocity, 1.5f);
                p = particle_spawn_sparkle(&at, 0x3c, size * 0.1f * 3.5f, size, colour, 0, spin, &velocity, D_L01_001DCEE0, 1);
                if (p) p->draw_range = 0x74;
                p = particle_spawn_sparkle(&at, 0x3c, size * 0.07f * 3.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DCEE0, 1);
                if (p) p->draw_range = 0x74;
            } else {
                vec_sub_ba(&t50, &D_L01_001E2A40_0032DA38, &at);
                vec_set_length_us(&t50, &t50, speed);
                vec_add_ab(&velocity, &velocity, &t50);
                p = particle_spawn_sparkle(&at, 0x28, size * 0.1f * 20.5f, size, colour, 0, spin, &velocity, D_L01_001DCEE0, 1);
                if (p) p->draw_range = 0x74;
                p = particle_spawn_sparkle(&at, 0x28, size * 0.07f * 20.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DCEE0, 1);
                if (p) p->draw_range = 0x74;
            }
        }
}
/* localdecomp:end func_L01_0032DA38 */
