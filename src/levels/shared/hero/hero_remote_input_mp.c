#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_core_records.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/shared_audio_records.h"
#include "structs/hero_types.h"

typedef void (*Fn_6600D8)(void *, void *);

/* declared by functions of L39_00662678.c, which this file was cut from */
extern void copy_memory_aligned(void *dst, void *src, s32 n);

/* localdecomp:start func_L39_00662C90 */
#include "vu0.h"
extern s32 D_001D5A1C_sda;
extern u8 hero_value_decode_table[];
extern void unpack_angles_mp(void *, void *);
extern void hero_remote_force_state_mp(struct MpHero *o, s32 cmd);
extern s32 points_within_radius(f32, void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern s32 hero_recent_state_type_mp(struct MpHero *o, s32 id, s32 limit);
extern s32 hero_recent_state_mp(struct MpHero *o, s32 id, s32 limit);
extern s32 clamp_vector_length(void *, void *, f32);
extern void hero_remote_apply_pad_mp(struct MpHero *a0);
extern void hero_strafe_buttons_update_mp(struct MpHero *);
extern s32 hero_pad_button_for_mp(s32, s32);
extern f32 stick_magnitude_mp(struct MpHero *, f32 *);
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);

/* a scratch quadword: the obfuscated-value getter's byte buffer, then a vector */
typedef union HeroInputScratch {
    u8 b[16];
    u32 w[4];
    vu0_v4 v;
} HeroInputScratch;


/* Reads a remote player's input for one of the four frames in his current network packet: takes
   the position, rotation and state on the first frame, feeds the recorded pad data into his
   stand-in pad, nudges him toward the received position and updates his stick input. */
void hero_remote_input_mp(struct MpHero *ratchet) {
    struct NetRecord *net_data = ratchet->net_data;
    u8 *q = net_data->unk_C44;
    struct HeroRemoteInputPacket *packet;
    HeroInputScratch scratch;
    u8 frame;
    struct MpQuickSelectRecord *pad;
    s32 v;

    packet = (q != 0 && (net_data->unk_C42 == 0 || D_001D5A1C_sda - net_data->unk_C3C >= net_data->unk_C41)) ? q : 0;
    if (packet == 0) {
        return;
    }
    frame = (ratchet->net_data)[0xC31];
    if (frame == 0) {
        f32 s = 0.015625f;
        ratchet->unk_4D21 = 0;
        ratchet->received_position.x = (f32)packet->unk_10 * s;
        ratchet->received_position.y = (f32)packet->unk_12 * s;
        ratchet->received_position.z = (f32)(u16)packet->unk_14 * s;
        *(s32 *)&ratchet->received_position.w = 0;
        if (packet->unk_14 & 0x1000000) {
            u32 tmp;
            u8 c;
            copy_memory_aligned(&tmp, packet->unk_68, 4);
            unpack_angles_mp(&ratchet->received_rotation, &tmp);
            *(s32 *)&ratchet->received_rotation.w = 0;
            c = packet->unk_6C;
            ratchet->unk_4D8C = c;
            copy_memory_aligned(&ratchet->received_position, (u8 *)packet + 0x6D, 12);
            if (ratchet->recorded_state != c) {
                hero_remote_force_state_mp(ratchet, c);
            }
        } else {
            ratchet->received_rotation.w = 1.0f;
        }
        if (ratchet->unk_4D20 != 0 && ratchet->unk_4D23 == 0 && ratchet->unk_4D88 == (((u8 *)packet)[0x16] + 255) % 256) {
            f32 r = 0.04f;
            if (packet->unk_14 & 0x1000000) {
                r = 0.03f;
            }
            vec_sub_ab(&ratchet->unk_4D50, &ratchet->received_position, &ratchet->unk_4D40);
            if (points_within_radius(r, &ratchet->unk_4D40, &ratchet->received_position) == 0) {
                ratchet->unk_4D23 = 4;
            }
            if (ratchet->received_rotation.w == 0.0f) {
                f32 ang = angle_between(ratchet->unk_4D70.z, ratchet->received_rotation.z);
                ratchet->unk_4D80 = ang;
                if (ang > 114.591553f) {
                    ratchet->unk_4D21 = 1;
                }
            }
        }
    }
    copy_memory_aligned(ratchet->net_data + 0xC4C, (u8 *)packet + (frame * 20 + 0x18), 20);
    if ((packet->unk_14 & 0xC000000) == 0x4000000) {
        copy_memory_aligned(ratchet->net_data + 0xC50, (u8 *)packet + frame * 2, 2);
        ((MpHeroNetData *)ratchet->net_data)->unk_1AC |= 4;
    } else {
        ((MpHeroNetData *)ratchet->net_data)->unk_1AC &= ~4;
    }
    /* Correction frames remaining: push the hero by the position error, in a way that depends on
       his state. */
    if (ratchet->unk_4D23 != 0) {
        ratchet->unk_4D23--;
        if ((({
                u8 *g = &ratchet->state;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 0x31) != 0 && vec_length(&ratchet->unk_4D50) > 6.0f) {
            hero_place_mp(ratchet, &ratchet->received_position, &ratchet->received_rotation, -1, 0, 0, 0);
            ratchet->unk_4D23 = 0;
        } else if ((({
                u8 *g = &ratchet->state;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 0x2C) == 0 || (({
                u8 *g = ratchet->state_type;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 0xE) == 0) {
            vec_sub_ab(&scratch.v, &ratchet->position, &ratchet->received_position);
            vec_scale(&scratch.v, &scratch.v, -1.0f / (f32)(5 - frame));
            ratchet->unk_15A0 = scratch.v;
            if (ratchet->unk_15A0.z > 0.015f) {
                ratchet->unk_15A0.z = 0.015f;
            } else if (ratchet->unk_15A0.z < -0.015f) {
                ratchet->unk_15A0.z = -0.015f;
            }
        } else if ((({
                u8 *g = ratchet->state_type;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 7) == 0 || (({
                u8 *g = ratchet->state_type;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 2) == 0) {
            vec_scale(&scratch.v, &ratchet->unk_4D50, 0.25f);
            ratchet->unk_15A0 = scratch.v;
            if (ratchet->unk_15A0.z > 0.015f) {
                ratchet->unk_15A0.z = 0.015f;
            } else if (ratchet->unk_15A0.z < -0.015f) {
                ratchet->unk_15A0.z = -0.015f;
            }
        } else if ((({
                u8 *g = ratchet->state_type;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 0x14) == 0) {
            ratchet->unk_4D23 = 0;
        } else if (hero_recent_state_type_mp(ratchet, 0x14, 10) != 0) {
            ratchet->unk_4D23 = 0;
        } else if ((({
                u8 *g = &ratchet->state;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 0x7E) == 0) {
            ratchet->unk_4D23 = 0;
        } else if ((({
                u8 *g = &ratchet->state;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 0x7A) == 0) {
            ratchet->unk_4D23 = 0;
        } else if ((({
                u8 *g = &ratchet->state;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 0x90) == 0) {
            ratchet->unk_4D23 = 0;
        } else if ((({
                u8 *g = &ratchet->state;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 0x31) == 0) {
            ratchet->unk_4D23 = 0;
        } else if (hero_recent_state_mp(ratchet, 0x7E, 10) != 0) {
            ratchet->unk_4D23 = 0;
        } else if (hero_recent_state_mp(ratchet, 0x7A, 10) != 0) {
            ratchet->unk_4D23 = 0;
        } else if (hero_recent_state_mp(ratchet, 0x31, 10) != 0) {
            ratchet->unk_4D23 = 0;
        } else if (hero_recent_state_mp(ratchet, 0x90, 10) != 0) {
            ratchet->unk_4D23 = 0;
        } else if (hero_recent_state_mp(ratchet, 0x8F, 0x5A) != 0) {
            ratchet->unk_4D23 = 0;
        } else if ((({
                u8 *g = ratchet->state_type;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 4) != 0 && (({
                u8 *g = ratchet->state_type;
                u32 x;
                if (*g == 0) {
                    x = 0;
                } else {
                    s32 n = *g;
                    s32 m = n + 1;
                    s32 k = ((s32)g - n) & 7;
                    u8 *d = scratch.b;
                    s32 i;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    scratch.w[0] ^= (u32)g;
                    scratch.w[1] ^= scratch.w[0];
                    x = scratch.w[1];
                }
                x;
        }) ^ 6) != 0
                   && hero_recent_state_mp(ratchet, 0x16, 10) == 0
                   && hero_recent_state_type_mp(ratchet, 4, 10) == 0
                   && hero_recent_state_type_mp(ratchet, 6, 10) == 0) {
            vec_scale(&scratch.v, &ratchet->unk_4D50, 0.25f);
            ratchet->unk_4D90 = scratch.v;
            if (ratchet->unk_4D90.z > 0.015f) {
                ratchet->unk_4D90.z = 0.015f;
            } else if (ratchet->unk_4D90.z < -0.015f) {
                ratchet->unk_4D90.z = -0.015f;
            }
        } else {
            vec_scale(&scratch.v, &ratchet->unk_4D50, 0.25f);
            scratch.v.z = 0.0f;
            clamp_vector_length(&scratch.v, &scratch.v, 0.15f);
            ratchet->unk_15A0 = scratch.v;
        }
    }
    hero_remote_apply_pad_mp(ratchet);
    hero_strafe_buttons_update_mp(ratchet);
    if ((((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(4, ratchet->player_index)) == 0) {
        ratchet->unk_338 = 0;
    }
    if (((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1D4 != 0) {
        ratchet->stick_held_frames = 0;
        (ratchet->stick_idle_frames)++;
    } else {
        ratchet->stick_idle_frames = 0;
        (ratchet->stick_held_frames)++;
    }
    ratchet->stick.x = ((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->stick_x;
    ratchet->stick.y = -((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_10C;
    ratchet->unk_248C = stick_magnitude_mp(ratchet, &ratchet->stick.x);
    if (vec_length_xy(&ratchet->stick.x) < 0.25f) {
        s32 b;
        s32 tt;
        pad = ratchet->pad;
        tt = ((pad->unk_1B0 >> 13) & 1) - ((pad->unk_1B0 >> 15) & 1);
        ratchet->stick.x = (f32)tt;
        b = pad->unk_1B0;
        tt = (b >> 14) & 1;
        if (b & 0x1000) {
            v = 1 - tt;
        } else {
            v = -tt;
        }
        ratchet->stick.y = (f32)v;
    }
    ratchet->stick_mag = stick_magnitude_mp(ratchet, &ratchet->stick.x);
    ratchet->stick_yaw = fast_atan2(ratchet->stick.x, ratchet->stick.y);
}
/* localdecomp:end func_L39_00662C90 */
