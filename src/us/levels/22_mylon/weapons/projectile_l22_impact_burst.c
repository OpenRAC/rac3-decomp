#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"
#include "structs/mylon_records.h"

#include "vu0.h"

/* localdecomp:start func_L22_00342F20 */
extern vu0_v4 D_L22_001E2A80_00342F20;
extern u8 D_L22_001D66B0_00342F20[8];
extern u8 *D_L22_0021FFAC_00342F20[];
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern void gravity_direction_us(void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern struct ProjectileImpactBurstParticle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct ProjectileImpactBurstParticle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_below_us(s32);

/* Spawns an explosion burst of 20 smoke puffs and ember sparks around a point, thrown away from a
 * fixed target, and with big set to 1 adds two glare sprites. */
void projectile_l22_impact_burst_us(vu0_v4 *pos, s32 a1, s32 big) {
    vu0_v4 d;
    vu0_v4 vel;
    vu0_v4 at;
    vu0_v4 pt;
    f32 heading;
    f32 speed;
    f32 size;
    f32 tilt;
    f32 yaw;
    s32 n;
    s32 i;
    struct ProjectileImpactBurstParticle *q;
    struct ProjectileImpactBurstParticleData *data;

    vec_sub_ab(&d, &D_L22_001E2A80_00342F20, pos);
    heading = fast_atan2_us(d.x, d.y);
    for (i = 0; i < 20; i++) {
        speed = rand_range_us(0.2f, 3.0f);
        gravity_direction_us(pos, &at, 1);
        vec_scale_us(&vel, &at, -(speed * NTSC_FRAME_TIME));
        n = rand_range_signed_us(1.0f, 2.0f);
        size = rand_range_us(0.3f, 0.75f) * 210000.0f;
        pt.x = pos->x + rand_range_signed_us(0.0f, 0.2f);
        pt.y = pos->y + rand_range_signed_us(0.0f, 0.2f);
        pt.z = pos->z + rand_range_signed_us(0.0f, 0.2f);
        q = particle_spawn_smoke_us(&pt, 0.0f, 1.0f, 1.01f, size, n, &vel, 0x7F202020, 1);
        if (q != 0) {
            q->unk_03 = 0x44;
            q->unk_0A = 0x5A;
            q->unk_09 = 0x44;
            data = q->unk_20;
            data->unk_1C = 5.0f;
            data->unk_04 = 3;
            data->unk_0A = 0x30;
            data->unk_0B = q->unk_0A;
        }
        speed = rand_range_us(1.0f, 2.0f);
        tilt = rand_range_us(0.0f, DEG_TO_RAD(80.0f));
        yaw = angle_add_us(heading, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        dir_from_angles_us(&vel, speed * NTSC_FRAME_TIME, yaw, tilt);
        pt.x = pos->x + rand_range_signed_us(0.0f, 0.1f);
        pt.y = pos->y + rand_range_signed_us(0.0f, 0.1f);
        pt.z = pos->z + rand_range_signed_us(0.0f, 0.1f);
        particle_spawn_ember_us(&pt, &vel, 0x1E, 0x7F, 0x7F7F7F, n, rand_range_us(0.1f, 0.5f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    }
    if (big == 1) {
        n = rand_below_us(0xFF);
        q = particle_spawn_ember_us(pos, D_L22_001D66B0_00342F20, 5, 0x7F, 0x207080, n, 525000.0f, 0.0f, 1.0f, 0.0f, 1.0f);
        if (q != 0) {
            q->unk_02 = *D_L22_0021FFAC_00342F20[0];
        }
        q = particle_spawn_ember_us(pos, D_L22_001D66B0_00342F20, 5, 0x7F, 0x207080, (n + 0x80) & 0xFF, 525000.0f, 0.0f, 1.0f, 0.0f, 1.0f);
        if (q != 0) {
            q->unk_02 = *D_L22_0021FFAC_00342F20[0];
        }
    }
}
/* localdecomp:end func_L22_00342F20 */
