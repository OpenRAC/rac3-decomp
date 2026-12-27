#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "structs/daxx_records.h"
#include "structs/globals_enemies.h"


/* localdecomp:start func_L05_003E6220 */
extern struct CameraPosition camera_position[];
extern f32 vec_distance(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ int unk_40;
} CameraStatusFlagsBlend;

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ int unk_E0;
} CameraStatusFlagsCameraData;



/* Returns status bits for the camera of one view: 1 when its requested change has finished or it
   has settled on the goal point, 4 when it has stopped short of the goal during a blend, and 2
   added while a blend is running with byte +0x89 set. */
int camera_status_flags(int view_index)
{
    struct CameraPosition *view = &camera_position[view_index];
    struct CameraStatusFlagsRecord *camera = view->camera;
    char *camera_data = camera->camera_data;
    int state = camera->state;
    int result = 0;
    CameraStatusFlagsBlend *blend = camera_data + 0xE0;
    float *angular_velocity = (camera_data + 0x30);
    float *velocity = (float *)camera_data;
    char *goal_point = camera_data + 0x80;
    float distance;

    if ((u32)(state - 2) < 2) {
        result = ((CameraStatusFlagsCameraData *)camera_data)->unk_E0 == 0;
    } else if ((u8)state != 1 && (u8)state != 4 && velocity[0] < 0.001f && velocity[1] < 0.001f && velocity[2] < 0.001f
               && angular_velocity[0] < 0.0001f && angular_velocity[1] < 0.0001f && angular_velocity[2] < 0.0001f) {
        distance = vec_distance(&camera->unk_30, goal_point);
        if (distance < 0.01f)
            result = 1;
        else if (blend->unk_40 != 0 && 0.1f < distance)
            result = 4;
    }
    if (blend->unk_40 != 0 && camera->unk_89 != 0)
        result |= 2;
    return result;
}
/* localdecomp:end func_L05_003E6220 */
