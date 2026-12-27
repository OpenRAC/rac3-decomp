#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"

/* localdecomp:start func_L39_00644F00 */
#include "vu0.h"
extern f32 D_001DA960_sda_00644F00;
__asm__(".extern D_001DA960_sda_00644F00, 4");
extern f32 D_001DA964_sda_00644F00;
__asm__(".extern D_001DA964_sda_00644F00, 4");
extern f32 D_001DA968_sda_00644F00;
__asm__(".extern D_001DA968_sda_00644F00, 4");
extern f32 D_001DA96C_sda_00644F00;
__asm__(".extern D_001DA96C_sda_00644F00, 4");
extern s32 D_001DA970_sda_00644F00;
__asm__(".extern D_001DA970_sda_00644F00, 4");
extern f32 D_001DA974_sda_00644F00;
__asm__(".extern D_001DA974_sda_00644F00, 4");
extern f32 D_001DA978_sda_00644F00;
__asm__(".extern D_001DA978_sda_00644F00, 4");
extern u32 D_001DA958_sda_00644F00;
__asm__(".extern D_001DA958_sda_00644F00, 4");
extern s32 D_001DA95C_sda_00644F00;
__asm__(".extern D_001DA95C_sda_00644F00, 4");
extern s32 hero_camera_option_active_mp_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
extern f32 func_L39_005B25C8_00644F00(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void *particle_spawn_drift_mp(vu0_v4 *pos, vu0_v4 *vel, u32 colour, f32 f, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);

/* Spawns the smoke-like particles of the hero's teleport at position,
   `hero_teleport_particle_count_mp` of them, half rising and half falling; for a local player in
   first person it also puts 50 in front of the camera. */
void hero_teleport_particles_mp_us(void *obj, void *a1) {
    struct GetStateRecord *o = obj;
    f32 b0[4];
    f32 b1[4];
    f32 b2[4];
    f32 b3[4];
    s32 i;
    s32 j;
    s32 cnt;
    f32 r, ang;

    if (o->is_local != 0) {
        if (hero_camera_option_active_mp_us(o) == 2) {
            vec_scale_us(b3, (u8 *)o->own_camera + 0x380, 1.5f);
            vec_add_ab(b1, b3, o->own_camera);
            qzero(b2);
            for (j = 0; j < 50; j++) {
                rand_direction_us(b0, 0.0f, 0.75f);
                vec_add_ab(b0, b1, b0);
                b0[2] = b0[2] - 0.4f;
                b2[2] = rand_range_mp_us(D_001DA964_sda_00644F00, D_001DA968_sda_00644F00) * 0.01666666753590107f;
                particle_spawn_drift_mp((vu0_v4 *)b0, (vu0_v4 *)b2, D_001DA958_sda_00644F00, D_001DA960_sda_00644F00, D_001DA95C_sda_00644F00, rand_below_mp_us(0xFF) & 0xFF, 0, 0x40, 0);
            }
        }
    }
    for (i = 0; i < D_001DA970_sda_00644F00; i++) {
        cnt = rand_below_mp_us(2);
        r = rand_range_mp_us(0.0f, 0.4f);
        ang = func_L39_005B25C8_00644F00();
        b0[0] = fast_cos_us(ang) * r;
        b0[1] = fast_sin_us(ang) * r;
        b0[2] = 0.0f;
        b0[2] = b0[2] + rand_range_mp_us(D_001DA974_sda_00644F00, D_001DA978_sda_00644F00);
        vec_add_ba(b0, b0, a1);
        *(vu0_q *)b2 = 0;
        b2[2] = rand_range_mp_us(D_001DA964_sda_00644F00, D_001DA968_sda_00644F00) * 0.01666666753590107f;
        *(vu0_q *)b1 = *(vu0_q *)b2;
        b1[2] = b1[2] + D_001DA96C_sda_00644F00 * 0.01666666753590107f * (0.4f - r) / 0.4f;
        if (cnt != 0) {
            b0[2] = b0[2] + 2.0f;
            vec_scale_us(b1, b1, -1.0f);
        }
        particle_spawn_drift_mp((vu0_v4 *)b0, (vu0_v4 *)b1, D_001DA958_sda_00644F00, D_001DA960_sda_00644F00, D_001DA95C_sda_00644F00, rand_below_mp_us(0xFF) & 0xFF, 0, 0x40, 0);
    }
}
/* localdecomp:end func_L39_00644F00 */
