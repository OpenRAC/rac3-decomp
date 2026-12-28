#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L40_0042CBA0 */
#include "vu0.h"

extern vu0_v4 camera_position_l40_us;
extern u8 particle_texture_table_us[];
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern struct ShockBoltImpactRecord *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct ShockBoltImpactRecord *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x184];
    /* 0x184 */ u8 *unk_184;
} ShockBoltImpactEffectsTbl;


/* Bursts 20 puffs of dark smoke and 20 sparks (orange embers) at position, the sparks thrown
   towards the camera within 80 degrees (the two extra arguments of the callers are not declared).
   @param position the impact point */
void shock_bolt_impact_effects_us(vu0_v4 *pos) {
    vu0_v4 dir;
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
    struct ShockBoltImpactRecord *q;
    struct ShockBoltImpactRecord2 *data;
    s32 alpha = 0x7F;
    s32 col;

    vec_sub_ab(&dir, &camera_position_l40_us, pos);
    heading = fast_atan2_us(dir.x, dir.y);
    for (i = 0; i < 20; i++) {
        ShockBoltImpactEffectsTbl *tbl = particle_texture_table_us;
        col = (alpha << 24) | 0xFF8040;
        speed = rand_range_mp_us(0.2f, 3.0f);
        qzero(&at);
        at.z = -1.0f;
        vec_scale_us(&vel, &at, -(speed * NTSC_FRAME_TIME));
        n = rand_range_signed_mp_us(1.0f, 2.0f);
        size = rand_range_mp_us(0.3f, 0.75f) * 210000.0f;
        pt.x = pos->x + rand_range_signed_mp_us(0.0f, 0.2f);
        pt.y = pos->y + rand_range_signed_mp_us(0.0f, 0.2f);
        pt.z = pos->z + rand_range_signed_mp_us(0.0f, 0.2f);
        q = particle_spawn_smoke_us(&pt, 0.0f, 1.0f, 1.01f, size, n, &vel, 0x7F202020, 0);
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
        speed = rand_range_mp_us(1.0f, 2.0f);
        tilt = rand_range_mp_us(0.0f, DEG_TO_RAD(80.0f));
        yaw = angle_add_us(heading, rand_range_signed_mp_us(0.0f, DEG_TO_RAD(80.0f)));
        dir_from_angles_us(&vel, speed * NTSC_FRAME_TIME, yaw, tilt);
        pt.x = pos->x + rand_range_signed_mp_us(0.0f, 0.1f);
        pt.y = pos->y + rand_range_signed_mp_us(0.0f, 0.1f);
        pt.z = pos->z + rand_range_signed_mp_us(0.0f, 0.1f);
        q = particle_spawn_ember_us(&pt, &vel, 0x1E, alpha, col, n, rand_range_mp_us(0.25f, 0.7f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (q != 0) {
            q->unk_02 = (tbl->unk_184)[6];
        }
    }
}
/* localdecomp:end func_L40_0042CBA0 */
