#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/hero/hero_collision_size_update_mp.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 b0;
    u8 b1;
    u8 b2;
} S_00627EF8;

/* declared by functions of L39_00622990.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern void hero_collision_size_update_mp(void *);
extern void hero_ground_probe_mp(u8 *);

/* localdecomp:start func_L39_00623FB8 */
extern u8 hero_value_decode_table[];
extern f32 approach_float(f32 *, f32, f32);
extern f32 game_spring(f32, f32, f32, f32, void *, void *);
extern f32 vec_distance_xy(void *, void *);

typedef union Buf_00623FB8 {
    u8 b[8];
    u32 w[2];
} Buf_00623FB8;

/* Sets the targets of the hero's three collision sizes (probably) from the table at +0x2520,
   adjusted for special states, and eases the current values towards them. */
void hero_collision_size_update_mp(void *hero_arg) {
    u8 *ratchet = hero_arg;
    Buf_00623FB8 raw;
    f32 *sizes = *(f32 **)(ratchet + 0x2520);

    *(f32 *)(ratchet + 0x1E8) = sizes[5];
    *(f32 *)(ratchet + 0x1EC) = sizes[6];
    *(f32 *)(ratchet + 0x1F0) = sizes[4];
    if ((({
        u8 *q = ratchet + 0x19E6;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 4) == 0) {
        if (*(s16 *)(ratchet + 0x14BC) < *(s32 *)(ratchet + 0x2F0) && ratchet[0x14AE] == 0) {
            *(f32 *)(ratchet + 0x1EC) = *(f32 *)(ratchet + 0x14C8);
        }
    } else if ((({
        u8 *q = ratchet + 0x19E4;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 6) == 0) {
        *(f32 *)(ratchet + 0x1EC) = (*(f32 **)(ratchet + 0x2520))[7];
    } else if ((({
        u8 *q = ratchet + 0x19E4;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 4) == 0 || ratchet[0x24FD] != 0) {
        *(f32 *)(ratchet + 0x1E8) = 0.8f - (*(f32 **)(ratchet + 0x2520))[4];
    } else if ((({
        u8 *q = ratchet + 0x19E4;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x7E) == 0) {
        *(f32 *)(ratchet + 0x1F0) = 0.8f;
    }
    if (ratchet[0x216] == 0 || (({
        u8 *q = ratchet + 0x19E8;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x12) == 0 || (({
        u8 *q = ratchet + 0x19EB;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x12) == 0 ||
        *(f32 *)(ratchet + 0x1E4) < (*(f32 **)(ratchet + 0x2520))[6] - 0.17f || (({
        u8 *q = ratchet + 0x19E6;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x11) == 0 ||
        ratchet[0x374] != 0 || vec_distance_xy(ratchet + 0x1D0, ratchet + 0xA0) > *(f32 *)(ratchet + 0x1F4) * 0.5f) {
        approach_float((f32 *)(ratchet + 0x1E0), *(f32 *)(ratchet + 0x1E8), 0.024f);
        approach_float((f32 *)(ratchet + 0x1E4), *(f32 *)(ratchet + 0x1EC), 0.024f);
        game_spring(*(f32 *)(ratchet + 0x1F0), 0.028800001f, 0.43200004f, 0.080000006f, ratchet + 0x1F4, ratchet + 0x1F8);
    }
}
/* localdecomp:end func_L39_00623FB8 */

/* localdecomp:start func_L39_006244E0 */
/* decode step as Dec16_00629098 in this file (same loop and (b >> 16) / ... step), inlined by hand, returning byte 4 */
typedef union HeroValueDecodeBuffer {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} HeroValueDecodeBuffer;

typedef struct { u8 pad0[0x18]; void *f18; u8 pad1C[0x24]; u8 v40[8]; f32 f48; } MpCollResult;

extern u8 hero_value_decode_table[];
extern s32 frame_count_mp;
extern MpCollResult coll_result;
extern void hero_move_mp(u8 *);
extern s32 hero_probe_forward_mp(u8 *, void *, f32, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern s32 moby_is_class_type_9_mp(void *);

/* When the protected byte at +0x1A18 is 0, runs `hero_move_mp` and, every third frame
   (staggered per player), probes the ground below the hero: records its slope and whether it is
   on an object. */
void hero_ground_probe_mp(u8 *ratchet) {
    u8 *slot = ratchet + 0x1A18;
    u8 value;

    if (*slot == 0) {
        value = 0;
    } else {
        HeroValueDecodeBuffer raw;
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        n = *slot;
        k = ((u32)slot - n) & 7;
        m = n + 1;
        d = raw.b;
        for (i = 0; i < 24; i += 3) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = raw.w[0] ^ (u32)slot;
        b = raw.w[1] ^ a;
        raw.w[0] = a;
        raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        value = raw.b[4];
    }
    if (value == 0) {
        hero_move_mp(ratchet);
        if ((frame_count_mp + ratchet[0x24C9]) % 3 == 0) {
            ratchet[0x214] = 0;
            ratchet[0x215] = 0;
            *(f32 *)(ratchet + 0x208) = 4.0f;
            if (hero_probe_forward_mp(ratchet, ratchet + 0x208, 0.7f, 4.0f) != 0) {
                *(f32 *)(ratchet + 0x210) = fast_atan2(coll_result.f48, vec_length_xy(coll_result.v40));
                if (coll_result.f18 != 0) {
                    ratchet[0x215] = 1;
                    if (moby_is_class_type_9_mp(coll_result.f18) != 0) {
                        ratchet[0x214] = 1;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006244E0 */
