#include "common.h"

/* declared by functions of L39_00634F38.c, which this file was cut from */
extern u8 D_L39_004997E0[];

/* localdecomp:start func_L39_00637310 */
extern u8 D_L39_004997E0[];
extern s32 D_001D5A18_sda;
extern s32 D_L39_00241128;

/* Reads the protected word whose one-byte handle is given: gathers its 8 scattered bytes from
   the pool D_L39_004997E0 and unmixes them with the handle's address. Returns 0 for an empty
   handle. */
static inline u32 Dec_00637310(u8 *handle) {
    u32 buf[2];
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = (u8 *)buf;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    buf[0] ^= (u32)handle;
    buf[1] ^= buf[0];
    return buf[1];
}

/* Same read as Dec_00637310, returning the protected word as a float (0.0 for an empty handle). */
static inline f32 DecFv_00637310(u8 *handle) {
    u32 buf[2];
    f32 value;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        value = 0.0f;
    } else {
        n = *handle;
        k = ((u32)handle - n) & 7;
        m = n + 1;
        dst = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)handle;
        buf[1] ^= buf[0];
        value = *(f32 *)&buf[1];
    }
    return value;
}

/* Probably decides whether the multiplayer hero may change to state new_state, returning 1 if
   so: states 0x39, 0x8E (or 0x90 with either as the byte at +0x19E7) single out 0x7A, 0x7E and
   0x76; state type 0x14 allows only 0x63, and only when a2 is 2; game modes 2 and 6 require a2
   to be 2; with zero health, state types 2 and 7 accept only a fixed list. */
s32 func_L39_00637310(u8 *hero, s32 new_state, s32 a2) {
    s32 special_exit = 0;
    s32 game_mode;
    s32 no_health;
    f32 zero;

    if ((Dec_00637310(hero + 0x19E4) ^ 0x39) == 0 || (Dec_00637310(hero + 0x19E4) ^ 0x8E) == 0 ||
        ((Dec_00637310(hero + 0x19E4) ^ 0x90) == 0 &&
         ((Dec_00637310(hero + 0x19E7) ^ 0x39) == 0 || (Dec_00637310(hero + 0x19E7) ^ 0x8E) == 0))) {
        if (new_state == 0x7A || new_state == 0x7E || new_state == 0x76) {
            special_exit = 1;
        }
    }
    if (!special_exit && (Dec_00637310(hero + 0x19E6) ^ 0x14) == 0) {
        s32 t;
        if (new_state != 0x63 || a2 != 2) return 0;
        t = D_L39_00241128;
        game_mode = t;
    } else {
        game_mode = D_001D5A18_sda;
    }
    if ((game_mode == 2 || game_mode == 6) && a2 != 2) return 0;
    if (special_exit) return 1;
    zero = 0.0f;
    no_health = DecFv_00637310(hero + 0x2476) == zero;
    if (!(u8)no_health) return 1;
    if ((Dec_00637310(hero + 0x19E6) ^ 2) == 0 || (Dec_00637310(hero + 0x19E6) ^ 7) == 0) {
        if (new_state != 6 && new_state != 0x39 && new_state != 0x76 && new_state != 0x7A && new_state != 0x7B && new_state != 0x7E &&
            new_state != 0x69 && new_state != 0x7F && new_state != 0x81 && new_state != 0x90) {
            return 0;
        }
        return 1;
    }
    return 1;
}
/* localdecomp:end func_L39_00637310 */

/* localdecomp:start func_L39_006378B0 */
#include "vu0.h"
typedef union { u8 b[8]; u32 w[2]; } Buf_006378B0;
typedef struct {
    u8 p0[0xA8];
    f32 fA8;
    u8 p1[0x2C0 - 0xAC];
    f32 f2C0;
    u8 p2[0x2F0 - 0x2C4];
    s32 w2F0;
    u8 p3[0x13E0 - 0x2F4];
    f32 f13E0;
    f32 f13E4;
    u8 p4[4];
    f32 f13EC;
    f32 f13F0;
    u8 p5[0x19E4 - 0x13F4];
    u8 b19E4;
    u8 p6[3];
    u8 b19E8;
    u8 p7[2];
    u8 b19EB;
} S_006378B0;
extern u8 D_L39_004997E0[];
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_L01_004482A0(f32 *, f32 *, f32, f32, f32, f32);

/* the protected-byte decode the original inlined at each read (func_L39_00636F30 has it expanded) */
static __inline__ u32 decode_006378B0(u8 *handle) {
    Buf_006378B0 buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;
    u32 a;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* Updates the multiplayer hero's height: a vertical offset (+0x13E0) with its rate (+0x13E4) is
   damped and added to an eased copy of the ground height (+0x13EC), and the result, lowered by
   0.12, becomes his z (+0xA8). Probably a floating or bobbing motion. */
void func_L39_006378B0(S_006378B0 *hero) {
    f32 rate;
    f32 offset;

    if (hero->w2F0 >= 9 || hero->f13E0 < 0.0f
        || (decode_006378B0(&hero->b19E8) ^ 0x11) == 0
        || (decode_006378B0(&hero->b19EB) ^ 0x11) == 0
        || (decode_006378B0(&hero->b19E4) ^ 0x90) == 0) {
        offset = hero->f13E0;
        rate = hero->f13E4;
        rate = rate - (offset * 0.0072000003f + rate * 0.054000005f);
        hero->f13E4 = rate;
        if (fabs_asm(offset) < 0.001f) {
            if (rate < 0.0001f) hero->f13E4 = 0.0f;
        }
    }
    hero->f13E0 = hero->f13E0 + hero->f13E4;
    if ((decode_006378B0(&hero->b19E4) ^ 0x35) == 0 && hero->f13E0 > 0.0f) {
        if (hero->f13E4 > 0.0f) hero->f13E4 = 0.0f;
        func_003C4138(&hero->f13E0, 0.0f, 0.014f);
    }
    if ((decode_006378B0(&hero->b19E4) ^ 0x7E) != 0) {
        if ((decode_006378B0(&hero->b19E4) ^ 0x90) != 0) {
            func_L01_004482A0(&hero->f13EC, &hero->f13F0, hero->f2C0, 0.03888f, 0.43200004f, 0.0f);
        }
    }
    hero->fA8 = hero->f13EC + -0.12f + hero->f13E0;
}
/* localdecomp:end func_L39_006378B0 */
