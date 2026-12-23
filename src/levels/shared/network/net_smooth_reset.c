#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/net_smooth_reset.h"

/* localdecomp:start func_L39_0061ECE0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct S_0061ECE0 {
    u128_t q00;
    u128_t q10;
    s32 i20;
    s32 i24;
    s32 i28;
    u8 pad2C[4];
    u128_t q30;
    u128_t q40;
    u128_t q50;
    u128_t q60;
    u128_t q70;
    u128_t q80;
    u128_t q90;
    u128_t qA0;
    u128_t qB0;
    u8 padC0[0x30];
    f32 *pF0;
    s32 iF4;
    s32 iF8;
    s32 iFC;
    u8 pad100[0x30];
    s32 i130;
    s32 i134;
    s32 i138;
    u8 pad13C[8];
    s32 i144;
    s32 i148;
    u8 pad14C[0xC];
    s32 i158;
    s32 i15C;
    u128_t q160;
} S_0061ECE0;

/* Resets a position smoothing track to rest at `position` at network time `now`: zeroes velocity
   and acceleration, copies the position into the samples and output, and back-dates the two
   sample times by a few frames. */
void net_smooth_reset(S_0061ECE0 *track, u128_t *position, s32 now) {
    s32 start_time = now - 0x1E;
    track->i138 = 0;
    track->i144 = 0x1E;
    track->i130 = 0;
    track->i134 = 0;
    track->q00 = *position;
    track->q10 = *position;
    track->i20 = now - 0x20;
    qzero(&track->q30);
    qzero(&track->q40);
    track->i24 = now - 0x1F;
    qzero(&track->q50);
    track->i28 = 0;
    qzero(&track->q60);
    qzero(&track->qA0);
    qzero(&track->qB0);
    track->q70 = *position;
    track->q80 = *position;
    track->q90 = *position;
    track->iF4 = start_time;
    track->iF8 = start_time;
    track->iFC = start_time;
    track->i15C = -1;
    track->i158 = -1;
    track->i148 = 1;
}
/* localdecomp:end func_L39_0061ECE0 */

LINKER_REMNANT("asm/levels", func_L39_0061ED70);

/* localdecomp:start func_L39_0061ED80 */
#include "vu0.h"

typedef struct {
    vu0_v4 q[2];
    s32 t[2];
    s32 idx;
    u8 pad2C[4];
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    u8 padC0[0x28];
    s32 iE8;
    f32 fEC;
    f32 *pF0;
    s32 iF4;
    s32 iF8;
    s32 iFC;
    u8 pad100[0x10];
    vu0_v4 q110[2];
    s32 pend[2];
    s32 i138;
    u8 pad13C[4];
    s32 i140;
    s32 i144;
    s32 i148;
    u8 pad14C[0xC];
    s32 i158;
    s32 i15C;
    vu0_v4 q160;
    vu0_v4 q170;
    vu0_v4 q180;
} NetSmoothTrack;
typedef struct { u8 p0[0x128]; s32 f128; } T_0061ED80;

extern T_0061ED80 mp_network_state;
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

    accel = track->pF0[8];
    decel = track->pF0[9];
    if (track->i15C >= 0 && mp_network_state.f128 >= track->i15C) {
        track->q180 = track->q170;
        track->q170 = track->q160;
        track->i15C = -1;
    }
    if (sample != 0) {
        if ((*sample_time >> 9) != (track->i158 >> 9) && track->i158 != -1 && (*sample_time & 0x1FF) < 0x100) {
            track->q160 = *(vu0_v4 *)sample;
            track->i15C = *sample_time + 0xF5;
        }
        track->i158 = *sample_time;
        track->iE8 = 0;
        track->i148 &= ~0x80U;
        net_smooth_add_sample(track, sample, *sample_time, 0);
    }
    elapsed = mp_network_state.f128 - track->i144;
    if ((track->i148 & 0x40) && elapsed >= track->i140) {
        track->iE8 = 0;
        track->i148 &= ~0x80U;
        net_smooth_add_sample(track, &track->q110[track->i138], track->pend[track->i138], 1);
    }
    old_position = track->v90;
    velocity = &track->vA0;
    old_velocity = *velocity;
    distance = vec_distance(&track->v80, &track->v90);
    if (elapsed < track->iF8) {
        track->fEC = distance;
    } else if (((u8)track->i148 ^ 1) & 1) {
        if (distance < 0.2f || (0.0f < track->fEC && track->fEC < distance && track->fEC < vec_length(&track->vA0))) {
            track->fEC = 0.0f;
            track->i148 |= 1;
        } else {
            track->fEC = distance;
        }
    } else {
        track->fEC = distance;
    }
    if (track->iE8 != 0 && elapsed >= track->iE8) {
        track->iE8 = 0;
        track->i148 |= 0x80;
    }
    if (track->i148 & 0x80) {
        f32 s70;
        f32 l70;
        f32 c70;
        l70 = vec_length_xy(&track->vA0);
        c70 = track->pF0[6] * (1.2f / 60.0f);
        s70 = l70;
        if (c70 < l70) {
            s70 = c70;
        }
        approach_eased_speed(0.0f, &s70, 0.0f, track->pF0[9] * 1.44f, c70);
        if (s70 < 0.0f) {
            s70 = 0.0f;
        }
        set_vector_length_xy(&track->vA0, &track->vA0, s70);
        vec_add_ab(&track->v90, &track->v90, &track->vA0);
    } else if (track->i148 & 1) {
        f32 s74;
        seconds = elapsed - track->t[(track->idx + 1) % 2];
        seconds = seconds / (video_frame_seconds * 1000.0f);
        max_speed = track->pF0[6];
        vec_scale(&linear_term, &track->v30, seconds);
        vec_scale(&quadratic_term, &track->v40, seconds * 0.5f * seconds);
        vec_add_ba(&offset, &linear_term, &quadratic_term);
        vec_add_ba(&target, &track->q[(track->idx + 1) % 2], &offset);
        track->v90.z = 0.0f;
        target_z = target.z;
        target.z = 0.0f;
        speed = vec_length_xy(&track->vA0);
        max_speed = max_speed * (1.2f / 60.0f);
        s74 = speed;
        if (max_speed < speed) {
            s74 = max_speed;
        }
        vec_sub_ba(&error, &target, &track->v90);
        dist = vec_length(&error);
        approach_eased_speed(dist, &s74, accel * 1.44f, decel * 1.44f, max_speed);
        vec_set_length(&error, &error, s74);
        vec_add_ab(&track->v90, &track->v90, &error);
        dist = dist - s74;
        dist = fabs_asm(dist);
        if (dist < max_speed * 0.01f) {
            track->v90 = target;
        }
        track->v90.z = target_z;
    } else {
        f32 s78;
        seconds = elapsed - track->iF4;
        seconds = seconds / (video_frame_seconds * 1000.0f);
        max_speed = track->pF0[7];
        vec_scale(&linear_term, &track->v50, seconds);
        vec_scale(&quadratic_term, &track->v60, seconds * 0.5f * seconds);
        vec_add_ba(&offset, &linear_term, &quadratic_term);
        vec_add_ab(&target, &track->v70, &offset);
        track->v90.z = 0.0f;
        target_z = target.z;
        target.z = 0.0f;
        speed = vec_length_xy(&track->vA0);
        max_speed = max_speed * (1.2f / 60.0f);
        s78 = speed;
        if (max_speed < speed) {
            s78 = max_speed;
        }
        vec_sub_ba(&error, &target, &track->v90);
        dist = vec_length(&error);
        approach_eased_speed(dist, &s78, accel * 1.44f, decel * 1.44f, max_speed);
        vec_set_length(&error, &error, s78);
        vec_add_ab(&track->v90, &track->v90, &error);
        dist = dist - s78;
        dist = fabs_asm(dist);
        if (dist < max_speed * 0.01f) {
            track->v90 = target;
        }
        track->v90.z = target_z;
    }
    if (elapsed != track->iFC) {
        f32 inv;
        inv = 1.0f / ((f32)(elapsed - track->iFC) / (video_frame_seconds * 1000.0f));
        vec_sub_ab(&track->vA0, &old_position, &track->v90);
        vec_scale(&track->vA0, &track->vA0, inv);
        vec_sub_ba(&track->vB0, &old_velocity, &track->vA0);
        vec_scale(&track->vB0, &track->vB0, inv);
        track->iFC = elapsed;
    }
}
/* localdecomp:end func_L39_0061ED80 */

/* localdecomp:start func_L39_0061F3F0 */
#include "vu0.h"
typedef int Q_0061F3F0 __attribute__((mode(TI)));

typedef struct S_0061F3F0 {
    Q_0061F3F0 q00;
    Q_0061F3F0 q10;
    s32 i20;
    s32 i24;
    s32 i28;
    u8 pad2C[4];
    Q_0061F3F0 q30;
    Q_0061F3F0 q40;
    Q_0061F3F0 q50;
    Q_0061F3F0 q60;
    Q_0061F3F0 q70;
    Q_0061F3F0 q80;
    Q_0061F3F0 q90;
    Q_0061F3F0 qA0;
    Q_0061F3F0 qB0;
    u8 padC0[0x34];
    s32 iF4;
    s32 iF8;
    s32 iFC;
    u8 pad100[0x5C];
    s32 i15C;
    Q_0061F3F0 q160;
    Q_0061F3F0 q170;
    Q_0061F3F0 q180;
} S_0061F3F0;

extern s32 net_time[];
extern f32 video_frame_seconds;
extern void vec_scale(void *, void *, f32);

/* Moves a smoothing track's output straight to the position predicted from its start point,
   velocity and acceleration at the current time, and derives the output velocity and
   acceleration from that movement. */
void net_smooth_extrapolate(void *track_arg) {
    S_0061F3F0 *track = track_arg;
    s32 now = net_time[0];
    vu0_v4 old_position;
    vu0_v4 old_velocity;
    vu0_v4 linear_term;
    vu0_v4 quadratic_term;
    vu0_v4 offset;
    Q_0061F3F0 *velocity;
    f32 seconds;
    f32 per_second;

    if (now == track->iFC) {
        return;
    }
    if (track->i15C >= 0 && now >= track->i15C) {
        track->q180 = track->q170;
        track->q170 = track->q160;
        track->i15C = -1;
    }
    seconds = (f32)(now - track->iF4) / (video_frame_seconds * 1000.0f);
    old_position = *(vu0_v4 *)&track->q90;
    old_velocity = *(vu0_v4 *)&track->qA0;
    velocity = &track->qA0;
    vec_scale(&linear_term, &track->q30, seconds);
    vec_scale(&quadratic_term, &track->q40, 0.5f * seconds * seconds);
    vec_add_ba(&offset, &linear_term, &quadratic_term);
    {
        vu0_q b, p, a, r, q, d;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)&track->q70));
        __asm__("lqc2 %0, %1" : "=j"(p) : "m"(old_position));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(offset));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(b), "j"(a));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&track->q90) : "j"(r));
        seconds = (f32)(now - track->iFC) / (video_frame_seconds * 1000.0f);
        __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)&track->q90));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "j"(p), "j"(q));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)velocity) : "j"(d));
    }
    per_second = 1.0f / seconds;
    vec_scale(velocity, velocity, per_second);
    vec_sub_ba(&track->qB0, &old_velocity, velocity);
    vec_scale(&track->qB0, &track->qB0, per_second);
    track->iFC = now;
}
/* localdecomp:end func_L39_0061F3F0 */

/* localdecomp:start func_L39_0061F5A0 */
#include "vu0.h"

typedef struct S_0061F5A0 {
    vu0_q q00[2];
    s32 i20[2];
    s32 i28;
    u8 pad2C[4];
    vu0_q q30;
    vu0_q q40;
    vu0_q q50;
    vu0_q q60;
    vu0_q q70;
    vu0_q q80;
    vu0_q q90;
    u8 padA0[0x50];
    f32 *pF0;
    s32 iF4;
    s32 iF8;
    s32 iFC;
    u8 pad100[0x10];
    vu0_q q110[2];
    s32 i130[2];
    s32 i138;
    u8 pad13C[4];
    s32 i140;
    u8 pad144[4];
    s32 i148;
} S_0061F5A0;

extern f32 video_frame_seconds;
extern f32 vec_angle_at(vu0_q *, vu0_q *, vu0_q *);
extern void net_smooth_predict_linear(f32 *out, s32 *outi, s32 base, f32 *a, f32 *b, s32 *p1, s32 *p2, f32 unused, f32 minv);
extern void vec_scale(void *, void *, f32);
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
    older_time = &track->i20[track->i28];
    older = &track->q00[track->i28];
    newer = &track->q00[(track->i28 + 1) % 2];
    newer_time = &track->i20[(track->i28 + 1) % 2];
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
    straight = (track->i148 & 4) || angle < track->pF0[0];
    if (force == 0) {
        s32 pending = track->i148 & 0x40;
        if (pending || (straight && track->iFC < *newer_time)) {
            s32 i = track->i138;
            s32 *pending_times = track->i130;
            s32 n = other_slot_0061F5A0(i);
            if (!pending) {
                s32 *p;
                *(track->q110 + i) = *sample;
                p = &pending_times[track->i138];
                *p = time;
                track->i148 |= 0x40;
                track->i140 = *newer_time;
            } else {
                s32 *p;
                *(track->q110 + n) = *sample;
                p = &pending_times[(track->i138 + 1) % 2];
                *p = time;
            }
            return;
        }
    }
    if (force != 0) {
        s32 *pending_times = track->i130;
        s32 *time_a = &pending_times[track->i138];
        s32 *time_b = &pending_times[(track->i138 + 1) % 2];
        if (*time_a < *time_b) {
            f32 d2 = vec_angle_at(newer, sample, &track->q110[(track->i138 + 1) % 2]);
            if (!(track->i148 & 4) && track->pF0[0] <= d2) {
                s32 *p;
                *older = *newer;
                angle = d2;
                straight = 0;
                *newer = *sample;
                *sample = *(track->q110 + (track->i138 + 1) % 2);
                *older_time = *newer_time;
                *newer_time = t;
                p = &pending_times[(track->i138 + 1) % 2];
                t = *p;
                *p = 0;
                track->i148 &= ~0x40U;
            } else {
                track->i140 = t;
                track->i138 = (track->i138 + 1) % 2;
            }
        } else {
            track->i148 &= ~0x40U;
        }
    }
    track->q70 = track->q90;
    track->iF4 = track->iFC;
    if (straight) {
        f32 f;
        net_smooth_predict_linear((f32 *)&track->q80, &track->iF8, track->iFC, (f32 *)newer, (f32 *)sample, newer_time, &t, track->pF0[2], track->pF0[3]);
        f = 1.0f / ((f32)(t - *newer_time) / (video_frame_seconds * 1000.0f));
        vec_sub_ab(&track->q30, sample, newer);
        vec_scale(&track->q30, &track->q30, f);
        qzero(&track->q40);
    } else {
        quadratic_fit_derivatives((vu0_v4 *)&track->q30, (vu0_v4 *)&track->q40, (vu0_v4 *)older, (vu0_v4 *)newer, (vu0_v4 *)sample, older_time, newer_time, &t);
        tmp = *(vu0_v4 *)&track->q40;
        net_smooth_predict_quadratic((vu0_v4 *)&track->q80, &track->iF8, track->iFC, (vu0_v4 *)&track->q30, tmp, (vu0_v4 *)sample, *newer_time, t, track->pF0[4]);
    }
    if ((track->i148 & 2) || track->pF0[1] < angle) {
        track->i148 = (track->i148 & ~1U) | 0x10;
        vec_velocity_between(&track->q50, &track->q90, &track->q80, &track->iFC, &track->iF8);
        qzero(&track->q60);
    } else {
        vu0_q *a;
        vu0_q *b;
        s32 *time_a;
        s32 *time_b;
        if ((track->i148 & 1) && track->iFC < t) {
            track->i148 |= 0x20;
        }
        if (track->iFC > t) {
            a = newer;
            b = &track->q90;
            time_a = newer_time;
            time_b = &track->iFC;
        } else if (*older_time < track->iFC) {
            a = older;
            b = &track->q90;
            time_a = older_time;
            time_b = &track->iFC;
        } else {
            a = &track->q90;
            b = older;
            time_a = &track->iFC;
            time_b = older_time;
        }
        track->i148 &= ~1U;
        track->i148 &= ~0x10U;
        quadratic_fit_derivatives_mid((f32 *)&track->q50, (f32 *)&track->q60, (f32 *)a, (f32 *)b, (f32 *)&track->q80, time_a, time_b, &track->iF8);
        if (track->iFC <= *older_time) {
            vec_scale(&tmp, &track->q60, (f32)(*older_time - track->iFC) / (video_frame_seconds * 1000.0f));
            vec_sub_ab(&track->q50, &track->q50, &tmp);
        }
    }
    *older = *sample;
    *older_time = time;
    track->i28 = (track->i28 + 1) % 2;
}
/* localdecomp:end func_L39_0061F5A0 */

/* localdecomp:start func_L39_0061FBC8 */
#include "vu0.h"

extern f32 video_frame_seconds_0061FBC8;
extern f32 vec_angle_at_0061FBC8(u128_t *, u128_t *, u128_t *);
extern void quadratic_fit_derivatives_0061FBC8(u128_t *, u128_t *, u128_t *, u128_t *, u128_t *, s32 *, s32 *, s32 *);
extern void vec_scale(void *, void *, f32);

/* The simple form of adding a sample to a smoothing track: inserts the position into the
   two-sample history, recomputes velocity and acceleration, and snaps the output to the new
   position. */
void net_smooth_add_sample_snap(S_0061ECE0 *track, u128_t *sample, s32 time) {
    vu0_v4 swap;
    s32 slot, other, tmp;
    s32 *time_ptr;
    s32 *older_time, *newer_time;
    u128_t *older, *newer;
    f32 angle;

    if (time >> 9 != track->i158 >> 9 && track->i158 != -1 && (time & 0x1FF) < 0x100) {
        track->q160 = *sample;
        track->i15C = time + 0xF5;
    }
    slot = track->i28;
    time_ptr = &time;
    other = slot + 1;
    other %= 2;
    older_time = &track->i20 + slot;
    older = &track->q00 + slot;
    newer = &track->q00 + other;
    newer_time = &track->i20 + other;
    track->i158 = time;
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
    if ((track->i148 & 4) || angle < *track->pF0) {
        angle = 1.0f / ((f32)(time - *newer_time) / (video_frame_seconds_0061FBC8 * 1000.0f));
        vec_sub_ab(&track->q30, sample, newer);
        vec_scale(&track->q30, &track->q30, angle);
        qzero(&track->q40);
    } else {
        quadratic_fit_derivatives_0061FBC8(&track->q30, &track->q40, older, newer, sample, older_time, newer_time, time_ptr);
    }
    *older = *sample;
    *older_time = time;
    track->i28 = (track->i28 + 1) % 2;
    track->q70 = track->q90 = *sample;
    track->iFC = *time_ptr;
    track->iF4 = *time_ptr;
}
/* localdecomp:end func_L39_0061FBC8 */
