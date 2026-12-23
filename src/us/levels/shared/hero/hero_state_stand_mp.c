#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0064AA70 (src/levels/shared/L39_0064AA70.c) */
/* localdecomp:start func_L39_006481E0 */
#include "vu0.h"

typedef int u128_0064AA70 __attribute__((mode(TI)));

typedef union HeroValueDecodeBuffer {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} HeroValueDecodeBuffer;

typedef struct HeroVtable {
    u8 pad0[0x30];
    void (*fn30)(void *);
} HeroVtable;

typedef struct HeroStandMobyView {
    u8 pad0[0x41];
    u8 b41;
    u8 b42;
    u8 b43;
} HeroStandMobyView;

typedef struct MpStandSettingsView {
    u8 pad0[0xA4];
    u8 bA4[4];
} MpStandSettingsView;

extern MpStandSettingsView mp_player_settings_us;
extern u8 hero_value_decode_table_us[];
extern u8 hero_weapon_bits_decode_table_us[];
extern s32 hero_walk_anim_start_keyframes_us;

extern s32 hero_stop_at_ledge_mp(void *, f32, f32, f32);
extern s32 hero_stand_fire_anim_start_mp(void *);
extern void hero_stick_move_mp(void *, s32, f32);
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_anim_speed_to_frame_mp(void *, f32, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_decay_momentum_mp(void *, f32);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern void hero_wall_collide_mp(void *, s32);
extern void hero_slide_off_steep_mp(void *);

static inline u32 Dec_0064AA70(u8 *q) {
    HeroValueDecodeBuffer buf;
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

static inline s32 DecEq_0064AA70(u8 *q, s32 v) {
    return Dec_0064AA70(q) == v;
}

static inline s32 Busy_0064AA70(u8 *o) {
    return DecEq_0064AA70(o + 0x19E4, 1) || DecEq_0064AA70(o + 0x19E4, 0x1D) ||
           o[0x24FE] != 0 || o[0x2500] != 0;
}

static inline f32 DecF_0064AA70(u8 *q) {
    HeroValueDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0.0f;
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
    return buf.f[1];
}

static inline s32 DecFEq_0064AA70(u8 *q, f32 v) {
    return DecF_0064AA70(q) == v;
}

static inline u16 Dec2_0064AA70(u8 *q) {
    HeroValueDecodeBuffer buf;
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
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_weapon_bits_decode_table_us[((k + i) & 7) * 209 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

void hero_state_stand_mp(u8 *o) {
    f32 v;
    f32 s;
    s32 a;
    s32 r;
    u8 c;

    if (DecEq_0064AA70(o + 0x19E7, 0x76) && DecEq_0064AA70(o + 0x19E4, 0x90)) {
        (*(HeroVtable **)(o + 0x14))->fn30(o);
        return;
    }
    hero_stop_at_ledge_mp(o, 3.7f, 0.0f, 0.35f);
    if (mp_player_settings_us.bA4[*(s32 *)(o + 0x2544)] != 0 ||
        ((c = Busy_0064AA70(o)) != 0 && (o[0x1A0A] != 0 || o[0x1A14] == 0))) {
        *(u128_0064AA70 *)(o + 0xFC0) = *(u128_0064AA70 *)(o + 0x11A0);
        *(f32 *)(o + 0xFD0) = *(f32 *)(o + 0x11E0);
    } else if (*(s16 *)(o + 0x3E4) != 0) {
        *(u128_0064AA70 *)(o + 0xFC0) = *(u128_0064AA70 *)(o + 0x23C0);
        *(f32 *)(o + 0xFD0) = *(f32 *)(o + 0x23B8);
    } else {
        hero_stick_move_mp(o, 0, 1.0f);
    }
    if (DecEq_0064AA70(o + 0x19E4, 3)) {
        if (hero_stand_fire_anim_start_mp(o) != 0) {
            return;
        }
    }
    if (o[0x24FE] == 0 && *(s16 *)(o + 0x320) == 0) {
        if (DecEq_0064AA70(o + 0x19E4, 4) || DecEq_0064AA70(o + 0x19E4, 1) ||
            DecEq_0064AA70(o + 0x19E4, 0x1D) || o[0x24FD] != 0) {
            if (DecEq_0064AA70(o + 0x19E4, 4)) {
                hero_turn_towards_mp_us(o, 0, 0.002f, 0.07f, 0.11635529f);
            } else {
                hero_turn_towards_mp_us(o, 0, 0.037f, 0.13f, 0.20362175f);
            }
            v = *(f32 *)(o + 0xFD4);
            if (0.0058177644f < fabs_asm(v)) {
                a = v < 0.0f;
                if (DecEq_0064AA70(o + 0x19E4, 4) || o[0x24FD] != 0) {
                    a += 14;
                } else {
                    a = 3;
                }
                if ((*(HeroStandMobyView **)(o + 0x2524))->b43 != a &&
                    ((*(HeroStandMobyView **)(o + 0x2524))->b43 != 40 || 21.0f <= *(f32 *)(o + 0x628))) {
                    r = 8;
                    if (DecFEq_0064AA70(o + 0x2476, 1.0f)) {
                        r = 12;
                    }
                    if (DecEq_0064AA70(o + 0x19EA, 0x22) || DecEq_0064AA70(o + 0x19E7, 0x22)) {
                        r = 15;
                    }
                    if (DecEq_0064AA70(o + 0x19EA, 0x85) || DecEq_0064AA70(o + 0x19E7, 0x85)) {
                        r = 15;
                    }
                    if (DecEq_0064AA70(o + 0x19E7, 0x13)) {
                        r = 13;
                    }
                    if (DecEq_0064AA70(o + 0x19EA, 6) || DecEq_0064AA70(o + 0x19EA, 0x2C)) {
                        r = 18;
                    }
                    if (DecEq_0064AA70(o + 0x19EB, 4) && o[0x14AC] >= 6) {
                        r = 13;
                    }
                    if (a == 3) {
                        hero_anim_set_mp(o, 3, hero_walk_anim_start_keyframes_us, 0, r);
                    } else {
                        hero_anim_set_mp(o, a, 0, 0, r);
                    }
                    *(f32 *)(o + 0x610) = fabs_asm(*(f32 *)(o + 0xFD4)) / 0.055268764f;
                    if (*(f32 *)(o + 0x610) < 0.55f) {
                        *(f32 *)(o + 0x610) = 0.55f;
                    }
                    if (2.5f < *(f32 *)(o + 0x610)) {
                        *(f32 *)(o + 0x610) = 2.5f;
                    }
                }
            } else if (v == 0.0f && o[0x1A07] == 0) {
                if (DecEq_0064AA70(o + 0x19E4, 4) || o[0x24FD] != 0) {
                    a = 13;
                } else {
                    a = 0;
                }
                if ((*(HeroStandMobyView **)(o + 0x2524))->b43 != a) {
                    hero_anim_set_mp(o, a, 0, 0, 7.0f);
                }
            }
        }
    }
    *(s32 *)(o + 0xFB0) = 0;
    if (DecEq_0064AA70(o + 0x19E4, 3)) {
        f32 t = *(f32 *)(o + 0x1AC) + 1.0f;
        HeroStandMobyView *an;
        if (1.0f < t) {
            t = 1.0f;
        }
        s = t * 0.0075000003f;
        *(f32 *)(o + 0x2484) = s;
        an = *(HeroStandMobyView **)(o + 0x2524);
        if (an->b42 == an->b43) {
            f32 q = *(f32 *)(o + 0x1A4) / s;
            if (5.0f < q && (f32)an->b41 < 5.5f) {
                hero_anim_speed_to_frame_mp(o, 13.0f, q, 0.5f, -1.0f);
                if (1.1f < *(f32 *)(o + 0x610)) {
                    *(f32 *)(o + 0x610) = 1.1f;
                }
            } else if (6.5f < (f32)(*(HeroStandMobyView **)(o + 0x2524))->b41) {
                *(f32 *)(o + 0x610) = 1.0f;
            }
        }
    } else if (DecEq_0064AA70(o + 0x19E4, 4) || o[0x24FD] != 0) {
        s = 0.0075000003f;
    } else {
        s = 0.004916667f;
    }
    hero_approach_speed_mp(o, 0.0f, s);
    qzero(o + 0x120);
    hero_decay_momentum_mp(o, s);
    if (o[0x377] != 0 && (Dec2_0064AA70(o + 0x1A40) >> 14) & 1) {
        if (0.2f < *(f32 *)(o + 0x2AC)) {
            hero_apply_gravity_mp(o, o + 0x120, o + 0x150, 0.0061111115f);
            return;
        }
        hero_apply_gravity_mp(o, o + 0x120, o + 0x120, 0.015000001f);
        if (*(s32 *)(o + 0x2CC) != 0) {
            *(u128_0064AA70 *)(o + 0xA0) = *(u128_0064AA70 *)(o + 0x260);
            *(f32 *)(o + 0x2AC) = 0.0f;
            *(s16 *)(o + 0x2DE) = 0;
        }
        return;
    }
    hero_wall_collide_mp(o, 0);
    if (*(s16 *)(o + 0x2DE) != 0) {
        hero_apply_gravity_mp(o, o + 0x120, o + 0x160, 0.0069444445f);
        hero_slide_off_steep_mp(o);
    } else {
        hero_apply_gravity_mp(o, o + 0x120, o + 0x120, 0.015000001f);
    }
}
/* localdecomp:end func_L39_006481E0 */
