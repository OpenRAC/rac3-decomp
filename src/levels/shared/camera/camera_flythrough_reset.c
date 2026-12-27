#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"

typedef struct FlythroughCameraVars {
    u8 pad00[0x20];
    s32 map_path_index;
    u8 pad24[0x14];
    u8 unk_38;
    u8 unk_39;
    s16 unk_3A;
    s32 unk_3C;
    u8 pad40[4];
    u8 unk_44;
    u8 pad45[7];
    s32 camera_index;
} FlythroughCameraVars;
typedef struct FlythroughPointW {
    f32 v;
    s32 pad04[3];
} FlythroughPointW;

/* localdecomp:start func_L02_003C5DC0 */
extern struct LevelCameras *level_cameras_florana;
extern struct MapPathTable *map_path_table[];

/* Resets a path camera record so it can play again: clears its started and finished bytes, sets
   every point's w on its spline to -1, and does the same for the camera chained after it. */
void camera_flythrough_reset(s32 camera_index)
{
    struct LevelCameras *el;
    FlythroughCameraVars *vars;
    struct MapPathTable *spline;
    FlythroughPointW *point_w;
    s32 j;
    s32 k;
    s32 offset;

    offset = camera_index << 5;
    vars = ((struct LevelCameras *)(offset + (s32)level_cameras_florana))->unk_1C;
    k = vars->unk_3A;
    vars->unk_44 = 0;
    vars->unk_38 = 0;
    vars->unk_39 = 0;
    if (k != 0) {
        vars->unk_3C = 0;
    }
    if (vars->map_path_index >= 0) {
        spline = map_path_table[vars->map_path_index];
        j = 0;
        if (spline->count > 0) {
            point_w = (FlythroughPointW *)&spline->pts[0].w;
            do {
                point_w->v = -1.0f;
                j++;
                point_w++;
            } while (j < spline->count);
        }
    }
    if (vars->camera_index != -1) {
        camera_flythrough_reset(vars->camera_index);
    }
}
/* localdecomp:end func_L02_003C5DC0 */
