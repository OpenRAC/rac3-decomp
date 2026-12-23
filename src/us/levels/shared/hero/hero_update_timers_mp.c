#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00624658 (src/levels/shared/L39_00624658.c): 0.1 -> 0.0833333; 0.2 -> 0.166667; 0.08 -> 0.0666667; 9 -> 11; 0.34 -> 0.283333; 0.002 -> 0.00166667; 0.02 -> 0.0166667 */
extern u8 hero_value_decode_table_us[];
extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_00621E80 */
#include "vu0.h"

typedef union HeroValueDecodeBuffer {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    s16 s[4];
    f32 f[2];
} HeroValueDecodeBuffer;

typedef int Q_00624658 __attribute__((mode(TI)));

extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;

extern void hero_orientation_update_mp(u8 *);
extern s32 func_003883C8(void *);
extern s32 timer_tick_seconds(void *);
extern s32 func_00388398(void *);
extern void hero_nametags_queue_mp(u8 *);
extern u8 *moby_get_guber(void *);
extern void func_003BFAF8(void *, void *, void *, void *);
extern void func_003888C8(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 mp_profile_flag_test_us(void *, s32);
extern void help_show_mp_us(void *, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388770(void *);
extern void hero_push_off_point_mp_us(u8 *);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void hero_die_mp(void *, s32);

static inline void Prep_00624658(u8 *q) {
    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        s32 t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
}

static inline void Set16_00624658(u8 *q, s16 v) {
    u8 *hk = q;
    HeroValueDecodeBuffer buf;
    u32 key = 0;
    s32 k = 0;
    s32 m = 0;
    s32 i;
    u8 *d = 0;

    Prep_00624658(q);
    k = ((u32)q - *q) & 7;
    buf.h[2] = v;
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

static inline u16 Dec16_00624658(u8 *q) {
    HeroValueDecodeBuffer buf;
    u32 a = 0;
    u32 b = 0;
    s32 n = 0;
    s32 k = 0;
    s32 m = 0;
    s32 i;
    u8 *d = 0;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

static inline u8 DecB_00624658(u8 *q) {
    HeroValueDecodeBuffer buf;
    u32 a = 0;
    u32 b = 0;
    s32 n = 0;
    s32 k = 0;
    s32 m = 0;
    s32 i;
    u8 *d = 0;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.b[4];
}

static inline u32 Dec32_00624658(u8 *q) {
    HeroValueDecodeBuffer buf;
    u32 a = 0;
    s32 n = 0;
    s32 k = 0;
    s32 m = 0;
    s32 i;
    u8 *d = 0;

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
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

static inline s32 Get16_00624658(u8 *q) {
    return (s16)Dec16_00624658(q);
}

static inline void Sub16_00624658(u8 *q, s32 d) {
    s32 v = Get16_00624658(q) - d;
    Set16_00624658(q, v);
}


void hero_update_timers_mp(void *arg0) {
    u8 *g = arg0;

    if (DecB_00624658(g + 0x1A18) == 0) {
        hero_orientation_update_mp(g);
    }
    (*(s32 *)(g + 0x2F0))++;
    (*(s32 *)(g + 0x2F4))++;
    (*(s32 *)(g + 0x2F8))++;
    (*(s32 *)(g + 0x2FC))++;
    (*(u16 *)(g + 0x31E))++;
    func_003883C8(g + 0x320);
    if (Get16_00624658(g + 0x311) > 0) {
        Sub16_00624658(g + 0x311, 1);
    } else {
        Set16_00624658(g + 0x311, 0);
    }
    func_003883C8(g + 0x30A);
    if (Get16_00624658(g + 0x31B) > 0) {
        Sub16_00624658(g + 0x31B, 1);
    } else {
        Set16_00624658(g + 0x31B, 0);
    }
    func_003883C8(g + 0x308);
    func_003883C8(g + 0x332);
    if (Get16_00624658(g + 0x313) > 0) {
        Sub16_00624658(g + 0x313, 1);
    } else {
        Set16_00624658(g + 0x313, 0);
    }
    timer_tick_seconds(g + 0x328);
    func_003883C8(g + 0x32C);
    func_003883C8(g + 0x334);
    if (Get16_00624658(g + 0x316) > 0) {
        Sub16_00624658(g + 0x316, 1);
    } else {
        Set16_00624658(g + 0x316, 0);
    }
    func_003883C8(g + 0x336);
    if (Get16_00624658(g + 0x318) > 0) {
        Sub16_00624658(g + 0x318, 1);
    } else {
        Set16_00624658(g + 0x318, 0);
    }
    if (Get16_00624658(g + 0x314) > 0) {
        Sub16_00624658(g + 0x314, 1);
    } else {
        Set16_00624658(g + 0x314, 0);
    }
    func_003883C8(g + 0x32E);
    func_003883C8(g + 0x33E);
    func_003883C8(g + 0x340);
    func_003883C8(g + 0x342);
    if (Get16_00624658(g + 0x31A) > 0) {
        Sub16_00624658(g + 0x31A, 1);
    } else {
        Set16_00624658(g + 0x31A, 0);
    }
    if (Get16_00624658(g + 0x312) > 0) {
        Sub16_00624658(g + 0x312, 1);
    } else {
        Set16_00624658(g + 0x312, 0);
    }
    func_003883C8(g + 0x348);
    func_003883C8(g + 0x34A);
    func_00388398(g + 0x35C);
    func_00388398(g + 0x360);
    if ((Dec32_00624658(g + 0x19E6) ^ 0x14) != 0 && (Dec32_00624658(g + 0x19E4) ^ 0x7A) != 0) {
        (*(s32 *)(g + 0x350))++;
    } else {
        *(s32 *)(g + 0x350) = 0;
    }
    hero_nametags_queue_mp(g);
    if (g[0x1A07] != 0) {
        (*(s32 *)(g + 0x30C))++;
    } else {
        *(s32 *)(g + 0x30C) = 0;
    }
    {
        u8 *p = *(u8 **)(g + 0x1FC);
        if (p != 0 && *(s16 *)(p + 0xAA) == 0x107C &&
            (*(s32 *)(g + 0x360) == 0 || *(u8 **)(g + 0x2578) != p)) {
            u8 *o = moby_get_guber(p);
            f32 a = fabs_asm(*(f32 *)(o + 0x310));
            if (0.0833333358f < a) {
                f32 v[4] __attribute__((aligned(16)));
                void *t;
                f32 s;
                vec_sub_ba(v, g + 0xA0, p + 0x10);
                func_003BFAF8(p, v, v, 0);
                *(s32 *)&v[0] = 0;
                s = (v[1] < v[0]) ? -1.0f : 1.0f;
                v[1] = s;
                v[2] = v[0];
                func_003888C8(v, v, p + 0xC0);
                func_00388830(v, v, 0.166666672f);
                v[2] = 0.0666666701f;
                t = 0;
                if (*(u8 **)(o + 0x2D8) != 0) {
                    t = *(void **)(*(u8 **)(o + 0x2D8) + 0x2524);
                }
                if (*(s32 *)(g + 0x2D0) >= 11 &&
                    (*(u8 **)(g + 0x2CC) == 0 || *(s16 *)(*(u8 **)(g + 0x2CC) + 0xAA) != 0x107C) &&
                    0.283333361f < *(f32 *)(o + 0x310)) {
                    Set16_00624658(g + 0x313, 1000);
                    damage_queue_add(*(void **)(g + 0x2524), t, 8, g + 0x1D0, v, 20.0f);
                } else {
                    s = a / 0.283333361f;
                    if (1.0f < s) {
                        s = 1.0f;
                    }
                    damage_queue_add(*(void **)(g + 0x2524), t, 1, g + 0x1D0, v, s * 4.0f + 2.0f);
                }
            }
        }
    }
    if (g[0x1A06] == 1 && mp_profile_flag_test_us(g, 0xB) == 0) {
        help_show_mp_us(g, 0xB);
    }
    if (g[0x1A06] != 0 && Dec32_00624658(g + 0x19E6) == 0 && *(s32 *)(g + 0x2D0) != 0 &&
        *(f32 *)(g + 0x1A0) < 0.00166666682f && *(f32 *)(g + 0x1B4) < 0.00166666682f) {
        *(Q_00624658 *)(g + 0xA0) = *(Q_00624658 *)(g + 0x100);
    }
    if ((*(s16 *)(g + 0x3E4) != 0 ||
         (*(s32 *)(g + 0x1310) == 1 && pad_pressed_within(0x28, 2, 0, *(s32 *)(g + 0x2534)) != 0 &&
          hero_held_item_mp(g) != 10)) &&
        (Dec32_00624658(g + 0x19E4) ^ 0x10) != 0) {
        *(s32 *)(g + 0x324) = 0;
    } else {
        (*(s32 *)(g + 0x324))++;
    }
    if (*(s16 *)(g + 0x2DE) != 0 && hero_up_component_mp(g, (f32 *)(g + 0x120)) < 0.0f) {
        if (*(s32 *)(g + 0x234C) == 0x20) {
            f32 sum[4] __attribute__((aligned(16)));
            s32 i;
            s32 n = 8;
            qzero(sum);

            for (i = 0; i < n; i++) {
                f32 d[4] __attribute__((aligned(16)));
                s32 j0 = (*(s32 *)(g + 0x2348) - i + 31) % 32;
                s32 j1 = (*(s32 *)(g + 0x2348) - i + 30) % 32;
                vec_sub_ab(d, g + 0x1DC0 + j0 * 16, g + 0x1DC0 + j1 * 16);
                vec_add_ab(sum, sum, d);
            }
            func_003886E8(sum, sum, 1.0f / n);
            if (func_00388770(sum) < 0.0166666675f) {
                (*(u16 *)(g + 0x330))++;
            } else {
                *(u16 *)(g + 0x330) = 0;
            }
        }
    } else {
        *(u16 *)(g + 0x330) = 0;
    }
    hero_push_off_point_mp_us(g);
    hero_point_local_mp(g, (f32 *)(g + 0xE0), 1, 0.0f, 0.0f, 0.7f);
    if (*(f32 *)(g + 0xA8) < 1.0f) {
        (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(g + 0x14) + 0x34))(g, 0x76, 1, 0, 1);
        hero_die_mp(g, 0);
    }
}
/* localdecomp:end func_L39_00621E80 */
