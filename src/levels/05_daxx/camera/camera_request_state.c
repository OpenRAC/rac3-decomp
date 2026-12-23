#include "common.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"

/* localdecomp:start func_L05_003E63C0 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct CameraViewPoint {
    u8 pad00[0x10];
    f32 pos[4];
} CameraViewPoint;

typedef struct CameraViewSlot {
    u8 pad00[0x50];
    char *camera;
    u8 pad54[0x180 - 0x54];
    CameraViewPoint sub;
    u8 pad1A0[0x460 - 0x1A0];
} CameraViewSlot;

extern CameraViewSlot camera_position[];
extern void position_to_spherical(void *, void *, void *);

/* Requests a new camera state for one view. State 2 just records arg; state 3 also copies the
   view's point and stores its spherical coordinates relative to the view named at camera +0x94. */
void camera_request_state(int view_index, int state, void *arg)
{
    CameraViewSlot *view = &camera_position[view_index];
    char *camera = view->camera;
    char *camera_data = *(char **)(camera + 0x70);
    char *blend = camera_data + 0xE0;
    *(u8 *)(camera + 0x88) = state;
    if (state == 2) {
        *(void **)(blend + 4) = arg;
        *(void **)(camera_data + 0xE0) = arg;
    } else if (state == 3) {
        CameraViewPoint *view_sub;
        *(u128_t *)(camera_data + 0x110) = *(u128_t *)camera_position[view_index].sub.pos;
        view_sub = &camera_position[view_index].sub;
        position_to_spherical(camera_data + 0xFC, &camera_position[*(int *)(camera + 0x94)], view_sub->pos);
        *(void **)(blend + 4) = arg;
        *(void **)(camera_data + 0xE0) = arg;
    }
}
/* localdecomp:end func_L05_003E63C0 */
