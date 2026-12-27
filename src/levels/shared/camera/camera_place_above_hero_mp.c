#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"

/* localdecomp:start func_L39_0056F660 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x40];
    vu0_v4 pos;
    u8 pad50[0xF0 - 0x50];
    u8 *obj;
} CameraOverheadHeroViewMp;

typedef struct {
    u8 pad0[0x54];
    u8 *prev_forward;
    u8 pad58[0x150 - 0x58];
    CameraOverheadHeroViewMp hero_copy;
    u8 pad250[0x460 - 0x250];
} CameraOverheadSlotMp;

extern CameraOverheadSlotMp mp_game_cameras[];
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

/* Places a camera object 1.6 units from the hero along the up axis of the moby held by the
   camera, and builds its basis from that axis and the previous camera object's first row. */
void camera_place_above_hero_mp(struct CameraPlaceAboveCameraObject *camera_object) {
    vu0_v4 up;
    vu0_v4 up_offset;
    u8 *prev_forward;
    CameraOverheadHeroViewMp *hero_copy = &mp_game_cameras[camera_object->mp_game_camera_index].hero_copy;

    vec_set_length(&up, hero_copy->obj + 0xE0, 1.0f);
    vec_scale(&up_offset, &up, 1.6f);
    vec_add_ba(&camera_object->unk_30, &hero_copy->pos, &up_offset);
    prev_forward = mp_game_cameras[camera_object->mp_game_camera_index].prev_forward;
    camera_object->unk_20 = up;
    vec3_cross(&camera_object->unk_10, prev_forward, &up);
    vec_set_length(&camera_object->unk_10, &camera_object->unk_10, 1.0f);
    vec3_cross(camera_object, &up, &camera_object->unk_10);
    camera_object->unk_40 = camera_object->unk_00;
}
/* localdecomp:end func_L39_0056F660 */
