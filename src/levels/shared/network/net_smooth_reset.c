#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/net_smooth_reset.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0061ECE0 */
#include "vu0.h"
typedef struct S_0061ECE0 {
    vu0_q unk_00;
    vu0_q unk_10;
    s32 unk_20;
    s32 unk_24;
    s32 slot;
    u8 pad2C[4];
    vu0_q unk_30;
    vu0_q unk_40;
    vu0_q unk_50;
    vu0_q unk_60;
    vu0_q unk_70;
    vu0_q unk_80;
    vu0_q unk_90;
    vu0_q unk_A0;
    vu0_q unk_B0;
    u8 padC0[0x30];
    f32 *unk_F0;
    s32 start_time;
    s32 start_time2;
    s32 start_time3;
    u8 pad100[0x30];
    s32 unk_130;
    s32 unk_134;
    s32 unk_138;
    u8 pad13C[8];
    s32 unk_144;
    s32 unk_148;
    u8 pad14C[0xC];
    s32 time;
    s32 unk_15C;
    vu0_q unk_160;
} S_0061ECE0;

/* Resets a position smoothing track to rest at `position` at network time `now`: zeroes velocity
   and acceleration, copies the position into the samples and output, and back-dates the two
   sample times by a few frames. */
void net_smooth_reset(S_0061ECE0 *track, vu0_q *position, s32 now) {
    s32 start_time = now - 0x1E;
    track->unk_138 = 0;
    track->unk_144 = 0x1E;
    track->unk_130 = 0;
    track->unk_134 = 0;
    track->unk_00 = *position;
    track->unk_10 = *position;
    track->unk_20 = now - 0x20;
    qzero(&track->unk_30);
    qzero(&track->unk_40);
    track->unk_24 = now - 0x1F;
    qzero(&track->unk_50);
    track->slot = 0;
    qzero(&track->unk_60);
    qzero(&track->unk_A0);
    qzero(&track->unk_B0);
    track->unk_70 = *position;
    track->unk_80 = *position;
    track->unk_90 = *position;
    track->start_time = start_time;
    track->start_time2 = start_time;
    track->start_time3 = start_time;
    track->unk_15C = -1;
    track->time = -1;
    track->unk_148 = 1;
}
/* localdecomp:end func_L39_0061ECE0 */

LINKER_REMNANT("asm/levels", func_L39_0061ED70);

/* localdecomp:start func_L39_0061ED80 */
#include "vu0.h"


extern struct MpNetworkState mp_network_state;
extern f32 video_frame_seconds;

/* Advances a position smoothing track by one frame. Takes a new received position (`sample`,
   sent at `*sample_time`) when there is one, then moves the output towards where the track says
   it should be, with limited speed and acceleration, and updates its velocity and acceleration. */
void net_smooth_update(NetSmoothTrack *track, vu0_q *sample, s32 *sample_time) {
    extern void net_smooth_add_sample();
    extern f32 vec_distance(void *, void *);
    extern f32 vec_length(void *);
    extern f32 vec_length_xy(void *);
    extern void set_vector_length_xy(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern void approach_eased_speed(f32, f32 *, f32, f32, f32);
    vu0_v4 *velocity;
    vu0_v4 old_position;
    vu0_v4 old_velocity;
    vu0_v4 linear_term;
    vu0_v4 quadratic_term;
    vu0_v4 offset;
    vu0_v4 target;
    vu0_v4 error;
    s32 elapsed;
    f32 distance;
    f32 accel;
    f32 decel;
    f32 speed;
    f32 max_speed;
    f32 dist;
    f32 seconds;
    f32 target_z;

    accel = track->unk_F0[8];
    decel = track->unk_F0[9];
    if (track->unk_15C >= 0 && mp_network_state.time >= track->unk_15C) {
        track->unk_180 = track->unk_170;
        track->unk_170 = track->unk_160;
        track->unk_15C = -1;
    }
    if (sample != 0) {
        if ((*sample_time >> 9) != (track->unk_158 >> 9) && track->unk_158 != -1 && (*sample_time & 0x1FF) < 0x100) {
            track->unk_160 = *(vu0_v4 *)sample;
            track->unk_15C = *sample_time + 0xF5;
        }
        track->unk_158 = *sample_time;
        track->unk_E8 = 0;
        track->unk_148 &= ~0x80U;
        net_smooth_add_sample(track, sample, *sample_time, 0);
    }
    elapsed = mp_network_state.time - track->unk_144;
    if ((track->unk_148 & 0x40) && elapsed >= track->unk_140) {
        track->unk_E8 = 0;
        track->unk_148 &= ~0x80U;
        net_smooth_add_sample(track, &track->unk_110[track->pend_index], track->pend[track->pend_index], 1);
    }
    old_position = track->unk_90;
    velocity = &track->velocity;
    old_velocity = *velocity;
    distance = vec_distance(&track->unk_80, &track->unk_90);
    if (elapsed < track->unk_F8) {
        track->distance = distance;
    } else if (((u8)track->unk_148 ^ 1) & 1) {
        if (distance < 0.2f || (0.0f < track->distance && track->distance < distance && track->distance < vec_length(&track->velocity))) {
            track->distance = 0.0f;
            track->unk_148 |= 1;
        } else {
            track->distance = distance;
        }
    } else {
        track->distance = distance;
    }
    if (track->unk_E8 != 0 && elapsed >= track->unk_E8) {
        track->unk_E8 = 0;
        track->unk_148 |= 0x80;
    }
    if (track->unk_148 & 0x80) {
        f32 s70;
        f32 l70;
        f32 c70;
        l70 = vec_length_xy(&track->velocity);
        c70 = track->unk_F0[6] * (1.2f / 60.0f);
        s70 = l70;
        if (c70 < l70) {
            s70 = c70;
        }
        approach_eased_speed(0.0f, &s70, 0.0f, track->unk_F0[9] * 1.44f, c70);
        if (s70 < 0.0f) {
            s70 = 0.0f;
        }
        set_vector_length_xy(&track->velocity, &track->velocity, s70);
        vec_add_ab(&track->unk_90, &track->unk_90, &track->velocity);
    } else if (track->unk_148 & 1) {
        f32 s74;
        seconds = elapsed - track->t[(track->idx + 1) % 2];
        seconds = seconds / (video_frame_seconds * 1000.0f);
        max_speed = track->unk_F0[6];
        vec_scale(&linear_term, &track->unk_30, seconds);
        vec_scale(&quadratic_term, &track->unk_40, seconds * 0.5f * seconds);
        vec_add_ba(&offset, &linear_term, &quadratic_term);
        vec_add_ba(&target, &track->q[(track->idx + 1) % 2], &offset);
        track->unk_90.z = 0.0f;
        target_z = target.z;
        target.z = 0.0f;
        speed = vec_length_xy(&track->velocity);
        max_speed = max_speed * (1.2f / 60.0f);
        s74 = speed;
        if (max_speed < speed) {
            s74 = max_speed;
        }
        vec_sub_ba(&error, &target, &track->unk_90);
        dist = vec_length(&error);
        approach_eased_speed(dist, &s74, accel * 1.44f, decel * 1.44f, max_speed);
        vec_set_length(&error, &error, s74);
        vec_add_ab(&track->unk_90, &track->unk_90, &error);
        dist = dist - s74;
        dist = fabs_asm(dist);
        if (dist < max_speed * 0.01f) {
            track->unk_90 = target;
        }
        track->unk_90.z = target_z;
    } else {
        f32 s78;
        seconds = elapsed - track->unk_F4;
        seconds = seconds / (video_frame_seconds * 1000.0f);
        max_speed = track->unk_F0[7];
        vec_scale(&linear_term, &track->unk_50, seconds);
        vec_scale(&quadratic_term, &track->unk_60, seconds * 0.5f * seconds);
        vec_add_ba(&offset, &linear_term, &quadratic_term);
        vec_add_ab(&target, &track->unk_70, &offset);
        track->unk_90.z = 0.0f;
        target_z = target.z;
        target.z = 0.0f;
        speed = vec_length_xy(&track->velocity);
        max_speed = max_speed * (1.2f / 60.0f);
        s78 = speed;
        if (max_speed < speed) {
            s78 = max_speed;
        }
        vec_sub_ba(&error, &target, &track->unk_90);
        dist = vec_length(&error);
        approach_eased_speed(dist, &s78, accel * 1.44f, decel * 1.44f, max_speed);
        vec_set_length(&error, &error, s78);
        vec_add_ab(&track->unk_90, &track->unk_90, &error);
        dist = dist - s78;
        dist = fabs_asm(dist);
        if (dist < max_speed * 0.01f) {
            track->unk_90 = target;
        }
        track->unk_90.z = target_z;
    }
    if (elapsed != track->elapsed) {
        f32 inv;
        inv = 1.0f / ((f32)(elapsed - track->elapsed) / (video_frame_seconds * 1000.0f));
        vec_sub_ab(&track->velocity, &old_position, &track->unk_90);
        vec_scale(&track->velocity, &track->velocity, inv);
        vec_sub_ba(&track->unk_B0, &old_velocity, &track->velocity);
        vec_scale(&track->unk_B0, &track->unk_B0, inv);
        track->elapsed = elapsed;
    }
}
/* localdecomp:end func_L39_0061ED80 */

/* localdecomp:start func_L39_0061F3F0 */
#include "vu0.h"


extern s32 net_time[];
extern void vec_scale(void *, void *, f32);

/* Moves a smoothing track's output straight to the position predicted from its start point,
   velocity and acceleration at the current time, and derives the output velocity and
   acceleration from that movement. */
void net_smooth_extrapolate(void *track_arg) {
    NetSmoothExtrapolateView *track = track_arg;
    s32 now = net_time[0];
    vu0_v4 old_position;
    vu0_v4 old_velocity;
    vu0_v4 linear_term;
    vu0_v4 quadratic_term;
    vu0_v4 offset;
    vu0_q *velocity;
    f32 seconds;
    f32 per_second;

    if (now == track->unk_FC) {
        return;
    }
    if (track->unk_15C >= 0 && now >= track->unk_15C) {
        track->unk_180 = track->unk_170;
        track->unk_170 = track->unk_160;
        track->unk_15C = -1;
    }
    seconds = (f32)(now - track->unk_F4) / (video_frame_seconds * 1000.0f);
    old_position = *(vu0_v4 *)&track->unk_90;
    old_velocity = *(vu0_v4 *)&track->velocity;
    velocity = &track->velocity;
    vec_scale(&linear_term, &track->unk_30, seconds);
    vec_scale(&quadratic_term, &track->unk_40, 0.5f * seconds * seconds);
    vec_add_ba(&offset, &linear_term, &quadratic_term);
    {
        vu0_q b, p, a, r, q, d;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)&track->unk_70));
        __asm__("lqc2 %0, %1" : "=j"(p) : "m"(old_position));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(offset));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(b), "j"(a));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&track->unk_90) : "j"(r));
        seconds = (f32)(now - track->unk_FC) / (video_frame_seconds * 1000.0f);
        __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)&track->unk_90));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "j"(p), "j"(q));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)velocity) : "j"(d));
    }
    per_second = 1.0f / seconds;
    vec_scale(velocity, velocity, per_second);
    vec_sub_ba(&track->unk_B0, &old_velocity, velocity);
    vec_scale(&track->unk_B0, &track->unk_B0, per_second);
    track->unk_FC = now;
}
/* localdecomp:end func_L39_0061F3F0 */

/* localdecomp:start func_L39_0061F5A0 */
#include "vu0.h"

typedef struct S_0061F5A0 {
    vu0_q unk_00[2];
    s32 unk_20[2];
    s32 unk_28;
    u8 pad2C[4];
    vu0_q velocity;
    vu0_q acceleration;
    vu0_q velocity2;
    vu0_q acceleration2;
    vu0_q unk_70;
    vu0_q position_out;
    vu0_q unk_90;
    u8 padA0[0x50];
    f32 *unk_F0;
    s32 time_b2;
    s32 time_out;
    s32 time_b;
    u8 pad100[0x10];
    vu0_q unk_110[2];
    s32 pending_times[2];
    s32 pending_time_index;
    u8 pad13C[4];
    s32 unk_140;
    u8 pad144[4];
    s32 unk_148;
} S_0061F5A0;

extern f32 vec_angle_at(vu0_q *, vu0_q *, vu0_q *);
extern void net_smooth_predict_linear(f32 *out, s32 *outi, s32 base, f32 *a, f32 *b, s32 *p1, s32 *p2, f32 unused, f32 minv);
extern void quadratic_fit_derivatives(vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, s32 *, s32 *);
extern void net_smooth_predict_quadratic(vu0_v4 *, s32 *, s32, vu0_v4 *, vu0_v4, vu0_v4 *, s32, s32, f32);
extern void vec_velocity_between(void *, void *, void *, s32 *, s32 *);
extern void quadratic_fit_derivatives_mid(f32 *, f32 *, f32 *, f32 *, f32 *, s32 *, s32 *, s32 *);

/* the index of the other of the two save slots */
static __inline__ s32 other_slot_0061F5A0(s32 i) {
    return (i + 1) % 2;
}

/* Feeds a received position and its time into a smoothing track, which keeps the last two
   samples. Out-of-order samples are swapped into place and samples older than both are ignored;
   a sharp turn holds the sample back until later unless `force` is set. It then recomputes
   velocity, acceleration and the point the output should reach. */
void net_smooth_add_sample(S_0061F5A0 *track, vu0_q *sample, s32 time, s32 force) {
    vu0_v4 tmp;
    u8 buf[0x30];
    s32 t;
    s32 *older_time;
    s32 *newer_time;
    vu0_q *older;
    vu0_q *newer;
    f32 angle;
    u8 straight;

    t = time;
    older_time = &track->unk_20[track->unk_28];
    older = &track->unk_00[track->unk_28];
    newer = &track->unk_00[(track->unk_28 + 1) % 2];
    newer_time = &track->unk_20[(track->unk_28 + 1) % 2];
    if (time < *older_time) {
        return;
    }
    if (time < *newer_time) {
        t = *newer_time;
        *newer_time = time;
        tmp = *(vu0_v4 *)newer;
        *newer = *sample;
        *(vu0_v4 *)sample = tmp;
    }
    angle = vec_angle_at(older, newer, sample);
    straight = (track->unk_148 & 4) || angle < track->unk_F0[0];
    if (force == 0) {
        s32 pending = track->unk_148 & 0x40;
        if (pending || (straight && track->time_b < *newer_time)) {
            s32 i = track->pending_time_index;
            s32 *pending_times = track->pending_times;
            s32 n = other_slot_0061F5A0(i);
            if (!pending) {
                s32 *p;
                *(track->unk_110 + i) = *sample;
                p = &pending_times[track->pending_time_index];
                *p = time;
                track->unk_148 |= 0x40;
                track->unk_140 = *newer_time;
            } else {
                s32 *p;
                *(track->unk_110 + n) = *sample;
                p = &pending_times[(track->pending_time_index + 1) % 2];
                *p = time;
            }
            return;
        }
    }
    if (force != 0) {
        s32 *pending_times = track->pending_times;
        s32 *time_a = &pending_times[track->pending_time_index];
        s32 *time_b = &pending_times[(track->pending_time_index + 1) % 2];
        if (*time_a < *time_b) {
            f32 d2 = vec_angle_at(newer, sample, &track->unk_110[(track->pending_time_index + 1) % 2]);
            if (!(track->unk_148 & 4) && track->unk_F0[0] <= d2) {
                s32 *p;
                *older = *newer;
                angle = d2;
                straight = 0;
                *newer = *sample;
                *sample = *(track->unk_110 + (track->pending_time_index + 1) % 2);
                *older_time = *newer_time;
                *newer_time = t;
                p = &pending_times[(track->pending_time_index + 1) % 2];
                t = *p;
                *p = 0;
                track->unk_148 &= ~0x40U;
            } else {
                track->unk_140 = t;
                track->pending_time_index = (track->pending_time_index + 1) % 2;
            }
        } else {
            track->unk_148 &= ~0x40U;
        }
    }
    track->unk_70 = track->unk_90;
    track->time_b2 = track->time_b;
    if (straight) {
        f32 f;
        net_smooth_predict_linear((f32 *)&track->position_out, &track->time_out, track->time_b, (f32 *)newer, (f32 *)sample, newer_time, &t, track->unk_F0[2], track->unk_F0[3]);
        f = 1.0f / ((f32)(t - *newer_time) / (video_frame_seconds * 1000.0f));
        vec_sub_ab(&track->velocity, sample, newer);
        vec_scale(&track->velocity, &track->velocity, f);
        qzero(&track->acceleration);
    } else {
        quadratic_fit_derivatives((vu0_v4 *)&track->velocity, (vu0_v4 *)&track->acceleration, (vu0_v4 *)older, (vu0_v4 *)newer, (vu0_v4 *)sample, older_time, newer_time, &t);
        tmp = *(vu0_v4 *)&track->acceleration;
        net_smooth_predict_quadratic((vu0_v4 *)&track->position_out, &track->time_out, track->time_b, (vu0_v4 *)&track->velocity, tmp, (vu0_v4 *)sample, *newer_time, t, track->unk_F0[4]);
    }
    if ((track->unk_148 & 2) || track->unk_F0[1] < angle) {
        track->unk_148 = (track->unk_148 & ~1U) | 0x10;
        vec_velocity_between(&track->velocity2, &track->unk_90, &track->position_out, &track->time_b, &track->time_out);
        qzero(&track->acceleration2);
    } else {
        vu0_q *a;
        vu0_q *b;
        s32 *time_a;
        s32 *time_b;
        if ((track->unk_148 & 1) && track->time_b < t) {
            track->unk_148 |= 0x20;
        }
        if (track->time_b > t) {
            a = newer;
            b = &track->unk_90;
            time_a = newer_time;
            time_b = &track->time_b;
        } else if (*older_time < track->time_b) {
            a = older;
            b = &track->unk_90;
            time_a = older_time;
            time_b = &track->time_b;
        } else {
            a = &track->unk_90;
            b = older;
            time_a = &track->time_b;
            time_b = older_time;
        }
        track->unk_148 &= ~1U;
        track->unk_148 &= ~0x10U;
        quadratic_fit_derivatives_mid((f32 *)&track->velocity2, (f32 *)&track->acceleration2, (f32 *)a, (f32 *)b, (f32 *)&track->position_out, time_a, time_b, &track->time_out);
        if (track->time_b <= *older_time) {
            vec_scale(&tmp, &track->acceleration2, (f32)(*older_time - track->time_b) / (video_frame_seconds * 1000.0f));
            vec_sub_ab(&track->velocity2, &track->velocity2, &tmp);
        }
    }
    *older = *sample;
    *older_time = time;
    track->unk_28 = (track->unk_28 + 1) % 2;
}
/* localdecomp:end func_L39_0061F5A0 */

/* localdecomp:start func_L39_0061FBC8 */
#include "vu0.h"

extern f32 video_frame_seconds_0061FBC8;
extern f32 vec_angle_at_0061FBC8(vu0_q *, vu0_q *, vu0_q *);
extern void quadratic_fit_derivatives_0061FBC8(vu0_q *, vu0_q *, vu0_q *, vu0_q *, vu0_q *, s32 *, s32 *, s32 *);

/* The simple form of adding a sample to a smoothing track: inserts the position into the
   two-sample history, recomputes velocity and acceleration, and snaps the output to the new
   position. */
void net_smooth_add_sample_snap(S_0061ECE0 *track, vu0_q *sample, s32 time) {
    vu0_v4 swap;
    s32 slot, other, tmp;
    s32 *time_ptr;
    s32 *older_time, *newer_time;
    vu0_q *older, *newer;
    f32 angle;

    if (time >> 9 != track->time >> 9 && track->time != -1 && (time & 0x1FF) < 0x100) {
        track->unk_160 = *sample;
        track->unk_15C = time + 0xF5;
    }
    slot = track->slot;
    time_ptr = &time;
    other = slot + 1;
    other %= 2;
    older_time = &track->unk_20 + slot;
    older = &track->unk_00 + slot;
    newer = &track->unk_00 + other;
    newer_time = &track->unk_20 + other;
    track->time = time;
    if (time < *older_time) {
        return;
    }
    if (time < *newer_time) {
        tmp = *newer_time;
        *newer_time = time;
        time = tmp;
        swap = *(vu0_v4 *)newer;
        *newer = *sample;
        *(vu0_v4 *)sample = swap;
    }
    angle = vec_angle_at_0061FBC8(older, newer, sample);
    if ((track->unk_148 & 4) || angle < *track->unk_F0) {
        angle = 1.0f / ((f32)(time - *newer_time) / (video_frame_seconds_0061FBC8 * 1000.0f));
        vec_sub_ab(&track->unk_30, sample, newer);
        vec_scale(&track->unk_30, &track->unk_30, angle);
        qzero(&track->unk_40);
    } else {
        quadratic_fit_derivatives_0061FBC8(&track->unk_30, &track->unk_40, older, newer, sample, older_time, newer_time, time_ptr);
    }
    *older = *sample;
    *older_time = time;
    track->slot = (track->slot + 1) % 2;
    track->unk_70 = track->unk_90 = *sample;
    track->start_time3 = *time_ptr;
    track->start_time = *time_ptr;
}
/* localdecomp:end func_L39_0061FBC8 */
