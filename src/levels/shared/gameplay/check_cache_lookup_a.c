#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/check_cache_lookup_a.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L40_00449788 */
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u16 id;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} CheckRangeEntry;
extern CheckRangeEntry check_cache_table_00449788[];
extern CheckRangeEntry check_cache_table_second[];

/*
 * Looks a request id up in one of the two cache tables, by its low six bits (`check_cache_table`
 * below 16, `check_cache_table_second` above). When the entry holds that id and has its answer,
 * writes the answer to the output and returns 1.
 */
s32 check_cache_lookup_a(s32 id, struct CheckCacheLookupRecord *out) {
    s32 slot = id & 0x3F;

    if (slot >= 16) {
        slot -= 16;
        if (check_cache_table_second[slot].id == id) {
            if (check_cache_table_second[slot].unk_04 == check_cache_table_second[slot].unk_0C) {
                out->unk_00 = check_cache_table_second[slot].unk_10;
                return 1;
            }
        }
    } else {
        if (check_cache_table_00449788[slot].id == id) {
            if (check_cache_table_00449788[slot].unk_01 != 0) {
                if (check_cache_table_00449788[slot].unk_04 == check_cache_table_00449788[slot].unk_08) {
                    out->unk_00 = check_cache_table_00449788[slot].unk_10;
                    return 1;
                }
            } else {
                if (check_cache_table_00449788[slot].unk_04 == check_cache_table_00449788[slot].unk_0C) {
                    out->unk_00 = check_cache_table_00449788[slot].unk_10;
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
} CheckSegment;

typedef struct {
    u8 pad0[6];
    s16 count;
    u8 pad8[4];
    s32 unk_0C;
    u8 pad10[0x190];
    CheckSegment arr[1];
} CheckSegmentTable;

extern CheckSegmentTable check_segment_table;
extern long func_001306F8(long, long);

/* Carries a position that runs past the end of the current segment into the following segments,
   wrapping at the end of the table, and updates the segment index. */
static __inline__ s32 adv_00449828(CheckSegmentTable *table, s32 position, s32 *segment) {
    CheckSegment *arr = table->arr;
    s32 count = table->count;
    s32 next_segment;

    while (position >= arr[*segment].b) {
        next_segment = (*segment + 1) % count;
        position += arr[next_segment].a - arr[*segment].b;
        *segment = next_segment;
    }
    return position;
}

/*
 * Turns a request code into a range of the game data. An odd code gives the start and length
 * directly; an even one is looked up in the segment table `check_segment_table`, stepping through
 * its segments. Fills in the range's start and end and the segment index (0xFFFF for a direct
 * range). Returns 1 when a direct range wraps past 0x2000000.
 */
u8 check_decode_range(void *code, s32 *start_out, s32 *end_out, u16 *segment_out) {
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
        start = (s32)(func_001306F8(check_segment_table.unk_0C, ((u32)code >> 4) & 0xFFFF) >> 16) & ~7;
        start += check_segment_table.arr[0].a;
        start_segment = &segments[0];
        segments[0] = 0;
        start = adv_00449828(&check_segment_table, start, start_segment);
        segments[1] = segments[0];
        end_segment = &segments[1];
        end = ((check_segment_table.unk_0C >> 11) << 3) + ((((check_segment_table.unk_0C >> 11) << 3) + ((u32)code >> 20)) << 8) + start;
        end = adv_00449828(&check_segment_table, end, end_segment);
        *start_out = start;
        *end_out = end;
        *segment_out = segments[0];
    }
    return wrapped != 0;
}
/* localdecomp:end func_L40_00449828 */

/* localdecomp:start func_L40_00449A38 */
extern s32 check_value_id_base;
extern s32 D_001D6D10_sda;
extern struct CheckCacheTable check_cache_table[];
extern u8 check_decode_range(void *, s32 *, s32 *, u16 *);

/*
 * Decodes a request code (check_decode_range) and checks that the range is not already in the
 * 16-entry cache, filling the outputs when start_out is given. Also returns 0 when the cache ring
 * is full. Returns 1 when the range is new.
 */
s32 check_range_is_new(void *code, s32 *start_out, s32 *end_out, u16 *segment_out, u8 *wrapped_out) {
    u16 segment;
    s32 start;
    s32 end;
    u8 wrapped;
    s32 i;

    if (((check_value_id_base + 1) & 0xF) == D_001D6D10_sda) {
        return 0;
    }
    wrapped = check_decode_range(code, &start, &end, &segment);
    for (i = 0; i < 16; i++) {
        if (start == check_cache_table[i].unk_08 && end == check_cache_table[i].unk_0C) {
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
