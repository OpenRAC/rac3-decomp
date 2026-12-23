#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 b0C;
    u8 b0D;
    u8 b0E;
} S_006618D8;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x128 - 8];
    s32 w128;
    u8 pad12C[0x170 - 0x12C];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} S_1A5CD0_006618D8;

/* localdecomp:start func_L39_0065D0A0 */
typedef struct VT_0065D0A0 {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} VT_0065D0A0;

typedef struct Aux_0065D0A0 {
    u8 pad0[0x1A0];
    u32 w1A0;
    u32 w1A4;
} Aux_0065D0A0;

typedef struct Obj450_0065D0A0 {
    u8 pad0[0x20];
    u8 b20;
} Obj450_0065D0A0;

typedef struct Obj2524_0065D0A0 {
    u8 pad0[0x43];
    u8 b43;
} Obj2524_0065D0A0;

typedef struct Rec_0065D0A0 {
    u8 pad0[0xC];
    s32 i0C;
    s32 i10;
    u8 pad14[0x18];
} Rec_0065D0A0;

typedef union Buf_0065D0A0 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_0065D0A0;

typedef struct Self_0065D0A0 {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ VT_0065D0A0 *vt;
    /* 0x018 */ u8 pad18[0xE0 - 0x18];
    /* 0x0E0 */ u8 unkE0[0x2AC - 0xE0];
    /* 0x2AC */ f32 f2AC;
    /* 0x2B0 */ u8 pad2B0[0x2D0 - 0x2B0];
    /* 0x2D0 */ s32 s2D0;
    /* 0x2D4 */ u8 pad2D4[4];
    /* 0x2D8 */ s16 h2D8;
    /* 0x2DA */ u8 pad2DA[4];
    /* 0x2DE */ s16 h2DE;
    /* 0x2E0 */ u8 pad2E0[0x2F0 - 0x2E0];
    /* 0x2F0 */ s32 state_timer;
    /* 0x2F4 */ u8 pad2F4[0x320 - 0x2F4];
    /* 0x320 */ s16 h320;
    /* 0x322 */ u8 pad322[0x332 - 0x322];
    /* 0x332 */ s16 h332;
    /* 0x334 */ u8 pad334[4];
    /* 0x338 */ unsigned long q338;
    /* 0x340 */ u8 pad340[0x378 - 0x340];
    /* 0x378 */ u8 b378;
    /* 0x379 */ u8 pad379[0x450 - 0x379];
    /* 0x450 */ Obj450_0065D0A0 *weapon_moby;
    /* 0x454 */ u8 pad454[0x460 - 0x454];
    /* 0x460 */ s32 s460;
    /* 0x464 */ u8 pad464[0x46A - 0x464];
    /* 0x46A */ u8 b46A;
    /* 0x46B */ u8 pad46B[0x470 - 0x46B];
    /* 0x470 */ s32 s470;
    /* 0x474 */ s32 s474;
    /* 0x478 */ s32 weapon_id;
    /* 0x47C */ u8 pad47C[0x61C - 0x47C];
    /* 0x61C */ s32 s61C;
    /* 0x620 */ u8 pad620[8];
    /* 0x628 */ f32 f628;
    /* 0x62C */ u8 pad62C[0x730 - 0x62C];
    /* 0x730 */ u8 unk730[0x748 - 0x730];
    /* 0x748 */ s32 s748;
    /* 0x74C */ u8 pad74C[8];
    /* 0x754 */ s32 s754;
    /* 0x758 */ u8 pad758[0x107C - 0x758];
    /* 0x107C */ s16 h107C;
    /* 0x107E */ u8 pad107E[0x1310 - 0x107E];
    /* 0x1310 */ s32 s1310;
    /* 0x1314 */ u8 pad1314[0x14AC - 0x1314];
    /* 0x14AC */ u8 b14AC;
    /* 0x14AD */ u8 pad14AD;
    /* 0x14AE */ u8 b14AE;
    /* 0x14AF */ u8 pad14AF[0x14E4 - 0x14AF];
    /* 0x14E4 */ s32 s14E4;
    /* 0x14E8 */ u8 pad14E8[0x15EE - 0x14E8];
    /* 0x15EE */ u8 b15EE;
    /* 0x15EF */ u8 pad15EF[0x18D4 - 0x15EF];
    /* 0x18D4 */ s32 s18D4;
    /* 0x18D8 */ u8 pad18D8[0x18F0 - 0x18D8];
    /* 0x18F0 */ f32 f18F0;
    /* 0x18F4 */ u8 pad18F4[0x19E4 - 0x18F4];
    /* 0x19E4 */ u8 state;
    /* 0x19E5 */ u8 pad19E5;
    /* 0x19E6 */ u8 state_type;
    /* 0x19E7 */ u8 pad19E7[0x1A05 - 0x19E7];
    /* 0x1A05 */ u8 b1A05;
    /* 0x1A06 */ u8 pad1A06;
    /* 0x1A07 */ u8 b1A07;
    /* 0x1A08 */ u8 pad1A08[0x1A0C - 0x1A08];
    /* 0x1A0C */ u8 b1A0C;
    /* 0x1A0D */ u8 b1A0D;
    /* 0x1A0E */ u8 pad1A0E[0x1A14 - 0x1A0E];
    /* 0x1A14 */ u8 b1A14;
    /* 0x1A15 */ u8 pad1A15[0x1A40 - 0x1A15];
    /* 0x1A40 */ u8 b1A40;
    /* 0x1A41 */ u8 pad1A41[0x2448 - 0x1A41];
    /* 0x2448 */ s32 s2448;
    /* 0x244C */ u8 pad244C[0x2468 - 0x244C];
    /* 0x2468 */ f32 f2468;
    /* 0x246C */ u8 pad246C[0x24A0 - 0x246C];
    /* 0x24A0 */ s16 h24A0;
    /* 0x24A2 */ u8 pad24A2[0x24FE - 0x24A2];
    /* 0x24FE */ u8 b24FE;
    /* 0x24FF */ u8 b24FF;
    /* 0x2500 */ u8 b2500;
    /* 0x2501 */ u8 pad2501[0x251C - 0x2501];
    /* 0x251C */ s32 s251C;
    /* 0x2520 */ u8 pad2520[4];
    /* 0x2524 */ Obj2524_0065D0A0 *p2524;
    /* 0x2528 */ u8 pad2528[0x2534 - 0x2528];
    /* 0x2534 */ Aux_0065D0A0 *pad;
    /* 0x2538 */ u8 pad2538[0x2544 - 0x2538];
    /* 0x2544 */ s32 player;
} Self_0065D0A0;

typedef struct Glob_0065D0A0 {
    u8 pad0[0xA4];
    u8 bA4[4];
} Glob_0065D0A0;

extern Glob_0065D0A0 D_001A5810;
extern u8 D_L39_004997E0[];
extern u8 D_L39_00483A00[];
extern Rec_0065D0A0 D_L39_0047A8A8[];

extern s32 func_L01_004606E8(s32, s32, void *, void *);
extern s32 func_L39_005C42E8(s32, s32);
extern s32 func_L39_0063BDE0(void *, void *);
extern void func_L39_0063D240(void *, s32);
extern void func_L39_0062B4A8(void *, s32, s32, s32, f32);
extern s32 func_L39_006223B0(void *, s32);
extern s32 func_L39_00673160(void *, s32, s32, s32);
extern void func_L39_00621D60(void *, s32);
extern void func_L39_005F33E0(s32, s32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_0038CB00(void *);

/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static inline u32 Dec_0065D0A0(u8 *scrambled) {
    Buf_0065D0A0 work;
    u32 a;
    u32 b;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = work.w[0] ^ (u32)scrambled;
    b = work.w[1] ^ a;
    work.w[0] = a;
    work.w[1] = b;
    return b;
}

/* Returns 1 when the scrambled value at scrambled decodes to value. */
static inline s32 DecEq_0065D0A0(u8 *scrambled, s32 value) {
    return Dec_0065D0A0(scrambled) == value;
}

/* Returns nonzero while the hero is in state 1 or 0x1D, or has either of the flags at +0x24FE
   and +0x2500 set. */
static inline s32 Busy_0065D0A0(Self_0065D0A0 *hero) {
    return DecEq_0065D0A0(&hero->state, 1) || DecEq_0065D0A0(&hero->state, 0x1D) ||
           hero->b24FE != 0 || hero->b2500 != 0;
}

/* Decodes the scrambled 16-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static inline u16 Dec2_0065D0A0(u8 *scrambled) {
    Buf_0065D0A0 work;
    u32 a;
    u32 b;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        *out_byte++ = D_L39_00483A00[((k + i) & 7) * 209 + m];
    }
    a = work.w[0] ^ (u32)scrambled;
    b = work.w[1] ^ a;
    work.w[0] = a;
    work.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return work.h[2];
}

/* Turns attack button presses into hero state changes, according to the weapon in the first hand
   slot (ids 10, 11, 6 and 12 are handled) and the hero's current state and state type. Returns 1
   if the state timer was reset, which means a new state started. */
s32 func_L39_0065D0A0(Self_0065D0A0 *hero) {
    s32 fire_buttons;
    s32 out;
    s32 start_timer;
    s32 weapon_id;
    s32 result;
    Rec_0065D0A0 *rec;
    Obj450_0065D0A0 *weapon_moby;
    u8 f;
    u8 c16;
    u16 owned_weapons;

    if (hero->b1A0C != 0) {
        if (hero->weapon_id != 10 || hero->h2D8 != 1) {
            return 0;
        }
    }
    if (hero->weapon_moby == 0) {
        return 0;
    }
    if (hero->b46A != 0) {
        return 0;
    }
    if (hero->s474 != 2) {
        return 0;
    }
    weapon_id = hero->weapon_id;
    fire_buttons = hero->s460;
    if (D_001A5810.bA4[hero->player] != 0) {
        if (fire_buttons & 0x20) {
            fire_buttons |= 8;
        }
    }
    start_timer = hero->state_timer;
    switch (weapon_id) {
    case 10:
        if (hero->b378 != 0) {
            break;
        }
        if (DecEq_0065D0A0(&hero->state_type, 0) || DecEq_0065D0A0(&hero->state_type, 1) ||
            (DecEq_0065D0A0(&hero->state_type, 4) && hero->b14AC != 0)) {
            if (func_L01_004606E8(fire_buttons, 8, &out, hero->pad) == 0) {
                break;
            }
            if (hero->h320 != 0) {
                break;
            }
            weapon_moby = hero->weapon_moby;
            if (weapon_moby == 0) {
                break;
            }
            if (func_L39_0063BDE0(hero, weapon_moby) == 0) {
                break;
            }
            if (weapon_moby->b20 != 0) {
                break;
            }
            if (hero->b24FE != 0) {
                break;
            }
            if ((hero->pad->w1A0 & func_L39_005C42E8(8, hero->player)) != 0 ||
                ((f = Busy_0065D0A0(hero)) != 0 &&
                 (hero->state_timer >= 0x12 || D_001A5810.bA4[hero->player] == 1))) {
                c16 = 0;
                f = Busy_0065D0A0(hero);
                if (f != 0) {
                    if (hero->state_timer >= 0x12 || hero->s1310 == 1) {
                        c16 = 1;
                    }
                }
                if (c16 == 0 || hero->b1A14 == 0) {
                    if (hero->s251C != 0) {
                        func_L39_0063D240(hero, 0);
                    } else {
                        hero->vt->fn34(hero, 0x15, 1, 0, 1);
                    }
                } else {
                    func_L39_0062B4A8(hero, 0x1A, 0, 0, 2.0f);
                }
                hero->b24FE = c16;
            } else {
                hero->vt->fn34(hero, 0x13, 1, 0, 1);
            }
            break;
        }
        if ((DecEq_0065D0A0(&hero->state, 7) || DecEq_0065D0A0(&hero->state, 9) ||
             DecEq_0065D0A0(&hero->state, 8) || DecEq_0065D0A0(&hero->state, 6) ||
             (DecEq_0065D0A0(&hero->state, 0xE) && 32.0f < hero->f628) ||
             (DecEq_0065D0A0(&hero->state, 0xB) && hero->s14E4 != 3 && 18.0f < hero->f628) ||
             (DecEq_0065D0A0(&hero->state, 0xB) && hero->s14E4 == 3 && 20.0f < hero->f628) ||
             DecEq_0065D0A0(&hero->state, 0x2C) || DecEq_0065D0A0(&hero->state, 0x11)) &&
            hero->state_timer >= 9) {
            s32 window_frames = 12;
            if (DecEq_0065D0A0(&hero->state, 0xB) || DecEq_0065D0A0(&hero->state, 0xE)) {
                window_frames = 15;
            }
            if (func_L01_004606E8(fire_buttons, window_frames, 0, hero->pad) == 0) {
                break;
            }
            if ((hero->b14AE == 0 ? 0.1f < hero->f2AC : 0.57f < hero->f2AC) ||
                (DecEq_0065D0A0(&hero->state, 8) && 0.57f < hero->f2AC)) {
                hero->vt->fn34(hero, 0x14, 1, 0, 1);
            } else {
                hero->vt->fn34(hero, 0x13, 1, 0, 1);
            }
            break;
        }
        if (!DecEq_0065D0A0(&hero->state_type, 6)) {
            break;
        }
        rec = &D_L39_0047A8A8[hero->h107C];
        if (DecEq_0065D0A0(&hero->state, 0x15) && hero->state_timer >= 0x1A && hero->b46A == 0 &&
            hero->s61C == 0 && (f32)rec->i10 <= hero->f628 &&
            (hero->pad->w1A0 & func_L39_005C42E8(8, hero->player)) &&
            func_L01_004606E8(fire_buttons, 0xC, 0, hero->pad) != 0) {
            if (hero->s251C != 0) {
                func_L39_0063D240(hero, 0);
            } else {
                hero->vt->fn34(hero, 0x15, 1, 0, 1);
            }
            break;
        }
        if (hero->s61C != 0) {
            break;
        }
        if (hero->b46A != 0) {
            break;
        }
        if (!((f32)rec->i10 <= hero->f628)) {
            break;
        }
        {
            s32 lvl = ((s32)hero->f628 - rec->i0C) * 2;
            s32 press_window = lvl > 0 ? lvl : 1;
            if (press_window >= 13) {
                press_window = 12;
            }
            if (func_L01_004606E8(fire_buttons, press_window, 0, hero->pad) == 0) {
                break;
            }
        }
        if ((hero->pad->w1A0 & func_L39_005C42E8(8, hero->player)) != 0) {
            if (hero->s251C != 0) {
                func_L39_0063D240(hero, 0);
            } else {
                hero->vt->fn34(hero, 0x15, 1, 0, 1);
            }
        } else {
            hero->vt->fn34(hero, 0x13, 1, 0, 1);
        }
        break;
    case 11: {
        s32 window = 4;
        if (hero->h2DE != 0) {
            window = 7;
        }
        if (DecEq_0065D0A0(&hero->state_type, 0) || DecEq_0065D0A0(&hero->state_type, 1) ||
            DecEq_0065D0A0(&hero->state_type, 0xC) || DecEq_0065D0A0(&hero->state_type, 4) ||
            DecEq_0065D0A0(&hero->state_type, 2) || DecEq_0065D0A0(&hero->state_type, 0x1E) ||
            DecEq_0065D0A0(&hero->state_type, 5) || DecEq_0065D0A0(&hero->state, 0x1D) ||
            DecEq_0065D0A0(&hero->state, 0x7D) || hero->b24FE != 0) {
            if (func_L01_004606E8(fire_buttons, window, 0, hero->pad) == 0) {
                if ((hero->pad->w1A0 & fire_buttons) == 0) {
                    break;
                }
                if (hero->s470 < 0xD) {
                    break;
                }
            }
            if (hero->b15EE == 0) {
                break;
            }
            if (hero->h332 != 0) {
                break;
            }
            if (DecEq_0065D0A0(&hero->state, 0x2B)) {
                break;
            }
            hero->vt->fn34(hero, 0x2B, 1, 0, 1);
        }
        break;
    }
    case 6:
    case 12:
        if ((DecEq_0065D0A0(&hero->state, 0x22) || hero->b1A07 != 0) && hero->b24FF == 0 &&
            hero->f18F0 != 0.0f) {
            if (func_003D3CB0(&hero->f18F0, hero->unk730, 0x22, 0, 0) != 0) {
                if (func_003D3CB0(hero->unkE0, hero->unk730, 2, 0, 0) != 0) {
                    if (DecEq_0065D0A0(&hero->state, 0x22)) {
                        hero->vt->fn34(hero, 0, 1, 0, 1);
                    } else {
                        if (hero->s748 != 0) {
                            hero->s754 = 1;
                        } else if (DecEq_0065D0A0(&hero->state, 0) &&
                                   hero->p2524->b43 == hero->s2448) {
                            func_L39_0062B4A8(hero, func_L39_006223B0(hero, 0), 0, 0, -2.0f);
                        }
                        hero->b1A07 = 0;
                        hero->b1A05 = 0;
                    }
                    hero->b1A0D = 0;
                    hero->b24FF = 1;
                }
            }
        } else {
            hero->b24FF = 0;
        }
        if (DecEq_0065D0A0(&hero->state, 0x1D)) {
            break;
        }
        if (hero->b24FE != 0) {
            break;
        }
        if (hero->b1A07 != 0) {
            break;
        }
        if (DecEq_0065D0A0(&hero->state, 0x22)) {
            break;
        }
        result = func_L39_00673160(&hero->b1A40, 0, 1, 0);
        if (result == 8) {
            if (DecEq_0065D0A0(&hero->state_type, 0xC) || DecEq_0065D0A0(&hero->state_type, 0) ||
                DecEq_0065D0A0(&hero->state, 3) ||
                (DecEq_0065D0A0(&hero->state_type, 1) && hero->f2468 < 0.7f)) {
                hero->vt->fn34(hero, 0x22, 1, 0, 1);
            } else {
                func_L39_00621D60(hero, -1);
                hero->b1A0D = 1;
            }
        } else if (result == 4) {
            func_L39_005F33E0(1, 0, hero->weapon_moby);
        }
        break;
    }
    if (hero->state_timer == start_timer) {
        owned_weapons = Dec2_0065D0A0(&hero->b1A40);
        if ((s16)owned_weapons < 0 && hero->s18D4 == 0xF) {
            f = Busy_0065D0A0(hero);
            if (f == 0 && (hero->q338 & 0xFFFFFFFF0000UL) == 0) {
                func_0038CB00(&hero->h24A0);
                if (hero->h24A0 != 0 && hero->h320 == 0 && hero->b378 == 0 &&
                    (DecEq_0065D0A0(&hero->state_type, 0) || DecEq_0065D0A0(&hero->state_type, 1) ||
                     DecEq_0065D0A0(&hero->state_type, 0xC) ||
                     ((DecEq_0065D0A0(&hero->state_type, 2) || DecEq_0065D0A0(&hero->state_type, 4)) &&
                      hero->s2D0 != 0))) {
                    if (hero->pad->w1A4 & func_L39_005C42E8(8, hero->player)) {
                        hero->vt->fn34(hero, 0x7D, 1, 0, 1);
                    }
                }
                if (hero->pad->w1A4 & func_L39_005C42E8(8, hero->player)) {
                    hero->h24A0 = 0x19;
                }
            }
        }
    }
    /* A state change restarts the timer. */
    return hero->state_timer < start_timer;
}
/* localdecomp:end func_L39_0065D0A0 */

/* localdecomp:start func_L39_0065F1A8 */
typedef union Buf_0065F1A8 {
    u8 b[8];
    u32 w[2];
} Buf_0065F1A8;

typedef struct VT_0065F1A8 {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} VT_0065F1A8;

typedef struct S_0065F1A8 {
    u8 pad0[0x14];
    VT_0065F1A8 *vt;
    u8 pad18[0x30C - 0x18];
    s32 s30C;
    u8 pad310[0x754 - 0x310];
    s32 s754;
    u8 pad758[0x19E4 - 0x758];
    u8 b19E4;
    u8 pad19E5[0x1A07 - 0x19E5];
    u8 b1A07;
    u8 pad1A08[0x1A17 - 0x1A08];
    u8 b1A17;
    u8 pad1A18[0x2468 - 0x1A18];
    f32 f2468;
} S_0065F1A8;

extern u8 D_L39_004997E0[];
extern void func_L39_00622288(void *);

/* In hero state 0, 2 or 3, with the byte at +0x1A07 set, the word at +0x30C below 5 and little
   stick tilt, puts the hero into state 0x22 once the scrambled byte at +0x1A17 reads zero.
   Returns 1 if it did. */
s32 func_L39_0065F1A8(S_0065F1A8 *hero) {
    Buf_0065F1A8 buf;

    if (({
            u32 r;
            u8 *q = &hero->b19E4;
            if (*q == 0) {
                r = 0;
            } else {
                u32 a, b;
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 m = n + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                r = b;
            }
            r == 2;
        }) ||
        ({
            u32 r;
            u8 *q = &hero->b19E4;
            if (*q == 0) {
                r = 0;
            } else {
                u32 a, b;
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 m = n + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                r = b;
            }
            r == 3;
        }) ||
        ({
            u32 r;
            u8 *q = &hero->b19E4;
            if (*q == 0) {
                r = 0;
            } else {
                u32 a, b;
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 m = n + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                r = b;
            }
            r == 0;
        })) {
        if (hero->b1A07 != 0 && hero->s30C < 5 && hero->f2468 < 0.7f) {
            if (({
                    u8 r;
                    u8 *q = &hero->b1A17;
                    if (*q == 0) {
                        r = 0;
                    } else {
                                u32 a, b;
                        s32 n = *q;
                        s32 k = ((u32)q - n) & 7;
                        s32 m = n + 1;
                        s32 i;
                        u8 *d = buf.b;
                        for (i = 0; i < 24; i += 3) {
                            *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                        }
                        a = buf.w[0] ^ (u32)q;
                        b = buf.w[1] ^ a;
                        buf.w[0] = a;
                        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                        r = buf.b[4];
                    }
                    r;
                }) == 0) {
                func_L39_00622288(hero);
                hero->s754 = 2;
                hero->vt->fn34(hero, 0x22, 1, 0, 1);
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0065F1A8 */

/* localdecomp:start func_L39_0065F468 */
extern void func_0038CB78(void *, s32, s32);
extern void *func_L39_00662510(u8 *p);
extern u8 D_L39_0047B2E0[];

/* Constructs a local player's hero record: clears its 0x4500 bytes, runs the base constructor,
   installs the local hero method table and sets two starting bytes. */
void func_L39_0065F468(u8 *hero) {
    func_0038CB78(hero, 0, 0x4500);
    func_L39_00662510(hero);
    *(u8 **)(hero + 0x14) = D_L39_0047B2E0;
    *(u8 *)(hero + 0x1A14) = 1;
    *(u8 *)(hero + 0x44EF) = 5;
}
/* localdecomp:end func_L39_0065F468 */

/* localdecomp:start func_L39_0065F4B8 */
typedef struct V_0065F4B8 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) V_0065F4B8;

typedef union Buf_0065F4B8 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_0065F4B8;

typedef struct Hdr_0065F4B8 {
    unsigned long x : 16;
    unsigned long y : 16;
    unsigned long z : 16;
    unsigned long seq : 8;
    unsigned long f56 : 1;
    unsigned long f57 : 1;
    unsigned long f58 : 2;
    unsigned long f60 : 4;
} Hdr_0065F4B8;

typedef struct Pkt_0065F4B8 {
    s32 w[4];
    Hdr_0065F4B8 hdr;
    u8 data[0x88];
} Pkt_0065F4B8;

typedef struct VT_0065F4B8 {
    u8 pad0[0x28];
    void (*fn28)(void *);
} VT_0065F4B8;

typedef struct Pad_0065F4B8 {
    u8 pad0[0x1A0];
    s32 w1A0;
    u8 pad1A4[0x1CC - 0x1A4];
    s32 w1CC;
} Pad_0065F4B8;

typedef struct O2530_0065F4B8 {
    u8 pad0[0x27B];
    u8 b27B;
} O2530_0065F4B8;

typedef struct O24_0065F4B8 {
    u8 pad0[0x10];
    s32 w10;
} O24_0065F4B8;

typedef struct O424_0065F4B8 {
    u8 pad0[0x24];
    O24_0065F4B8 *p24;
    u8 pad28[0x98 - 0x28];
    s32 w98;
} O424_0065F4B8;

typedef struct In_0065F4B8 {
    u8 pad0[0x48];
    s32 w48;
    u8 pad4C[0x80 - 0x4C];
    u16 h80;
    u16 h82;
    u16 h84;
} In_0065F4B8;

typedef struct O2558_0065F4B8 {
    u8 pad0[4];
    In_0065F4B8 *p4;
    u8 pad8[0x160 - 8];
    s32 w160;
    s32 w164;
    u8 pad168[4];
    s32 s16C;
    V_0065F4B8 v170;
    V_0065F4B8 v180;
    V_0065F4B8 v190;
} O2558_0065F4B8;

typedef struct Core_0065F4B8 {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x128 - 8];
    s32 w128;
    s32 w12C;
    u8 pad130[0x170 - 0x130];
    s32 w170;
    u8 pad174[0x7D0 - 0x174];
    s32 w7D0;
    u8 b7D4;
} Core_0065F4B8;

typedef struct E_0065F4B8 {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x1C - 0xC];
} E_0065F4B8;

typedef struct S_0065F4B8 {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ VT_0065F4B8 *vt;
    /* 0x0018 */ u8 pad18[0xA0 - 0x18];
    /* 0x00A0 */ V_0065F4B8 pos;
    /* 0x00B0 */ V_0065F4B8 vB0;
    /* 0x00C0 */ u8 padC0[0x2A8 - 0xC0];
    /* 0x02A8 */ f32 f2A8;
    /* 0x02AC */ f32 f2AC;
    /* 0x02B0 */ u8 pad2B0[0x314 - 0x2B0];
    /* 0x0314 */ u8 b314;
    /* 0x0315 */ u8 pad315[0x320 - 0x315];
    /* 0x0320 */ s16 h320;
    /* 0x0322 */ u8 pad322[0x370 - 0x322];
    /* 0x0370 */ s16 h370;
    /* 0x0372 */ u8 pad372[0x424 - 0x372];
    /* 0x0424 */ O424_0065F4B8 *p424;
    /* 0x0428 */ u8 pad428[0x478 - 0x428];
    /* 0x0478 */ s32 s478;
    /* 0x047C */ u8 pad47C[0x1540 - 0x47C];
    /* 0x1540 */ u8 x1540[0x15EE - 0x1540];
    /* 0x15EE */ u8 b15EE;
    /* 0x15EF */ u8 pad15EF[0x19E0 - 0x15EF];
    /* 0x19E0 */ s16 h19E0;
    /* 0x19E2 */ s16 h19E2;
    /* 0x19E4 */ u8 state;
    /* 0x19E5 */ u8 pad19E5;
    /* 0x19E6 */ u8 state_type;
    /* 0x19E7 */ u8 pad19E7[0x1A08 - 0x19E7];
    /* 0x1A08 */ u8 b1A08;
    /* 0x1A09 */ u8 pad1A09;
    /* 0x1A0A */ u8 b1A0A;
    /* 0x1A0B */ u8 b1A0B;
    /* 0x1A0C */ u8 pad1A0C[2];
    /* 0x1A0E */ u8 b1A0E;
    /* 0x1A0F */ u8 pad1A0F[4];
    /* 0x1A13 */ u8 b1A13;
    /* 0x1A14 */ u8 pad1A14[0x1A40 - 0x1A14];
    /* 0x1A40 */ u8 owned_weapons;
    /* 0x1A41 */ u8 b1A41;
    /* 0x1A42 */ u8 pad1A42[0x1A52 - 0x1A42];
    /* 0x1A52 */ u8 weapon_ammo[16];
    /* 0x1A62 */ u8 pad1A62[0x2378 - 0x1A62];
    /* 0x2378 */ s32 hist[8];
    /* 0x2398 */ s32 idx;
    /* 0x239C */ s32 cnt;
    /* 0x23A0 */ u8 pad23A0[0x2450 - 0x23A0];
    /* 0x2450 */ s32 s2450;
    /* 0x2454 */ u8 pad2454[0x24C9 - 0x2454];
    /* 0x24C9 */ u8 b24C9;
    /* 0x24CA */ u8 pad24CA[0x24FE - 0x24CA];
    /* 0x24FE */ u8 b24FE;
    /* 0x24FF */ u8 pad24FF;
    /* 0x2500 */ u8 b2500;
    /* 0x2501 */ u8 pad2501[0x251C - 0x2501];
    /* 0x251C */ s32 s251C;
    /* 0x2520 */ u8 pad2520[4];
    /* 0x2524 */ void *moby;
    /* 0x2528 */ u8 pad2528[8];
    /* 0x2530 */ O2530_0065F4B8 *camera;
    /* 0x2534 */ Pad_0065F4B8 *pad;
    /* 0x2538 */ f32 f2538;
    /* 0x253C */ f32 f253C;
    /* 0x2540 */ f32 f2540;
    /* 0x2544 */ s32 player;
    /* 0x2548 */ u8 pad2548[4];
    /* 0x254C */ s32 s254C;
    /* 0x2550 */ s32 s2550;
    /* 0x2554 */ u8 pad2554[4];
    /* 0x2558 */ O2558_0065F4B8 *net_data;
    /* 0x255C */ u8 pad255C[0x430C - 0x255C];
    /* 0x430C */ u8 x430C[0x431C - 0x430C];
    /* 0x431C */ u8 x431C[8];
    /* 0x4324 */ unsigned long w4324 : 32;
    /* 0x4328 */ u8 pad4328[0x44EC - 0x4328];
    /* 0x44EC */ u8 b44EC;
    /* 0x44ED */ u8 b44ED;
    /* 0x44EE */ u8 b44EE;
    /* 0x44EF */ u8 b44EF;
    /* 0x44F0 */ u8 pad44F0[0x4500 - 0x44F0];
} S_0065F4B8;

__asm__(".extern D_L39_00241120, 16");
extern s32 *D_L39_00241120;
extern s32 D_L39_0024112C;
__asm__(".extern D_L39_002461DC, 4");
extern s32 D_L39_002461DC;
__asm__(".extern D_L39_002405CC, 16");
extern s32 D_L39_002405CC;
extern s32 D_L39_00352944 __attribute__((section(".data")));
extern E_0065F4B8 D_L39_004840A0[];
extern S_0065F4B8 D_L39_002FB000[];
extern Core_0065F4B8 D_001A5CD0_0065F4B8;

extern f32 func_L01_0040E548(void *, void *);
extern void func_L39_006613D0();
extern void func_L39_00661488(void *);
extern void func_L39_00622450(void *);
extern void func_L01_00451F60(s32, s32, s32);
extern void func_L39_00622990(void *);
extern void func_L39_00622C28(void *);
extern void func_L39_006233A8(void *, void *, void *, void *);
extern void func_L39_006617C8(u8 *);
extern void func_L39_00629FE0(void *, s32);
extern void func_L39_00656F28(void *);
extern void func_L39_0063EE68_0065F4B8(void *);
extern void func_L39_0063A230(void *);
extern void func_L39_006390D0(void *);
extern s32 func_L39_00639D90(void *);
extern void func_L39_006217C0(void *);
extern void func_L39_0063C468(void *);
extern void func_L39_0063C840(void *);
extern void func_L39_0063EE70_0065F4B8(void *);
extern void func_L39_0063EC20(void *);
extern void func_L35_003A53C0(void *);
extern void func_L39_0063AE10(void *);
extern void func_L39_0062B838(void *, s32);
extern void func_L39_0063EE78(void *);
extern void func_L39_0063FC90(void *);
extern void func_L39_00621388(void *);
extern void func_L39_00621600(void *);
extern void func_L39_00631E90(void *);
extern void func_L39_0063A540(void *);
extern void func_L39_00644D08(void *);
extern void func_L01_004436F4(void *);
extern void func_L39_0063F0C0_0065F4B8(void *);
extern void func_L39_0063F0C8(void *);
extern void func_L39_0063B0A8(void *);
extern s32 func_L39_0066EE90(void *, void *);
extern void func_0038CC88(void *, void *, s32);
extern void func_L39_005BA3A0(f32 *v, s32 *out);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern void func_L39_00677348(s32, s32);
extern void func_L39_006772F8(s32, s32);
extern void func_L39_00661988(u8 *);
extern void func_L39_00674190(void *);


/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ u32 Dec_0065F4B8(u8 *scrambled) {
    Buf_0065F4B8 work;
    u32 a;
    u32 b;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = work.w[0] ^ (u32)scrambled;
    b = work.w[1] ^ a;
    work.w[0] = a;
    work.w[1] = b;
    return b;
}

/* Returns 1 when the scrambled value at scrambled decodes to value. */
static __inline__ s32 DecEq_0065F4B8(u8 *scrambled, s32 value) {
    return Dec_0065F4B8(scrambled) == value;
}

/* Decodes the scrambled 16-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ s16 Dec16_0065F4B8(u8 *scrambled) {
    Buf_0065F4B8 work;
    u32 a;
    u32 b;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        *out_byte++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = work.w[0] ^ (u32)scrambled;
    b = work.w[1] ^ a;
    work.w[0] = a;
    work.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return work.h[2];
}

/* Decodes the scrambled 16-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ s16 Dec2_0065F4B8(u8 *p) {
    u8 *scrambled = p;
    Buf_0065F4B8 work;
    u32 a;
    u32 b;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((k + i) & 7) * 209 + m;

        *out_byte++ = D_L39_00483A00[x];
    }
    a = work.w[0] ^ (u32)scrambled;
    b = work.w[1] ^ a;
    work.w[0] = a;
    work.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return work.h[2];
}


/* Returns nonzero while the hero is in state 1 or 0x1D, or has either of the flags at +0x24FE
   and +0x2500 set. */
static __inline__ s32 Busy_0065F4B8(S_0065F4B8 *hero) {
    return DecEq_0065F4B8(&hero->state, 1) || DecEq_0065F4B8(&hero->state, 0x1D) || hero->b24FE != 0 ||
           hero->b2500 != 0;
}

/* Per-frame update of a local player's hero in multiplayer: runs movement, collision, weapons,
   camera and animation, sends his input, aim history, position and state to the other players,
   and copies his weapon masks into the shared player data. It also puts him back if something
   moved him far since the last frame. */
void func_L39_0065F4B8(S_0065F4B8 *hero) {
    V_0065F4B8 last_position;
    f32 airborne_height;
    s32 airborne;
    s32 result;
    s32 input_size;
    s32 player_index;
    s32 weapon;
    u8 busy;
    u8 host;

    last_position.x = hero->f2538;
    last_position.y = hero->f253C;
    last_position.z = hero->f2540;
    if (100.0f < func_L01_0040E548(&last_position, &hero->pos)) {
        hero->pos = last_position;
    }
    func_L39_006613D0(hero);
    func_L39_00661488(hero);
    hero->h19E2 = 0;
    hero->h19E0 = 0;
    func_L39_00622450(hero);
    if (D_001A5CD0_0065F4B8.w170 == 0 && D_001A5CD0_0065F4B8.w12C >= 2 &&
        D_001A5CD0_0065F4B8.w7D0 < D_001A5CD0_0065F4B8.w128 - 3000 && D_L39_00352944 > 0 &&
        D_L39_00352944 + 25000 < D_001A5CD0_0065F4B8.w128) {
        hero->pad->w1CC = 1;
        hero->h320 = 2;
        D_L39_004840A0[hero->player].w0 = 5;
        D_L39_004840A0[hero->player].w8 = 2;
        func_L01_00451F60(0x18D2, 2, 0);
    }
    hero->vt->fn28(hero);
    func_L39_00622990(hero);
    func_L39_00622C28(hero);
    func_L39_006233A8(hero, &hero->pos, &hero->vB0, hero->x1540);
    func_L39_006617C8((u8 *)hero);
    airborne_height = 2.5f;
    if (hero->h370 == -1) {
        airborne_height = 10.0f;
    }
    airborne = hero->f2A8 == 0.0f || airborne_height < hero->f2AC;
    if (!DecEq_0065F4B8(&hero->state_type, 0x14) && !DecEq_0065F4B8(&hero->state, 0x83) && (hero->s478 == 11 || airborne)) {
        func_L39_00629FE0(hero, airborne);
        if (hero->s478 != 11 && airborne && (hero->b1A0E == 0 || hero->s251C != 0) && hero->b1A0B == 0 &&
            hero->b15EE != 0) {
            hero->b1A13 = 1;
        }
    }
    func_L39_00656F28(hero);
    func_L39_0063EE68_0065F4B8(hero);
    func_L39_0063A230(hero);
    func_L39_006390D0(hero);
    if (hero->b1A08 != 0 || func_L39_00639D90(hero) != 0 || DecEq_0065F4B8(&hero->state, 1) ||
        DecEq_0065F4B8(&hero->state, 0x1D) || hero->player == (D_L39_0024112C & 7)) {
        func_L39_006217C0(hero);
    }
    func_L39_0063C468(hero);
    func_L39_0063C840(hero);
    func_L39_0063EE70_0065F4B8(hero);
    func_L39_0063EC20(hero);
    func_L35_003A53C0(hero);
    func_L39_0063AE10(hero);
    func_L39_0062B838(hero, 0);
    func_L39_0063EE78(hero);
    func_L39_0063FC90(hero);
    result = func_L39_00639D90(hero);
    if (hero->b1A0A != 0 || (result == 2 && !DecEq_0065F4B8(&hero->state_type, 0x14)) ||
        (result == 1 && (busy = Busy_0065F4B8(hero)) != 0) ||
        Dec16_0065F4B8(&hero->b314) != 0) {
        func_L39_00621388(hero);
    } else {
        func_L39_00621600(hero);
    }
    func_L39_00631E90(hero);
    func_L39_0063A540(hero);
    func_L39_00644D08(hero);
    func_L01_004436F4(hero->moby);
    func_L39_0063F0C0_0065F4B8(hero);
    func_L39_0063F0C8(hero);
    if (func_L39_00639D90(hero) != 0 && hero->s2450 != 4 && hero->s2450 != 0x51) {
        hero->s2450 = 0x20;
    } else if (hero->s2450 == 0x20) {
        hero->s2450 = 0;
    }
    func_L39_0063B0A8(hero);
    /* Player 0 holds back packets until this counter reaches 5. */
    if (hero->player == 0 && hero->b44EC < 5) {
        if ((hero->pad->w1A0 & func_L39_005C42E8(0x40, 0)) == 0 || hero->b44EC != 0) {
            hero->b44EC++;
        }
    } else {
        Pkt_0065F4B8 packet;

        if (D_L39_002461DC++ > 600) {
            D_L39_002461DC = 0;
        }
        /* Packet: four aim history words, the position in 1/64 units, then the recorded pad
           input. Every fifth packet appends rotation, state and exact position. */
        input_size = func_L39_0066EE90(hero->x430C, packet.data);
        if (input_size != 0) {
            packet.hdr.f57 = hero->b24C9;
            packet.hdr.f58 = 0;
            if (DecEq_0065F4B8(&hero->state, 0x31) &&
                !(host = hero->camera != 0 ? (hero->camera->b27B != 0 && DecEq_0065F4B8(&hero->state, 0x31)) : 0)) {
                packet.hdr.f58 = 1;
                func_0038CC88(&packet, hero->x431C, 8);
            } else {
                s32 k;

                for (k = 0; k < 4; k++) {
                    s32 m = (hero->idx - (4 - k) + 8) % 8;
                    if (hero->cnt - 1 < m) {
                        m = 0;
                    }
                    packet.w[k] = hero->hist[m];
                }
            }
            packet.hdr.x = hero->pos.x * 64.0f + 0.5f;
            packet.hdr.y = hero->pos.y * 64.0f + 0.5f;
            packet.hdr.z = hero->pos.z * 64.0f + 0.5f;
            if (--hero->b44EF == 0) {
                s32 packed_rotation;

                hero->b44EF = 5;
                func_L39_005BA3A0(&hero->vB0.x, &packed_rotation);
                func_0038CC88(&packet.data[input_size], &packed_rotation, 4);
                input_size += 4;
                packet.data[input_size++] = Dec_0065F4B8(&hero->state);
                func_0038CC88(&packet.data[input_size], &hero->pos, 12);
                input_size += 12;
                packet.hdr.f56 = 1;
            } else {
                packet.hdr.f56 = 0;
            }
            packet.hdr.seq = hero->b44ED++;
            packet.hdr.f60 = (u8)hero->w4324;
            hero->b44EE = 0;
            if (D_001A5CD0_0065F4B8.w170 == 0) {
                func_0014AD08(D_001A5CD0_0065F4B8.b7D4 | 0x80, D_001A5CD0_0065F4B8.w4, -1, D_L39_002405CC,
                              input_size + 0x18, &packet);
            }
        } else {
            hero->b44EE++;
        }
    }
    if (hero->net_data->s16C >= 0 && D_001A5CD0_0065F4B8.w128 >= hero->net_data->s16C) {
        hero->net_data->v190 = hero->net_data->v180;
        hero->net_data->w160 = hero->net_data->w164;
        hero->net_data->v180 = hero->net_data->v170;
        hero->net_data->w164 = hero->net_data->s16C - 0xF5;
        hero->net_data->s16C = -1;
    }
    for (player_index = 0; player_index < *D_L39_00241120; player_index++) {
        if (&D_L39_002FB000[player_index] == hero) {
            break;
        }
    }
    if (DecEq_0065F4B8(&hero->state_type, 0x14)) {
        func_L39_00677348(player_index, 1);
        func_L39_006772F8(player_index, 1);
    } else {
        func_L39_00677348(player_index, 0);
        func_L39_006772F8(player_index, 0);
    }
    if (hero->net_data != 0) {
        func_L39_00661988((u8 *)hero);
        hero->net_data->p4->w48 = hero->s478;
        func_L39_00674190(hero);
        hero->net_data->p4->h84 = 0;
        for (weapon = 0; weapon < 16; weapon++) {
            if (Dec2_0065F4B8(&hero->weapon_ammo[weapon]) != 0 || weapon == 11 || weapon == 14 || weapon == 15) {
                hero->net_data->p4->h84 |= 1 << weapon;
            }
        }
        hero->net_data->p4->h80 = Dec2_0065F4B8(&hero->owned_weapons);
        hero->net_data->p4->h82 = Dec2_0065F4B8(&hero->b1A41);
    }
    if (hero->b1A0A == 0 && D_001A5810.bA4[hero->player] == 2 && !DecEq_0065F4B8(&hero->state, 0x90)) {
        hero->p424->w98 = hero->p424->p24->w10;
    }
    if (++hero->s2550 > 100) {
        s32 exit_mode = hero->s254C;
        if (exit_mode == 1 || exit_mode == 3 || exit_mode == 4 || exit_mode == 2) {
            if (exit_mode == 3) {
                hero->s254C = 5;
            } else if (exit_mode == 4) {
                hero->s254C = 6;
            } else {
                hero->s254C = 0;
            }
        }
    }
    hero->f2538 = hero->pos.x;
    hero->f253C = hero->pos.y;
    hero->f2540 = hero->pos.z;
}
/* localdecomp:end func_L39_0065F4B8 */

/* localdecomp:start func_L39_006606E0 */
typedef struct Ent_006606E0 {
    /* 0x00 */ u8 b0;
    /* 0x01 */ u8 pad1[7];
    /* 0x08 */ s32 f8;
    /* 0x0C */ u8 padC[0x11 - 0xC];
    /* 0x11 */ u8 b11;
    /* 0x12 */ u8 pad12[0x18 - 0x12];
    /* 0x18 */ s32 f18;
    /* 0x1C */ s32 f1C;
    /* 0x20 */ s32 f20;
    /* 0x24 */ u8 pad24[0x50 - 0x24];
} Ent_006606E0;

typedef struct Tab_006606E0 {
    /* 0x00 */ u8 pad0[0xB];
    /* 0x0B */ s8 b0B;
    /* 0x0C */ u8 pad0C[0x21 - 0xC];
    /* 0x21 */ s8 b21;
    /* 0x22 */ u8 pad22[0x28 - 0x22];
    /* 0x28 */ f32 f28;
    /* 0x2C */ u8 pad2C[0x80 - 0x2C];
} Tab_006606E0;

typedef struct Self_006606E0 {
    /* 0x000 */ u8 pad0[0x2F0];
    /* 0x2F0 */ s32 s2F0;
    /* 0x2F4 */ u8 pad2F4[0x320 - 0x2F4];
    /* 0x320 */ s16 h320;
    /* 0x322 */ u8 pad322[0x328 - 0x322];
    /* 0x328 */ f32 f328;
    /* 0x32C */ u8 pad32C[0x458 - 0x32C];
    /* 0x458 */ Ent_006606E0 ent[1];
    /* 0x4A8 */ u8 pad4A8[0x628 - 0x4A8];
    /* 0x628 */ f32 f628;
    /* 0x62C */ u8 pad62C[0x14E4 - 0x62C];
    /* 0x14E4 */ s32 s14E4;
    /* 0x14E8 */ u8 pad14E8[0x153C - 0x14E8];
    /* 0x153C */ u8 b153C;
    /* 0x153D */ u8 pad153D[0x19E4 - 0x153D];
    /* 0x19E4 */ u8 b19E4;
    /* 0x19E5 */ u8 pad19E5;
    /* 0x19E6 */ u8 b19E6;
    /* 0x19E7 */ u8 pad19E7[0x1A07 - 0x19E7];
    /* 0x1A07 */ u8 b1A07;
    /* 0x1A08 */ unsigned long q1A08;
    /* 0x1A10 */ u8 pad1A10[0x1A40 - 0x1A10];
    /* 0x1A40 */ u8 b1A40;
    /* 0x1A41 */ u8 pad1A41;
    /* 0x1A42 */ u8 b1A42[1];
    /* 0x1A43 */ u8 pad1A43[0x2488 - 0x1A43];
    /* 0x2488 */ s16 h2488;
    /* 0x248A */ u8 pad248A[0x2534 - 0x248A];
    /* 0x2534 */ void *p2534;
} Self_006606E0;

typedef union Buf_006606E0 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_006606E0;

extern u8 D_L39_004997E0[];

/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static inline u32 Dec_006606E0(u8 *scrambled) {
    Buf_006606E0 work;
    u32 a;
    u32 b;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = work.w[0] ^ (u32)scrambled;
    b = work.w[1] ^ a;
    work.w[0] = a;
    work.w[1] = b;
    return b;
}

/* Returns 1 when the scrambled value at scrambled decodes to value. */
static inline s32 DecEq_006606E0(u8 *scrambled, s32 value) {
    return Dec_006606E0(scrambled) == value;
}

__asm__(".extern D_L39_0024112C, 16");
extern s32 D_L39_0024112C;
extern u32 D_L39_0024B9C8;
extern u8 D_L39_0049AAC0[];
extern u8 D_L39_0049AAC1[];
extern Tab_006606E0 D_L39_0049C890[];

extern s32 func_L39_005C2F50(void *);
extern s32 func_L39_00620CF8(void *, s32);
extern s32 func_L39_00620E28(void *, s32, s32);
extern s32 func_L39_00648AE0(u8 *, s32);
extern void func_L39_00672DD8(void *, s32, s32, s32, s32, s32);

/* Returns the hero pointer advanced by i hand slots, so that ent[0] of the result is slot i. */
static inline Self_006606E0 *Slot_006606E0(Self_006606E0 *hero, s32 slot) {
    return (Self_006606E0 *)((u8 *)hero + slot * 0x50);
}

/* Returns the weapon table row for weapon id mode, following the row's link to the upgraded row
   when the hero's weapon is upgraded. */
static inline Tab_006606E0 *TabGet_006606E0(Self_006606E0 *hero, s32 weapon_id) {
    Tab_006606E0 *row;
    if (func_L39_00648AE0((u8 *)hero, weapon_id)) {
        row = &D_L39_0049C890[((Tab_006606E0 *)((u8 *)D_L39_0049C890 + (weapon_id << 7)))->b21];
    } else {
        row = (Tab_006606E0 *)((u8 *)D_L39_0049C890 + (weapon_id << 7));
    }
    return row;
}

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. */
static inline void Prep_006606E0(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++D_L39_0049AAC0[0];
    } else {
        old_index = *scrambled;
        *scrambled = D_L39_0049AAC1[0];
        D_L39_0049AAC1[0] = old_index;
    }
}

/* Stores value as a scrambled 32-bit value at scrambled: moves it to another table slot, masks
   it with a key picked by the address and scatters the eight bytes through the table. */
static inline void SetW_006606E0(u8 *scrambled, s32 value) {
    u8 *address = scrambled;
    Buf_006606E0 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    Prep_006606E0(scrambled);
    key = ((u32 *)D_L39_0049AAC0)[((u32)address * D_L39_0024B9C8) % 0x182];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[0] = (u32)scrambled ^ key;
    work.w[1] = value ^ key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        D_L39_0049AAC0[m + ((k + i) & 7) * 0xC1] = *in_byte++;
    }
}

/* Handles the fire button of the weapon in hand slot 0 (nothing happens for other slots, or for
   weapon 10): tracks press and release, and when the hero's state allows it, fires the shot or
   signals a dry fire, starts the cooldown and records the frame it was fired. */
void func_L39_006606E0(Self_006606E0 *hero, s32 slot) {
    s32 weapon_id = Slot_006606E0(hero, slot)->ent[0].f20;
    s32 held;
    s32 blocked;
    Tab_006606E0 *weapon_row;
    Self_006606E0 *hand;

    if (slot == 0) {
        if (weapon_id != 10 && hero->h320 == 0 && hero->ent[0].f18 >= 4) {
            held = 0;
            blocked = 0;
            if ((hero->q1A08 & 0xFFFFFF00000000UL) != 0 ||
                DecEq_006606E0(&hero->b19E6, 0x14) || DecEq_006606E0(&hero->b19E4, 0x66) ||
                DecEq_006606E0(&hero->b19E4, 0x64) || hero->h2488 != 0) {
                blocked = 1;
            }
            if (blocked == 0 && (func_L39_005C2F50(hero->p2534) & (hand = Slot_006606E0(hero, slot))->ent[0].f8) != 0) {
                held = 1;
                if (func_L39_00620CF8(hero, weapon_id)) {
                    if (hand->ent[0].b0 == 0) {
                        hand->ent[0].b0 = 1;
                        func_L39_00672DD8(&hero->b1A40, 1, -1, -1, 0, 0);
                    }
                } else if (hand->ent[0].b0 == 1) {
                    hand->ent[0].b0 = 0;
                    func_L39_00672DD8(&hero->b1A40, 2, -1, -1, 0, 0);
                }
            } else if (Slot_006606E0(hero, slot)->ent[0].b0 == 1) {
                Slot_006606E0(hero, slot)->ent[0].b0 = 0;
                func_L39_00672DD8(&hero->b1A40, 2, -1, -1, 0, 0);
            }
            if (blocked != 0) {
                return;
            }
            if (DecEq_006606E0(&hero->b19E4, 0x1D) && hero->s2F0 < 0x11) {
                return;
            }
            if (Slot_006606E0(hero, slot)->ent[0].f18 < 0x13) {
                return;
            }
            if (hero->f328 != 0.0f) {
                return;
            }
            if (DecEq_006606E0(&hero->b19E4, 0xE) && 25.0f < hero->f628 && hero->f628 < 35.0f) {
                return;
            }
            if (DecEq_006606E0(&hero->b19E4, 0xB) && hero->s14E4 == 3 && 10.0f < hero->f628 &&
                hero->f628 < 20.0f) {
                return;
            }
            if (held == 0) {
                return;
            }
            weapon_row = TabGet_006606E0(hero, weapon_id);
            if (weapon_row->b0B != 0 ||
                ((DecEq_006606E0(&hero->b19E6, 0) || DecEq_006606E0(&hero->b19E6, 1) ||
                  DecEq_006606E0(&hero->b19E6, 0xC) || DecEq_006606E0(&hero->b19E6, 5) ||
                  DecEq_006606E0(&hero->b19E6, 0xF) ||
                  (DecEq_006606E0(&hero->b19E6, 4) && hero->b153C != 0)) &&
                 hero->b1A07 == 0) ||
                (DecEq_006606E0(&hero->b19E4, 0x22) && 20.0f < hero->f628)) {
                weapon_row = TabGet_006606E0(hero, weapon_id);
                if ((weapon_row->b0B == 0 && func_L39_00620CF8(hero, -1)) || func_L39_00620E28(hero, -1, 1)) {
                    func_L39_00672DD8(&hero->b1A40, 8, -1, -1, 0, 0);
                    weapon_row = TabGet_006606E0(hero, weapon_id);
                    if (weapon_row->b0B == 0) {
                        hero->ent[0].b11 = 0x11;
                    }
                } else {
                    func_L39_00672DD8(&hero->b1A40, 4, -1, -1, 0, 0);
                }
                weapon_row = TabGet_006606E0(hero, weapon_id);
                hero->f328 = 1.0f / weapon_row->f28;
                SetW_006606E0(&hero->b1A42[weapon_id], D_L39_0024112C);
            }
        }
    }
}
/* localdecomp:end func_L39_006606E0 */

/* localdecomp:start func_L39_00661268 */
/* Returns the moby of the vehicle the hero is in (the word at +0x2D0 of the record at hero
   +0x2528), or 0 when there is none. */
s32 func_L39_00661268(u8 *hero) {
    u8 *vehicle = *(u8 **)(hero + 9512);
    if (vehicle != 0) {
        return *(s32 *)(vehicle + 720);
    }
    return 0;
}
/* localdecomp:end func_L39_00661268 */

/* localdecomp:start func_L39_00661288 */
typedef struct {
    u8 pad0[0x108];
    f32 x;
    f32 y;
    u8 pad110[0x1A0 - 0x110];
    s32 mask;
    u8 pad1A4[0x1B0 - 0x1A4];
    s32 buttons;
    u8 pad1B4[0x1D4 - 0x1B4];
    s32 flag;
} S_65E9B0_Pad;

typedef struct {
    u8 pad0[0x110];
    f32 x;
    f32 y;
    u8 pad118[0x300 - 0x118];
    s32 c300;
    s32 c304;
    u8 pad308[0x338 - 0x308];
    s16 h338;
    u8 pad33A[0x2468 - 0x33A];
    f32 f2468;
    f32 f246C;
    u8 pad2470[0x248C - 0x2470];
    f32 f248C;
    u8 pad2490[0x2534 - 0x2490];
    S_65E9B0_Pad *pad;
    u8 pad2538[0x2544 - 0x2538];
    s32 port;
} S_65E9B0;

extern void func_L39_0063BF40(S_65E9B0 *);
extern s32 func_L39_005C42E8(s32, s32);
extern f32 func_L39_00647588(S_65E9B0 *, f32 *);
extern f32 func_0038CED8(f32 *);
extern f32 func_0038D160(f32, f32);

/* Reads a local player's pad into the hero's stick input: tracks how long the pad byte at +0x1D4
   has been on or off, copies the left stick (y negated), falls back to the directional buttons
   when the stick is near center, and computes the tilt strength and angle. */
void func_L39_00661288(S_65E9B0 *hero) {
    S_65E9B0_Pad *pad;
    s32 buttons;
    s32 direction;
    s32 vertical;

    func_L39_0063BF40(hero);
    if ((hero->pad->mask & func_L39_005C42E8(4, hero->port)) == 0) {
        hero->h338 = 0;
    }
    if (hero->pad->flag != 0) {
        hero->c300 = 0;
        hero->c304++;
    } else {
        hero->c304 = 0;
        hero->c300++;
    }
    hero->x = hero->pad->x;
    hero->y = -hero->pad->y;
    hero->f248C = func_L39_00647588(hero, &hero->x);
    if (func_0038CED8(&hero->x) < 0.25f) {
        pad = hero->pad;
        direction = ((pad->buttons >> 13) & 1) - ((pad->buttons >> 15) & 1);
        hero->x = (f32)direction;
        buttons = pad->buttons;
        direction = (buttons >> 14) & 1;
        if (buttons & 0x1000) {
            vertical = 1 - direction;
        } else {
            vertical = -direction;
        }
        hero->y = (f32)vertical;
    }
    hero->f2468 = func_L39_00647588(hero, &hero->x);
    hero->f246C = func_0038D160(hero->x, hero->y);
}
/* localdecomp:end func_L39_00661288 */

/* localdecomp:start func_L39_006613D0 */
typedef struct {
    u8 pad0[9048];
    s32 position_history[8];
    s32 aim_history[8];
    s32 index;
    s32 count;
    u8 pad1[9520 - 9120];
    u8 *camera;
} Self_65EAF8;

extern void func_003C48A8(void *a, f32 *out);
extern void func_L39_005BA3A0(f32 *v, s32 *out);
extern void func_L39_005BA488(u8 *target, s32 *out);

/* Adds the camera's current aim and position, each packed into one word, to the hero's
   eight-entry history, unless the camera is in mode 33. */
void func_L39_006613D0(Self_65EAF8 *hero) {
    f32 angles[4];
    if (*(s16 *)(*(u8 **)(hero->camera + 80) + 134) == 33) {
        return;
    }
    func_003C48A8(hero->camera + 896, angles);
    func_L39_005BA3A0(angles, &hero->aim_history[hero->index]);
    func_L39_005BA488(hero->camera, &hero->position_history[hero->index]);
    hero->index = (hero->index + 1) % 8;
    hero->count++;
    if (hero->count > 8) {
        hero->count = 8;
    }
}
/* localdecomp:end func_L39_006613D0 */
