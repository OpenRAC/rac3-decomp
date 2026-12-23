#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef struct {
    s32 a;
    s16 b;
    s16 c;
    s32 id;
    s32 pad;
} CheckValueEntry;
extern CheckValueEntry check_value_ring[];

/* localdecomp:start func_L40_0044A2F8 */
extern s32 check_value_segment_scale;
typedef struct {
    s32 lo;
    s32 hi;
} CheckValueSegment;
extern CheckValueSegment check_value_segment_table;
extern s32 check_value_ring_head;
extern s32 check_value_ring_tail;

/* Carries a position that runs past the end of a segment of the table `check_value_segment_table` into the
   following segments and stores the segment reached. */
static __inline__ s32 wrap_0044A2F8(s32 position, s32 *segment)
{
    CheckValueSegment *table = &check_value_segment_table;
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
        x = (s32)(((long)check_value_segment_scale * (long)(code >> 12)) >> 20) + check_value_segment_table.lo;
        segment = 0;
        *size = (code >> 1) & 0x7FF;
        x = wrap_0044A2F8(x, &segment);
        *position = x;
    }
}

/* check_value_is_new: decodes a second-kind request code into a position and size and checks
   that it is not already in the 16-entry ring `check_value_ring`. Also returns 0 when the ring is
   full. Returns 1 when new, filling in the position and size. */
s32 check_value_is_new(s32 code, s32 *pos_out, s16 *size_out)
{
    s16 size;
    s32 position;
    s32 i;
    CheckValueEntry *row;

    decode_0044A2F8(code, &size, &position);
    if (((check_value_ring_head + 1) & 0xF) == check_value_ring_tail) {
        return 0;
    }
    row = check_value_ring;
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
extern s32 check_value_ring_head;
extern s32 check_value_id_counter;
extern u16 check_value_id_base;
extern s32 check_value_is_new(s32 a0, s32 *a1, s16 *a2);
/* check_value_register: Registers a new request of the second kind in the ring `check_value_ring` and returns its id (a counter in the high bits); 0 when the code is a duplicate or the ring is full.
 * @param a0 the code.
 */
s32 check_value_register(s32 code) {
    s32 id;
    if (check_value_is_new(code, &check_value_ring[check_value_ring_head].a, &check_value_ring[check_value_ring_head].b) != 0) {
        check_value_ring[check_value_ring_head].c = 1;
        id = (s16)(check_value_id_base | (*(u16 *)&check_value_id_counter << 6));
        check_value_ring[check_value_ring_head].id = id;
        check_value_id_counter++;
        check_value_ring_head = (check_value_ring_head + 1) & 15;
        return id;
    }
    return 0;
}
/* localdecomp:end func_L40_0044A430 */

/* localdecomp:start func_L40_0044A4C8 */
/* check_value_lookup: looks a second-kind request id up and, when it has been answered (+0x6 is
   -1), writes the answer to the output and returns 1. */
s32 check_value_lookup(s32 id, u8 *out) {
    if (check_value_ring[id & 0x2F].id == id && check_value_ring[id & 0x2F].c == -1) {
        *(s32 *)out = check_value_ring[id & 0x2F].pad;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_0044A4C8 */
