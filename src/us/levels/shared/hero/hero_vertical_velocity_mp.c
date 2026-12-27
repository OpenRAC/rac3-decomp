#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/hero_types.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} HeroVerticalVelocityVec4;
extern u8 hero_value_decode_table_us[];
extern s32 hero_pad_button_for_mp_us(s32, s32);

/* localdecomp:start func_L39_0062C118 */
#include "vu0.h"

typedef union Buf_0062E930 {
    u8 b[8];
    u32 w[2];
    u128_t q;
} Buf_0062E930;


typedef struct S_0062E930 {
    u8 pad0[0xA0];
    HeroVerticalVelocityVec4 position;
    u8 padB0[0x120 - 0xB0];
    HeroVerticalVelocityVec4 velocity;
    u8 pad130[0x2F0 - 0x130];
    s32 state_timer;
    u8 pad2F4[0x1440 - 0x2F4];
    HeroSpeedCurve seq;
    u8 pad1464[0x1470 - 0x1464];
    HeroVerticalVelocityVec4 start_position;
    u8 pad1480[0x14AC - 0x1480];
    u8 unk_14AC;
    u8 unk_14AD;
    u8 pad14AE[2];
    f32 max_fall_speed;
    u8 pad14B4[4];
    f32 jump_height;
    s16 takeoff_frame;
    u8 pad14BE[2];
    f32 pending_up_speed;
    f32 applied_up_speed;
    u8 pad14C8[0x1518 - 0x14C8];
    f32 jump_height_min;
    f32 jump_height_max;
    u8 pad1520[0x1528 - 0x1520];
    s16 jump_hold_frames;
    u8 pad152A[0x1530 - 0x152A];
    f32 gravity;
    u8 pad1534[0x19E4 - 0x1534];
    u8 state_handle;
    u8 pad19E5[0x2534 - 0x19E5];
    HeroPad *unk_2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 unk_2544;
} S_0062E930;

extern void hero_set_up_component_mp(HeroWallGravityView *, HeroVerticalVelocityVec4 *, HeroVerticalVelocityVec4 *, f32);
extern void hero_apply_gravity_mp(void *, HeroVerticalVelocityVec4 *, HeroVerticalVelocityVec4 *, f32);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern void hero_add_up_mp(void *, HeroVerticalVelocityVec4 *, HeroVerticalVelocityVec4 *, f32);
extern void approach_float_us(f32 *, f32, f32);

/* Updates the multiplayer hero's vertical velocity for the current state: applies gravity along
   the gravity mode's up axis, and runs the jump, where holding the jump button raises the target
   height and so adds upward speed. Some moves also add a per-frame speed curve from a segment
   table. */
void hero_vertical_velocity_mp_us(S_0062E930 *s) {
    Buf_0062E930 buf;
    u32 dec;
    s32 eq;

    {
    u8 *q = &s->state_handle;
    if (*q == 0) {
        dec = 0;
    } else {
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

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
        dec = b;
    }
    }
    eq = dec == 0x1B;
    if (!eq || s->state_timer >= 10) {
        if (s->state_timer < s->takeoff_frame) {
            hero_set_up_component_mp((HeroWallGravityView *)s, &s->velocity, &s->velocity, 0.0f);
            hero_apply_gravity_mp(s, &s->velocity, &s->velocity, 0.013333333656191826f);
        } else if (s->unk_14AC != 0) {
            hero_set_up_component_mp((HeroWallGravityView *)s, &s->velocity, &s->velocity, 0.0f);
            hero_apply_gravity_mp(s, &s->velocity, &s->velocity, 0.015000000596046448f);
        } else {
            f32 r;
            f32 lim;
            hero_apply_gravity_mp(s, &s->velocity, &s->velocity, s->gravity);
            r = hero_up_component_mp((u8 *)s, (f32 *)&s->velocity);
            lim = -s->max_fall_speed;
            if (r < lim) {
                r = lim;
            }
            hero_set_up_component_mp((HeroWallGravityView *)s, &s->velocity, &s->velocity, r);
        }
    }

    {
    u8 *q = &s->state_handle;
    if (*q == 0) {
        dec = 0;
    } else {
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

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
        dec = b;
    }
    }
    eq = dec == 0xE;
    if (eq) {
        f32 d;
        f32 lim;
        f32 r;
        HeroVerticalVelocityVec4 unused[2];

        vec_sub_ab(&buf, &s->position, &s->start_position);
        d = hero_up_component_mp((u8 *)s, (f32 *)&buf);
        lim = 0.11666667461395264f;
        if (2.1f < d) {
            lim = 0.05250000208616257f;
        } else if (1.7f < d) {
            lim = 0.08166667073965073f;
        }
        if (s->state_timer < 8) {
            r = hero_up_component_mp((u8 *)s, (f32 *)&s->velocity);
            if (r < lim) {
                approach_float_us(&r, lim, 0.0416666679084301f);
            }
            hero_set_up_component_mp((HeroWallGravityView *)s, &s->velocity, &s->velocity, r);
        }
    } else {
        s32 still = 0;
        if (s->pending_up_speed == 0.0f && s->applied_up_speed == 0.0f) {
            still = 1;
        }
        if ((s->unk_2534->unk_1A0 & hero_pad_button_for_mp_us(0x40, s->unk_2544)) != 0 || still != 0) {
            goto ramp;
        }
        {
        u8 *q = &s->state_handle;
        if (*q == 0) {
            dec = 0;
        } else {
                    u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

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
            dec = b;
        }
        }
        eq = dec == 0x12;
        if (eq) {
        ramp:
            if (s->jump_height < s->jump_height_max && s->jump_hold_frames >= s->state_timer) {
                f32 hi = s->jump_height_max;
                f32 v = s->jump_height + (hi - s->jump_height_min) / (f32)s->jump_hold_frames;
                s->jump_height = v;
                if (hi < v) {
                    s->jump_height = hi;
                }
                s->pending_up_speed = s->pending_up_speed + (sqrt_asm((s->jump_height + s->jump_height) * s->gravity) - s->applied_up_speed - s->pending_up_speed);
            }
        }
        if (s->state_timer >= s->takeoff_frame) {
            if (0.0f < s->pending_up_speed) {
                hero_add_up_mp(s, &s->velocity, &s->velocity, s->pending_up_speed);
                s->applied_up_speed = s->applied_up_speed + s->pending_up_speed;
                s->pending_up_speed = 0.0f;
            }
        }
        if (s->unk_14AD != 0 && s->state_timer >= s->seq.start && s->state_timer < s->seq.end) {
            HeroSpeedCurve *p = &s->seq;
            p->cnt++;
            while (p->idx == -1 || p->cnt >= p->arr[p->idx].n) {
                p->idx++;
                p->cnt = 0;
                if (p->arr[p->idx].unk_00 != -999999.0f) {
                    p->val = p->arr[p->idx].unk_00 * 0.00027777778450399637f;
                }
            }
            if (p->cnt > 0) {
                p->val += p->arr[p->idx].unk_04 * 0.00027777778450399637f;
            }
            hero_add_up_mp(s, &s->velocity, &s->velocity, p->val);
        }
    }
}
/* localdecomp:end func_L39_0062C118 */
