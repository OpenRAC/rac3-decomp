#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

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
    u8 *p54;
    u8 pad58[0x150 - 0x58];
    CameraOverheadHeroViewMp st;
    u8 pad250[0x460 - 0x250];
} CameraOverheadSlotMp;

extern CameraOverheadSlotMp mp_game_cameras[];
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

/* Places a camera object 1.6 units from the hero along the up axis of the moby held by the
   camera, and builds its basis from that axis and the previous camera object's first row. */
void camera_place_above_hero_mp(u8 *camera_object) {
    vu0_v4 up;
    vu0_v4 up_offset;
    u8 *prev_forward;
    CameraOverheadHeroViewMp *hero_copy = &mp_game_cameras[*(s32 *)(camera_object + 0x94)].st;

    vec_set_length(&up, hero_copy->obj + 0xE0, 1.0f);
    vec_scale(&up_offset, &up, 1.6f);
    vec_add_ba(camera_object + 0x30, &hero_copy->pos, &up_offset);
    prev_forward = mp_game_cameras[*(s32 *)(camera_object + 0x94)].p54;
    *(vu0_v4 *)(camera_object + 0x20) = up;
    vec3_cross(camera_object + 0x10, prev_forward, &up);
    vec_set_length(camera_object + 0x10, camera_object + 0x10, 1.0f);
    vec3_cross(camera_object, &up, camera_object + 0x10);
    *(vu0_v4 *)(camera_object + 0x40) = *(vu0_v4 *)camera_object;
}
/* localdecomp:end func_L39_0056F660 */
