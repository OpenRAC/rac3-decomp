#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_attack_input_mp.h"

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
typedef struct HeroAttackMethods {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} HeroAttackMethods;

typedef struct HeroAttackPad {
    u8 pad0[0x1A0];
    u32 w1A0;
    u32 w1A4;
} HeroAttackPad;

typedef struct HeroAttackWeaponMoby {
    u8 pad0[0x20];
    u8 b20;
} HeroAttackWeaponMoby;

typedef struct HeroAttackBodyMoby {
    u8 pad0[0x43];
    u8 b43;
} HeroAttackBodyMoby;

typedef struct HeroAttackEntry {
    u8 pad0[0xC];
    s32 i0C;
    s32 i10;
    u8 pad14[0x18];
} HeroAttackEntry;

typedef union HeroAttackDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroAttackDecodeBuf;

typedef struct HeroAttackInput {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ HeroAttackMethods *vt;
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
    /* 0x450 */ HeroAttackWeaponMoby *weapon_moby;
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
    /* 0x2524 */ HeroAttackBodyMoby *p2524;
    /* 0x2528 */ u8 pad2528[0x2534 - 0x2528];
    /* 0x2534 */ HeroAttackPad *pad;
    /* 0x2538 */ u8 pad2538[0x2544 - 0x2538];
    /* 0x2544 */ s32 player;
} HeroAttackInput;

typedef struct HeroAttackPlayerSettings {
    u8 pad0[0xA4];
    u8 bA4[4];
} HeroAttackPlayerSettings;

extern HeroAttackPlayerSettings mp_player_settings;
extern u8 hero_value_decode_table[];
extern u8 hero_weapon_bits_decode_table[];
extern HeroAttackEntry hero_attack_table[];

extern s32 pad_pressed_within(s32, s32, void *, void *);
extern s32 hero_pad_button_for_mp(s32, s32);
extern s32 hero_moby_is_wrench_mp(void *, void *);
extern void hero_drop_flag_mp(void *, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern s32 hero_fire_sequence_mp(void *, s32);
extern s32 gadget_event_peek(void *, s32, s32, s32);
extern void hero_fire_anim_start_mp(void *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 timer_tick_short(void *);

/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static inline u32 Dec_0065D0A0(u8 *scrambled) {
    HeroAttackDecodeBuf work;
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
        *out_byte++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
static inline s32 Busy_0065D0A0(HeroAttackInput *ratchet) {
    return DecEq_0065D0A0(&ratchet->state, 1) || DecEq_0065D0A0(&ratchet->state, 0x1D) ||
           ratchet->b24FE != 0 || ratchet->b2500 != 0;
}

/* Decodes the scrambled 16-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static inline u16 Dec2_0065D0A0(u8 *scrambled) {
    HeroAttackDecodeBuf work;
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
        *out_byte++ = hero_weapon_bits_decode_table[((k + i) & 7) * 209 + m];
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
s32 hero_attack_input_mp(HeroAttackInput *ratchet) {
    s32 fire_buttons;
    s32 out;
    s32 start_timer;
    s32 weapon_id;
    s32 result;
    HeroAttackEntry *rec;
    HeroAttackWeaponMoby *weapon_moby;
    u8 f;
    u8 c16;
    u16 owned_weapons;

    if (ratchet->b1A0C != 0) {
        if (ratchet->weapon_id != 10 || ratchet->h2D8 != 1) {
            return 0;
        }
    }
    if (ratchet->weapon_moby == 0) {
        return 0;
    }
    if (ratchet->b46A != 0) {
        return 0;
    }
    if (ratchet->s474 != 2) {
        return 0;
    }
    weapon_id = ratchet->weapon_id;
    fire_buttons = ratchet->s460;
    if (mp_player_settings.bA4[ratchet->player] != 0) {
        if (fire_buttons & 0x20) {
            fire_buttons |= 8;
        }
    }
    start_timer = ratchet->state_timer;
    switch (weapon_id) {
    case 10:
        if (ratchet->b378 != 0) {
            break;
        }
        if (DecEq_0065D0A0(&ratchet->state_type, 0) || DecEq_0065D0A0(&ratchet->state_type, 1) ||
            (DecEq_0065D0A0(&ratchet->state_type, 4) && ratchet->b14AC != 0)) {
            if (pad_pressed_within(fire_buttons, 8, &out, ratchet->pad) == 0) {
                break;
            }
            if (ratchet->h320 != 0) {
                break;
            }
            weapon_moby = ratchet->weapon_moby;
            if (weapon_moby == 0) {
                break;
            }
            if (hero_moby_is_wrench_mp(ratchet, weapon_moby) == 0) {
                break;
            }
            if (weapon_moby->b20 != 0) {
                break;
            }
            if (ratchet->b24FE != 0) {
                break;
            }
            if ((ratchet->pad->w1A0 & hero_pad_button_for_mp(8, ratchet->player)) != 0 ||
                ((f = Busy_0065D0A0(ratchet)) != 0 &&
                 (ratchet->state_timer >= 0x12 || mp_player_settings.bA4[ratchet->player] == 1))) {
                c16 = 0;
                f = Busy_0065D0A0(ratchet);
                if (f != 0) {
                    if (ratchet->state_timer >= 0x12 || ratchet->s1310 == 1) {
                        c16 = 1;
                    }
                }
                if (c16 == 0 || ratchet->b1A14 == 0) {
                    if (ratchet->s251C != 0) {
                        hero_drop_flag_mp(ratchet, 0);
                    } else {
                        ratchet->vt->fn34(ratchet, 0x15, 1, 0, 1);
                    }
                } else {
                    hero_anim_set_mp(ratchet, 0x1A, 0, 0, 2.0f);
                }
                ratchet->b24FE = c16;
            } else {
                ratchet->vt->fn34(ratchet, 0x13, 1, 0, 1);
            }
            break;
        }
        if ((DecEq_0065D0A0(&ratchet->state, 7) || DecEq_0065D0A0(&ratchet->state, 9) ||
             DecEq_0065D0A0(&ratchet->state, 8) || DecEq_0065D0A0(&ratchet->state, 6) ||
             (DecEq_0065D0A0(&ratchet->state, 0xE) && 32.0f < ratchet->f628) ||
             (DecEq_0065D0A0(&ratchet->state, 0xB) && ratchet->s14E4 != 3 && 18.0f < ratchet->f628) ||
             (DecEq_0065D0A0(&ratchet->state, 0xB) && ratchet->s14E4 == 3 && 20.0f < ratchet->f628) ||
             DecEq_0065D0A0(&ratchet->state, 0x2C) || DecEq_0065D0A0(&ratchet->state, 0x11)) &&
            ratchet->state_timer >= 9) {
            s32 window_frames = 12;
            if (DecEq_0065D0A0(&ratchet->state, 0xB) || DecEq_0065D0A0(&ratchet->state, 0xE)) {
                window_frames = 15;
            }
            if (pad_pressed_within(fire_buttons, window_frames, 0, ratchet->pad) == 0) {
                break;
            }
            if ((ratchet->b14AE == 0 ? 0.1f < ratchet->f2AC : 0.57f < ratchet->f2AC) ||
                (DecEq_0065D0A0(&ratchet->state, 8) && 0.57f < ratchet->f2AC)) {
                ratchet->vt->fn34(ratchet, 0x14, 1, 0, 1);
            } else {
                ratchet->vt->fn34(ratchet, 0x13, 1, 0, 1);
            }
            break;
        }
        if (!DecEq_0065D0A0(&ratchet->state_type, 6)) {
            break;
        }
        rec = &hero_attack_table[ratchet->h107C];
        if (DecEq_0065D0A0(&ratchet->state, 0x15) && ratchet->state_timer >= 0x1A && ratchet->b46A == 0 &&
            ratchet->s61C == 0 && (f32)rec->i10 <= ratchet->f628 &&
            (ratchet->pad->w1A0 & hero_pad_button_for_mp(8, ratchet->player)) &&
            pad_pressed_within(fire_buttons, 0xC, 0, ratchet->pad) != 0) {
            if (ratchet->s251C != 0) {
                hero_drop_flag_mp(ratchet, 0);
            } else {
                ratchet->vt->fn34(ratchet, 0x15, 1, 0, 1);
            }
            break;
        }
        if (ratchet->s61C != 0) {
            break;
        }
        if (ratchet->b46A != 0) {
            break;
        }
        if (!((f32)rec->i10 <= ratchet->f628)) {
            break;
        }
        {
            s32 lvl = ((s32)ratchet->f628 - rec->i0C) * 2;
            s32 press_window = lvl > 0 ? lvl : 1;
            if (press_window >= 13) {
                press_window = 12;
            }
            if (pad_pressed_within(fire_buttons, press_window, 0, ratchet->pad) == 0) {
                break;
            }
        }
        if ((ratchet->pad->w1A0 & hero_pad_button_for_mp(8, ratchet->player)) != 0) {
            if (ratchet->s251C != 0) {
                hero_drop_flag_mp(ratchet, 0);
            } else {
                ratchet->vt->fn34(ratchet, 0x15, 1, 0, 1);
            }
        } else {
            ratchet->vt->fn34(ratchet, 0x13, 1, 0, 1);
        }
        break;
    case 11: {
        s32 window = 4;
        if (ratchet->h2DE != 0) {
            window = 7;
        }
        if (DecEq_0065D0A0(&ratchet->state_type, 0) || DecEq_0065D0A0(&ratchet->state_type, 1) ||
            DecEq_0065D0A0(&ratchet->state_type, 0xC) || DecEq_0065D0A0(&ratchet->state_type, 4) ||
            DecEq_0065D0A0(&ratchet->state_type, 2) || DecEq_0065D0A0(&ratchet->state_type, 0x1E) ||
            DecEq_0065D0A0(&ratchet->state_type, 5) || DecEq_0065D0A0(&ratchet->state, 0x1D) ||
            DecEq_0065D0A0(&ratchet->state, 0x7D) || ratchet->b24FE != 0) {
            if (pad_pressed_within(fire_buttons, window, 0, ratchet->pad) == 0) {
                if ((ratchet->pad->w1A0 & fire_buttons) == 0) {
                    break;
                }
                if (ratchet->s470 < 0xD) {
                    break;
                }
            }
            if (ratchet->b15EE == 0) {
                break;
            }
            if (ratchet->h332 != 0) {
                break;
            }
            if (DecEq_0065D0A0(&ratchet->state, 0x2B)) {
                break;
            }
            ratchet->vt->fn34(ratchet, 0x2B, 1, 0, 1);
        }
        break;
    }
    case 6:
    case 12:
        if ((DecEq_0065D0A0(&ratchet->state, 0x22) || ratchet->b1A07 != 0) && ratchet->b24FF == 0 &&
            ratchet->f18F0 != 0.0f) {
            if (coll_line(&ratchet->f18F0, ratchet->unk730, 0x22, 0, 0) != 0) {
                if (coll_line(ratchet->unkE0, ratchet->unk730, 2, 0, 0) != 0) {
                    if (DecEq_0065D0A0(&ratchet->state, 0x22)) {
                        ratchet->vt->fn34(ratchet, 0, 1, 0, 1);
                    } else {
                        if (ratchet->s748 != 0) {
                            ratchet->s754 = 1;
                        } else if (DecEq_0065D0A0(&ratchet->state, 0) &&
                                   ratchet->p2524->b43 == ratchet->s2448) {
                            hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -2.0f);
                        }
                        ratchet->b1A07 = 0;
                        ratchet->b1A05 = 0;
                    }
                    ratchet->b1A0D = 0;
                    ratchet->b24FF = 1;
                }
            }
        } else {
            ratchet->b24FF = 0;
        }
        if (DecEq_0065D0A0(&ratchet->state, 0x1D)) {
            break;
        }
        if (ratchet->b24FE != 0) {
            break;
        }
        if (ratchet->b1A07 != 0) {
            break;
        }
        if (DecEq_0065D0A0(&ratchet->state, 0x22)) {
            break;
        }
        result = gadget_event_peek(&ratchet->b1A40, 0, 1, 0);
        if (result == 8) {
            if (DecEq_0065D0A0(&ratchet->state_type, 0xC) || DecEq_0065D0A0(&ratchet->state_type, 0) ||
                DecEq_0065D0A0(&ratchet->state, 3) ||
                (DecEq_0065D0A0(&ratchet->state_type, 1) && ratchet->f2468 < 0.7f)) {
                ratchet->vt->fn34(ratchet, 0x22, 1, 0, 1);
            } else {
                hero_fire_anim_start_mp(ratchet, -1);
                ratchet->b1A0D = 1;
            }
        } else if (result == 4) {
            moby_play_sound_mp(1, 0, ratchet->weapon_moby);
        }
        break;
    }
    if (ratchet->state_timer == start_timer) {
        owned_weapons = Dec2_0065D0A0(&ratchet->b1A40);
        if ((s16)owned_weapons < 0 && ratchet->s18D4 == 0xF) {
            f = Busy_0065D0A0(ratchet);
            if (f == 0 && (ratchet->q338 & 0xFFFFFFFF0000UL) == 0) {
                timer_tick_short(&ratchet->h24A0);
                if (ratchet->h24A0 != 0 && ratchet->h320 == 0 && ratchet->b378 == 0 &&
                    (DecEq_0065D0A0(&ratchet->state_type, 0) || DecEq_0065D0A0(&ratchet->state_type, 1) ||
                     DecEq_0065D0A0(&ratchet->state_type, 0xC) ||
                     ((DecEq_0065D0A0(&ratchet->state_type, 2) || DecEq_0065D0A0(&ratchet->state_type, 4)) &&
                      ratchet->s2D0 != 0))) {
                    if (ratchet->pad->w1A4 & hero_pad_button_for_mp(8, ratchet->player)) {
                        ratchet->vt->fn34(ratchet, 0x7D, 1, 0, 1);
                    }
                }
                if (ratchet->pad->w1A4 & hero_pad_button_for_mp(8, ratchet->player)) {
                    ratchet->h24A0 = 0x19;
                }
            }
        }
    }
    /* A state change restarts the timer. */
    return ratchet->state_timer < start_timer;
}
/* localdecomp:end func_L39_0065D0A0 */

/* localdecomp:start func_L39_0065F1A8 */
typedef union HeroPendingDecodeBuf {
    u8 b[8];
    u32 w[2];
} HeroPendingDecodeBuf;

typedef struct HeroPendingStateMethods {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} HeroPendingStateMethods;

typedef struct HeroPendingStateView {
    u8 pad0[0x14];
    HeroPendingStateMethods *vt;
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
} HeroPendingStateView;

extern u8 hero_value_decode_table[];
extern void hero_fire_anim_stop_mp(void *);

/* In hero state 0, 2 or 3, with the byte at +0x1A07 set, the word at +0x30C below 5 and little
   stick tilt, puts the hero into state 0x22 once the scrambled byte at +0x1A17 reads zero.
   Returns 1 if it did. */
s32 hero_pending_state_22_start_mp(HeroPendingStateView *ratchet) {
    HeroPendingDecodeBuf buf;

    if (({
            u32 r;
            u8 *q = &ratchet->b19E4;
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
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
            u8 *q = &ratchet->b19E4;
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
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
            u8 *q = &ratchet->b19E4;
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
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                r = b;
            }
            r == 0;
        })) {
        if (ratchet->b1A07 != 0 && ratchet->s30C < 5 && ratchet->f2468 < 0.7f) {
            if (({
                    u8 r;
                    u8 *q = &ratchet->b1A17;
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
                            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                        }
                        a = buf.w[0] ^ (u32)q;
                        b = buf.w[1] ^ a;
                        buf.w[0] = a;
                        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                        r = buf.b[4];
                    }
                    r;
                }) == 0) {
                hero_fire_anim_stop_mp(ratchet);
                ratchet->s754 = 2;
                ratchet->vt->fn34(ratchet, 0x22, 1, 0, 1);
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0065F1A8 */

/* localdecomp:start func_L39_0065F468 */
extern void fill_words(void *, s32, s32);
extern void *hero_construct_base_mp(u8 *p);
extern u8 mp_local_hero_vtable[];

/* Constructs a local player's hero record: clears its 0x4500 bytes, runs the base constructor,
   installs the local hero method table and sets two starting bytes. */
void hero_construct_local_mp(u8 *ratchet) {
    fill_words(ratchet, 0, 0x4500);
    hero_construct_base_mp(ratchet);
    *(u8 **)(ratchet + 0x14) = mp_local_hero_vtable;
    *(u8 *)(ratchet + 0x1A14) = 1;
    *(u8 *)(ratchet + 0x44EF) = 5;
}
/* localdecomp:end func_L39_0065F468 */

/* localdecomp:start func_L39_0065F4B8 */
typedef struct HeroUpdateVec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) HeroUpdateVec;

typedef union HeroUpdateDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroUpdateDecodeBuf;

typedef struct HeroPacketHeader {
    unsigned long x : 16;
    unsigned long y : 16;
    unsigned long z : 16;
    unsigned long seq : 8;
    unsigned long f56 : 1;
    unsigned long f57 : 1;
    unsigned long f58 : 2;
    unsigned long f60 : 4;
} HeroPacketHeader;

typedef struct HeroStatePacket {
    s32 w[4];
    HeroPacketHeader hdr;
    u8 data[0x88];
} HeroStatePacket;

typedef struct HeroUpdateMethods {
    u8 pad0[0x28];
    void (*fn28)(void *);
} HeroUpdateMethods;

typedef struct HeroUpdatePad {
    u8 pad0[0x1A0];
    s32 w1A0;
    u8 pad1A4[0x1CC - 0x1A4];
    s32 w1CC;
} HeroUpdatePad;

typedef struct HeroUpdateCamera {
    u8 pad0[0x27B];
    u8 b27B;
} HeroUpdateCamera;

typedef struct HeroLinkedMobyClass {
    u8 pad0[0x10];
    s32 w10;
} HeroLinkedMobyClass;

typedef struct HeroLinkedMoby {
    u8 pad0[0x24];
    HeroLinkedMobyClass *p24;
    u8 pad28[0x98 - 0x28];
    s32 w98;
} HeroLinkedMoby;

typedef struct HeroNetPlayerRecord {
    u8 pad0[0x48];
    s32 w48;
    u8 pad4C[0x80 - 0x4C];
    u16 h80;
    u16 h82;
    u16 h84;
} HeroNetPlayerRecord;

typedef struct HeroNetData {
    u8 pad0[4];
    HeroNetPlayerRecord *p4;
    u8 pad8[0x160 - 8];
    s32 w160;
    s32 w164;
    u8 pad168[4];
    s32 s16C;
    HeroUpdateVec v170;
    HeroUpdateVec v180;
    HeroUpdateVec v190;
} HeroNetData;

typedef struct HeroUpdateNetState {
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
} HeroUpdateNetState;

typedef struct HeroRequestSlot {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x1C - 0xC];
} HeroRequestSlot;

typedef struct HeroLocalUpdate {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ HeroUpdateMethods *vt;
    /* 0x0018 */ u8 pad18[0xA0 - 0x18];
    /* 0x00A0 */ HeroUpdateVec pos;
    /* 0x00B0 */ HeroUpdateVec vB0;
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
    /* 0x0424 */ HeroLinkedMoby *p424;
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
    /* 0x2530 */ HeroUpdateCamera *camera;
    /* 0x2534 */ HeroUpdatePad *pad;
    /* 0x2538 */ f32 f2538;
    /* 0x253C */ f32 f253C;
    /* 0x2540 */ f32 f2540;
    /* 0x2544 */ s32 player;
    /* 0x2548 */ u8 pad2548[4];
    /* 0x254C */ s32 s254C;
    /* 0x2550 */ s32 s2550;
    /* 0x2554 */ u8 pad2554[4];
    /* 0x2558 */ HeroNetData *net_data;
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
} HeroLocalUpdate;

__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern s32 frame_count_mp;
__asm__(".extern D_L39_002461DC, 4");
extern s32 mp_hero_packet_counter;
__asm__(".extern D_L39_002405CC, 16");
extern s32 mp_hero_packet_msg_type;
extern s32 D_L39_00352944 __attribute__((section(".data")));
extern HeroRequestSlot mp_request_slots[];
extern HeroLocalUpdate mp_local_heroes[];
extern HeroUpdateNetState mp_network_state;

extern f32 vec_distance_squared(void *, void *);
extern void hero_record_aim_history_mp();
extern void hero_camera_from_history_mp(void *);
extern void hero_anim_advance_mp(void *);
extern void message_show(s32, s32, s32);
extern void hero_update_mp(void *);
extern void hero_surface_update_mp(void *);
extern void hero_ledge_search_mp(void *, void *, void *, void *);
extern void hero_proximity_help_mp(u8 *);
extern void hero_find_aim_target_mp(void *, s32);
extern void hero_l39_update_state_mp(void *);
extern void func_L39_0063EE68_0065F4B8(void *);
extern void hero_queued_sounds_update_mp(void *);
extern void hero_offset_joint_targets_mp(void *);
extern s32 hero_camera_option_active_mp(void *);
extern void hero_aim_pitch_update_mp(void *);
extern void hero_idle_look_mp(void *);
extern void hero_look_at_target_mp(void *);
extern void func_L39_0063EE70_0065F4B8(void *);
extern void hero_joint_springs_update_mp(void *);
extern void vidcomic_rocket_trail_effects(void *);
extern void hero_moby_sync_mp(void *);
extern void hero_update_joints_mp(void *, s32);
extern void hero_items_update_mp(void *);
extern void hero_color_flicker_mp(void *);
extern void hero_mobys_hide_mp(void *);
extern void hero_mobys_show_mp(void *);
extern void hero_squash_stretch_mp(void *);
extern void hero_footsteps_update_mp(void *);
extern void hero_camera_update_mp(void *);
extern void moby_env_transition_apply(void *);
extern void func_L39_0063F0C0_0065F4B8(void *);
extern void hero_shadow_update_mp(void *);
extern void hero_camera_publish_mp(void *);
extern s32 pad_history_serialize(void *, void *);
extern void copy_memory_aligned(void *, void *, s32);
extern void pack_angles_mp(f32 *v, s32 *out);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void overlay_set_first_flag_mp(s32, s32);
extern void overlay_set_respawn_message_mp(s32, s32);
extern void hero_store_camera_settings_mp(u8 *);
extern void mp_hero_target_store(void *);


/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ u32 Dec_0065F4B8(u8 *scrambled) {
    HeroUpdateDecodeBuf work;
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
        *out_byte++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
    HeroUpdateDecodeBuf work;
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
        *out_byte++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
    HeroUpdateDecodeBuf work;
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

        *out_byte++ = hero_weapon_bits_decode_table[x];
    }
    a = work.w[0] ^ (u32)scrambled;
    b = work.w[1] ^ a;
    work.w[0] = a;
    work.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return work.h[2];
}


/* Returns nonzero while the hero is in state 1 or 0x1D, or has either of the flags at +0x24FE
   and +0x2500 set. */
static __inline__ s32 Busy_0065F4B8(HeroLocalUpdate *ratchet) {
    return DecEq_0065F4B8(&ratchet->state, 1) || DecEq_0065F4B8(&ratchet->state, 0x1D) || ratchet->b24FE != 0 ||
           ratchet->b2500 != 0;
}

/* Per-frame update of a local player's hero in multiplayer: runs movement, collision, weapons,
   camera and animation, sends his input, aim history, position and state to the other players,
   and copies his weapon masks into the shared player data. It also puts him back if something
   moved him far since the last frame. */
void hero_update_local_mp(HeroLocalUpdate *ratchet) {
    HeroUpdateVec last_position;
    f32 airborne_height;
    s32 airborne;
    s32 result;
    s32 input_size;
    s32 player_index;
    s32 weapon;
    u8 busy;
    u8 host;

    last_position.x = ratchet->f2538;
    last_position.y = ratchet->f253C;
    last_position.z = ratchet->f2540;
    if (100.0f < vec_distance_squared(&last_position, &ratchet->pos)) {
        ratchet->pos = last_position;
    }
    hero_record_aim_history_mp(ratchet);
    hero_camera_from_history_mp(ratchet);
    ratchet->h19E2 = 0;
    ratchet->h19E0 = 0;
    hero_anim_advance_mp(ratchet);
    if (mp_network_state.w170 == 0 && mp_network_state.w12C >= 2 &&
        mp_network_state.w7D0 < mp_network_state.w128 - 3000 && D_L39_00352944 > 0 &&
        D_L39_00352944 + 25000 < mp_network_state.w128) {
        ratchet->pad->w1CC = 1;
        ratchet->h320 = 2;
        mp_request_slots[ratchet->player].w0 = 5;
        mp_request_slots[ratchet->player].w8 = 2;
        message_show(0x18D2, 2, 0);
    }
    ratchet->vt->fn28(ratchet);
    hero_update_mp(ratchet);
    hero_surface_update_mp(ratchet);
    hero_ledge_search_mp(ratchet, &ratchet->pos, &ratchet->vB0, ratchet->x1540);
    hero_proximity_help_mp((u8 *)ratchet);
    airborne_height = 2.5f;
    if (ratchet->h370 == -1) {
        airborne_height = 10.0f;
    }
    airborne = ratchet->f2A8 == 0.0f || airborne_height < ratchet->f2AC;
    if (!DecEq_0065F4B8(&ratchet->state_type, 0x14) && !DecEq_0065F4B8(&ratchet->state, 0x83) && (ratchet->s478 == 11 || airborne)) {
        hero_find_aim_target_mp(ratchet, airborne);
        if (ratchet->s478 != 11 && airborne && (ratchet->b1A0E == 0 || ratchet->s251C != 0) && ratchet->b1A0B == 0 &&
            ratchet->b15EE != 0) {
            ratchet->b1A13 = 1;
        }
    }
    hero_l39_update_state_mp(ratchet);
    func_L39_0063EE68_0065F4B8(ratchet);
    hero_queued_sounds_update_mp(ratchet);
    hero_offset_joint_targets_mp(ratchet);
    if (ratchet->b1A08 != 0 || hero_camera_option_active_mp(ratchet) != 0 || DecEq_0065F4B8(&ratchet->state, 1) ||
        DecEq_0065F4B8(&ratchet->state, 0x1D) || ratchet->player == (frame_count_mp & 7)) {
        hero_aim_pitch_update_mp(ratchet);
    }
    hero_idle_look_mp(ratchet);
    hero_look_at_target_mp(ratchet);
    func_L39_0063EE70_0065F4B8(ratchet);
    hero_joint_springs_update_mp(ratchet);
    vidcomic_rocket_trail_effects(ratchet);
    hero_moby_sync_mp(ratchet);
    hero_update_joints_mp(ratchet, 0);
    hero_items_update_mp(ratchet);
    hero_color_flicker_mp(ratchet);
    result = hero_camera_option_active_mp(ratchet);
    if (ratchet->b1A0A != 0 || (result == 2 && !DecEq_0065F4B8(&ratchet->state_type, 0x14)) ||
        (result == 1 && (busy = Busy_0065F4B8(ratchet)) != 0) ||
        Dec16_0065F4B8(&ratchet->b314) != 0) {
        hero_mobys_hide_mp(ratchet);
    } else {
        hero_mobys_show_mp(ratchet);
    }
    hero_squash_stretch_mp(ratchet);
    hero_footsteps_update_mp(ratchet);
    hero_camera_update_mp(ratchet);
    moby_env_transition_apply(ratchet->moby);
    func_L39_0063F0C0_0065F4B8(ratchet);
    hero_shadow_update_mp(ratchet);
    if (hero_camera_option_active_mp(ratchet) != 0 && ratchet->s2450 != 4 && ratchet->s2450 != 0x51) {
        ratchet->s2450 = 0x20;
    } else if (ratchet->s2450 == 0x20) {
        ratchet->s2450 = 0;
    }
    hero_camera_publish_mp(ratchet);
    /* Player 0 holds back packets until this counter reaches 5. */
    if (ratchet->player == 0 && ratchet->b44EC < 5) {
        if ((ratchet->pad->w1A0 & hero_pad_button_for_mp(0x40, 0)) == 0 || ratchet->b44EC != 0) {
            ratchet->b44EC++;
        }
    } else {
        HeroStatePacket packet;

        if (mp_hero_packet_counter++ > 600) {
            mp_hero_packet_counter = 0;
        }
        /* Packet: four aim history words, the position in 1/64 units, then the recorded pad
           input. Every fifth packet appends rotation, state and exact position. */
        input_size = pad_history_serialize(ratchet->x430C, packet.data);
        if (input_size != 0) {
            packet.hdr.f57 = ratchet->b24C9;
            packet.hdr.f58 = 0;
            if (DecEq_0065F4B8(&ratchet->state, 0x31) &&
                !(host = ratchet->camera != 0 ? (ratchet->camera->b27B != 0 && DecEq_0065F4B8(&ratchet->state, 0x31)) : 0)) {
                packet.hdr.f58 = 1;
                copy_memory_aligned(&packet, ratchet->x431C, 8);
            } else {
                s32 k;

                for (k = 0; k < 4; k++) {
                    s32 m = (ratchet->idx - (4 - k) + 8) % 8;
                    if (ratchet->cnt - 1 < m) {
                        m = 0;
                    }
                    packet.w[k] = ratchet->hist[m];
                }
            }
            packet.hdr.x = ratchet->pos.x * 64.0f + 0.5f;
            packet.hdr.y = ratchet->pos.y * 64.0f + 0.5f;
            packet.hdr.z = ratchet->pos.z * 64.0f + 0.5f;
            if (--ratchet->b44EF == 0) {
                s32 packed_rotation;

                ratchet->b44EF = 5;
                pack_angles_mp(&ratchet->vB0.x, &packed_rotation);
                copy_memory_aligned(&packet.data[input_size], &packed_rotation, 4);
                input_size += 4;
                packet.data[input_size++] = Dec_0065F4B8(&ratchet->state);
                copy_memory_aligned(&packet.data[input_size], &ratchet->pos, 12);
                input_size += 12;
                packet.hdr.f56 = 1;
            } else {
                packet.hdr.f56 = 0;
            }
            packet.hdr.seq = ratchet->b44ED++;
            packet.hdr.f60 = (u8)ratchet->w4324;
            ratchet->b44EE = 0;
            if (mp_network_state.w170 == 0) {
                dme_send_app(mp_network_state.b7D4 | 0x80, mp_network_state.w4, -1, mp_hero_packet_msg_type,
                              input_size + 0x18, &packet);
            }
        } else {
            ratchet->b44EE++;
        }
    }
    if (ratchet->net_data->s16C >= 0 && mp_network_state.w128 >= ratchet->net_data->s16C) {
        ratchet->net_data->v190 = ratchet->net_data->v180;
        ratchet->net_data->w160 = ratchet->net_data->w164;
        ratchet->net_data->v180 = ratchet->net_data->v170;
        ratchet->net_data->w164 = ratchet->net_data->s16C - 0xF5;
        ratchet->net_data->s16C = -1;
    }
    for (player_index = 0; player_index < *mp_local_player_count; player_index++) {
        if (&mp_local_heroes[player_index] == ratchet) {
            break;
        }
    }
    if (DecEq_0065F4B8(&ratchet->state_type, 0x14)) {
        overlay_set_first_flag_mp(player_index, 1);
        overlay_set_respawn_message_mp(player_index, 1);
    } else {
        overlay_set_first_flag_mp(player_index, 0);
        overlay_set_respawn_message_mp(player_index, 0);
    }
    if (ratchet->net_data != 0) {
        hero_store_camera_settings_mp((u8 *)ratchet);
        ratchet->net_data->p4->w48 = ratchet->s478;
        mp_hero_target_store(ratchet);
        ratchet->net_data->p4->h84 = 0;
        for (weapon = 0; weapon < 16; weapon++) {
            if (Dec2_0065F4B8(&ratchet->weapon_ammo[weapon]) != 0 || weapon == 11 || weapon == 14 || weapon == 15) {
                ratchet->net_data->p4->h84 |= 1 << weapon;
            }
        }
        ratchet->net_data->p4->h80 = Dec2_0065F4B8(&ratchet->owned_weapons);
        ratchet->net_data->p4->h82 = Dec2_0065F4B8(&ratchet->b1A41);
    }
    if (ratchet->b1A0A == 0 && mp_player_settings.bA4[ratchet->player] == 2 && !DecEq_0065F4B8(&ratchet->state, 0x90)) {
        ratchet->p424->w98 = ratchet->p424->p24->w10;
    }
    if (++ratchet->s2550 > 100) {
        s32 exit_mode = ratchet->s254C;
        if (exit_mode == 1 || exit_mode == 3 || exit_mode == 4 || exit_mode == 2) {
            if (exit_mode == 3) {
                ratchet->s254C = 5;
            } else if (exit_mode == 4) {
                ratchet->s254C = 6;
            } else {
                ratchet->s254C = 0;
            }
        }
    }
    ratchet->f2538 = ratchet->pos.x;
    ratchet->f253C = ratchet->pos.y;
    ratchet->f2540 = ratchet->pos.z;
}
/* localdecomp:end func_L39_0065F4B8 */

/* localdecomp:start func_L39_006606E0 */
typedef struct HeroHandSlot {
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
} HeroHandSlot;

typedef struct MpWeaponFireRow {
    /* 0x00 */ u8 pad0[0xB];
    /* 0x0B */ s8 b0B;
    /* 0x0C */ u8 pad0C[0x21 - 0xC];
    /* 0x21 */ s8 b21;
    /* 0x22 */ u8 pad22[0x28 - 0x22];
    /* 0x28 */ f32 f28;
    /* 0x2C */ u8 pad2C[0x80 - 0x2C];
} MpWeaponFireRow;

typedef struct HeroHandFire {
    /* 0x000 */ u8 pad0[0x2F0];
    /* 0x2F0 */ s32 s2F0;
    /* 0x2F4 */ u8 pad2F4[0x320 - 0x2F4];
    /* 0x320 */ s16 h320;
    /* 0x322 */ u8 pad322[0x328 - 0x322];
    /* 0x328 */ f32 f328;
    /* 0x32C */ u8 pad32C[0x458 - 0x32C];
    /* 0x458 */ HeroHandSlot ent[1];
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
} HeroHandFire;

typedef union HeroFireDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroFireDecodeBuf;

extern u8 hero_value_decode_table[];

/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static inline u32 Dec_006606E0(u8 *scrambled) {
    HeroFireDecodeBuf work;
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
        *out_byte++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
extern s32 frame_count_mp;
extern u32 mp_menu_frame_count;
extern u8 hero_fire_frame_decode_table[];
extern u8 hero_fire_frame_spare_handle[];
extern MpWeaponFireRow mp_weapon_table[];

extern s32 pad_buttons_latest_mp(void *);
extern s32 hero_ammo_mp(void *, s32);
extern s32 hero_ammo_use_mp(void *, s32, s32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void gadget_event_add(void *, s32, s32, s32, s32, s32);

/* Returns the hero pointer advanced by i hand slots, so that ent[0] of the result is slot i. */
static inline HeroHandFire *Slot_006606E0(HeroHandFire *ratchet, s32 slot) {
    return (HeroHandFire *)((u8 *)ratchet + slot * 0x50);
}

/* Returns the weapon table row for weapon id mode, following the row's link to the upgraded row
   when the hero's weapon is upgraded. */
static inline MpWeaponFireRow *TabGet_006606E0(HeroHandFire *ratchet, s32 weapon_id) {
    MpWeaponFireRow *row;
    if (hero_weapon_upgraded_mp((u8 *)ratchet, weapon_id)) {
        row = &mp_weapon_table[((MpWeaponFireRow *)((u8 *)mp_weapon_table + (weapon_id << 7)))->b21];
    } else {
        row = (MpWeaponFireRow *)((u8 *)mp_weapon_table + (weapon_id << 7));
    }
    return row;
}

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. */
static inline void Prep_006606E0(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++hero_fire_frame_decode_table[0];
    } else {
        old_index = *scrambled;
        *scrambled = hero_fire_frame_spare_handle[0];
        hero_fire_frame_spare_handle[0] = old_index;
    }
}

/* Stores value as a scrambled 32-bit value at scrambled: moves it to another table slot, masks
   it with a key picked by the address and scatters the eight bytes through the table. */
static inline void SetW_006606E0(u8 *scrambled, s32 value) {
    u8 *address = scrambled;
    HeroFireDecodeBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    Prep_006606E0(scrambled);
    key = ((u32 *)hero_fire_frame_decode_table)[((u32)address * mp_menu_frame_count) % 0x182];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[0] = (u32)scrambled ^ key;
    work.w[1] = value ^ key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        hero_fire_frame_decode_table[m + ((k + i) & 7) * 0xC1] = *in_byte++;
    }
}

/* Handles the fire button of the weapon in hand slot 0 (nothing happens for other slots, or for
   weapon 10): tracks press and release, and when the hero's state allows it, fires the shot or
   signals a dry fire, starts the cooldown and records the frame it was fired. */
void hero_weapon_trigger_mp(HeroHandFire *ratchet, s32 slot) {
    s32 weapon_id = Slot_006606E0(ratchet, slot)->ent[0].f20;
    s32 held;
    s32 blocked;
    MpWeaponFireRow *weapon_row;
    HeroHandFire *hand;

    if (slot == 0) {
        if (weapon_id != 10 && ratchet->h320 == 0 && ratchet->ent[0].f18 >= 4) {
            held = 0;
            blocked = 0;
            if ((ratchet->q1A08 & 0xFFFFFF00000000UL) != 0 ||
                DecEq_006606E0(&ratchet->b19E6, 0x14) || DecEq_006606E0(&ratchet->b19E4, 0x66) ||
                DecEq_006606E0(&ratchet->b19E4, 0x64) || ratchet->h2488 != 0) {
                blocked = 1;
            }
            if (blocked == 0 && (pad_buttons_latest_mp(ratchet->p2534) & (hand = Slot_006606E0(ratchet, slot))->ent[0].f8) != 0) {
                held = 1;
                if (hero_ammo_mp(ratchet, weapon_id)) {
                    if (hand->ent[0].b0 == 0) {
                        hand->ent[0].b0 = 1;
                        gadget_event_add(&ratchet->b1A40, 1, -1, -1, 0, 0);
                    }
                } else if (hand->ent[0].b0 == 1) {
                    hand->ent[0].b0 = 0;
                    gadget_event_add(&ratchet->b1A40, 2, -1, -1, 0, 0);
                }
            } else if (Slot_006606E0(ratchet, slot)->ent[0].b0 == 1) {
                Slot_006606E0(ratchet, slot)->ent[0].b0 = 0;
                gadget_event_add(&ratchet->b1A40, 2, -1, -1, 0, 0);
            }
            if (blocked != 0) {
                return;
            }
            if (DecEq_006606E0(&ratchet->b19E4, 0x1D) && ratchet->s2F0 < 0x11) {
                return;
            }
            if (Slot_006606E0(ratchet, slot)->ent[0].f18 < 0x13) {
                return;
            }
            if (ratchet->f328 != 0.0f) {
                return;
            }
            if (DecEq_006606E0(&ratchet->b19E4, 0xE) && 25.0f < ratchet->f628 && ratchet->f628 < 35.0f) {
                return;
            }
            if (DecEq_006606E0(&ratchet->b19E4, 0xB) && ratchet->s14E4 == 3 && 10.0f < ratchet->f628 &&
                ratchet->f628 < 20.0f) {
                return;
            }
            if (held == 0) {
                return;
            }
            weapon_row = TabGet_006606E0(ratchet, weapon_id);
            if (weapon_row->b0B != 0 ||
                ((DecEq_006606E0(&ratchet->b19E6, 0) || DecEq_006606E0(&ratchet->b19E6, 1) ||
                  DecEq_006606E0(&ratchet->b19E6, 0xC) || DecEq_006606E0(&ratchet->b19E6, 5) ||
                  DecEq_006606E0(&ratchet->b19E6, 0xF) ||
                  (DecEq_006606E0(&ratchet->b19E6, 4) && ratchet->b153C != 0)) &&
                 ratchet->b1A07 == 0) ||
                (DecEq_006606E0(&ratchet->b19E4, 0x22) && 20.0f < ratchet->f628)) {
                weapon_row = TabGet_006606E0(ratchet, weapon_id);
                if ((weapon_row->b0B == 0 && hero_ammo_mp(ratchet, -1)) || hero_ammo_use_mp(ratchet, -1, 1)) {
                    gadget_event_add(&ratchet->b1A40, 8, -1, -1, 0, 0);
                    weapon_row = TabGet_006606E0(ratchet, weapon_id);
                    if (weapon_row->b0B == 0) {
                        ratchet->ent[0].b11 = 0x11;
                    }
                } else {
                    gadget_event_add(&ratchet->b1A40, 4, -1, -1, 0, 0);
                }
                weapon_row = TabGet_006606E0(ratchet, weapon_id);
                ratchet->f328 = 1.0f / weapon_row->f28;
                SetW_006606E0(&ratchet->b1A42[weapon_id], frame_count_mp);
            }
        }
    }
}
/* localdecomp:end func_L39_006606E0 */

/* localdecomp:start func_L39_00661268 */
/* Returns the moby of the vehicle the hero is in (the word at +0x2D0 of the record at hero
   +0x2528), or 0 when there is none. */
s32 hero_vehicle_moby_mp(u8 *ratchet) {
    u8 *vehicle = *(u8 **)(ratchet + 9512);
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
} HeroStickInput;

extern void hero_strafe_buttons_update_mp(HeroStickInput *);
extern s32 hero_pad_button_for_mp(s32, s32);
extern f32 stick_magnitude_mp(HeroStickInput *, f32 *);
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);

/* Reads a local player's pad into the hero's stick input: tracks how long the pad byte at +0x1D4
   has been on or off, copies the left stick (y negated), falls back to the directional buttons
   when the stick is near center, and computes the tilt strength and angle. */
void hero_read_stick_mp(HeroStickInput *ratchet) {
    S_65E9B0_Pad *pad;
    s32 buttons;
    s32 direction;
    s32 vertical;

    hero_strafe_buttons_update_mp(ratchet);
    if ((ratchet->pad->mask & hero_pad_button_for_mp(4, ratchet->port)) == 0) {
        ratchet->h338 = 0;
    }
    if (ratchet->pad->flag != 0) {
        ratchet->c300 = 0;
        ratchet->c304++;
    } else {
        ratchet->c304 = 0;
        ratchet->c300++;
    }
    ratchet->x = ratchet->pad->x;
    ratchet->y = -ratchet->pad->y;
    ratchet->f248C = stick_magnitude_mp(ratchet, &ratchet->x);
    if (vec_length_xy(&ratchet->x) < 0.25f) {
        pad = ratchet->pad;
        direction = ((pad->buttons >> 13) & 1) - ((pad->buttons >> 15) & 1);
        ratchet->x = (f32)direction;
        buttons = pad->buttons;
        direction = (buttons >> 14) & 1;
        if (buttons & 0x1000) {
            vertical = 1 - direction;
        } else {
            vertical = -direction;
        }
        ratchet->y = (f32)vertical;
    }
    ratchet->f2468 = stick_magnitude_mp(ratchet, &ratchet->x);
    ratchet->f246C = fast_atan2(ratchet->x, ratchet->y);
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
} HeroAimHistory;

extern void matrix_to_angles(void *a, f32 *out);
extern void pack_angles_mp(f32 *v, s32 *out);
extern void pack_position_mp(u8 *target, s32 *out);

/* Adds the camera's current aim and position, each packed into one word, to the hero's
   eight-entry history, unless the camera is in mode 33. */
void hero_record_aim_history_mp(HeroAimHistory *ratchet) {
    f32 angles[4];
    if (*(s16 *)(*(u8 **)(ratchet->camera + 80) + 134) == 33) {
        return;
    }
    matrix_to_angles(ratchet->camera + 896, angles);
    pack_angles_mp(angles, &ratchet->aim_history[ratchet->index]);
    pack_position_mp(ratchet->camera, &ratchet->position_history[ratchet->index]);
    ratchet->index = (ratchet->index + 1) % 8;
    ratchet->count++;
    if (ratchet->count > 8) {
        ratchet->count = 8;
    }
}
/* localdecomp:end func_L39_006613D0 */
