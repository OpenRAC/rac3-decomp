#include "common.h"

/* declared by functions of L39_00621600.c, which this file was cut from */
extern u8 D_L39_004997E0[];

/* localdecomp:start func_L39_00621D30 */
/* Clears the two words at +0x1094 and the four pairs at +0x10B4 (16 bytes apart) of the hero. */
void func_L39_00621D30(void *hero) {
    s32 remaining;
    void *entry;

    *(s32 *)((u8 *)hero + 0x1094) = 0;
    remaining = 3;
    *(s32 *)((u8 *)hero + 0x1098) = 0;
    entry = hero;
    do {
        *(s32 *)((u8 *)entry + 0x10B4) = 0;
        remaining -= 1;
        *(s32 *)((u8 *)entry + 0x10B8) = 0;
        entry += 0x10;
    } while (remaining >= 0);
}
/* localdecomp:end func_L39_00621D30 */

/* localdecomp:start func_L39_00621D60 */
typedef struct {
    u8 pad0[0xB];
    s8 bB;
    s16 h0C;
    s16 h0E;
    s16 h10;
    u8 pad12[0x20 - 0x12];
    u8 b20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} E_00621D60;

typedef struct {
    u8 pad0[8];
    f32 f8;
} N_00621D60;

typedef struct {
    u8 pad0[0x474];
    s32 f474;
    s32 f478;
    u8 pad47C[0x748 - 0x47C];
    N_00621D60 *f748[2];
    s32 f750;
    s32 f754;
    u8 pad758[0x10A0 - 0x758];
    s32 f10A0;
    u8 pad10A4[0x19E6 - 0x10A4];
    u8 b19E6;
    u8 pad19E7[0x1A05 - 0x19E7];
    u8 b1A05;
    u8 pad1A06;
    u8 b1A07;
    u8 b1A08;
    u8 pad1A09[0x1A17 - 0x1A09];
    u8 b1A17;
    u8 pad1A18[0x2448 - 0x1A18];
    s32 f2448;
    s32 f244C;
    u8 pad2450[0x24FD - 0x2450];
    u8 b24FD;
    u8 pad24FE[0x2524 - 0x24FE];
    s32 f2524;
    u8 pad2528[0x2580 - 0x2528];
    u8 b2580[1];
} O_00621D60;

typedef union {
    u32 w[2];
    u8 b[8];
} B_00621D60;

extern E_00621D60 D_L39_0049C890_00621D60[];
extern u8 D_L39_004997E0[];
extern s32 D_L39_002460E8[] __attribute__((section(".sdata")));

extern s32 func_L39_00648AE0(u8 *, s32);
extern void func_L39_00621D30(void *);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L39_0062B4A8(void *, s32, s32, s32, f32);
extern void func_L01_00439D70(s32, void *);
extern N_00621D60 *func_L39_005AAD08(s32, s32, void *, s32);
extern void func_L01_0043A1E8(s32, void *, s32, s32, s32, s32);

/* the weapon table entry of idx (its upgraded row when func_L39_00648AE0 says so) */
static __inline__ E_00621D60 *ent_00621D60(O_00621D60 *hero, s32 item) {
    if (func_L39_00648AE0((u8 *)hero, item)) {
        return &D_L39_0049C890_00621D60[((E_00621D60 *)((u8 *)D_L39_0049C890_00621D60 + (item << 7)))->b21];
    }
    return (E_00621D60 *)((u8 *)D_L39_0049C890_00621D60 + (item << 7));
}

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   D_L39_004997E0, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ u32 Dec_00621D60(u8 *slot) {
    B_00621D60 raw;
    u8 *dst;
    s32 value;
    long t;
    s32 i;

    t = *slot;
    if (t == 0) {
        value = 0;
    } else {
        s32 column;
        s32 phase;
        s32 index = *slot;
        column = index + 1;
        phase = ((s32)slot - index) & 7;
        dst = raw.b;
        for (i = 0; i < 40; i += 5) {
            *dst++ = D_L39_004997E0[column + ((phase + i) & 7) * 255];
        }
        raw.w[0] ^= (u32)slot;
        raw.w[1] ^= raw.w[0];
        value = raw.w[1];
    }
    return value;
}

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   D_L39_004997E0, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ u32 DecB_00621D60(u8 *slot) {
    B_00621D60 raw;
    u32 value;

    if (*slot == 0) {
        value = 0;
    } else {
        s32 index = *slot;
        s32 column = index + 1;
        s32 phase = ((s32)slot - index) & 7;
        u8 *dst = raw.b;
        s32 i;
        for (i = 0; i < 40; i += 5) {
            *dst++ = D_L39_004997E0[column + ((phase + i) & 7) * 255];
        }
        raw.w[0] ^= (u32)slot;
        raw.w[1] ^= raw.w[0];
        value = raw.w[1];
    }
    return value;
}

/* Reads a protected byte: the byte at `slot` picks a slot in the scattered table D_L39_004997E0,
   whose bytes are gathered and unscrambled with a key made from the byte's address. A slot of 0
   reads as 0. */
static __inline__ u32 DecC_00621D60(u8 *slot) {
    B_00621D60 raw;
    u32 value;

    if (*slot == 0) {
        value = 0;
    } else {
        u32 aa;
        u32 bb;
        s32 index = *slot;
        s32 column = index + 1;
        s32 phase = ((u32)slot - index) & 7;
        u8 *dst = raw.b;
        s32 i;
        for (i = 0; i < 24; i += 3) {
            *dst++ = D_L39_004997E0[column + ((phase + i) & 7) * 255];
        }
        aa = raw.w[0] ^ (u32)slot;
        bb = raw.w[1] ^ aa;
        raw.w[0] = aa;
        raw.w[1] = (bb >> 16) / (((bb ^ (bb >> 16)) << 16) + 1);
        value = raw.b[4];
    }
    return value;
}

/* Starts the firing animation of an item (-1 means the held one) from its weapon table row: on
   the whole body when the hero is standing freely, otherwise layered on the upper body, on a
   second layer too for one item kind. */
void func_L39_00621D60(void *self, s32 item) {
    O_00621D60 *hero = self;
    s32 start_frame;
    s32 state2;
    s32 state;
    s32 blend;
    s32 layer_blend;
    s32 body_sequence;
    s32 layer_sequence;
    s32 i;

    if (item == -1) {
        s32 r;
        if (hero->f474 == 2) {
            r = hero->f478;
        } else {
            r = -1;
        }
        item = r;
    }
    if (item == -1 || item == 0) {
        return;
    }
    hero->f244C = item;
    body_sequence = ent_00621D60(hero, item)->h0C;
    layer_sequence = ent_00621D60(hero, item)->h0E;
    state2 = Dec_00621D60((u8 *)hero + 0x19E6);
    if ((state2 ^ 0xC) == 0 || hero->b24FD != 0) {
        layer_sequence = ent_00621D60(hero, item)->h10;
    }
    hero->b1A05 = ent_00621D60(hero, item)->b20;
    hero->b1A07 = 1;
    start_frame = 0;
    blend = -1;
    if (ent_00621D60(hero, item)->bB == 0) {
        blend = 7;
        start_frame = 7;
    } else if (body_sequence == 0x2E || item == 2) {
        blend = 2;
    } else if (item == 1) {
        blend = 4;
    }
    layer_blend = blend;
    if (blend < 0) {
        layer_blend = 9;
    }
    func_L39_00621D30(hero);
    hero->f10A0 = func_L39_005B43C8(0x4B, 0x64);
    state = DecB_00621D60((u8 *)hero + 0x19E6);
    if (state == 0 && hero->b1A08 == 0 && hero->b24FD == 0) {
        hero->f2448 = body_sequence;
        func_L39_0062B4A8(hero, body_sequence, start_frame, 0, (f32)blend);
        hero->f754 = 1;
        return;
    }
    if (layer_sequence == -1) {
        for (i = 0; i < 2; i++) {
            if (hero->f748[i] != 0) {
                func_L01_00439D70(hero->f2524, &hero->f748[i]);
            }
        }
        return;
    }
    for (i = 0; i < 2; i++) {
        N_00621D60 *layer;
        if (i == 1) {
            if ((DecC_00621D60(&hero->b1A17) ^ 2) != 0) {
                return;
            }
        }
        if (hero->f748[i] != 0) {
            func_L01_00439D70(hero->f2524, &hero->f748[i]);
        }
        layer = func_L39_005AAD08(hero->f2524, D_L39_002460E8[i], &hero->b2580[i * 0x3C0], 0x3C0);
        hero->f748[i] = layer;
        if (layer != 0) {
            hero->f2448 = layer_sequence;
            hero->f754 = 0;
            layer->f8 = 1.0f;
            func_L01_0043A1E8(hero->f2524, layer, hero->f2448, 0, layer_blend, 1);
        }
    }
}
/* localdecomp:end func_L39_00621D60 */

/* localdecomp:start func_L39_00622288 */
typedef struct {
    u8 pad0[0x43];
    u8 b43;
} Obj2524_00622288;

typedef struct {
    u8 pad0[0x748];
    s32 s748;
    u8 pad74C[8];
    s32 s754;
    u8 pad758[0x19E4 - 0x758];
    u8 b19E4;
    u8 pad19E5[0x1A05 - 0x19E5];
    u8 b1A05;
    u8 pad1A06;
    u8 b1A07;
    u8 pad1A08[0x2448 - 0x1A08];
    s32 s2448;
    u8 pad244C[0x2524 - 0x244C];
    Obj2524_00622288 *p2524;
} Self_00622288;

extern u8 D_L39_004997E0[];
extern void func_L39_0062B4A8(void *, s32, s32, s32, f32);
extern s32 func_L39_006223B0(u8 *, s32);

/* Ends a firing animation: clears its flags, marks the layer (+0x754) when one is playing, and
   otherwise, if the body is still in the firing sequence and in state 0, returns it to its idle
   sequence. */
void func_L39_00622288(Self_00622288 *hero) {
    u32 raw[2];
    u8 *slot;
    u8 *dst;
    u32 state;
    s32 index, phase, column, i;
    long t;

    if (hero->b1A07 != 0) {
        if (hero->s2448 == 0x32 && hero->s748 != 0) {
            return;
        }
        hero->b1A07 = 0;
        hero->b1A05 = 0;
        if (hero->s748 != 0) {
            hero->s754 = 1;
        } else {
            slot = &hero->b19E4;
            state = 0;
            t = *slot;
            if (t != 0) {
                index = *slot;
                phase = ((u32)slot - index) & 7;
                column = index + 1;
                dst = (u8 *)raw;
                for (i = 0; i < 40; i += 5) {
                    *dst++ = D_L39_004997E0[column + ((phase + i) & 7) * 255];
                }
                raw[0] ^= (u32)slot;
                raw[1] ^= raw[0];
                state = raw[1];
            }
            if (state == 0 && hero->p2524->b43 == hero->s2448) {
                func_L39_0062B4A8(hero, func_L39_006223B0((u8 *)hero, 0), 0, 0, -2.0f);
            }
        }
        hero->b1A07 = 0;
        hero->b1A05 = 0;
    }
}
/* localdecomp:end func_L39_00622288 */

/* localdecomp:start func_L39_006223B0 */
typedef struct {
    u8 pad0[12];
    s16 h12;
    u8 pad1[33 - 14];
    s8 b33;
    u8 pad2[128 - 34];
} Ent_0061FC10;
extern Ent_0061FC10 D_L39_0049C890[];
extern s32 func_L39_00648AE0(u8 *, s32);
/* When `active` is set and a firing animation is on the body, returns the held item's body
   sequence from its weapon table row; otherwise 0. */
s32 func_L39_006223B0(u8 *hero, s32 active) {
    s32 item;
    Ent_0061FC10 *row;
    if (active != 0) {
        if (hero[6661] == 0) return 0;
        if (hero[6664] != 0) return 0;
        item = -1;
        if (*(s32 *)(hero + 1140) == 2) item = *(s32 *)(hero + 1144);
        if (item == -1) return 0;
        if (func_L39_00648AE0(hero, item)) {
            row = &D_L39_0049C890[D_L39_0049C890[item].b33];
        } else {
            row = &D_L39_0049C890[item];
        }
        return row->h12;
    }
    return 0;
}
/* localdecomp:end func_L39_006223B0 */
