#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0061CC50 */
#include "vu0.h"


extern s32 net_time_us[];
extern f32 video_frame_seconds_us;
extern void vec_scale_us(void *, void *, f32);

/* Moves a smoothing track's output straight to the position predicted from its start point,
   velocity and acceleration at the current time, and derives the output velocity and acceleration
   from that movement. */
void net_smooth_extrapolate_us(void *arg) {
    NetSmoothExtrapolateView *s = arg;
    s32 now = net_time_us[0];
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 dv;
    vu0_v4 da;
    vu0_v4 sum;
    vu0_q *v;
    f32 dt;
    f32 inv;

    if (now == s->unk_FC) {
        return;
    }
    if (s->unk_15C >= 0 && now >= s->unk_15C) {
        s->unk_180 = s->unk_170;
        s->unk_170 = s->unk_160;
        s->unk_15C = -1;
    }
    dt = (f32)(now - s->unk_F4) / (video_frame_seconds_us * 1000.0f);
    pos = *(vu0_v4 *)&s->unk_90;
    vel = *(vu0_v4 *)&s->velocity;
    v = &s->velocity;
    vec_scale_us(&dv, &s->unk_30, dt);
    vec_scale_us(&da, &s->unk_40, 0.5f * dt * dt);
    vec_add_ba(&sum, &dv, &da);
    {
        vu0_q b, p, a, r, q, d;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)&s->unk_70));
        __asm__("lqc2 %0, %1" : "=j"(p) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(sum));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(b), "j"(a));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&s->unk_90) : "j"(r));
        dt = (f32)(now - s->unk_FC) / (video_frame_seconds_us * 1000.0f);
        __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)&s->unk_90));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "j"(p), "j"(q));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)v) : "j"(d));
    }
    inv = 1.0f / dt;
    vec_scale_us(v, v, inv);
    vec_sub_ba(&s->unk_B0, &vel, v);
    vec_scale_us(&s->unk_B0, &s->unk_B0, inv);
    s->unk_FC = now;
}
/* localdecomp:end func_L39_0061CC50 */
