#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"

/*
 * NTSC-U version of `hero_eye_update_mp` in src/levels/shared/hero/hero_eye_height_set_mp.c: the
 * easing rates scaled for 60 Hz.
 */
/* localdecomp:start func_L39_00644368 */
#include "vu0.h"

extern u8 hero_value_decode_table_us[];

extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern f32 hero_up_component_mp(struct MpHero *, f32 *);
extern f32 vec_distance_us(void *, void *);
extern void approach_eased_us(void *, f32, f32, f32, f32, void *);
extern void vec_set_length_us(void *, s32, f32);

typedef union Buf_00644368 {
    u8 b[8];
    u32 w[2];
} Buf_00644368;

static __inline__ u32 Dec_00644368(u8 *q) {
    Buf_00644368 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

static __inline__ s32 DecEq_00644368(u8 *q, s32 v) {
    return Dec_00644368(q) == v;
}

/* eases the speed at 0x132C (rate at 0x1330) towards t, then the point at 0x1180 = direction * speed + 0xA0 */
static __inline__ void Move_00644368(struct MpHero *o, f32 t) {
    approach_eased_us(&o->look_eye_height, t, 0.00888888911f, 0.00888888911f, 1.06666672f, o->unk_1330);
    vec_set_length_us(&o->look_eye, o->unk_1288 + 0x20, o->look_eye_height);
    __asm__ __volatile__(
        "lqc2 $vf1, 0x1180(%0)\n"
        "lqc2 $vf2, 0xA0(%0)\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, 0x1180(%0)\n"
        : : "r"(o) : "memory");
}

/*
 * Eases the hero's eye height towards the value for the camera mode and state and puts the eye
 * point that far up from the hero. In lock-strafe jumps it can also take away vertical speed, and
 * it keeps the eye above the water in some states.
 */
void hero_eye_update_mp_us(struct MpHero *o) {
    f32 t;
    f32 d;

    if (o->look_eye_height == 0.0f) {
        o->look_eye_height = 1.15f;
    }
    if (o->look_cam_mode == 1) {
        t = 2.0f;
    } else {
        if (((DecEq_00644368(&o->state, 4) || DecEq_00644368(&o->state, 0x15)) && o->look_cam_mode == 2) ||
            o->unk_24FD != 0) {
            t = 0.6f;
        } else {
            t = 1.15f;
        }
        if (DecEq_00644368(o->state_type, 3)) {
            t = 1.75f;
        }
    }
    o->outside_push2 = o->outside_push;
    if (o->look_cam_mode == 1) {
        if (!DecEq_00644368(o->state_type, 4)) {
            o->unk_1334 = 0;
        } else if (!DecEq_00644368(&o->state, 0x83)) {
            if (o->ground_distance < 3.0f && o->unk_1334 == 0) {
                hero_set_up_component_mp(o, &o->outside_push2, &o->outside_push, 0.0f);
                o->look_eye_height -= hero_up_component_mp(o, &o->outside_push.x);
                d = vec_distance_us(&o->ground_point, &o->position);
                if (d > 1.0f) {
                    d = o->ground_distance;
                }
                t = 2.0f - d;
            } else {
                o->unk_1334 = 1;
            }
        } else {
            o->unk_1334 = 0;
        }
    }
    Move_00644368(o, t);
    if (DecEq_00644368(o->state_type, 0x19) || DecEq_00644368(&o->state, 0x68)) {
        f32 f = o->quicksand_height + 0.75f;
        if (o->look_eye.z < f) {
            o->look_eye.z = f;
        }
    }
}
/* localdecomp:end func_L39_00644368 */
