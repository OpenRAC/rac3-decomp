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

/* check_cache_lookup_a: looks a request id up in one of the two cache tables, by its low six
   bits (D_L40_00257CC0 below 16, D_L40_00257E00 above). When the entry holds that id and has its
   answer, writes the answer to the output and returns 1. */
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

/* Carries a position that runs past the end of the current segment into the following segments,
   wrapping at the end of the table, and updates the segment index. */
static __inline__ s32 adv_00449828(S_00449828 *table, s32 position, s32 *segment) {
    R_00449828 *arr = table->arr;
    s32 count = table->count;
    s32 next_segment;

    while (position >= arr[*segment].b) {
        next_segment = (*segment + 1) % count;
        position += arr[next_segment].a - arr[*segment].b;
        *segment = next_segment;
    }
    return position;
}

/* check_decode_range: turns a request code into a range of the game data. An odd code gives the
   start and length directly; an even one is looked up in the segment table D_L40_003A8FB8,
   stepping through its segments. Fills in the range's start and end and the segment index
   (0xFFFF for a direct range). Returns 1 when a direct range wraps past 0x2000000. */
u8 func_L40_00449828(void *code, s32 *start_out, s32 *end_out, u16 *segment_out) {
    s32 wrapped = 0;
    s32 start_offset;
    s32 length;
    s32 start;
    s32 end;
    s32 idx;
    s32 segments[2];
    s32 *start_segment;
    s32 *end_segment;

    if ((u32)code & 1) {
        code = (void *)((u32)code >> 1);
        start_offset = ((u32)code / 481) << 3;
        length = (((u32)code % 481) + 1) << 3;
        *start_out = start_offset;
        if (*start_out > 0x2000000) {
            wrapped = 1;
            *start_out -= 0x2000000;
            *end_out = *start_out;
            *start_out += length;
        } else {
            *end_out = *start_out + length;
        }
        idx = -1;
        *segment_out = idx;
    } else {
        start = (s32)(func_001306F8(D_L40_003A8FB8.xC, ((u32)code >> 4) & 0xFFFF) >> 16) & ~7;
        start += D_L40_003A8FB8.arr[0].a;
        start_segment = &segments[0];
        segments[0] = 0;
        start = adv_00449828(&D_L40_003A8FB8, start, start_segment);
        segments[1] = segments[0];
        end_segment = &segments[1];
        end = ((D_L40_003A8FB8.xC >> 11) << 3) + ((((D_L40_003A8FB8.xC >> 11) << 3) + ((u32)code >> 20)) << 8) + start;
        end = adv_00449828(&D_L40_003A8FB8, end, end_segment);
        *start_out = start;
        *end_out = end;
        *segment_out = segments[0];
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

/* check_range_is_new: decodes a request code (check_decode_range) and checks that the range is
   not already in the 16-entry cache, filling the outputs when start_out is given. Also returns 0
   when the cache ring is full. Returns 1 when the range is new. */
s32 func_L40_00449A38(void *code, s32 *start_out, s32 *end_out, u16 *segment_out, u8 *wrapped_out) {
    u16 segment;
    s32 start;
    s32 end;
    u8 wrapped;
    s32 i;

    if (((D_001D6D14_sda + 1) & 0xF) == D_001D6D10_sda) {
        return 0;
    }
    wrapped = func_L40_00449828(code, &start, &end, &segment);
    for (i = 0; i < 16; i++) {
        if (start == D_L40_00257CC0[i].w8 && end == D_L40_00257CC0[i].wC) {
            return 0;
        }
    }
    if (start_out != 0) {
        *start_out = start;
        *end_out = end;
        *segment_out = segment;
        *wrapped_out = wrapped;
    }
    return 1;
}
/* localdecomp:end func_L40_00449A38 */
