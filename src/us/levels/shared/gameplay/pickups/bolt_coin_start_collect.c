#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
/* localdecomp:start func_L01_002F8D80 */
#include "vu0.h"
/* Sends a bolt coin flying to target (state 4), with a sideways curve given by two angles; a 0
   angle is replaced by a random one. directed sets the coin's flag 8, giving a faster start and a
   collection radius that grows to 1.6 units instead of 0.64. Returns 0 if the coin is already on
   its way, else 1. */
s32 bolt_coin_start_collect_us(struct Moby *m, u8 *target, s32 directed, f32 angle, f32 speed) {
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void quaternion_from_axis_angle_us(void *, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    vu0_v4 delta, toward;
    struct BoltCoinVars *data = m->pvar;
    if (m->state == 4) {
        return 0;
    }
    if (angle == 0.0f) {
        angle = rand_range_us(-DEG_TO_RAD(30.0f), DEG_TO_RAD(30.0f));
    }
    if (speed == 0.0f) {
        speed = rand_range_us(0.0f, DEG_TO_RAD(30.0f));
    }
    if (directed) {
        data->unk_6D |= 8;
    }
    if ((u32)(m->state - 2) < 2) {
        if (directed) {
            vec_sub_ab(&delta, target + 0x10, &m->position);
            vec_set_length_us(&data->unk_30, &delta, 0.333333343f);
        } else {
            vec_set_length_us(&data->unk_30, &data->direction, 0.13333334f);
        }
    }
    data->curve_yaw = angle;
    data->curve_pitch = speed;
    data->unk_60 = 0;
    data->target = target;
    vec_sub_ba(&toward, target + 0x10, &m->position);
    vec3_cross_us(&delta, &data->unk_30, &toward);
    vec_set_length_us(&data->unk_20, &delta, 1.0f);
    quaternion_from_axis_angle_us(&data->unk_20, &data->unk_20, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    moby_set_state(m, 4, -1);
    return 1;
}
/* localdecomp:end func_L01_002F8D80 */
