#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct GuberEvent { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct GuberEvent *next; } GuberEvent;
typedef struct N_65FE10 { u8 pad[0x58]; struct N_65FE10 *next; } N_65FE10;
typedef void (*Fn_6600D8)(void *, void *);
typedef struct {
    u32 pad0 : 4;
    u32 cap : 6;
    u32 pad1 : 22;
} GuberEventHeader;

/* declared by functions of L39_00662678.c, which this file was cut from */
extern void copy_memory_aligned(void *dst, void *src, s32 n);

/* localdecomp:start func_L39_00662C90 */
#include "vu0.h"
extern s32 D_001D5A1C_sda;
extern u8 hero_value_decode_table[];
extern void unpack_angles_mp(void *, void *);
extern void hero_remote_force_state_mp(u8 *o, s32 cmd);
extern s32 points_within_radius(f32, void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern s32 hero_recent_state_type_mp(u8 *o, s32 id, s32 limit);
extern s32 hero_recent_state_mp(u8 *o, s32 id, s32 limit);
extern s32 clamp_vector_length(void *, void *, f32);
extern void hero_remote_apply_pad_mp(u8 *a0);
extern void hero_strafe_buttons_update_mp(u8 *);
extern s32 hero_pad_button_for_mp(s32, s32);
extern f32 stick_magnitude_mp(u8 *, f32 *);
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
void hero_remote_input_mp(u8 *ratchet) {
    u8 *net_data = *(u8 **)(ratchet + 0x2558);
    u8 *q = *(u8 **)(net_data + 0xC44);
    u8 *packet;
    HeroInputScratch scratch;
    u8 frame;
    u8 *pad;
    s32 v;

    packet = (q != 0 && (net_data[0xC42] == 0 || D_001D5A1C_sda - *(s32 *)(net_data + 0xC3C) >= *(s8 *)(net_data + 0xC41))) ? q : 0;
    if (packet == 0) {
        return;
    }
    frame = (*(u8 **)(ratchet + 0x2558))[0xC31];
    if (frame == 0) {
        f32 s = 0.015625f;
        ratchet[0x4D21] = 0;
        *(f32 *)(ratchet + 0x4D30) = (f32)*(u16 *)(packet + 0x10) * s;
        *(f32 *)(ratchet + 0x4D34) = (f32)*(u16 *)(packet + 0x12) * s;
        *(f32 *)(ratchet + 0x4D38) = (f32)*(u16 *)(packet + 0x14) * s;
        *(s32 *)(ratchet + 0x4D3C) = 0;
        if (*(u32 *)(packet + 0x14) & 0x1000000) {
            u32 tmp;
            u8 c;
            copy_memory_aligned(&tmp, packet + 0x68, 4);
            unpack_angles_mp(ratchet + 0x4D60, &tmp);
            *(s32 *)(ratchet + 0x4D6C) = 0;
            c = packet[0x6C];
            *(s32 *)(ratchet + 0x4D8C) = c;
            copy_memory_aligned(ratchet + 0x4D30, packet + 0x6D, 12);
            if (ratchet[0x4D24] != c) {
                hero_remote_force_state_mp(ratchet, c);
            }
        } else {
            *(f32 *)(ratchet + 0x4D6C) = 1.0f;
        }
        if (ratchet[0x4D20] != 0 && ratchet[0x4D23] == 0 && *(s32 *)(ratchet + 0x4D88) == (packet[0x16] + 255) % 256) {
            f32 r = 0.04f;
            if (*(u32 *)(packet + 0x14) & 0x1000000) {
                r = 0.03f;
            }
            vec_sub_ab(ratchet + 0x4D50, ratchet + 0x4D30, ratchet + 0x4D40);
            if (points_within_radius(r, ratchet + 0x4D40, ratchet + 0x4D30) == 0) {
                ratchet[0x4D23] = 4;
            }
            if (*(f32 *)(ratchet + 0x4D6C) == 0.0f) {
                f32 ang = angle_between(*(f32 *)(ratchet + 0x4D78), *(f32 *)(ratchet + 0x4D68));
                *(f32 *)(ratchet + 0x4D80) = ang;
                if (ang > 114.591553f) {
                    ratchet[0x4D21] = 1;
                }
            }
        }
    }
    copy_memory_aligned(*(u8 **)(ratchet + 0x2558) + 0xC4C, packet + (frame * 20 + 0x18), 20);
    if ((*(u32 *)(packet + 0x14) & 0xC000000) == 0x4000000) {
        copy_memory_aligned(*(u8 **)(ratchet + 0x2558) + 0xC50, packet + frame * 2, 2);
        *(u32 *)(*(u8 **)(ratchet + 0x2558) + 0x1AC) |= 4;
    } else {
        *(u32 *)(*(u8 **)(ratchet + 0x2558) + 0x1AC) &= ~4;
    }
    /* Correction frames remaining: push the hero by the position error, in a way that depends on
       his state. */
    if (ratchet[0x4D23] != 0) {
        ratchet[0x4D23]--;
        if ((({
                u8 *g = ratchet + 0x19E4;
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
        }) ^ 0x31) != 0 && vec_length(ratchet + 0x4D50) > 6.0f) {
            hero_place_mp(ratchet, ratchet + 0x4D30, ratchet + 0x4D60, -1, 0, 0, 0);
            ratchet[0x4D23] = 0;
        } else if ((({
                u8 *g = ratchet + 0x19E4;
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
                u8 *g = ratchet + 0x19E6;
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
            vec_sub_ab(&scratch.v, ratchet + 0xA0, ratchet + 0x4D30);
            vec_scale(&scratch.v, &scratch.v, -1.0f / (f32)(5 - frame));
            *(vu0_q *)(ratchet + 0x15A0) = *(vu0_q *)&scratch.v;
            if (*(f32 *)(ratchet + 0x15A8) > 0.015f) {
                *(f32 *)(ratchet + 0x15A8) = 0.015f;
            } else if (*(f32 *)(ratchet + 0x15A8) < -0.015f) {
                *(f32 *)(ratchet + 0x15A8) = -0.015f;
            }
        } else if ((({
                u8 *g = ratchet + 0x19E6;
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
                u8 *g = ratchet + 0x19E6;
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
            vec_scale(&scratch.v, ratchet + 0x4D50, 0.25f);
            *(vu0_q *)(ratchet + 0x15A0) = *(vu0_q *)&scratch.v;
            if (*(f32 *)(ratchet + 0x15A8) > 0.015f) {
                *(f32 *)(ratchet + 0x15A8) = 0.015f;
            } else if (*(f32 *)(ratchet + 0x15A8) < -0.015f) {
                *(f32 *)(ratchet + 0x15A8) = -0.015f;
            }
        } else if ((({
                u8 *g = ratchet + 0x19E6;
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
            ratchet[0x4D23] = 0;
        } else if (hero_recent_state_type_mp(ratchet, 0x14, 10) != 0) {
            ratchet[0x4D23] = 0;
        } else if ((({
                u8 *g = ratchet + 0x19E4;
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
            ratchet[0x4D23] = 0;
        } else if ((({
                u8 *g = ratchet + 0x19E4;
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
            ratchet[0x4D23] = 0;
        } else if ((({
                u8 *g = ratchet + 0x19E4;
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
            ratchet[0x4D23] = 0;
        } else if ((({
                u8 *g = ratchet + 0x19E4;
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
            ratchet[0x4D23] = 0;
        } else if (hero_recent_state_mp(ratchet, 0x7E, 10) != 0) {
            ratchet[0x4D23] = 0;
        } else if (hero_recent_state_mp(ratchet, 0x7A, 10) != 0) {
            ratchet[0x4D23] = 0;
        } else if (hero_recent_state_mp(ratchet, 0x31, 10) != 0) {
            ratchet[0x4D23] = 0;
        } else if (hero_recent_state_mp(ratchet, 0x90, 10) != 0) {
            ratchet[0x4D23] = 0;
        } else if (hero_recent_state_mp(ratchet, 0x8F, 0x5A) != 0) {
            ratchet[0x4D23] = 0;
        } else if ((({
                u8 *g = ratchet + 0x19E6;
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
                u8 *g = ratchet + 0x19E6;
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
            vec_scale(&scratch.v, ratchet + 0x4D50, 0.25f);
            *(vu0_q *)(ratchet + 0x4D90) = *(vu0_q *)&scratch.v;
            if (*(f32 *)(ratchet + 0x4D98) > 0.015f) {
                *(f32 *)(ratchet + 0x4D98) = 0.015f;
            } else if (*(f32 *)(ratchet + 0x4D98) < -0.015f) {
                *(f32 *)(ratchet + 0x4D98) = -0.015f;
            }
        } else {
            vec_scale(&scratch.v, ratchet + 0x4D50, 0.25f);
            scratch.v.z = 0.0f;
            clamp_vector_length(&scratch.v, &scratch.v, 0.15f);
            *(vu0_v4 *)(ratchet + 0x15A0) = scratch.v;
        }
    }
    hero_remote_apply_pad_mp(ratchet);
    hero_strafe_buttons_update_mp(ratchet);
    if ((*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(4, *(s32 *)(ratchet + 0x2544))) == 0) {
        *(s16 *)(ratchet + 0x338) = 0;
    }
    if (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1D4) != 0) {
        *(s32 *)(ratchet + 0x300) = 0;
        (*(s32 *)(ratchet + 0x304))++;
    } else {
        *(s32 *)(ratchet + 0x304) = 0;
        (*(s32 *)(ratchet + 0x300))++;
    }
    *(f32 *)(ratchet + 0x110) = *(f32 *)(*(u8 **)(ratchet + 0x2534) + 0x108);
    *(f32 *)(ratchet + 0x114) = -*(f32 *)(*(u8 **)(ratchet + 0x2534) + 0x10C);
    *(f32 *)(ratchet + 0x248C) = stick_magnitude_mp(ratchet, (f32 *)(ratchet + 0x110));
    if (vec_length_xy((f32 *)(ratchet + 0x110)) < 0.25f) {
        s32 b;
        s32 tt;
        pad = *(u8 **)(ratchet + 0x2534);
        tt = ((*(s32 *)(pad + 0x1B0) >> 13) & 1) - ((*(s32 *)(pad + 0x1B0) >> 15) & 1);
        *(f32 *)(ratchet + 0x110) = (f32)tt;
        b = *(s32 *)(pad + 0x1B0);
        tt = (b >> 14) & 1;
        if (b & 0x1000) {
            v = 1 - tt;
        } else {
            v = -tt;
        }
        *(f32 *)(ratchet + 0x114) = (f32)v;
    }
    *(f32 *)(ratchet + 0x2468) = stick_magnitude_mp(ratchet, (f32 *)(ratchet + 0x110));
    *(f32 *)(ratchet + 0x246C) = fast_atan2(*(f32 *)(ratchet + 0x110), *(f32 *)(ratchet + 0x114));
}
/* localdecomp:end func_L39_00662C90 */
