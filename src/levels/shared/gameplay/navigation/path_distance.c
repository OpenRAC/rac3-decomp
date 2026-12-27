#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} PathDistanceData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} PathDistancePath;



/* localdecomp:start func_L06_0045B290 */
/* Returns the signed distance along the path from from_offset in from_segment to to_offset in
   to_segment, negative when the destination is behind. Each point's w (at +0x1C for point 0)
   holds the length of its segment. */
f32 path_segment_distance(u8 *path, s32 from_segment, s32 to_segment, f32 from_offset, f32 to_offset) {
    f32 distance;
    s32 i;

    if (from_segment == to_segment) {
        return to_offset - from_offset;
    }
    distance = 0.0f;
    if (from_segment < to_segment) {
        u8 *e = path + from_segment * 16;
        distance = ((PathDistanceData *)e)->unk_1C - from_offset;
        i = from_segment + 1;
        if (i < to_segment) {
            from_segment = to_segment - i;
            do {
                distance += ((PathDistancePath *)(path + i * 16))->unk_1C;
                i++;
                from_segment--;
            } while (from_segment != 0);
        }
        distance = distance + to_offset;
    } else {
        from_segment--;
        distance = distance - from_offset;
        if (to_segment < from_segment) {
            do {
                distance = distance - ((PathDistancePath *)(path + from_segment * 16))->unk_1C;
                from_segment--;
            } while (to_segment < from_segment);
        }
        {
            u8 *e = path + to_segment * 16;
            distance = distance - (((PathDistanceData *)e)->unk_1C - to_offset);
        }
    }
    return distance;
}
/* localdecomp:end func_L06_0045B290 */

LINKER_REMNANT("asm/levels", func_L06_0045B348);
