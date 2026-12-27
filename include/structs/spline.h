#ifndef STRUCTS_SPLINE_H
#define STRUCTS_SPLINE_H

/*
 * A level spline: a path of points that the level data stores, reached through map_path_table.
 * Read in the PAL functions spline_advance, spline_measure_segments and spline_length_from.
 */

#include "common.h"
#include "vu0.h"

typedef struct SplinePath {
    /* 0x00 */ s32 count;          /* number of points */
    /* 0x04 */ s32 measured;       /* 1 once spline_measure_segments has written the lengths */
    /* 0x08 */ s32 unk_08[2];
    /* 0x10 */ vu0_v4 points[1];   /* count points; w is the distance to the next point, 0 for no wall */
} SplinePath;

#endif
