#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00638C28 (src/levels/shared/L39_00637D38.c): 4 -> 5; 6 -> 7; 7 -> 9 */
/* localdecomp:start func_L39_006363E0 */
/* Log: 00638C28 first draft differed only by xori vs compare: written as (Dec ^ 14) == 0 (same idiom as func_L39_0055AD78). */
typedef union Buf_00638C28 {
    u8 b[8];
    u32 w[2];
} Buf_00638C28;

typedef struct VT_00638C28 {
    u8 pad0[0x34];
    s32 (*f34)(void *, s32, s32, s32, s32);
} VT_00638C28;

typedef struct Aux_00638C28 {
    u8 pad0[0x1A0];
    s32 w1A0;
} Aux_00638C28;

typedef struct Self_00638C28 {
    u8 pad0[0x14];
    VT_00638C28 *vt;
    u8 pad18[0x2F0 - 0x18];
    s32 s2F0;
    u8 pad2F4[0x320 - 0x2F4];
    s16 h320;
    u8 pad322[0x19E4 - 0x322];
    u8 b19E4;
    u8 pad19E5[0x2534 - 0x19E5];
    Aux_00638C28 *p2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 s2544;
} Self_00638C28;

typedef struct Tab_00638C28 {
    u8 pad0[0xA4];
    u8 bA4[0x100];
} Tab_00638C28;

extern u8 hero_value_decode_table_us[];
extern Tab_00638C28 mp_player_settings_us;
extern s32 hero_push_direction_mp(void *);
extern s32 hero_flip_window_us(void *);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern s32 pad_pressed_together(s32, s32, s32, s32, void *);
extern s32 pad_pressed_within(s32, s32, void *, void *);

/* Checks hero attack options: returns 0 when the state is 14, else tests two button combinations
 * against the hero's pad and, on a match, starts state 0xB or 7 through the vtable and returns 1;
 * else 0. */
s32 hero_crouch_jump_check_mp(Self_00638C28 *s) {
    s32 a;
    s32 b;
    u8 *q;
    Buf_00638C28 buf;
    u32 r;
    u32 x;
    u32 y;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (s->h320 != 0) {
        return 1;
    }
    q = &s->b19E4;
    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        x = buf.w[0] ^ (u32)q;
        y = buf.w[1] ^ x;
        buf.w[0] = x;
        buf.w[1] = y;
        r = y;
    }
    if ((r ^ 14) == 0) {
        return 0;
    }
    a = hero_push_direction_mp(s);
    b = hero_flip_window_us(s);
    if ((s->p2534->w1A0 & hero_pad_button_for_mp_us(8, s->s2544)) != 0) {
        if (b > 0) {
            if (mp_player_settings_us.bA4[s->s2544] != 2 || (u32)(a - 2) >= 2) {
                if (pad_pressed_together(hero_pad_button_for_mp_us(0x40, s->s2544), 0x1F000, b + 5, b, s->p2534) != 0) {
                    s->vt->f34(s, 0xB, 1, 0, 1);
                    return 1;
                }
            }
        }
    }
    if (s->s2F0 >= 7) {
        if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->s2544), 9, 0, s->p2534) != 0) {
            s->vt->f34(s, 7, 1, 0, 1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006363E0 */
