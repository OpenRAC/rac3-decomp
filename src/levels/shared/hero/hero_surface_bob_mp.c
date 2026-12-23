#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[8128];
    f32 hist[224];
    s32 head;
    s32 count;
} HeroHistoryView;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x20];
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x1A06 - 0xA0];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} HeroWallGravityView;

/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_006319D8 */
/* Returns 1 when the 80-byte entry in the given slot has type 2 (word +0x474) and its value
   (word +0x478) is 14 or 15. */
s32 hero_slot_has_paired_item_mp(char *ratchet, s32 slot) {
    char *entry = ratchet + slot * 80;
    s32 value = (*(s32 *)(entry + 1140) == 2) ? *(s32 *)(entry + 1144) : -1;
    return value == 14 || value == 15;
}
/* localdecomp:end func_L39_006319D8 */

/* localdecomp:start func_L39_00631A08 */
/* Returns v, or the byte at p+0xA9 when v is 255. */
s32 hero_layer_sequence_or_default_mp(s32 a0, u8 *p, s32 value) {
    if (value == 255) {
        value = p[169];
    }
    return value;
}
/* localdecomp:end func_L39_00631A08 */

/* localdecomp:start func_L39_00631A20 */
/* Returns 1 for the hero's animation sequences 28, 29 and 31, else 0. *angle receives an angle
   in radians: -1.48 in those sequences once the frame at +0x628 is past 25, otherwise 0. */
s32 hero_sequence_forced_pitch_mp(u8 *ratchet, s32 anim_seq, f32 *angle) {
    *angle = 0.0f;
    switch (anim_seq) {
    case 28:
    case 29:
    case 31:
        if (*(f32 *)(ratchet + 1576) > 25.0f) {
            *angle = -1.4835298f;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00631A20 */

/* localdecomp:start func_L39_00631A88 */

/* Returns the float recorded entries_ago entries before the newest one in the hero's 32-entry
   ring buffer, limiting entries_ago to 31 and to the number of entries held. */
f32 hero_yaw_history_get_mp(HeroHistoryView *ratchet, int entries_ago)
{
    int count;
    if (entries_ago >= 32) {
        entries_ago = 31;
    }
    count = ratchet->count;
    if (count < entries_ago) {
        entries_ago = count;
    }
    return ratchet->hist[(ratchet->head - entries_ago + 31) % 32];
}
/* localdecomp:end func_L39_00631A88 */

/* localdecomp:start func_L39_00631AD8 */
typedef union SurfaceBobScrambleBuf {
    u8 b[8];
    u32 w[2];
} SurfaceBobScrambleBuf;

extern u8 hero_value_decode_table[];
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/* In state 0x7E, or in state 0x90 entered from 0x7E, bobs the hero's body moby using the phase
   values at +0x13F8 and +0x13FC. */
void hero_surface_bob_mp(u8 *ratchet) {
    SurfaceBobScrambleBuf buf;
    u32 value;
    s32 eq;

    {
        u8 *q = ratchet + 0x19E4;
        if (*q == 0) {
            value = 0;
        } else {
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            value = b;
        }
    }
    eq = value == 0x7E;
    if (!eq) {
        {
            u8 *q = ratchet + 0x19E4;
            if (*q == 0) {
                value = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                value = b;
            }
        }
        eq = value == 0x90;
        if (!eq) {
            return;
        }
        {
            u8 *q = ratchet + 0x19E7;
            if (*q == 0) {
                value = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                value = b;
            }
        }
        eq = value == 0x7E;
        if (!eq) {
            return;
        }
    }
    moby_bob(*(void **)(ratchet + 0x2524), ratchet + 0x13F8, ratchet + 0x13FC, 0.3f, 0.139626354f, -1.0f);
}
/* localdecomp:end func_L39_00631AD8 */

/* localdecomp:start func_L39_00631CB0 */
typedef union SurfaceWobbleScrambleBuf {
    u8 b[8];
    u32 w[2];
} SurfaceWobbleScrambleBuf;

extern void moby_wobble(void *, void *, void *, f32, f32, f32);

/* In state 0x7E, or in state 0x90 entered from 0x7E, wobbles the hero's body moby using the
   phase values at +0x1400 and +0x1404. */
void hero_surface_wobble_mp(u8 *ratchet) {
    SurfaceWobbleScrambleBuf buf;
    u32 value;
    s32 eq;

    {
        u8 *q = ratchet + 0x19E4;
        if (*q == 0) {
            value = 0;
        } else {
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            value = b;
        }
    }
    eq = value == 0x7E;
    if (!eq) {
        {
            u8 *q = ratchet + 0x19E4;
            if (*q == 0) {
                value = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                value = b;
            }
        }
        eq = value == 0x90;
        if (!eq) {
            return;
        }
        {
            u8 *q = ratchet + 0x19E7;
            if (*q == 0) {
                value = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                value = b;
            }
        }
        eq = value == 0x7E;
        if (!eq) {
            return;
        }
    }
    moby_wobble(*(void **)(ratchet + 0x2524), ratchet + 0x1400, ratchet + 0x1404, 0.17453292f, 0.031415928f, 0.041887905f);
}
/* localdecomp:end func_L39_00631CB0 */
