#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hero_types.h"
#include "structs/globals_movie.h"

/* localdecomp:start func_L39_0065A7C8 */


typedef struct HeroAttackInput {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ HeroAttackMethods *vt;
    /* 0x018 */ u8 pad18[0xE0 - 0x18];
    /* 0x0E0 */ u8 unk_E0[0x2AC - 0xE0];
    /* 0x2AC */ f32 ground_distance;
    /* 0x2B0 */ u8 pad2B0[0x2D0 - 0x2B0];
    /* 0x2D0 */ s32 ground_frames;
    /* 0x2D4 */ u8 pad2D4[4];
    /* 0x2D8 */ s16 magnet_mode;
    /* 0x2DA */ u8 pad2DA[4];
    /* 0x2DE */ s16 air_frames;
    /* 0x2E0 */ u8 pad2E0[0x2F0 - 0x2E0];
    /* 0x2F0 */ s32 state_timer;
    /* 0x2F4 */ u8 pad2F4[0x320 - 0x2F4];
    /* 0x320 */ s16 timer;
    /* 0x322 */ u8 pad322[0x332 - 0x322];
    /* 0x332 */ s16 unk_332;
    /* 0x334 */ u8 pad334[4];
    /* 0x338 */ unsigned long unk_338;
    /* 0x340 */ u8 pad340[0x378 - 0x340];
    /* 0x378 */ u8 unk_378;
    /* 0x379 */ u8 pad379[0x450 - 0x379];
    /* 0x450 */ struct Moby *weapon_moby;
    /* 0x454 */ u8 pad454[0x460 - 0x454];
    /* 0x460 */ s32 fire_button;
    /* 0x464 */ u8 pad464[0x46A - 0x464];
    /* 0x46A */ u8 thrown;
    /* 0x46B */ u8 pad46B[0x470 - 0x46B];
    /* 0x470 */ s32 unk_470;
    /* 0x474 */ s32 unk_474;
    /* 0x478 */ s32 weapon_id;
    /* 0x47C */ u8 pad47C[0x61C - 0x47C];
    /* 0x61C */ s32 anim_changing;
    /* 0x620 */ u8 pad620[8];
    /* 0x628 */ f32 anim_frame;
    /* 0x62C */ u8 pad62C[0x730 - 0x62C];
    /* 0x730 */ u8 unk_730[0x748 - 0x730];
    /* 0x748 */ s32 fire_layers;
    /* 0x74C */ u8 pad74C[8];
    /* 0x754 */ s32 unk_754;
    /* 0x758 */ u8 pad758[0x107C - 0x758];
    /* 0x107C */ s16 attack_record;
    /* 0x107E */ u8 pad107E[0x1310 - 0x107E];
    /* 0x1310 */ s32 look_cam_mode;
    /* 0x1314 */ u8 pad1314[0x14AC - 0x1314];
    /* 0x14AC */ u8 landed_frames;
    /* 0x14AD */ u8 pad14AD;
    /* 0x14AE */ u8 past_jump_apex;
    /* 0x14AF */ u8 pad14AF[0x14E4 - 0x14AF];
    /* 0x14E4 */ s32 flip_direction;
    /* 0x14E8 */ u8 pad14E8[0x15EE - 0x14E8];
    /* 0x15EE */ u8 swing_target_in_sight;
    /* 0x15EF */ u8 pad15EF[0x18D4 - 0x15EF];
    /* 0x18D4 */ s32 unk_18D4;
    /* 0x18D8 */ u8 pad18D8[0x18F0 - 0x18D8];
    /* 0x18F0 */ f32 unk_18F0;
    /* 0x18F4 */ u8 pad18F4[0x19E4 - 0x18F4];
    /* 0x19E4 */ u8 state;
    /* 0x19E5 */ u8 pad19E5;
    /* 0x19E6 */ u8 state_type;
    /* 0x19E7 */ u8 pad19E7[0x1A05 - 0x19E7];
    /* 0x1A05 */ u8 unk_1A05;
    /* 0x1A06 */ u8 pad1A06;
    /* 0x1A07 */ u8 firing;
    /* 0x1A08 */ u8 pad1A08[0x1A0C - 0x1A08];
    /* 0x1A0C */ u8 tilt_disabled;
    /* 0x1A0D */ u8 unk_1A0D;
    /* 0x1A0E */ u8 pad1A0E[0x1A14 - 0x1A0E];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 pad1A15[0x1A40 - 0x1A15];
    /* 0x1A40 */ u8 unk_1A40;
    /* 0x1A41 */ u8 pad1A41[0x2448 - 0x1A41];
    /* 0x2448 */ s32 unk_2448;
    /* 0x244C */ u8 pad244C[0x2468 - 0x244C];
    /* 0x2468 */ f32 stick_mag;
    /* 0x246C */ u8 pad246C[0x24A0 - 0x246C];
    /* 0x24A0 */ s16 timer2;
    /* 0x24A2 */ u8 pad24A2[0x24FE - 0x24A2];
    /* 0x24FE */ u8 unk_24FE;
    /* 0x24FF */ u8 unk_24FF;
    /* 0x2500 */ u8 unk_2500;
    /* 0x2501 */ u8 pad2501[0x251C - 0x2501];
    /* 0x251C */ s32 unk_251C;
    /* 0x2520 */ u8 pad2520[4];
    /* 0x2524 */ struct Moby *body_moby;
    /* 0x2528 */ u8 pad2528[0x2534 - 0x2528];
    /* 0x2534 */ HeroAttackPad *unk_2534;
    /* 0x2538 */ u8 pad2538[0x2544 - 0x2538];
    /* 0x2544 */ s32 player;
} HeroAttackInput;


extern struct MpPlayerSettings mp_player_settings_us;
extern u8 hero_value_decode_table_us[];
extern u8 hero_weapon_bits_decode_table_us[];
extern struct HeroAttackRow hero_attack_table_l39_us[];

extern s32 pad_pressed_within(s32, s32, void *, void *);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern s32 hero_moby_is_wrench_mp(void *, void *);
extern void hero_drop_flag_mp_us(void *, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern s32 hero_fire_sequence_mp(void *, s32);
extern s32 gadget_event_peek_us(void *, s32, s32, s32);
extern void hero_fire_anim_start_mp_us(void *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 timer_tick_short_us(void *);

static inline u32 Dec_0065D0A0(u8 *q) {
    HeroAttackDecodeBuf buf;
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

static inline s32 DecEq_0065D0A0(u8 *q, s32 v) {
    return Dec_0065D0A0(q) == v;
}

static inline s32 Busy_0065D0A0(HeroAttackInput *s) {
    return DecEq_0065D0A0(&s->state, 1) || DecEq_0065D0A0(&s->state, 0x1D) ||
           s->unk_24FE != 0 || s->unk_2500 != 0;
}

static inline u16 Dec2_0065D0A0(u8 *q) {
    HeroAttackDecodeBuf buf;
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

/* Decides from the player's state, its pad flags and the held object whether an action starts,
 * returning 0 when the player is busy and otherwise checking its mode (10 and others) with decoded
 * state fields and pad_pressed_within. */
s32 hero_attack_input_mp_us(HeroAttackInput *s) {
    s32 flags;
    s32 out;
    s32 base;
    s32 mode;
    s32 x;
    struct HeroAttackRow *rec;
    struct Moby *obj;
    u8 f;
    u8 c16;
    u16 bits;

    if (s->tilt_disabled != 0) {
        if (s->weapon_id != 10 || s->magnet_mode != 1) {
            return 0;
        }
    }
    if (s->weapon_moby == 0) {
        return 0;
    }
    if (s->thrown != 0) {
        return 0;
    }
    if (s->unk_474 != 2) {
        return 0;
    }
    mode = s->weapon_id;
    flags = s->fire_button;
    if (mp_player_settings_us.time[s->player] != 0) {
        if (flags & 0x20) {
            flags |= 8;
        }
    }
    base = s->state_timer;
    switch (mode) {
    case 10:
        if (s->unk_378 != 0) {
            break;
        }
        if (DecEq_0065D0A0(&s->state_type, 0) || DecEq_0065D0A0(&s->state_type, 1) ||
            (DecEq_0065D0A0(&s->state_type, 4) && s->landed_frames != 0)) {
            if (pad_pressed_within(flags, 10, &out, s->unk_2534) == 0) {
                break;
            }
            if (s->timer != 0) {
                break;
            }
            obj = s->weapon_moby;
            if (obj == 0) {
                break;
            }
            if (hero_moby_is_wrench_mp(s, obj) == 0) {
                break;
            }
            if (obj->state != 0) {
                break;
            }
            if (s->unk_24FE != 0) {
                break;
            }
            if ((s->unk_2534->held & hero_pad_button_for_mp_us(8, s->player)) != 0 ||
                ((f = Busy_0065D0A0(s)) != 0 &&
                 (s->state_timer >= 0x15 || mp_player_settings_us.time[s->player] == 1))) {
                c16 = 0;
                f = Busy_0065D0A0(s);
                if (f != 0) {
                    if (s->state_timer >= 0x15 || s->look_cam_mode == 1) {
                        c16 = 1;
                    }
                }
                if (c16 == 0 || s->is_local == 0) {
                    if (s->unk_251C != 0) {
                        hero_drop_flag_mp_us(s, 0);
                    } else {
                        s->vt->fn34(s, 0x15, 1, 0, 1);
                    }
                } else {
                    hero_anim_set_mp(s, 0x1A, 0, 0, 3.0f);
                }
                s->unk_24FE = c16;
            } else {
                s->vt->fn34(s, 0x13, 1, 0, 1);
            }
            break;
        }
        if ((DecEq_0065D0A0(&s->state, 7) || DecEq_0065D0A0(&s->state, 9) ||
             DecEq_0065D0A0(&s->state, 8) || DecEq_0065D0A0(&s->state, 6) ||
             (DecEq_0065D0A0(&s->state, 0xE) && 32.0f < s->anim_frame) ||
             (DecEq_0065D0A0(&s->state, 0xB) && s->flip_direction != 3 && 18.0f < s->anim_frame) ||
             (DecEq_0065D0A0(&s->state, 0xB) && s->flip_direction == 3 && 20.0f < s->anim_frame) ||
             DecEq_0065D0A0(&s->state, 0x2C) || DecEq_0065D0A0(&s->state, 0x11)) &&
            s->state_timer >= 11) {
            s32 lim = 14;
            if (DecEq_0065D0A0(&s->state, 0xB) || DecEq_0065D0A0(&s->state, 0xE)) {
                lim = 18;
            }
            if (pad_pressed_within(flags, lim, 0, s->unk_2534) == 0) {
                break;
            }
            if ((s->past_jump_apex == 0 ? 0.1f < s->ground_distance : 0.57f < s->ground_distance) ||
                (DecEq_0065D0A0(&s->state, 8) && 0.57f < s->ground_distance)) {
                s->vt->fn34(s, 0x14, 1, 0, 1);
            } else {
                s->vt->fn34(s, 0x13, 1, 0, 1);
            }
            break;
        }
        if (!DecEq_0065D0A0(&s->state_type, 6)) {
            break;
        }
        rec = &hero_attack_table_l39_us[s->attack_record];
        if (DecEq_0065D0A0(&s->state, 0x15) && s->state_timer >= 0x1F && s->thrown == 0 &&
            s->anim_changing == 0 && (f32)rec->chain_from <= s->anim_frame &&
            (s->unk_2534->held & hero_pad_button_for_mp_us(8, s->player)) &&
            pad_pressed_within(flags, 15, 0, s->unk_2534) != 0) {
            if (s->unk_251C != 0) {
                hero_drop_flag_mp_us(s, 0);
            } else {
                s->vt->fn34(s, 0x15, 1, 0, 1);
            }
            break;
        }
        if (s->anim_changing != 0) {
            break;
        }
        if (s->thrown != 0) {
            break;
        }
        if (!((f32)rec->chain_from <= s->anim_frame)) {
            break;
        }
        {
            s32 lvl = ((s32)s->anim_frame - rec->buffer_from) * 2;
            s32 n2 = lvl > 0 ? lvl : 1;
            if (n2 >= 16) {
                n2 = 15;
            }
            if (pad_pressed_within(flags, n2, 0, s->unk_2534) == 0) {
                break;
            }
        }
        if ((s->unk_2534->held & hero_pad_button_for_mp_us(8, s->player)) != 0) {
            if (s->unk_251C != 0) {
                hero_drop_flag_mp_us(s, 0);
            } else {
                s->vt->fn34(s, 0x15, 1, 0, 1);
            }
        } else {
            s->vt->fn34(s, 0x13, 1, 0, 1);
        }
        break;
    case 11: {
        s32 id = 5;
        if (s->air_frames != 0) {
            id = 8;
        }
        if (DecEq_0065D0A0(&s->state_type, 0) || DecEq_0065D0A0(&s->state_type, 1) ||
            DecEq_0065D0A0(&s->state_type, 0xC) || DecEq_0065D0A0(&s->state_type, 4) ||
            DecEq_0065D0A0(&s->state_type, 2) || DecEq_0065D0A0(&s->state_type, 0x1E) ||
            DecEq_0065D0A0(&s->state_type, 5) || DecEq_0065D0A0(&s->state, 0x1D) ||
            DecEq_0065D0A0(&s->state, 0x7D) || s->unk_24FE != 0) {
            if (pad_pressed_within(flags, id, 0, s->unk_2534) == 0) {
                if ((s->unk_2534->held & flags) == 0) {
                    break;
                }
                if (s->unk_470 < 0x10) {
                    break;
                }
            }
            if (s->swing_target_in_sight == 0) {
                break;
            }
            if (s->unk_332 != 0) {
                break;
            }
            if (DecEq_0065D0A0(&s->state, 0x2B)) {
                break;
            }
            s->vt->fn34(s, 0x2B, 1, 0, 1);
        }
        break;
    }
    case 6:
    case 12:
        if ((DecEq_0065D0A0(&s->state, 0x22) || s->firing != 0) && s->unk_24FF == 0 &&
            s->unk_18F0 != 0.0f) {
            if (coll_line_us(&s->unk_18F0, s->unk_730, 0x22, 0, 0) != 0) {
                if (coll_line_us(s->unk_E0, s->unk_730, 2, 0, 0) != 0) {
                    if (DecEq_0065D0A0(&s->state, 0x22)) {
                        s->vt->fn34(s, 0, 1, 0, 1);
                    } else {
                        if (s->fire_layers != 0) {
                            s->unk_754 = 1;
                        } else if (DecEq_0065D0A0(&s->state, 0) &&
                                   s->body_moby->cur_seq == s->unk_2448) {
                            hero_anim_set_mp(s, hero_fire_sequence_mp(s, 0), 0, 0, -2.0f);
                        }
                        s->firing = 0;
                        s->unk_1A05 = 0;
                    }
                    s->unk_1A0D = 0;
                    s->unk_24FF = 1;
                }
            }
        } else {
            s->unk_24FF = 0;
        }
        if (DecEq_0065D0A0(&s->state, 0x1D)) {
            break;
        }
        if (s->unk_24FE != 0) {
            break;
        }
        if (s->firing != 0) {
            break;
        }
        if (DecEq_0065D0A0(&s->state, 0x22)) {
            break;
        }
        x = gadget_event_peek_us(&s->unk_1A40, 0, 1, 0);
        if (x == 8) {
            if (DecEq_0065D0A0(&s->state_type, 0xC) || DecEq_0065D0A0(&s->state_type, 0) ||
                DecEq_0065D0A0(&s->state, 3) ||
                (DecEq_0065D0A0(&s->state_type, 1) && s->stick_mag < 0.7f)) {
                s->vt->fn34(s, 0x22, 1, 0, 1);
            } else {
                hero_fire_anim_start_mp_us(s, -1);
                s->unk_1A0D = 1;
            }
        } else if (x == 4) {
            moby_play_sound_mp(1, 0, s->weapon_moby);
        }
        break;
    }
    if (s->state_timer == base) {
        bits = Dec2_0065D0A0(&s->unk_1A40);
        if ((s16)bits < 0 && s->unk_18D4 == 0xF) {
            f = Busy_0065D0A0(s);
            if (f == 0 && (s->unk_338 & 0xFFFFFFFF0000UL) == 0) {
                timer_tick_short_us(&s->timer2);
                if (s->timer2 != 0 && s->timer == 0 && s->unk_378 == 0 &&
                    (DecEq_0065D0A0(&s->state_type, 0) || DecEq_0065D0A0(&s->state_type, 1) ||
                     DecEq_0065D0A0(&s->state_type, 0xC) ||
                     ((DecEq_0065D0A0(&s->state_type, 2) || DecEq_0065D0A0(&s->state_type, 4)) &&
                      s->ground_frames != 0))) {
                    if (s->unk_2534->pressed & hero_pad_button_for_mp_us(8, s->player)) {
                        s->vt->fn34(s, 0x7D, 1, 0, 1);
                    }
                }
                if (s->unk_2534->pressed & hero_pad_button_for_mp_us(8, s->player)) {
                    s->timer2 = 0x1E;
                }
            }
        }
    }
    return s->state_timer < base;
}
/* localdecomp:end func_L39_0065A7C8 */
