#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern f32 rand_range_signed_us(f32, f32);
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003877D8 */
#include "vu0.h"
extern struct Hero hero_us;
extern u8 *particle_type_textures_us[];

/* A burst of 20 smoke puffs (particle_spawn_smoke) and embers (particle_spawn_ember) from position,
 * thrown out along a direction tilted 20 deg about the hero's axes and spun by a random angle each
 * time, carrying 1.7 x the hero's velocity when he moves. */
void shock_cannon_muzzle_burst_us(void *unused, vu0_q *position) {
    extern void vec_rotate_axis_us(f32 *, f32 *, f32 *, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern struct ShockCannonMuzzleParticle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern struct ShockCannonMuzzleParticle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void quaternion_from_axis_angle_us(void *, void *, f32);
    extern void quat_rotate_vec_us(void *, void *, void *);
    vu0_v4 spin, direction, base, origin, velocity, point, inherited, offset;
    s32 i, kind;
    f32 angle = 0.0f;
    struct ShockCannonMuzzleParticle *particle;

    *(vu0_q *)&base = 0;
    base.x = 0.3f;
    base.y = -1.0f;
    base.w = 1.0f;
    *(vu0_q *)&origin = *position;
    vec_rotate_axis_us((f32 *)&base, &hero_us.aim_matrix[0].x, &hero_us.aim_matrix[1].x, DEG_TO_RAD(20.0f));
    direction = base;
    qzero(&inherited);
    if (hero_us.ground_frames)
        vec_scale_us(&inherited, &hero_us.vel, 1.7f);
    vec_scale_us(&offset, hero_us.aim_matrix, 0.4f);
    vec_add_ab(&origin, &origin, &offset);
    for (i = 0; i < 20; i++) {
        angle = angle_add_us(angle, rand_range_us(0.0f, DEG_TO_RAD(36.0f)));
        vec_scale_us(&velocity, &direction, rand_range_us(0.200000018f, 0.266666681f));
        vec_add_ab(&velocity, &velocity, &inherited);
        point.x = origin.x + rand_range_signed_us(0.0f, 0.3f);
        point.y = origin.y + rand_range_signed_us(0.0f, 0.3f);
        point.z = origin.z + rand_range_signed_us(0.0f, 0.3f);
        kind = (s32)rand_range_signed_us(1.0f, 2.0f);
        particle = particle_spawn_smoke_us(&point, 0.0f, 1.0f, 1.01f, rand_range_us(0.2f, 0.75f) * 210000.0f, kind,
                                     &hero_us.vel, 0x7FFFFFFF, 0);
        if (particle) {
            struct ShockCannonMuzzleRecord *p;
            particle->unk_03 = 72;
            particle->unk_0A = 60;
            p = particle->unk_20;
            particle->unk_09 = 68;
            p->unk_1C = 5.0f;
            p->unk_04 = 3;
            p->unk_0A = 48;
            p->unk_0B = particle->unk_0A;
        }
        point.x = origin.x + rand_range_signed_us(0.0f, 0.6f);
        point.y = origin.y + rand_range_signed_us(0.0f, 0.6f);
        point.z = origin.z + rand_range_signed_us(0.0f, 0.6f);
        {
            f32 size = rand_range_us(0.2f, 1.75f);
            vec_sub_ab(&point, &point, &velocity);
            particle = particle_spawn_ember_us(&point, &velocity, 6, 127, 0x404040, kind, size * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        }
        if (particle) particle->unk_02 = particle_type_textures_us[0x5B][1];
        if (fabs_asm(angle) > 0.00001f) {
            quaternion_from_axis_angle_us(&spin, hero_us.aim_matrix, angle);
            quat_rotate_vec_us(&direction, &base, &spin);
        }
    }
    {
        f32 scale = rand_range_us(8.0f, 12.0f) * NTSC_FRAME_TIME;
        vec_scale_us(&base, hero_us.aim_matrix, scale);
    }
}
/* localdecomp:end func_L01_003877D8 */
