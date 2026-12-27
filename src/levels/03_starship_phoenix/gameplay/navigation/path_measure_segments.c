#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"

/* localdecomp:start func_L03_004641C8 */
extern f32 vec_distance(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 length;
} PathMeasureSegmentsPoint;


/* For a closed path (a point count, then 16-byte points from +0x10), writes the length of each
   segment into its start point's w and returns the total length; returns -1 for a null path. */
f32 path_measure_segments(unsigned char *path) {
    unsigned char *points;
    PathMeasureSegmentsPoint *point;
    s32 i, next, count;
    f32 total;
    f32 length;

    points = path;
    total = 0.0f;
    if (points == 0) {
        return -1.0f;
    }
    count = *(s32 *)points;
    if (count <= 0) {
        return total;
    }
    i = 0;
    do {
        next = i + 1;
        length = vec_distance(points + 0x10 + (i << 4), points + 0x10 + ((next % count) << 4));
        point = points + (i << 4);
        point->length = length;
        total += length;
        i = next;
        count = *(s32 *)points;
    } while (i < count);
    return total;
}
/* localdecomp:end func_L03_004641C8 */

LINKER_REMNANT("asm/levels", func_L03_00464270);
