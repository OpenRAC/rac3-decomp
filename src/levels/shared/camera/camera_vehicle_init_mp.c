#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005720D8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x20];
    u8 *a20[4];
    u8 pad30[0x10];
    s32 a40[4];
    s32 a50[4];
    u8 pad60[0x40];
    f32 aA0[4];
    u8 padB0[0x30];
    f32 aE0[4];
    s32 aF0[4];
} VehicleCameraShared;
__asm__(".extern D_L39_0024B850, 16");
extern u8 *level_cameras_mp;
extern vu0_v4 vehicle_camera_offsets[];
extern u8 coll_result_multiplayer_menu[];
__asm__(".extern D_L39_0024B778, 8");
extern f32 vehicle_camera_heights_mp[] __attribute__((section(".sdata")));
extern u8 *hero_local_get(s32);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern u8 *moby_damage_record(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vec_length_xy(void *);
extern void vec3_cross(void *, void *, void *);

/* Sets up a camera that tracks a moby: the thing the hero is riding or controlling (probably a
   vehicle), or else the hero's own. Places it at an offset in that moby's frame, pushes it out
   of walls and aims it at the moby. */
void camera_vehicle_init_mp(u8 *camera_object) {
    s32 player;
    u8 *ratchet;
    u8 *camera_data;
    VehicleCameraShared *pvars;
    u8 *offset;
    u8 *target;
    u8 *damage_record;
    u8 *coll_result;
    u8 *target_up;
    f32 *height;
    vu0_v4 basis[4];
    vu0_v4 delta;
    vu0_v4 focus;
    vu0_v4 up;

    player = *(s32 *)(camera_object + 0x94);
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    ratchet = hero_local_get(player);
    camera_data = *(u8 **)(camera_object + 0x70);
    height = (f32 *)(camera_data + 0x90);
    pvars = *(VehicleCameraShared **)(level_cameras_mp + *(s16 *)(camera_object + 0x84) * 0x20 + 0x1C);
    *(s32 *)(camera_data + 0x94) = 0;
    *(s32 *)(camera_data + 0x98) = 0;
    pvars->aA0[player] = 90.0f;
    offset = camera_data + 0x70;
    if (*(u8 **)(ratchet + 0x2528) != 0) {
        target = *(u8 **)(*(u8 **)(ratchet + 0x2528) + 0x2D0);
        pvars->a20[player] = target;
        *(vu0_v4 *)(camera_data + 0x70) = vehicle_camera_offsets[*(s16 *)(*(u8 **)(ratchet + 0x2528) + 0x2FC)];
        *height = vehicle_camera_heights_mp[*(s16 *)(*(u8 **)(ratchet + 0x2528) + 0x2FC)];
        *(f32 *)(offset + 0x10) = vec_length(offset);
    } else {
        qzero(camera_data + 0x70);
        *(f32 *)(offset + 0x10) = 0.0f;
        *height = 0.0f;
        target = *(u8 **)(ratchet + 0x2524);
    }
    vec_scale(&basis[0], target + 0xC0, -1.0f);
    vec_scale(&basis[1], target + 0xD0, -1.0f);
    target_up = target + 0xE0;
    basis[2] = *(vu0_v4 *)target_up;
    basis[3] = *(vu0_v4 *)(target + 0x10);
    pvars->aE0[player] = *(f32 *)(target + 0x18);
    pvars->aF0[player] = 0;
    vec4_transform(camera_object + 0x30, offset, basis);
    qzero(&focus);
    damage_record = moby_damage_record(target);
    if (damage_record != 0) {
        vec_scale(&focus, target_up, *(f32 *)(damage_record + 0x10));
    }
    vec_add_ab(&focus, &focus, target + 0x10);
    if (coll_line(&focus, camera_object + 0x30, 4, 0, 0) != 0) {
        coll_result = coll_result_multiplayer_menu;
        if (*(u8 **)(coll_result + 0x18) == 0 || *(s16 *)(*(u8 **)(coll_result + 0x18) + 0xAA) == 0x1AD6) {
            vec_sub_ba(&delta, &focus, coll_result + 0x20);
            vec_set_length(&up, &delta, 0.02f);
            vec_add_ab(camera_object + 0x30, coll_result + 0x20, &up);
        }
    }
    if (coll_sphere_push(camera_object + 0x30, 4, 0, 0.15f) != 0) {
        u8 *sphere_result = coll_result_multiplayer_menu;
        if (*(u8 **)(sphere_result + 0x18) == 0 || *(s16 *)(*(u8 **)(sphere_result + 0x18) + 0xAA) == 0x1AD6) {
            *(vu0_v4 *)(camera_object + 0x30) = *(vu0_v4 *)(sphere_result + 0x30);
        }
    }
    vec_sub_ba(offset, camera_object + 0x30, target + 0x10);
    *(f32 *)(offset + 0x10) = vec_length_xy(offset);
    delta = *(vu0_v4 *)(target + 0x10);
    delta.z = delta.z + *height;
    vec_sub_ba(camera_object, &delta, camera_object + 0x30);
    vec_set_length(camera_object, camera_object, 1.0f);
    vec3_cross(camera_object + 0x10, camera_object, &up);
    vec_set_length(camera_object + 0x10, camera_object + 0x10, 1.0f);
    vec3_cross(camera_object + 0x20, camera_object + 0x10, camera_object);
    pvars->a40[player] = 0;
    pvars->a50[player] = 0;
}
/* localdecomp:end func_L39_005720D8 */
