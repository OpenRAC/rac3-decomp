#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"

/*
 * NTSC-U version of `net_smooth_update` in src/levels/shared/network/net_smooth_reset.c: the
 * speeds lose PAL's 1.44 factor and the frame time is 1.0f / 60.0f instead of 1.2f / 60.0f.
 */

/* localdecomp:start func_L39_0061C608 */
#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 unk_00[0x128];
    /* 0x128 */ s32 unk_128;
} T_0061ED80;

extern T_0061ED80 D_001A5CD0_0061ED80;
extern f32 video_frame_seconds_us;

/* Advances a position smoothing track by one frame. Takes a new received position (`sample`, sent
   at `*sample_time`) when there is one, then moves the output towards where the track says it
   should be, with limited speed and acceleration, and updates its velocity and acceleration. */
void net_smooth_update_us(NetSmoothTrack *k, vu0_q *vec, s32 *tp) {
    extern void net_smooth_add_sample();
    extern f32 vec_distance_us(void *, void *);
    extern f32 vec_length_us(void *);
    extern f32 vec_length_xy_us(void *);
    extern void set_vector_length_xy_us(void *, void *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern void approach_eased_speed_us(f32, f32 *, f32, f32, f32);
    vu0_v4 *pA;
    vu0_v4 old90;
    vu0_v4 oldA0;
    vu0_v4 p20;
    vu0_v4 p30;
    vu0_v4 p40;
    vu0_v4 p50;
    vu0_v4 p60;
    s32 now;
    f32 d;
    f32 fa;
    f32 fb;
    f32 len;
    f32 cap;
    f32 dist;
    f32 tt;
    f32 z;

    fa = k->unk_F0[8];
    fb = k->unk_F0[9];
    if (k->unk_15C >= 0 && D_001A5CD0_0061ED80.unk_128 >= k->unk_15C) {
        k->unk_180 = k->unk_170;
        k->unk_170 = k->unk_160;
        k->unk_15C = -1;
    }
    if (vec != 0) {
        if ((*tp >> 9) != (k->unk_158 >> 9) && k->unk_158 != -1 && (*tp & 0x1FF) < 0x100) {
            k->unk_160 = *(vu0_v4 *)vec;
            k->unk_15C = *tp + 0xF5;
        }
        k->unk_158 = *tp;
        k->unk_E8 = 0;
        k->unk_148 &= ~0x80U;
        net_smooth_add_sample(k, vec, *tp, 0);
    }
    now = D_001A5CD0_0061ED80.unk_128 - k->unk_144;
    if ((k->unk_148 & 0x40) && now >= k->unk_140) {
        k->unk_E8 = 0;
        k->unk_148 &= ~0x80U;
        net_smooth_add_sample(k, &k->unk_110[k->pend_index], k->pend[k->pend_index], 1);
    }
    old90 = k->unk_90;
    pA = &k->velocity;
    oldA0 = *pA;
    d = vec_distance_us(&k->unk_80, &k->unk_90);
    if (now < k->unk_F8) {
        k->distance = d;
    } else if (((u8)k->unk_148 ^ 1) & 1) {
        if (d < 0.2f || (0.0f < k->distance && k->distance < d && k->distance < vec_length_us(&k->velocity))) {
            k->distance = 0.0f;
            k->unk_148 |= 1;
        } else {
            k->distance = d;
        }
    } else {
        k->distance = d;
    }
    if (k->unk_E8 != 0 && now >= k->unk_E8) {
        k->unk_E8 = 0;
        k->unk_148 |= 0x80;
    }
    if (k->unk_148 & 0x80) {
        f32 s70;
        f32 l70;
        f32 c70;
        l70 = vec_length_xy_us(&k->velocity);
        c70 = k->unk_F0[6] * (1.0f / 60.0f);
        s70 = l70;
        if (c70 < l70) {
            s70 = c70;
        }
        approach_eased_speed_us(0.0f, &s70, 0.0f, k->unk_F0[9], c70);
        if (s70 < 0.0f) {
            s70 = 0.0f;
        }
        set_vector_length_xy_us(&k->velocity, &k->velocity, s70);
        vec_add_ab(&k->unk_90, &k->unk_90, &k->velocity);
    } else if (k->unk_148 & 1) {
        f32 s74;
        tt = now - k->t[(k->idx + 1) % 2];
        tt = tt / (video_frame_seconds_us * 1000.0f);
        cap = k->unk_F0[6];
        fe_func_0038CE20(&p20, &k->unk_30, tt);
        fe_func_0038CE20(&p30, &k->unk_40, tt * 0.5f * tt);
        vec_add_ba(&p40, &p20, &p30);
        vec_add_ba(&p50, &k->q[(k->idx + 1) % 2], &p40);
        k->unk_90.z = 0.0f;
        z = p50.z;
        p50.z = 0.0f;
        len = vec_length_xy_us(&k->velocity);
        cap = cap * (1.0f / 60.0f);
        s74 = len;
        if (cap < len) {
            s74 = cap;
        }
        vec_sub_ba(&p60, &p50, &k->unk_90);
        dist = vec_length_us(&p60);
        approach_eased_speed_us(dist, &s74, fa, fb, cap);
        vec_set_length_us(&p60, &p60, s74);
        vec_add_ab(&k->unk_90, &k->unk_90, &p60);
        dist = dist - s74;
        dist = fabs_asm(dist);
        if (!(dist < cap * 0.01f)) {
        } else {
            k->unk_90 = p50;
        }
        k->unk_90.z = z;
    } else {
        f32 s78;
        tt = now - k->unk_F4;
        tt = tt / (video_frame_seconds_us * 1000.0f);
        cap = k->unk_F0[7];
        fe_func_0038CE20(&p20, &k->unk_50, tt);
        fe_func_0038CE20(&p30, &k->unk_60, tt * 0.5f * tt);
        vec_add_ba(&p40, &p20, &p30);
        vec_add_ab(&p50, &k->unk_70, &p40);
        k->unk_90.z = 0.0f;
        z = p50.z;
        p50.z = 0.0f;
        len = vec_length_xy_us(&k->velocity);
        cap = cap * (1.0f / 60.0f);
        s78 = len;
        if (cap < len) {
            s78 = cap;
        }
        vec_sub_ba(&p60, &p50, &k->unk_90);
        dist = vec_length_us(&p60);
        approach_eased_speed_us(dist, &s78, fa, fb, cap);
        vec_set_length_us(&p60, &p60, s78);
        vec_add_ab(&k->unk_90, &k->unk_90, &p60);
        dist = dist - s78;
        dist = fabs_asm(dist);
        if (dist < cap * 0.01f) {
            k->unk_90 = p50;
        }
        k->unk_90.z = z;
    }
    if (now != k->elapsed) {
        f32 inv;
        inv = 1.0f / ((f32)(now - k->elapsed) / (video_frame_seconds_us * 1000.0f));
        vec_sub_ab(&k->velocity, &old90, &k->unk_90);
        fe_func_0038CE20(&k->velocity, &k->velocity, inv);
        vec_sub_ba(&k->unk_B0, &oldA0, &k->velocity);
        fe_func_0038CE20(&k->unk_B0, &k->unk_B0, inv);
        k->elapsed = now;
    }
}
/* localdecomp:end func_L39_0061C608 */
