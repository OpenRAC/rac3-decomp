#include "common.h"

/* localdecomp:start func_L40_00449788 */
typedef struct {
    u8 x0;
    u8 x1;
    u16 id;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
} E_00449788;
extern E_00449788 D_L40_00257CC0_00449788[];
extern E_00449788 D_L40_00257E00[];

/* check_cache_lookup_a: Looks a request id up in the two cache tables (D_L40_00257CC0 for ids under 16, D_L40_00257E00 above). When the entry matches and has its answer, writes the answer to the output and returns 1.
 * @param a0 the request id.
 * @param a1 receives the answer.
 */
s32 func_L40_00449788(s32 id, u8 *out) {
    s32 slot = id & 0x3F;

    if (slot >= 16) {
        slot -= 16;
        if (D_L40_00257E00[slot].id == id) {
            if (D_L40_00257E00[slot].x4 == D_L40_00257E00[slot].xC) {
                *(s32 *)out = D_L40_00257E00[slot].x10;
                return 1;
            }
        }
    } else {
        if (D_L40_00257CC0_00449788[slot].id == id) {
            if (D_L40_00257CC0_00449788[slot].x1 != 0) {
                if (D_L40_00257CC0_00449788[slot].x4 == D_L40_00257CC0_00449788[slot].x8) {
                    *(s32 *)out = D_L40_00257CC0_00449788[slot].x10;
                    return 1;
                }
            } else {
                if (D_L40_00257CC0_00449788[slot].x4 == D_L40_00257CC0_00449788[slot].xC) {
                    *(s32 *)out = D_L40_00257CC0_00449788[slot].x10;
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L40_00449788 */

LINKER_REMNANT("asm/levels", func_L40_00449820);

/* localdecomp:start func_L40_00449828 */
typedef struct {
    s32 a;
    s32 b;
} R_00449828;

typedef struct {
    u8 pad0[6];
    s16 count;
    u8 pad8[4];
    s32 xC;
    u8 pad10[0x190];
    R_00449828 arr[1];
} S_00449828;

extern S_00449828 D_L40_003A8FB8;
extern long func_001306F8(long, long);

static __inline__ s32 adv_00449828(S_00449828 *s, s32 pos, s32 *pi) {
    R_00449828 *arr = s->arr;
    s32 count = s->count;
    s32 n;

    while (pos >= arr[*pi].b) {
        n = (*pi + 1) % count;
        pos += arr[n].a - arr[*pi].b;
        *pi = n;
    }
    return pos;
}

/* check_decode_range: Decodes a request code into a range of the game data: an odd code is a direct start and length, an even one is looked up in the table D_L40_003A8FB8 (by wrapping through its segments). Returns 1 when the range wraps past 0x2000000.
 * @param a0 the code.
 * @param o1 receives the range start.
 * @param o2 receives the range end.
 * @param o3 receives the segment index.
 */
u8 func_L40_00449828(void *code, s32 *start_out, s32 *end_out, u16 *segment_out) {
    s32 wrapped = 0;
    s32 x;
    s32 y;
    s32 pos;
    s32 pos2;
    s32 idx;
    s32 loc[2];
    s32 *p0;
    s32 *p1;

    if ((u32)code & 1) {
        code = (void *)((u32)code >> 1);
        x = ((u32)code / 481) << 3;
        y = (((u32)code % 481) + 1) << 3;
        *start_out = x;
        if (*start_out > 0x2000000) {
            wrapped = 1;
            *start_out -= 0x2000000;
            *end_out = *start_out;
            *start_out += y;
        } else {
            *end_out = *start_out + y;
        }
        idx = -1;
        *segment_out = idx;
    } else {
        pos = (s32)(func_001306F8(D_L40_003A8FB8.xC, ((u32)code >> 4) & 0xFFFF) >> 16) & ~7;
        pos += D_L40_003A8FB8.arr[0].a;
        p0 = &loc[0];
        loc[0] = 0;
        pos = adv_00449828(&D_L40_003A8FB8, pos, p0);
        loc[1] = loc[0];
        p1 = &loc[1];
        pos2 = ((D_L40_003A8FB8.xC >> 11) << 3) + ((((D_L40_003A8FB8.xC >> 11) << 3) + ((u32)code >> 20)) << 8) + pos;
        pos2 = adv_00449828(&D_L40_003A8FB8, pos2, p1);
        *start_out = pos;
        *end_out = pos2;
        *segment_out = loc[0];
    }
    return wrapped != 0;
}
/* localdecomp:end func_L40_00449828 */

/* localdecomp:start func_L40_00449A38 */
typedef struct {
    u8 b0;
    u8 b1;
    s16 id;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
} E_00449A38;
extern s32 D_001D6D14_sda;
extern s32 D_001D6D10_sda;
extern E_00449A38 D_L40_00257CC0[];
extern u8 func_L40_00449828(void *, s32 *, s32 *, u16 *);

/* check_range_is_new: Decodes a request code (check_decode_range) and tells whether the range is not already in the 16-entry cache; fills the outputs when asked. Returns 0 when the cache ring is full.
 * @param a0 the code.
 * @param o1 range start out.
 * @param o2 range end out.
 * @param o3 segment out.
 * @param o4 wrapped flag out.
 * @return 1 when new.
 */
s32 func_L40_00449A38(void *code, s32 *start_out, s32 *end_out, u16 *segment_out, u8 *wrapped_out) {
    u16 c0;
    s32 s4;
    s32 s8;
    u8 r;
    s32 i;

    if (((D_001D6D14_sda + 1) & 0xF) == D_001D6D10_sda) {
        return 0;
    }
    r = func_L40_00449828(code, &s4, &s8, &c0);
    for (i = 0; i < 16; i++) {
        if (s4 == D_L40_00257CC0[i].w8 && s8 == D_L40_00257CC0[i].wC) {
            return 0;
        }
    }
    if (start_out != 0) {
        *start_out = s4;
        *end_out = s8;
        *segment_out = c0;
        *wrapped_out = r;
    }
    return 1;
}
/* localdecomp:end func_L40_00449A38 */
