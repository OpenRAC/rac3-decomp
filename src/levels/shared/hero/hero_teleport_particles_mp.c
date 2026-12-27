#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_teleport_particles_mp.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00647730 */
#include "vu0.h"
extern f32 D_001DA960_sda;
__asm__(".extern D_001DA960_sda, 4");
extern f32 D_001DA964_sda;
__asm__(".extern D_001DA964_sda, 4");
extern f32 D_001DA968_sda;
__asm__(".extern D_001DA968_sda, 4");
extern f32 D_001DA96C_sda;
__asm__(".extern D_001DA96C_sda, 4");
extern s32 hero_teleport_particle_count_mp;
__asm__(".extern D_001DA970_sda, 4");
extern f32 D_001DA974_sda;
__asm__(".extern D_001DA974_sda, 4");
extern f32 D_001DA978_sda;
__asm__(".extern D_001DA978_sda, 4");
extern u32 D_001DA958_sda;
__asm__(".extern D_001DA958_sda, 4");
extern s32 D_001DA95C_sda;
__asm__(".extern D_001DA95C_sda, 4");
extern s32 hero_camera_option_active_mp(void *);
extern void vec_scale(void *, void *, f32);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern f32 rand_angle_mp(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void *particle_spawn_drift_mp(vu0_v4 *pos, vu0_v4 *vel, u32 colour, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f);

/* Spawns the smoke-like particles of the hero's teleport at position, `hero_teleport_particle_count_mp` of them, half
   rising and half falling; for a local player in first person it also puts 50 in front of the
   camera. */
void hero_teleport_particles_mp(void *hero_data, void *position) {
    struct MpHero *ratchet = hero_data;
    f32 b0[4];
    f32 b1[4];
    f32 b2[4];
    f32 b3[4];
    s32 i;
    s32 j;
    s32 upward;
    f32 radius, angle;

    if (ratchet->is_local != 0) {
        if (hero_camera_option_active_mp(ratchet) == 2) {
            vec_scale(b3, (u8 *)ratchet->own_camera + 0x380, 1.5f);
            vec_add_ab(b1, b3, ratchet->own_camera);
            qzero(b2);
            for (j = 0; j < 50; j++) {
                rand_direction(b0, 0.0f, 0.75f);
                vec_add_ab(b0, b1, b0);
                b0[2] = b0[2] - 0.4f;
                b2[2] = rand_range_mp(D_001DA964_sda, D_001DA968_sda) * 0.020000001f;
                particle_spawn_drift_mp((vu0_v4 *)b0, (vu0_v4 *)b2, D_001DA958_sda, (D_001DA95C_sda * 5 + 2) / 6, rand_below_mp(0xFF) & 0xFF, 0, 0x40, 0, D_001DA960_sda);
            }
        }
    }
    for (i = 0; i < hero_teleport_particle_count_mp; i++) {
        upward = rand_below_mp(2);
        radius = rand_range_mp(0.0f, 0.4f);
        angle = rand_angle_mp();
        b0[0] = fast_cos(angle) * radius;
        b0[1] = fast_sin(angle) * radius;
        b0[2] = 0.0f;
        b0[2] = b0[2] + rand_range_mp(D_001DA974_sda, D_001DA978_sda);
        vec_add_ba(b0, b0, position);
        *(vu0_q *)b2 = 0;
        b2[2] = rand_range_mp(D_001DA964_sda, D_001DA968_sda) * 0.020000001f;
        *(vu0_q *)b1 = *(vu0_q *)b2;
        b1[2] = b1[2] + D_001DA96C_sda * 0.020000001f * (0.4f - radius) / 0.4f;
        if (upward != 0) {
            b0[2] = b0[2] + 2.0f;
            vec_scale(b1, b1, -1.0f);
        }
        particle_spawn_drift_mp((vu0_v4 *)b0, (vu0_v4 *)b1, D_001DA958_sda, (D_001DA95C_sda * 5 + 2) / 6, rand_below_mp(0xFF) & 0xFF, 0, 0x40, 0, D_001DA960_sda);
    }
}
/* localdecomp:end func_L39_00647730 */
