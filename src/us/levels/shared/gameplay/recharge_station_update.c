#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L40_00434240 */
typedef struct RechargeViewSphere {
    f32 x, y, z, w;
} __attribute__((aligned(16))) RechargeViewSphere;

typedef union Buf {
    u8 b[8];
    u32 w[2];
    f32 f[4];
} Buf;

typedef struct RechargeStationVars {
    f32 f0;
    f32 f4;
    s32 w8;
    u8 *p0C;
    u8 pad10[1];
    u8 b11;
    u8 pad12[0x30 - 0x12];
    f32 f30;
} RechargeStationVars;

typedef struct RechargeMatchSettings {
    u8 pad[0x190];
    s8 b190;
} RechargeMatchSettings;

__asm__(".extern D_L40_002417C0, 16");
extern RechargeMatchSettings *D_L40_002417C0;
extern s32 *D_L40_002412A0;
extern u8 scramble_table_us[];
extern u8 scramble_spare_key_us[];
__asm__(".extern D_L40_00248048, 16");
extern u32 scramble_key_multiplier_us;

extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 trigger_linked_light_enabled(void *);
extern void func_003BD360(void *);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern u8 *hero_local_get(s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 moby_state_entered(void *);
extern void draw_callback2_add(void *, void *);
extern f32 func_003BEBF8(void *, f32, f32);
extern void func_00389018(void *, s32, f32);
extern f32 func_003893C8(f32, f32);
extern void recharge_station_draw(u8 *);

static inline u8 Gt(f32 a, f32 b) {
    return (u8)(a > b);
}

static inline u8 Ne(f32 a, f32 b) {
    return (u8)(a != b);
}

static inline f32 SfGet(u8 *q) {
    Buf buf;
    s32 n, k, m, i;
    u8 *d;
    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = scramble_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
    return buf.f[1];
}

static inline void SfSet(u8 *q, f32 v) {
    u8 *hk = q;
    Buf buf;
    u32 key;
    s32 k, m, j, tt;
    u8 *d;
    if (*q == 0) {
        *q = ++scramble_table_us[0];
    } else {
        tt = *q;
        *q = scramble_spare_key_us[0];
        scramble_spare_key_us[0] = tt;
    }
    key = ((u32 *)scramble_table_us)[((u32)hk * scramble_key_multiplier_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.f[1] = v;
    buf.w[1] ^= key;
    m = *q + 1;
    d = buf.b;
    for (j = 0; j < 40; j += 5) {
        scramble_table_us[m + ((k + j) & 7) * 255] = *d++;
    }
}

void recharge_station_update(u8 *a0) {
    RechargeStationVars *s;
    RechargeViewSphere vec;
    s32 s5;
    s32 i;

    s = *(RechargeStationVars **)(a0 + 0x68);
    if (*(u16 *)(a0 + 0x96) < 0x7FFD) {
        *(u16 *)(a0 + 0x96) += 1;
    }
    vec = *(RechargeViewSphere *)(a0 + 0x10);
    vec.w = 2.0f;
    if (sphere_in_view_mp(&vec, 0, (f32)a0[0x30]) == -1) {
        s->w8 = 0;
        return;
    }
    s5 = trigger_linked_light_enabled(a0);
    switch (a0[0x20]) {
    case 0:
        if (D_L40_002417C0->b190 == 0) {
            func_003BD360(a0);
            return;
        }
        s->p0C = 0;
        if (s->b11 == 0) {
            joint_layer_hook(a0, 0, (u8 *)s + 0x10);
        }
        moby_set_state(a0, 1, -1);
    case 1:
        if (s->p0C != 0) {
            if (*(u8 **)(s->p0C + 0x2CC) != a0) {
                s->p0C = 0;
            }
        } else {
            for (i = 0; i < *D_L40_002412A0; i++) {
                u8 *t0 = hero_local_get(i);
                s32 ok;
                s32 t4;
                f32 zero;
                if (t0 != 0 && *(u8 **)(t0 + 0x2CC) == a0 && *(s16 *)(t0 + 0x2DE) == 0) {
                    f32 fa = SfGet(t0 + 0x2554);
                    f32 fb = SfGet(t0 + 0x2476);
                    ok = fb < fa;
                    if ((u8)ok && s5 != 0) {
                        if (s->w8 == 0) {
                            s32 arg = 0;
                            s->w8 = 1;
                            t4 = (s32)SfGet(t0 + 0x2554);
                            zero = 0.0f;
                            ok = SfGet(t0 + 0x2476) != zero;
                            if ((u8)ok) {
                                SfSet(t0 + 0x2476, (f32)t4);
                                *(s32 *)(t0 + 0x2514) = 360;
                            }
                            s->p0C = t0;
                            moby_play_sound_mp(arg, 0, a0);
                            moby_set_state(a0, 2, -1);
                            break;
                        }
                    } else {
                        s->w8 = 0;
                    }
                } else {
                    s->w8 = 0;
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(a0) != 0) {
            s->f0 = 0.0f;
        }
        if (s->f0 < 0.85f) {
            draw_callback2_add(recharge_station_draw, a0);
            func_003BEBF8(s, 0.85f, 0.0333333351f);
        } else {
            moby_set_state(a0, 1, -1);
        }
        break;
    }
    if (s5 != 0) {
        s->f30 = 1.0f;
    } else {
        s->f30 = 0.0f;
    }
    func_00389018((u8 *)s + 0x20, 2, s->f4);
    s->f4 = func_003893C8(s->f4, 0.0581776462f);
}
/* localdecomp:end func_L40_00434240 */
