#include "common.h"

typedef struct Slot_003E6220 {
    u8 pad00[0x50];
    char *camera;
    u8 pad54[0x460 - 0x54];
} Slot_003E6220;

/* localdecomp:start func_L05_003E6220 */
extern Slot_003E6220 D_L05_001E2700[];
extern f32 func_0038CF00(void *, void *);

/* Returns status bits for the camera of one view: 1 when its requested change has finished or it
   has settled on the goal point, 4 when it has stopped short of the goal during a blend, and 2
   added while a blend is running with byte +0x89 set. */
int func_L05_003E6220(int view_index)
{
    Slot_003E6220 *view = &D_L05_001E2700[view_index];
    char *camera = view->camera;
    char *camera_data = *(char **)(camera + 0x70);
    int state = *(u8 *)(camera + 0x88);
    int result = 0;
    char *blend = camera_data + 0xE0;
    float *angular_velocity = (float *)(camera_data + 0x30);
    float *velocity = (float *)camera_data;
    char *goal_point = camera_data + 0x80;
    float distance;

    if ((u32)(state - 2) < 2) {
        result = *(int *)(camera_data + 0xE0) == 0;
    } else if ((u8)state != 1 && (u8)state != 4 && velocity[0] < 0.001f && velocity[1] < 0.001f && velocity[2] < 0.001f
               && angular_velocity[0] < 0.0001f && angular_velocity[1] < 0.0001f && angular_velocity[2] < 0.0001f) {
        distance = func_0038CF00(camera + 0x30, goal_point);
        if (distance < 0.01f)
            result = 1;
        else if (*(int *)(blend + 0x40) != 0 && 0.1f < distance)
            result = 4;
    }
    if (*(int *)(blend + 0x40) != 0 && *(u8 *)(camera + 0x89) != 0)
        result |= 2;
    return result;
}
/* localdecomp:end func_L05_003E6220 */
