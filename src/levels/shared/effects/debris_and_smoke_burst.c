#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L41_0041B9C8 */
#include "vu0.h"
extern s32 *local_player_count_ptr;
extern s32 mp_current_level;
__asm__(".extern D_L41_002476F8, 4");
__asm__(".extern D_L41_00247704, 4");
__asm__(".extern D_L41_00247708, 4");
__asm__(".extern D_L41_0024770C, 4");
__asm__(".extern D_L41_00247710, 4");
__asm__(".extern D_L41_00247714, 4");
__asm__(".extern D_L41_00247718, 4");
extern s32 debris_burst_smoke_count;
extern f32 debris_burst_smoke_size_min;
extern f32 debris_burst_smoke_size_max;
extern f32 debris_burst_smoke_speed_min;
extern f32 debris_burst_smoke_speed_max;
extern f32 debris_burst_smoke_rise_min;
extern f32 debris_burst_smoke_rise_max;
extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 rand_below_mp(s32);
extern void smoke_puff_burst(void *, s32, f32, f32, f32, f32, f32, f32, f32);
extern void debris_chunk_spawn(void *, f32, f32, f32);

/*
 * When a point is in view (sphere test, radius 128), emits count bursts: smoke puffs
 * (smoke_puff_burst) or, on one in four on the normal maps, a debris chunk (debris_chunk_spawn).
 * @param pos the position.
 * @param count the number of bursts.
 * @param scale debris speed scale.
 * @param lo smallest debris size factor.
 * @param hi largest debris size factor.
 */
void debris_and_smoke_burst(u8 *pos, s32 count, f32 scale, f32 lo, f32 hi) {
    vu0_v4 probe;
    s32 always_smoke = 0;
    *(vu0_q *)&probe = *(vu0_q *)pos;
    probe.w = 5.0f;
    if (sphere_in_view_mp(&probe, 0, 128.0f) != -1) {
        if (mp_current_level == 0x2D || mp_current_level == 0x37) {
            always_smoke = 1;
        }
        if (!(*local_player_count_ptr < 3)) {
            always_smoke = 1;
        }
        if (count > 0) {
            do {
                if (always_smoke != 0 || rand_below_mp(4) != 0) {
                    smoke_puff_burst(pos, debris_burst_smoke_count, 15.6f, debris_burst_smoke_size_min, debris_burst_smoke_size_max, debris_burst_smoke_speed_min, debris_burst_smoke_speed_max, debris_burst_smoke_rise_min, debris_burst_smoke_rise_max);
                } else {
                    debris_chunk_spawn(pos, scale, lo, hi);
                }
                count--;
            } while (count != 0);
        }
    }
}
/* localdecomp:end func_L41_0041B9C8 */

/* localdecomp:start func_L41_0041BAF8 */
extern f32 camera_shake_record_l41[];
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern struct SmokePlumeEmitPuff *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern s32 rand_int_mp(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);

/*
 * When pos is in view, emits count smoke particles (a third as many with 3 or more players)
 * scattered around it, with random speed and direction within 90 degrees of the heading towards
 * `camera_shake_record_l41` (probably the camera). color is passed to particle_spawn_smoke and
 * scale sets spread, speed and size.
 */
void smoke_plume_emit(f32 *pos, s32 count, u32 color, f32 scale) {
    vu0_v4 probe;
    vu0_v4 spawn_pos;
    vu0_v4 velocity;
    s32 sign = 1;
    s32 i;
    f32 heading;
    f32 speed;
    f32 pitch;
    f32 yaw;
    struct SmokePlumeEmitPuff *puff;
    struct SmokePlumeEmitPuffData *puff_data;
    *(vu0_q *)&probe = *(vu0_q *)pos;
    probe.w = 5.0f;
    if (sphere_in_view_mp(&probe, 0, 128.0f) != -1) {
        heading = fast_atan2(camera_shake_record_l41[0] - pos[0], camera_shake_record_l41[1] - pos[1]);
        if (!(*local_player_count_ptr < 3)) {
            count /= 3;
        }
        for (i = 0; i < count; i++) {
            sign = -sign;
            spawn_pos.x = pos[0] + rand_range_signed_mp(0.0f, 1.0f) * scale;
            spawn_pos.y = pos[1] + rand_range_signed_mp(0.0f, 1.0f) * scale;
            spawn_pos.z = pos[2] + rand_range_signed_mp(0.0f, 1.0f) * scale;
            speed = rand_range_mp(0.020000001f, 0.040000003f) * scale;
            pitch = rand_range_signed_mp(0.0f, 1.3962634f);
            yaw = angle_add(heading, rand_range_signed_mp(0.0f, 1.5707964f));
            dir_from_angles(&velocity, speed, yaw, pitch);
            puff = particle_spawn_smoke(&spawn_pos, 0.0f, 1.0f, 1.05f, scale * 1.5f * 210000.0f, sign, &velocity, color, 0);
            if (puff != 0) {
                puff_data = (u8 *)puff + 0x20;
                puff->unk_0A = (rand_int_mp(40, 70) * 5 + 2) / 6;
                puff->unk_09 = 0x44;
                puff_data->unk_04 = 3;
                puff_data->unk_1C = (f32)((rand_int_mp(1, 10) * 5 + 2) / 6);
                puff_data->unk_0A = 0x40;
                puff->unk_03 = 0x44;
                puff_data->unk_0B = puff->unk_0A;
            }
        }
    }
}
/* localdecomp:end func_L41_0041BAF8 */
