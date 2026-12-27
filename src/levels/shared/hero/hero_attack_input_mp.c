#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_attack_input_mp.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/globals_hero.h"
#include "structs/globals_vehicles.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"
#include "structs/globals_movie.h"
#include "structs/globals_network.h"
#include "structs/globals_camera.h"


/* localdecomp:start func_L39_0065D0A0 */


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
    /* 0x2534 */ HeroAttackPad *pad;
    /* 0x2538 */ u8 pad2538[0x2544 - 0x2538];
    /* 0x2544 */ s32 player;
} HeroAttackInput;


extern struct MpPlayerSettings mp_player_settings;
extern u8 hero_value_decode_table[];
extern u8 hero_weapon_bits_decode_table[];
extern struct HeroAttackRow hero_attack_table[];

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

/* Returns nonzero while the hero is in state 1 or 0x1D, or has either of the flags set. */
static inline s32 Busy_0065D0A0(HeroAttackInput *ratchet) {
    return DecEq_0065D0A0(&ratchet->state, 1) || DecEq_0065D0A0(&ratchet->state, 0x1D) ||
           ratchet->unk_24FE != 0 || ratchet->unk_2500 != 0;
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
    struct HeroAttackRow *rec;
    struct Moby *weapon_moby;
    u8 f;
    u8 c16;
    u16 owned_weapons;

    if (ratchet->tilt_disabled != 0) {
        if (ratchet->weapon_id != 10 || ratchet->magnet_mode != 1) {
            return 0;
        }
    }
    if (ratchet->weapon_moby == 0) {
        return 0;
    }
    if (ratchet->thrown != 0) {
        return 0;
    }
    if (ratchet->unk_474 != 2) {
        return 0;
    }
    weapon_id = ratchet->weapon_id;
    fire_buttons = ratchet->fire_button;
    if (mp_player_settings.time[ratchet->player] != 0) {
        if (fire_buttons & 0x20) {
            fire_buttons |= 8;
        }
    }
    start_timer = ratchet->state_timer;
    switch (weapon_id) {
    case 10:
        if (ratchet->unk_378 != 0) {
            break;
        }
        if (DecEq_0065D0A0(&ratchet->state_type, 0) || DecEq_0065D0A0(&ratchet->state_type, 1) ||
            (DecEq_0065D0A0(&ratchet->state_type, 4) && ratchet->landed_frames != 0)) {
            if (pad_pressed_within(fire_buttons, 8, &out, ratchet->pad) == 0) {
                break;
            }
            if (ratchet->timer != 0) {
                break;
            }
            weapon_moby = ratchet->weapon_moby;
            if (weapon_moby == 0) {
                break;
            }
            if (hero_moby_is_wrench_mp(ratchet, weapon_moby) == 0) {
                break;
            }
            if (weapon_moby->state != 0) {
                break;
            }
            if (ratchet->unk_24FE != 0) {
                break;
            }
            if ((ratchet->pad->held & hero_pad_button_for_mp(8, ratchet->player)) != 0 ||
                ((f = Busy_0065D0A0(ratchet)) != 0 &&
                 (ratchet->state_timer >= 0x12 || mp_player_settings.time[ratchet->player] == 1))) {
                c16 = 0;
                f = Busy_0065D0A0(ratchet);
                if (f != 0) {
                    if (ratchet->state_timer >= 0x12 || ratchet->look_cam_mode == 1) {
                        c16 = 1;
                    }
                }
                if (c16 == 0 || ratchet->is_local == 0) {
                    if (ratchet->unk_251C != 0) {
                        hero_drop_flag_mp(ratchet, 0);
                    } else {
                        ratchet->vt->fn34(ratchet, 0x15, 1, 0, 1);
                    }
                } else {
                    hero_anim_set_mp(ratchet, 0x1A, 0, 0, 2.0f);
                }
                ratchet->unk_24FE = c16;
            } else {
                ratchet->vt->fn34(ratchet, 0x13, 1, 0, 1);
            }
            break;
        }
        if ((DecEq_0065D0A0(&ratchet->state, 7) || DecEq_0065D0A0(&ratchet->state, 9) ||
             DecEq_0065D0A0(&ratchet->state, 8) || DecEq_0065D0A0(&ratchet->state, 6) ||
             (DecEq_0065D0A0(&ratchet->state, 0xE) && 32.0f < ratchet->anim_frame) ||
             (DecEq_0065D0A0(&ratchet->state, 0xB) && ratchet->flip_direction != 3 && 18.0f < ratchet->anim_frame) ||
             (DecEq_0065D0A0(&ratchet->state, 0xB) && ratchet->flip_direction == 3 && 20.0f < ratchet->anim_frame) ||
             DecEq_0065D0A0(&ratchet->state, 0x2C) || DecEq_0065D0A0(&ratchet->state, 0x11)) &&
            ratchet->state_timer >= 9) {
            s32 window_frames = 12;
            if (DecEq_0065D0A0(&ratchet->state, 0xB) || DecEq_0065D0A0(&ratchet->state, 0xE)) {
                window_frames = 15;
            }
            if (pad_pressed_within(fire_buttons, window_frames, 0, ratchet->pad) == 0) {
                break;
            }
            if ((ratchet->past_jump_apex == 0 ? 0.1f < ratchet->ground_distance : 0.57f < ratchet->ground_distance) ||
                (DecEq_0065D0A0(&ratchet->state, 8) && 0.57f < ratchet->ground_distance)) {
                ratchet->vt->fn34(ratchet, 0x14, 1, 0, 1);
            } else {
                ratchet->vt->fn34(ratchet, 0x13, 1, 0, 1);
            }
            break;
        }
        if (!DecEq_0065D0A0(&ratchet->state_type, 6)) {
            break;
        }
        rec = &hero_attack_table[ratchet->attack_record];
        if (DecEq_0065D0A0(&ratchet->state, 0x15) && ratchet->state_timer >= 0x1A && ratchet->thrown == 0 &&
            ratchet->anim_changing == 0 && (f32)rec->chain_from <= ratchet->anim_frame &&
            (ratchet->pad->held & hero_pad_button_for_mp(8, ratchet->player)) &&
            pad_pressed_within(fire_buttons, 0xC, 0, ratchet->pad) != 0) {
            if (ratchet->unk_251C != 0) {
                hero_drop_flag_mp(ratchet, 0);
            } else {
                ratchet->vt->fn34(ratchet, 0x15, 1, 0, 1);
            }
            break;
        }
        if (ratchet->anim_changing != 0) {
            break;
        }
        if (ratchet->thrown != 0) {
            break;
        }
        if (!((f32)rec->chain_from <= ratchet->anim_frame)) {
            break;
        }
        {
            s32 lvl = ((s32)ratchet->anim_frame - rec->buffer_from) * 2;
            s32 press_window = lvl > 0 ? lvl : 1;
            if (press_window >= 13) {
                press_window = 12;
            }
            if (pad_pressed_within(fire_buttons, press_window, 0, ratchet->pad) == 0) {
                break;
            }
        }
        if ((ratchet->pad->held & hero_pad_button_for_mp(8, ratchet->player)) != 0) {
            if (ratchet->unk_251C != 0) {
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
        if (ratchet->air_frames != 0) {
            window = 7;
        }
        if (DecEq_0065D0A0(&ratchet->state_type, 0) || DecEq_0065D0A0(&ratchet->state_type, 1) ||
            DecEq_0065D0A0(&ratchet->state_type, 0xC) || DecEq_0065D0A0(&ratchet->state_type, 4) ||
            DecEq_0065D0A0(&ratchet->state_type, 2) || DecEq_0065D0A0(&ratchet->state_type, 0x1E) ||
            DecEq_0065D0A0(&ratchet->state_type, 5) || DecEq_0065D0A0(&ratchet->state, 0x1D) ||
            DecEq_0065D0A0(&ratchet->state, 0x7D) || ratchet->unk_24FE != 0) {
            if (pad_pressed_within(fire_buttons, window, 0, ratchet->pad) == 0) {
                if ((ratchet->pad->held & fire_buttons) == 0) {
                    break;
                }
                if (ratchet->unk_470 < 0xD) {
                    break;
                }
            }
            if (ratchet->swing_target_in_sight == 0) {
                break;
            }
            if (ratchet->unk_332 != 0) {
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
        if ((DecEq_0065D0A0(&ratchet->state, 0x22) || ratchet->firing != 0) && ratchet->unk_24FF == 0 &&
            ratchet->unk_18F0 != 0.0f) {
            if (coll_line(&ratchet->unk_18F0, ratchet->unk_730, 0x22, 0, 0) != 0) {
                if (coll_line(ratchet->unk_E0, ratchet->unk_730, 2, 0, 0) != 0) {
                    if (DecEq_0065D0A0(&ratchet->state, 0x22)) {
                        ratchet->vt->fn34(ratchet, 0, 1, 0, 1);
                    } else {
                        if (ratchet->fire_layers != 0) {
                            ratchet->unk_754 = 1;
                        } else if (DecEq_0065D0A0(&ratchet->state, 0) &&
                                   ratchet->body_moby->cur_seq == ratchet->unk_2448) {
                            hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -2.0f);
                        }
                        ratchet->firing = 0;
                        ratchet->unk_1A05 = 0;
                    }
                    ratchet->unk_1A0D = 0;
                    ratchet->unk_24FF = 1;
                }
            }
        } else {
            ratchet->unk_24FF = 0;
        }
        if (DecEq_0065D0A0(&ratchet->state, 0x1D)) {
            break;
        }
        if (ratchet->unk_24FE != 0) {
            break;
        }
        if (ratchet->firing != 0) {
            break;
        }
        if (DecEq_0065D0A0(&ratchet->state, 0x22)) {
            break;
        }
        result = gadget_event_peek(&ratchet->unk_1A40, 0, 1, 0);
        if (result == 8) {
            if (DecEq_0065D0A0(&ratchet->state_type, 0xC) || DecEq_0065D0A0(&ratchet->state_type, 0) ||
                DecEq_0065D0A0(&ratchet->state, 3) ||
                (DecEq_0065D0A0(&ratchet->state_type, 1) && ratchet->stick_mag < 0.7f)) {
                ratchet->vt->fn34(ratchet, 0x22, 1, 0, 1);
            } else {
                hero_fire_anim_start_mp(ratchet, -1);
                ratchet->unk_1A0D = 1;
            }
        } else if (result == 4) {
            moby_play_sound_mp(1, 0, ratchet->weapon_moby);
        }
        break;
    }
    if (ratchet->state_timer == start_timer) {
        owned_weapons = Dec2_0065D0A0(&ratchet->unk_1A40);
        if ((s16)owned_weapons < 0 && ratchet->unk_18D4 == 0xF) {
            f = Busy_0065D0A0(ratchet);
            if (f == 0 && (ratchet->unk_338 & 0xFFFFFFFF0000UL) == 0) {
                timer_tick_short(&ratchet->timer2);
                if (ratchet->timer2 != 0 && ratchet->timer == 0 && ratchet->unk_378 == 0 &&
                    (DecEq_0065D0A0(&ratchet->state_type, 0) || DecEq_0065D0A0(&ratchet->state_type, 1) ||
                     DecEq_0065D0A0(&ratchet->state_type, 0xC) ||
                     ((DecEq_0065D0A0(&ratchet->state_type, 2) || DecEq_0065D0A0(&ratchet->state_type, 4)) &&
                      ratchet->ground_frames != 0))) {
                    if (ratchet->pad->pressed & hero_pad_button_for_mp(8, ratchet->player)) {
                        ratchet->vt->fn34(ratchet, 0x7D, 1, 0, 1);
                    }
                }
                if (ratchet->pad->pressed & hero_pad_button_for_mp(8, ratchet->player)) {
                    ratchet->timer2 = 0x19;
                }
            }
        }
    }
    /* A state change restarts the timer. */
    return ratchet->state_timer < start_timer;
}
/* localdecomp:end func_L39_0065D0A0 */

/* localdecomp:start func_L39_0065F1A8 */


extern void hero_fire_anim_stop_mp(void *);

/*
 * In hero state 0, 2 or 3, with the byte set, the word below 5 and little stick tilt, puts the
 * hero into state 0x22 once the scrambled byte reads zero. Returns 1 if it did.
 */
s32 hero_pending_state_22_start_mp(struct MpHero *ratchet) {
    HeroPendingDecodeBuf buf;

    if (({
            u32 r;
            u8 *q = &ratchet->state;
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
            u8 *q = &ratchet->state;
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
            u8 *q = &ratchet->state;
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
        if (ratchet->firing != 0 && ratchet->unk_30C < 5 && ratchet->stick_mag < 0.7f) {
            if (({
                    u8 r;
                    u8 *q = &ratchet->unk_1A17[0];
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
                ratchet->fire_layers_fade = 2;
                ((HeroAttackMethods *)ratchet->vtable)->fn34(ratchet, 0x22, 1, 0, 1);
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0065F1A8 */

/* localdecomp:start func_L39_0065F468 */
extern void fill_words(void *, s32, s32);
extern void *hero_construct_base_mp(struct MpHero *p);
extern u8 mp_local_hero_vtable[];

/* Constructs a local player's hero record: clears its 0x4500 bytes, runs the base constructor,
   installs the local hero method table and sets two starting bytes. */
void hero_construct_local_mp(struct MpHero *ratchet) {
    fill_words(ratchet, 0, 0x4500);
    hero_construct_base_mp(ratchet);
    ratchet->vtable = mp_local_hero_vtable;
    ratchet->is_local = 1;
    ratchet->unk_44EF = 5;
}
/* localdecomp:end func_L39_0065F468 */

/* localdecomp:start func_L39_0065F4B8 */


typedef struct HeroNetPlayerRecord {
    u8 pad0[0x48];
    s32 unk_48;
    u8 pad4C[0x80 - 0x4C];
    u16 unk_80;
    u16 unk_82;
    u16 unk_84;
} HeroNetPlayerRecord;


typedef struct HeroLocalUpdate {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ HeroUpdateMethods *vt;
    /* 0x0018 */ u8 pad18[0xA0 - 0x18];
    /* 0x00A0 */ vu0_v4 pos;
    /* 0x00B0 */ vu0_v4 rotation;
    /* 0x00C0 */ u8 padC0[0x2A8 - 0xC0];
    /* 0x02A8 */ f32 ground_z;
    /* 0x02AC */ f32 ground_distance;
    /* 0x02B0 */ u8 pad2B0[0x314 - 0x2B0];
    /* 0x0314 */ u8 unk_314;
    /* 0x0315 */ u8 pad315[0x320 - 0x315];
    /* 0x0320 */ s16 timer;
    /* 0x0322 */ u8 pad322[0x370 - 0x322];
    /* 0x0370 */ s16 ground_type;
    /* 0x0372 */ u8 pad372[0x424 - 0x372];
    /* 0x0424 */ struct Moby *unk_424;
    /* 0x0428 */ u8 pad428[0x478 - 0x428];
    /* 0x0478 */ s32 item_in_hand;
    /* 0x047C */ u8 pad47C[0x1540 - 0x47C];
    /* 0x1540 */ u8 unk_1540[0x15EE - 0x1540];
    /* 0x15EE */ u8 swing_target_in_sight;
    /* 0x15EF */ u8 pad15EF[0x19E0 - 0x15EF];
    /* 0x19E0 */ s16 unk_19E0;
    /* 0x19E2 */ s16 unk_19E2;
    /* 0x19E4 */ u8 state;
    /* 0x19E5 */ u8 pad19E5;
    /* 0x19E6 */ u8 state_type;
    /* 0x19E7 */ u8 pad19E7[0x1A08 - 0x19E7];
    /* 0x1A08 */ u8 wading;
    /* 0x1A09 */ u8 pad1A09;
    /* 0x1A0A */ u8 can_look;
    /* 0x1A0B */ u8 no_firing;
    /* 0x1A0C */ u8 pad1A0C[2];
    /* 0x1A0E */ u8 no_hold;
    /* 0x1A0F */ u8 pad1A0F[4];
    /* 0x1A13 */ u8 unk_1A13;
    /* 0x1A14 */ u8 pad1A14[0x1A40 - 0x1A14];
    /* 0x1A40 */ u8 owned_weapons;
    /* 0x1A41 */ u8 unk_1A41;
    /* 0x1A42 */ u8 pad1A42[0x1A52 - 0x1A42];
    /* 0x1A52 */ u8 weapon_ammo[16];
    /* 0x1A62 */ u8 pad1A62[0x2378 - 0x1A62];
    /* 0x2378 */ s32 hist[8];
    /* 0x2398 */ s32 idx;
    /* 0x239C */ s32 cnt;
    /* 0x23A0 */ u8 pad23A0[0x2450 - 0x23A0];
    /* 0x2450 */ s32 camera_request;
    /* 0x2454 */ u8 pad2454[0x24C9 - 0x2454];
    /* 0x24C9 */ u8 local_player;
    /* 0x24CA */ u8 pad24CA[0x24FE - 0x24CA];
    /* 0x24FE */ u8 unk_24FE;
    /* 0x24FF */ u8 pad24FF;
    /* 0x2500 */ u8 unk_2500;
    /* 0x2501 */ u8 pad2501[0x251C - 0x2501];
    /* 0x251C */ s32 unk_251C;
    /* 0x2520 */ u8 pad2520[4];
    /* 0x2524 */ void *moby;
    /* 0x2528 */ u8 pad2528[8];
    /* 0x2530 */ struct MpLocalHeroesUnk2530 *camera;
    /* 0x2534 */ struct MpLocalHeroesUnk2534 *pad;
    /* 0x2538 */ f32 unk_2538;
    /* 0x253C */ f32 unk_253C;
    /* 0x2540 */ f32 unk_2540;
    /* 0x2544 */ s32 player;
    /* 0x2548 */ u8 pad2548[4];
    /* 0x254C */ s32 vehicle_mode;
    /* 0x2550 */ s32 unk_2550;
    /* 0x2554 */ u8 pad2554[4];
    /* 0x2558 */ struct MpLocalHeroesUnk2558 *net_data;
    /* 0x255C */ u8 pad255C[0x430C - 0x255C];
    /* 0x430C */ u8 unk_430C[0x431C - 0x430C];
    /* 0x431C */ u8 unk_431C[8];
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
extern struct MpRequestSlots mp_request_slots[];
extern HeroLocalUpdate mp_local_heroes[];
extern struct MpNetworkState mp_network_state;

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
static __inline__ s32 DecEq_0065F4B8(u8 *scrambled, s32 value) {
    return Dec_0065F4B8(scrambled) == value;
}

/* Decodes the scrambled 16-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ s16 Dec16_0065F4B8(u8 *scrambled) {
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
        s32 x = ((k + i) & 7) * 209 + m;

        *out_byte++ = hero_weapon_bits_decode_table[x];
    }
    a = work.w[0] ^ (u32)scrambled;
    b = work.w[1] ^ a;
    work.w[0] = a;
    work.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return work.h[2];
}


/* Returns nonzero while the hero is in state 1 or 0x1D, or has either of the flags set. */
static __inline__ s32 Busy_0065F4B8(HeroLocalUpdate *ratchet) {
    return DecEq_0065F4B8(&ratchet->state, 1) || DecEq_0065F4B8(&ratchet->state, 0x1D) || ratchet->unk_24FE != 0 ||
           ratchet->unk_2500 != 0;
}

/* Per-frame update of a local player's hero in multiplayer: runs movement, collision, weapons,
   camera and animation, sends his input, aim history, position and state to the other players,
   and copies his weapon masks into the shared player data. It also puts him back if something
   moved him far since the last frame. */
void hero_update_local_mp(HeroLocalUpdate *ratchet) {
    vu0_v4 last_position;
    f32 airborne_height;
    s32 airborne;
    s32 result;
    s32 input_size;
    s32 player_index;
    s32 weapon;
    u8 busy;
    u8 host;

    last_position.x = ratchet->unk_2538;
    last_position.y = ratchet->unk_253C;
    last_position.z = ratchet->unk_2540;
    if (100.0f < vec_distance_squared(&last_position, &ratchet->pos)) {
        ratchet->pos = last_position;
    }
    hero_record_aim_history_mp(ratchet);
    hero_camera_from_history_mp(ratchet);
    ratchet->unk_19E2 = 0;
    ratchet->unk_19E0 = 0;
    hero_anim_advance_mp(ratchet);
    if (mp_network_state.offline == 0 && mp_network_state.client_count >= 2 &&
        mp_network_state.last_host < mp_network_state.time - 3000 && D_L39_00352944 > 0 &&
        D_L39_00352944 + 25000 < mp_network_state.time) {
        ratchet->pad->unk_1CC = 1;
        ratchet->timer = 2;
        mp_request_slots[ratchet->player].unk_00 = 5;
        mp_request_slots[ratchet->player].left_slot = 2;
        message_show(0x18D2, 2, 0);
    }
    ratchet->vt->fn28(ratchet);
    hero_update_mp(ratchet);
    hero_surface_update_mp(ratchet);
    hero_ledge_search_mp(ratchet, &ratchet->pos, &ratchet->rotation, ratchet->unk_1540);
    hero_proximity_help_mp((u8 *)ratchet);
    airborne_height = 2.5f;
    if (ratchet->ground_type == -1) {
        airborne_height = 10.0f;
    }
    airborne = ratchet->ground_z == 0.0f || airborne_height < ratchet->ground_distance;
    if (!DecEq_0065F4B8(&ratchet->state_type, 0x14) && !DecEq_0065F4B8(&ratchet->state, 0x83) && (ratchet->item_in_hand == 11 || airborne)) {
        hero_find_aim_target_mp(ratchet, airborne);
        if (ratchet->item_in_hand != 11 && airborne && (ratchet->no_hold == 0 || ratchet->unk_251C != 0) && ratchet->no_firing == 0 &&
            ratchet->swing_target_in_sight != 0) {
            ratchet->unk_1A13 = 1;
        }
    }
    hero_l39_update_state_mp(ratchet);
    func_L39_0063EE68_0065F4B8(ratchet);
    hero_queued_sounds_update_mp(ratchet);
    hero_offset_joint_targets_mp(ratchet);
    if (ratchet->wading != 0 || hero_camera_option_active_mp(ratchet) != 0 || DecEq_0065F4B8(&ratchet->state, 1) ||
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
    if (ratchet->can_look != 0 || (result == 2 && !DecEq_0065F4B8(&ratchet->state_type, 0x14)) ||
        (result == 1 && (busy = Busy_0065F4B8(ratchet)) != 0) ||
        Dec16_0065F4B8(&ratchet->unk_314) != 0) {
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
    if (hero_camera_option_active_mp(ratchet) != 0 && ratchet->camera_request != 4 && ratchet->camera_request != 0x51) {
        ratchet->camera_request = 0x20;
    } else if (ratchet->camera_request == 0x20) {
        ratchet->camera_request = 0;
    }
    hero_camera_publish_mp(ratchet);
    /* Player 0 holds back packets until this counter reaches 5. */
    if (ratchet->player == 0 && ratchet->b44EC < 5) {
        if ((ratchet->pad->unk_1A0 & hero_pad_button_for_mp(0x40, 0)) == 0 || ratchet->b44EC != 0) {
            ratchet->b44EC++;
        }
    } else {
        HeroStatePacket packet;

        if (mp_hero_packet_counter++ > 600) {
            mp_hero_packet_counter = 0;
        }
        /* Packet: four aim history words, the position in 1/64 units, then the recorded pad
           input. Every fifth packet appends rotation, state and exact position. */
        input_size = pad_history_serialize(ratchet->unk_430C, packet.data);
        if (input_size != 0) {
            packet.hdr.local_player = ratchet->local_player;
            packet.hdr.f58 = 0;
            if (DecEq_0065F4B8(&ratchet->state, 0x31) &&
                !(host = ratchet->camera != 0 ? (ratchet->camera->unk_27B != 0 && DecEq_0065F4B8(&ratchet->state, 0x31)) : 0)) {
                packet.hdr.f58 = 1;
                copy_memory_aligned(&packet, ratchet->unk_431C, 8);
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
                pack_angles_mp(&ratchet->rotation.x, &packed_rotation);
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
            if (mp_network_state.offline == 0) {
                dme_send_app(mp_network_state.reliable | 0x80, mp_network_state.connection, -1, mp_hero_packet_msg_type,
                              input_size + 0x18, &packet);
            }
        } else {
            ratchet->b44EE++;
        }
    }
    if (ratchet->net_data->unk_16C >= 0 && mp_network_state.time >= ratchet->net_data->unk_16C) {
        ratchet->net_data->unk_190 = ratchet->net_data->unk_180;
        ratchet->net_data->unk_160 = ratchet->net_data->unk_164;
        ratchet->net_data->unk_180 = ratchet->net_data->unk_170;
        ratchet->net_data->unk_164 = ratchet->net_data->unk_16C - 0xF5;
        ratchet->net_data->unk_16C = -1;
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
        ((struct HeroNetPlayerRecord *)ratchet->net_data->unk_04)->unk_48 = ratchet->item_in_hand;
        mp_hero_target_store(ratchet);
        ((struct HeroNetPlayerRecord *)ratchet->net_data->unk_04)->unk_84 = 0;
        for (weapon = 0; weapon < 16; weapon++) {
            if (Dec2_0065F4B8(&ratchet->weapon_ammo[weapon]) != 0 || weapon == 11 || weapon == 14 || weapon == 15) {
                ((struct HeroNetPlayerRecord *)ratchet->net_data->unk_04)->unk_84 |= 1 << weapon;
            }
        }
        ((struct HeroNetPlayerRecord *)ratchet->net_data->unk_04)->unk_80 = Dec2_0065F4B8(&ratchet->owned_weapons);
        ((struct HeroNetPlayerRecord *)ratchet->net_data->unk_04)->unk_82 = Dec2_0065F4B8(&ratchet->unk_1A41);
    }
    if (ratchet->can_look == 0 && mp_player_settings.time[ratchet->player] == 2 && !DecEq_0065F4B8(&ratchet->state, 0x90)) {
        ratchet->unk_424->collision = ((HeroLinkedMobyClass *)ratchet->unk_424->pclass)->collision;
    }
    if (++ratchet->unk_2550 > 100) {
        s32 exit_mode = ratchet->vehicle_mode;
        if (exit_mode == 1 || exit_mode == 3 || exit_mode == 4 || exit_mode == 2) {
            if (exit_mode == 3) {
                ratchet->vehicle_mode = 5;
            } else if (exit_mode == 4) {
                ratchet->vehicle_mode = 6;
            } else {
                ratchet->vehicle_mode = 0;
            }
        }
    }
    ratchet->unk_2538 = ratchet->pos.x;
    ratchet->unk_253C = ratchet->pos.y;
    ratchet->unk_2540 = ratchet->pos.z;
}
/* localdecomp:end func_L39_0065F4B8 */

/* localdecomp:start func_L39_006606E0 */


/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static inline u32 Dec_006606E0(u8 *scrambled) {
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
static inline s32 DecEq_006606E0(u8 *scrambled, s32 value) {
    return Dec_006606E0(scrambled) == value;
}

__asm__(".extern D_L39_0024112C, 16");
extern u32 mp_menu_frame_count;
extern u8 hero_fire_frame_decode_table[];
extern u8 hero_fire_frame_spare_handle[];
extern struct MpWeaponTable mp_weapon_table[];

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
static inline struct MpWeaponTable *TabGet_006606E0(HeroHandFire *ratchet, s32 weapon_id) {
    struct MpWeaponTable *row;
    if (hero_weapon_upgraded_mp((u8 *)ratchet, weapon_id)) {
        row = &mp_weapon_table[((struct MpWeaponTable *)((u8 *)mp_weapon_table + (weapon_id << 7)))->mp_weapon_index2];
    } else {
        row = (struct MpWeaponTable *)((u8 *)mp_weapon_table + (weapon_id << 7));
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
    HeroAttackDecodeBuf work;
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
    s32 weapon_id = Slot_006606E0(ratchet, slot)->ent[0].unk_20;
    s32 held;
    s32 blocked;
    struct MpWeaponTable *weapon_row;
    HeroHandFire *hand;

    if (slot == 0) {
        if (weapon_id != 10 && ratchet->unk_320 == 0 && ratchet->ent[0].unk_18 >= 4) {
            held = 0;
            blocked = 0;
            if ((ratchet->unk_1A08 & 0xFFFFFF00000000UL) != 0 ||
                DecEq_006606E0(&ratchet->unk_19E6, 0x14) || DecEq_006606E0(&ratchet->unk_19E4, 0x66) ||
                DecEq_006606E0(&ratchet->unk_19E4, 0x64) || ratchet->unk_2488 != 0) {
                blocked = 1;
            }
            if (blocked == 0 && (pad_buttons_latest_mp(ratchet->unk_2534) & (hand = Slot_006606E0(ratchet, slot))->ent[0].unk_08) != 0) {
                held = 1;
                if (hero_ammo_mp(ratchet, weapon_id)) {
                    if (hand->ent[0].unk_00 == 0) {
                        hand->ent[0].unk_00 = 1;
                        gadget_event_add(&ratchet->queue, 1, -1, -1, 0, 0);
                    }
                } else if (hand->ent[0].unk_00 == 1) {
                    hand->ent[0].unk_00 = 0;
                    gadget_event_add(&ratchet->queue, 2, -1, -1, 0, 0);
                }
            } else if (Slot_006606E0(ratchet, slot)->ent[0].unk_00 == 1) {
                Slot_006606E0(ratchet, slot)->ent[0].unk_00 = 0;
                gadget_event_add(&ratchet->queue, 2, -1, -1, 0, 0);
            }
            if (blocked != 0) {
                return;
            }
            if (DecEq_006606E0(&ratchet->unk_19E4, 0x1D) && ratchet->unk_2F0 < 0x11) {
                return;
            }
            if (Slot_006606E0(ratchet, slot)->ent[0].unk_18 < 0x13) {
                return;
            }
            if (ratchet->unk_328 != 0.0f) {
                return;
            }
            if (DecEq_006606E0(&ratchet->unk_19E4, 0xE) && 25.0f < ratchet->unk_628 && ratchet->unk_628 < 35.0f) {
                return;
            }
            if (DecEq_006606E0(&ratchet->unk_19E4, 0xB) && ratchet->unk_14E4 == 3 && 10.0f < ratchet->unk_628 &&
                ratchet->unk_628 < 20.0f) {
                return;
            }
            if (held == 0) {
                return;
            }
            weapon_row = TabGet_006606E0(ratchet, weapon_id);
            if (weapon_row->tag != 0 ||
                ((DecEq_006606E0(&ratchet->unk_19E6, 0) || DecEq_006606E0(&ratchet->unk_19E6, 1) ||
                  DecEq_006606E0(&ratchet->unk_19E6, 0xC) || DecEq_006606E0(&ratchet->unk_19E6, 5) ||
                  DecEq_006606E0(&ratchet->unk_19E6, 0xF) ||
                  (DecEq_006606E0(&ratchet->unk_19E6, 4) && ratchet->unk_153C != 0)) &&
                 ratchet->unk_1A07 == 0) ||
                (DecEq_006606E0(&ratchet->unk_19E4, 0x22) && 20.0f < ratchet->unk_628)) {
                weapon_row = TabGet_006606E0(ratchet, weapon_id);
                if ((weapon_row->tag == 0 && hero_ammo_mp(ratchet, -1)) || hero_ammo_use_mp(ratchet, -1, 1)) {
                    gadget_event_add(&ratchet->queue, 8, -1, -1, 0, 0);
                    weapon_row = TabGet_006606E0(ratchet, weapon_id);
                    if (weapon_row->tag == 0) {
                        ratchet->ent[0].unk_11 = 0x11;
                    }
                } else {
                    gadget_event_add(&ratchet->queue, 4, -1, -1, 0, 0);
                }
                weapon_row = TabGet_006606E0(ratchet, weapon_id);
                ratchet->unk_328 = 1.0f / weapon_row->rate;
                SetW_006606E0(&ratchet->unk_1A42[weapon_id], frame_count_mp);
            }
        }
    }
}
/* localdecomp:end func_L39_006606E0 */

/* localdecomp:start func_L39_00661268 */
/*
 * Returns the moby of the vehicle the hero is in (the word of the record at hero +0x2528), or 0
 * when there is none.
 */
s32 hero_vehicle_moby_mp(struct MpHero *ratchet) {
    struct HeroRemoteVehicle *vehicle = ratchet->vehicle;
    if (vehicle != 0) {
        return (s32)vehicle->unk_2D0;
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


extern void hero_strafe_buttons_update_mp(struct MpHero *);
extern f32 stick_magnitude_mp(struct MpHero *, f32 *);
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);

/*
 * Reads a local player's pad into the hero's stick input: tracks how long the pad byte has been on
 * or off, copies the left stick (y negated), falls back to the directional buttons when the stick
 * is near center, and computes the tilt strength and angle.
 */
void hero_read_stick_mp(struct MpHero *ratchet) {
    S_65E9B0_Pad *pad;
    s32 buttons;
    s32 direction;
    s32 vertical;

    hero_strafe_buttons_update_mp(ratchet);
    if ((((S_65E9B0_Pad *)ratchet->pad)->mask & hero_pad_button_for_mp(4, ratchet->player_index)) == 0) {
        ratchet->unk_338 = 0;
    }
    if (((S_65E9B0_Pad *)ratchet->pad)->flag != 0) {
        ratchet->stick_held_frames = 0;
        ratchet->stick_idle_frames++;
    } else {
        ratchet->stick_idle_frames = 0;
        ratchet->stick_held_frames++;
    }
    ratchet->stick.x = ((S_65E9B0_Pad *)ratchet->pad)->x;
    ratchet->stick.y = -((S_65E9B0_Pad *)ratchet->pad)->y;
    ratchet->unk_248C = stick_magnitude_mp(ratchet, &ratchet->stick.x);
    if (vec_length_xy(&ratchet->stick.x) < 0.25f) {
        pad = ratchet->pad;
        direction = ((pad->buttons >> 13) & 1) - ((pad->buttons >> 15) & 1);
        ratchet->stick.x = (f32)direction;
        buttons = pad->buttons;
        direction = (buttons >> 14) & 1;
        if (buttons & 0x1000) {
            vertical = 1 - direction;
        } else {
            vertical = -direction;
        }
        ratchet->stick.y = (f32)vertical;
    }
    ratchet->stick_mag = stick_magnitude_mp(ratchet, &ratchet->stick.x);
    ratchet->stick_yaw = fast_atan2(ratchet->stick.x, ratchet->stick.y);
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
extern void pack_position_mp(u8 *target, s32 *out);

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *unk_50;
} HeroAimHistoryCamera;

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} HeroAimHistoryCameraUnk50;


/* Adds the camera's current aim and position, each packed into one word, to the hero's
   eight-entry history, unless the camera is in mode 33. */
void hero_record_aim_history_mp(HeroAimHistory *ratchet) {
    f32 angles[4];
    if (((HeroAimHistoryCameraUnk50 *)((HeroAimHistoryCamera *)ratchet->camera)->unk_50)->unk_86 == 33) {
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
