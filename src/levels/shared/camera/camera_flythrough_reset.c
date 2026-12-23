#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

typedef struct FlythroughCameraVars {
    u8 pad00[0x20];
    s32 f20;
    u8 pad24[0x14];
    u8 f38;
    u8 f39;
    s16 f3A;
    s32 f3C;
    u8 pad40[4];
    u8 f44;
    u8 pad45[7];
    s32 f4C;
} FlythroughCameraVars;
typedef struct LevelCameraRecord {
    u8 pad00[0x1C];
    FlythroughCameraVars *f1C;
} LevelCameraRecord;
typedef struct FlythroughSpline {
    s32 n;
    u8 pad04[0x18];
} FlythroughSpline;
typedef struct FlythroughPointW {
    f32 v;
    s32 pad04[3];
} FlythroughPointW;

/* localdecomp:start func_L02_003C5DC0 */
extern LevelCameraRecord *level_cameras_florana;
extern FlythroughSpline *map_path_table[];

/* Resets a path camera record so it can play again: clears its started and finished bytes, sets
   every point's w on its spline to -1, and does the same for the camera chained after it. */
void camera_flythrough_reset(s32 camera_index)
{
    LevelCameraRecord *el;
    FlythroughCameraVars *vars;
    FlythroughSpline *spline;
    FlythroughPointW *point_w;
    s32 j;
    s32 k;
    s32 offset;

    offset = camera_index << 5;
    vars = ((LevelCameraRecord *)(offset + (s32)level_cameras_florana))->f1C;
    k = vars->f3A;
    vars->f44 = 0;
    vars->f38 = 0;
    vars->f39 = 0;
    if (k != 0) {
        vars->f3C = 0;
    }
    if (vars->f20 >= 0) {
        spline = map_path_table[vars->f20];
        j = 0;
        if (spline->n > 0) {
            point_w = (FlythroughPointW *)((u8 *)spline + 0x1C);
            do {
                point_w->v = -1.0f;
                j++;
                point_w++;
            } while (j < spline->n);
        }
    }
    if (vars->f4C != -1) {
        camera_flythrough_reset(vars->f4C);
    }
}
/* localdecomp:end func_L02_003C5DC0 */
