#include "common.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "structs/daxx_records.h"
#include "vu0.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L05_003E63C0 */



extern struct CameraPosition camera_position[];
extern void position_to_spherical(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
} CameraRequestStateBlend;


/* Requests a new camera state for one view. State 2 just records arg; state 3 also copies the
   view's point and stores its spherical coordinates relative to the view named at camera +0x94. */
void camera_request_state(int view_index, int state, void *arg)
{
    struct CameraPosition *view = &camera_position[view_index];
    struct CameraRequestRecord *camera = view->camera;
    struct CameraRequestStateCameraData *camera_data = camera->camera_data;
    CameraRequestStateBlend *blend = &camera_data->unk_E0;
    camera->state = state;
    if (state == 2) {
        blend->unk_04 = arg;
        camera_data->unk_E0 = arg;
    } else if (state == 3) {
        struct CameraPositionUnk180 *view_sub;
        *(vu0_q *)&camera_data->unk_110 = *(vu0_q *)camera_position[view_index].view_sub.pos;
        view_sub = &camera_position[view_index].view_sub;
        position_to_spherical(&camera_data->unk_E4[24], &camera_position[camera->camera_position_index], view_sub->pos);
        blend->unk_04 = arg;
        camera_data->unk_E0 = arg;
    }
}
/* localdecomp:end func_L05_003E63C0 */
