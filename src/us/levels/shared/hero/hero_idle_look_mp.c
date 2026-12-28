#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"

extern u8 hero_value_decode_table_us[];
#include "vu0.h"

/* localdecomp:start func_L39_00639C20 */
typedef union Buf_0063C468 {
    u8 b[8];
    u32 w[2];
} Buf_0063C468;

extern void hero_fire_anim_pairs_clear_mp(struct HeroIdleLookRecord *);
extern void hero_neck_spring_set_gains_mp(struct HeroIdleLookRecord *, f32, f32);
extern void hero_waist_spring_set_gains_mp(struct HeroIdleLookRecord *, f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 timer_tick_us(void *);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 lerp_us(f32, f32, f32);

/* Reads the protected word of the handle (0 for an empty handle). */
static __inline__ u32 Dec_0063C468(u8 *q) {
    Buf_0063C468 buf;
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

/* Idle look-around: once the hero has idled a while in state 0, turns his head and chest at
   random intervals to a random direction, with narrower limits in animations 1 and 2. */
void hero_idle_look_mp_us(struct HeroIdleLookRecord *self) {
    s32 flag;
    s32 t;
    u8 *p;
    u8 c;
    f32 r;

    if (self->unk_324 < 0x14) {
        return;
    }
    if (self->firing != 0 || self->hand_gun_target != 0) {
        hero_fire_anim_pairs_clear_mp(self);
        hero_neck_spring_set_gains_mp(self, 0.03f, 0.2f);
        hero_waist_spring_set_gains_mp(self, 0.03f, 0.2f);
        self->idle_look_timer = rand_int_mp_us(0x5A, 0x78);
        self->timer = rand_int_mp_us(0x5A, 0x78);
        return;
    }
    flag = 1;
    t = -1;
    if (self->unk_474 == 2) {
        t = self->item_in_hand;
    }
    if (t == 1) {
        flag = 0;
    }
    if (Dec_0063C468(self->unk_19E4) != 0) {
        return;
    }
    p = self->body_moby;
    c = p[0x43];
    if (c >= 3) {
        return;
    }
    if (self->unk_2454 != 0) {
        return;
    }
    if ((u32)(c - 1) < 2) {
        self->idle_look_timer = rand_int_mp_us(0x28, 0x46);
    }
    if (timer_tick_us(&self->idle_look_timer)) {
        self->idle_look_pitch = -rand_range_mp_us(-DEG_TO_RAD(9.0f), DEG_TO_RAD(25.0f));
        if (self->wall_probe_distance < 1.5f) {
            self->idle_look_yaw = rand_range_signed_mp_us(DEG_TO_RAD(50.0f), DEG_TO_RAD(70.0f));
        } else {
            self->idle_look_yaw = rand_range_signed_mp_us(DEG_TO_RAD(20.0f), DEG_TO_RAD(57.0f));
        }
        r = rand_range_mp_us(0.0f, 1.0f);
        self->idle_look_rate = lerp_us(0.015f, 0.007f, r);
        self->idle_look_damping = lerp_us(0.29f, 0.3f, r);
        self->idle_look_timer = rand_int_mp_us(0x5A, 0xC8) + (s32)(r * 80.0f);
    }
    if ((u32)(((u8 *)self->body_moby)[0x43] - 1) < 2) {
        if (DEG_TO_RAD(20.0f) < self->idle_look_yaw) {
            self->idle_look_yaw = DEG_TO_RAD(20.0f);
        } else if (self->idle_look_yaw < -DEG_TO_RAD(20.0f)) {
            self->idle_look_yaw = -DEG_TO_RAD(20.0f);
        }
        if ((DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME) < self->idle_look_pitch) {
            self->idle_look_pitch = DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME;
        }
        if (self->idle_look_pitch < 0.0f) {
            self->idle_look_pitch = 0.0f;
        }
    }
    hero_neck_spring_set_gains_mp(self, self->idle_look_rate, self->idle_look_damping);
    self->unk_9D8 = self->idle_look_yaw;
    self->unk_9D4 = self->idle_look_pitch;
    if (flag) {
        hero_waist_spring_set_gains_mp(self, 0.008f, 0.3f);
        self->unk_878 = self->unk_9D8 * 0.52f;
        self->unk_874 = self->unk_9D4 * 0.55f;
    }
}
/* localdecomp:end func_L39_00639C20 */
