#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "structs/levels_records.h"
#include "structs/mp_hero.h"
#include "structs/shared_camera_records.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/camera_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_005720D8 */
#include "vu0.h"
__asm__(".extern D_L39_0024B850, 16");
extern u8 *level_cameras_mp;
extern vu0_v4 vehicle_camera_offsets[];
extern u8 coll_result_multiplayer_menu[];
__asm__(".extern D_L39_0024B778, 8");
extern f32 vehicle_camera_heights_mp[] __attribute__((section(".sdata")));
extern struct MpHero *hero_local_get(s32);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vec_length_xy(void *);
extern void vec3_cross(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ void *pvars;
} LevelCameraEntry;


/* Sets up a camera that tracks a moby: the thing the hero is riding or controlling (probably a
   vehicle), or else the hero's own. Places it at an offset in that moby's frame, pushes it out
   of walls and aims it at the moby. */
void camera_vehicle_init_mp(struct CameraVehicleCameraObject *camera_object) {
    s32 player;
    struct MpHero *ratchet;
    struct CameraVehicleCameraData *camera_data;
    VehicleCameraShared *pvars;
    struct VehicleCameraOffset *offset;
    struct CameraVehicleRecord *target;
    struct DamageRecord *damage_record;
    struct CameraVehicleCollResult *coll_result;
    u8 *target_up;
    f32 *height;
    vu0_v4 basis[4];
    vu0_v4 delta;
    vu0_v4 focus;
    vu0_v4 up;

    player = camera_object->player;
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    ratchet = hero_local_get(player);
    camera_data = camera_object->camera_data;
    height = (f32 *)&camera_data->unk_80[16];
    pvars = ((LevelCameraEntry *)level_cameras_mp)[camera_object->level_cameras_index].pvars;
    camera_data->unk_94 = 0;
    camera_data->unk_98 = 0;
    pvars->unk_A0[player] = 90.0f;
    offset = &camera_data->offset;
    if (ratchet->vehicle != 0) {
        target = ((struct CameraVehicle *)ratchet->vehicle)->moby;
        pvars->unk_20[player] = target;
        camera_data->offset = vehicle_camera_offsets[((struct CameraVehicle *)ratchet->vehicle)->unk_2FC];
        *height = vehicle_camera_heights_mp[((struct CameraVehicle *)ratchet->vehicle)->unk_2FC];
        offset->length = vec_length(offset);
    } else {
        qzero(&camera_data->offset);
        offset->length = 0.0f;
        *height = 0.0f;
        target = (struct CameraVehicleRecord *)ratchet->body_moby;
    }
    vec_scale(&basis[0], &target->unk_C0, -1.0f);
    vec_scale(&basis[1], &target->unk_D0, -1.0f);
    target_up = target->unk_E0;
    basis[2] = *(vu0_v4 *)target_up;
    basis[3] = target->delta;
    pvars->unk_E0[player] = target->delta.z;
    pvars->unk_F0[player] = 0;
    vec4_transform(&camera_object->prev_position, offset, basis);
    qzero(&focus);
    damage_record = moby_damage_record(target);
    if (damage_record != 0) {
        vec_scale(&focus, target_up, damage_record->aim_height);
    }
    vec_add_ab(&focus, &focus, &target->delta);
    if (coll_line(&focus, &camera_object->prev_position, 4, 0, 0) != 0) {
        coll_result = coll_result_multiplayer_menu;
        if (coll_result->unk_18 == 0 || ((struct Moby *)coll_result->unk_18)->oclass == 0x1AD6) {
            vec_sub_ba(&delta, &focus, &coll_result->unk_1C[4]);
            vec_set_length(&up, &delta, 0.02f);
            vec_add_ab(&camera_object->prev_position, &coll_result->unk_1C[4], &up);
        }
    }
    if (coll_sphere_push(&camera_object->prev_position, 4, 0, 0.15f) != 0) {
        struct CameraVehicleCollResult *sphere_result = coll_result_multiplayer_menu;
        if (sphere_result->unk_18 == 0 || ((struct Moby *)sphere_result->unk_18)->oclass == 0x1AD6) {
            camera_object->prev_position = sphere_result->prev_position;
        }
    }
    vec_sub_ba(offset, &camera_object->prev_position, &target->delta);
    offset->length = vec_length_xy(offset);
    delta = target->delta;
    delta.z = delta.z + *height;
    vec_sub_ba(camera_object, &delta, &camera_object->prev_position);
    vec_set_length(camera_object, camera_object, 1.0f);
    vec3_cross(&camera_object->unk_10, camera_object, &up);
    vec_set_length(&camera_object->unk_10, &camera_object->unk_10, 1.0f);
    vec3_cross(camera_object->unk_20, &camera_object->unk_10, camera_object);
    pvars->unk_40[player] = 0;
    pvars->unk_50[player] = 0;
}
/* localdecomp:end func_L39_005720D8 */
