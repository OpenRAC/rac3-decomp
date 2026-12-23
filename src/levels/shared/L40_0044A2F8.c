#include "common.h"

typedef struct {
    s32 a;
    s16 b;
    s16 c;
    s32 id;
    s32 pad;
} Ent00449588;
extern Ent00449588 D_L40_00257F40[];

/* localdecomp:start func_L40_0044A2F8 */
extern s32 D_L40_00242440;
typedef struct {
    s32 lo;
    s32 hi;
} R_0044A2F8;
extern R_0044A2F8 D_L40_00242448;
extern s32 D_L40_0024243C;
extern s32 D_L40_00242438;

/* Carries a position that runs past the end of a segment of the table D_L40_00242448 into the
   following segments and stores the segment reached. */
static __inline__ s32 wrap_0044A2F8(s32 position, s32 *segment)
{
    R_0044A2F8 *table = &D_L40_00242448;
    s32 i;
    s32 n;

    if (position >= table[*segment].hi) {
        i = 0;
        do {
            n = 0;
            position += table[n].lo - table[i].hi;
            i = n;
        } while (position >= table[i].hi);
        *segment = i;
    }
    return position;
}

/* Splits a second-kind request code into a position and a size: an odd code holds both directly,
   an even one is scaled into the segmented data. */
static __inline__ void decode_0044A2F8(s32 code, s16 *size, s32 *position)
{
    s32 segment;
    s32 x;

    if (code & 1) {
        *position = (code >> 1) & 0x3FFFFF;
        *size = (code >> 23) << 2;
    } else {
        x = (s32)(((long)D_L40_00242440 * (long)(code >> 12)) >> 20) + D_L40_00242448.lo;
        segment = 0;
        *size = (code >> 1) & 0x7FF;
        x = wrap_0044A2F8(x, &segment);
        *position = x;
    }
}

/* check_value_is_new: decodes a second-kind request code into a position and size and checks
   that it is not already in the 16-entry ring D_L40_00257F40. Also returns 0 when the ring is
   full. Returns 1 when new, filling in the position and size. */
s32 func_L40_0044A2F8(s32 code, s32 *pos_out, s16 *size_out)
{
    s16 size;
    s32 position;
    s32 i;
    Ent00449588 *row;

    decode_0044A2F8(code, &size, &position);
    if (((D_L40_0024243C + 1) & 0xF) == D_L40_00242438) {
        return 0;
    }
    row = D_L40_00257F40;
    for (i = 0; i < 16; i++) {
        if (position == row->a && size == row->b) {
            return 0;
        }
        row++;
    }
    *pos_out = position;
    *size_out = size;
    return 1;
}
/* localdecomp:end func_L40_0044A2F8 */

/* localdecomp:start func_L40_0044A430 */
extern s32 D_L40_0024243C;
extern s32 D_L40_00242428;
extern u16 D_L40_00242424;
extern s32 func_L40_0044A2F8(s32 a0, s32 *a1, s16 *a2);
/* check_value_register: Registers a new request of the second kind in the ring D_L40_00257F40 and returns its id (a counter in the high bits); 0 when the code is a duplicate or the ring is full.
 * @param a0 the code.
 */
s32 func_L40_0044A430(s32 code) {
    s32 id;
    if (func_L40_0044A2F8(code, &D_L40_00257F40[D_L40_0024243C].a, &D_L40_00257F40[D_L40_0024243C].b) != 0) {
        D_L40_00257F40[D_L40_0024243C].c = 1;
        id = (s16)(D_L40_00242424 | (*(u16 *)&D_L40_00242428 << 6));
        D_L40_00257F40[D_L40_0024243C].id = id;
        D_L40_00242428++;
        D_L40_0024243C = (D_L40_0024243C + 1) & 15;
        return id;
    }
    return 0;
}
/* localdecomp:end func_L40_0044A430 */

/* localdecomp:start func_L40_0044A4C8 */
/* check_value_lookup: looks a second-kind request id up and, when it has been answered (+0x6 is
   -1), writes the answer to the output and returns 1. */
s32 func_L40_0044A4C8(s32 id, u8 *out) {
    if (D_L40_00257F40[id & 0x2F].id == id && D_L40_00257F40[id & 0x2F].c == -1) {
        *(s32 *)out = D_L40_00257F40[id & 0x2F].pad;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_0044A4C8 */
