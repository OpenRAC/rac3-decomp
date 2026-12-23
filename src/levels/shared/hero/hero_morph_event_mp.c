#include "common.h"

/* localdecomp:start func_L39_00620638 */
typedef int u128_00620638 __attribute__((mode(TI)));

typedef struct {
    u128_00620638 q[1];
} V4_00620638;

typedef struct {
    u8 pad0[0x34];
    s32 (*fn34)(void *, s32, s32, s32, s32);
} VT_00620638;

typedef struct {
    u8 pad0[0x68];
    u8 *p68;
} Obj58_00620638;

typedef struct {
    u8 pad0[0x27B];
    u8 b27B;
} Obj30_00620638;

typedef struct {
    u8 pad0[0x14];
    VT_00620638 *p14;
    u8 pad18[0xA0 - 0x18];
    V4_00620638 vA0;
    s32 wB0;
    s32 wB4;
    u8 padB8[0x19E4 - 0xB8];
    u8 b19E4;
    u8 b19E5;
    u8 b19E6;
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 b1A06;
    u8 pad1A07[0x1A0A - 0x1A07];
    u8 b1A0A;
    u8 pad1A0B[0x1A14 - 0x1A0B];
    u8 b1A14;
    u8 pad1A15[0x2450 - 0x1A15];
    s32 w2450;
    u8 pad2454[0x2458 - 0x2454];
    Obj58_00620638 *p2458;
    u8 pad245C[0x24C9 - 0x245C];
    u8 b24C9;
    u8 pad24CA[0x2524 - 0x24CA];
    void *p2524;
    u8 pad2528[0x2530 - 0x2528];
    Obj30_00620638 *p2530;
    u8 pad2534[0x2544 - 0x2534];
    s32 w2544;
} G_00620638;

typedef struct {
    u32 w0;
    u32 w4;
} R_00620638;

typedef union {
    u8 b[8];
    u32 w[2];
} Buf_00620638;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 pad4[4];
    u32 w8;
} Msg_00620638;

extern u8 D_L39_004997E0[];
typedef struct {
    u16 a;
    u16 b;
} Cnt_00620638;

typedef struct {
    u8 pad0[0x78];
    Cnt_00620638 t[8][9];
} Stats_00620638;

extern Stats_00620638 D_L39_00352940;
extern G_00620638 *D_L39_0024CE20[] __attribute__((section(".sdata")));
extern u8 *func_00382348(void *);
extern void func_L39_00662B18(void *, void *, s32);
extern void func_L01_00511158(void *, void *, void *, f32);
extern void func_L39_00629290(void *);
extern void func_L39_00628760(void *);
extern void func_L39_0057B4C0(s32, s32);
extern s32 func_L39_00648840(void *, s32);
extern void func_L39_00648960(void *, s32);
extern void *func_L39_0051DB38(void *, void *, s32);
extern void *func_L39_00556448(void *, void *, s32);
extern s32 func_L39_00672118(s32);
extern void func_L39_00629550(void *, void *);

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   D_L39_004997E0, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ u32 Dec_00620638(u8 *slot) {
    Buf_00620638 raw;
    u32 a;
    u32 b;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[column + ((phase + i) & 7) * 255];
    }
    a = raw.w[0] ^ (u32)slot;
    b = raw.w[1] ^ a;
    raw.w[0] = a;
    raw.w[1] = b;
    return b;
}

/* Handles a received hero event. Types 5 and 7 (probably the Morph-o-Ray) put a living hero into
   state 0x31 with a timed effect moby and count the death and the attacker's kill in the weapon
   statistics; types 6 and 8 end the effect with a result code. */
void func_L39_00620638(G_00620638 *hero, R_00620638 *event) {
    u8 attacker, delay_secs, result_a, result_b, result_c, result_d;
    u8 blocked;
    u8 *anim_block;
    s32 end_time;
    s32 weapon_slot;

    switch (event->w0 & 0xF) {
    case 5:
    case 7:
        if ((Dec_00620638(&hero->b19E6) ^ 0x14) == 0
            || (blocked = hero->p2530 != 0 ? (hero->p2530->b27B != 0 && (Dec_00620638(&hero->b19E4) ^ 0x31) == 0) : 0)) {
            return;
        }
        func_L39_00662B18(event, &attacker, 1);
        func_L39_00662B18(event, &delay_secs, 1);
        anim_block = func_00382348(hero->p2524);
        anim_block[0xE] = 3;
        if (hero->b1A14 != 0) {
            V4_00620638 saved_position = hero->vA0;
            func_L01_00511158(hero, &hero->vA0, &hero->vA0, 0.7f);
            func_L39_00629290(hero);
            hero->vA0 = saved_position;
        }
        func_L39_00628760(hero);
        hero->p14->fn34(hero, 0x31, 1, 0, 1);
        hero->p2530->b27B = 1;
        hero->b1A06 = 0;
        hero->w2450 = 0;
        if (hero->b1A14 != 0) {
            func_L39_0057B4C0(hero->b24C9, 1);
        }
        hero->b1A0A = 1;
        end_time = event->w4 + (event->w0 >> 13) + delay_secs * 1000;
        hero->wB0 = 0;
        hero->wB4 = 0;
        if ((event->w0 & 0xF) == 5) {
            if (func_L39_00648840(hero, 0x18) == 0) {
                func_L39_00648960(hero, 0x18);
            }
            hero->p2458 = func_L39_0051DB38(hero->p2524, hero, end_time);
        } else {
            if (func_L39_00648840(hero, 0x17) == 0) {
                func_L39_00648960(hero, 0x17);
            }
            hero->p2458 = func_L39_00556448(hero->p2524, hero, end_time);
        }
        anim_block = func_00382348(hero->p2524);
        if (anim_block != 0) {
            anim_block[0xE] = 3;
        }
        weapon_slot = func_L39_00672118(9);
        D_L39_00352940.t[hero->w2544][weapon_slot].b++;
        if (attacker != 0xFF) {
            G_00620638 *attacker_hero;
            D_L39_00352940.t[attacker][weapon_slot].a++;
            attacker_hero = D_L39_0024CE20[attacker];
            if (attacker_hero != 0 && attacker_hero->b1A14 != 0) {
                Msg_00620638 message;
                message.b1 = 0x39;
                message.b2 = hero->w2544;
                message.w8 = *(u32 *)attacker_hero;
                message.b0 = attacker_hero->w2544;
                message.b3 = 9;
                func_L39_00629550(attacker_hero, &message);
            }
        }
        break;
    case 6:
        func_L39_00662B18(event, &result_a, 1);
        func_L39_00662B18(event, &result_b, 1);
        anim_block = func_00382348(hero->p2524);
        if (anim_block != 0) {
            anim_block[0xE] = 1;
        }
        if (hero->p2458 != 0) {
            u8 *q = hero->p2458->p68;
            if (result_a) {
                *(s32 *)(q + 0x84) = 2;
            } else if (result_b) {
                *(s32 *)(q + 0x84) = 3;
            } else {
                *(s32 *)(q + 0x84) = 1;
            }
        }
        hero->p2458 = 0;
        break;
    case 8:
        func_L39_00662B18(event, &result_c, 1);
        func_L39_00662B18(event, &result_d, 1);
        anim_block = func_00382348(hero->p2524);
        if (anim_block != 0) {
            anim_block[0xE] = 1;
        }
        if (hero->p2458 != 0) {
            u8 *q = hero->p2458->p68;
            if (result_c) {
                *(s32 *)(q + 0x84) = 2;
            } else if (result_d) {
                *(s32 *)(q + 0x84) = 3;
            } else {
                *(s32 *)(q + 0x84) = 1;
            }
        }
        hero->p2458 = 0;
        break;
    }
}
/* localdecomp:end func_L39_00620638 */
