#include "common.h"
#include "version.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_mode_index.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/globals_camera.h"


/* localdecomp:start func_L01_003F5A78 */
extern struct CameraModeTable camera_mode_table[];
/* Returns the index of a camera class in the camera class table; for an id that is not there,
   returns the index of the table's end marker (-1). */
s32 camera_mode_index(s32 class_id) {
    s32 i;
    for (i = 0; camera_mode_table[i].unk_00 != -1 && camera_mode_table[i].unk_00 != class_id; i++) {
    }
    return i;
}
/* localdecomp:end func_L01_003F5A78 */

/* localdecomp:start func_L01_003F5AC0 */
extern u8 camera_transform[];
extern u8 follow_camera_data[];
extern void camera_hero_copy(s32);
extern u8 *camera_find_by_class(s32, s32);
extern void camera_track_hero_update(s32, s32);
extern void camera_class_init(u8 *);
extern void snapshot_camera(s32);
extern void camera_fov_reset(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} CameraModeIndexUpdate;


/* Makes the follow camera current with no blend and re-initialises it. */
void camera_reset_follow(s32 player, s32 reset_timer) {
    struct CameraResetFollowRecord *camera = camera_transform + player * 0x460; /* GameCamera, 0x460 per player */
    u8 *update;
    f32 *update_pos;
    f32 *hero_pos;
    f32 *follow_pos;

    camera_hero_copy(0); /* camera_hero_copy */
    /* end the current camera: active (+0x8E), asked_for (+0x7D), ending (+0x7E) */
    if (camera->camera_object != 0) {
        ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_8E = 0;
        ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_7D = 0;
        ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_7E = 0;
    }
    /* the follow camera (class 0) becomes current, with player's follow block (0x780 each) */
    camera->camera_object = camera_find_by_class(player, 0);
    ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_8E = 1;
    ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_70 = follow_camera_data + player * 0x780;
    ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_7D = 0;
    camera->unk_2A0 = 0; /* blend_state: no blend */
    camera_track_hero_update(player, 1);
    if (reset_timer) {
        camera->unk_454 = 0;
    }
    camera_class_init(camera->camera_object);
    snapshot_camera(player);
    /* the camera takes the follow camera's position */
    update = camera->camera_object;
    *(vu0_q *)&camera->unk_00 = ((CameraModeIndexUpdate *)update)->unk_30;
    update_pos = (f32 *)(update + 0x64);
    update_pos[0] = camera->unk_00.x;
    update_pos[1] = camera->unk_00.y;
    update_pos[2] = camera->unk_00.z;
    hero_pos = (f32 *)&camera->unk_54[316];
    follow_pos = (f32 *)&camera->unk_54[12];
    follow_pos[0] = hero_pos[0];
    follow_pos[1] = hero_pos[1];
    follow_pos[2] = hero_pos[2];
    camera_fov_reset(player);
}
/* localdecomp:end func_L01_003F5AC0 */

/* localdecomp:start func_L01_003F5BE0 */
extern u8 *D_L01_001DF8C0[1];
extern u8 camera_object_used[] __attribute__((section(".sdata")));
extern u8 camera_objects[];
extern s32 camera_instance_total;
extern u8 *camera_instance_table;
extern s32 D_L01_001DF800_003F5BE0[] __attribute__((section(".sdata")));
__asm__(".extern D_001D5FE8_sda, 8");
extern f32 D_001D5FE8_sda[2];
/* Resets the camera system: empties the 16-entry list, clears the player's camera and follow
   state and its 48 camera objects, creates an object for each camera placed in the level, then
   switches to the follow camera. */
void camera_system_init(void) {
    extern void camera_fov_reset(s32);
    extern void vec_set_length(void *, void *, f32);
    extern void camera_volumes_clear(s32);
    s32 i, player;
    {
        s32 k = 15;
        u8 **slot = D_L01_001DF8C0 + 15;
        for (; k >= 0; k--) { *slot-- = 0; }
    }
    player = 0;
    do {
        struct CameraSystemRecord *camera = camera_transform + player * 0x460;
        struct CameraSystemFollow *follow = &camera->unk_58[8];

        camera->unk_450 = 0;
        camera->unk_454 = 0;
        camera_fov_reset(player);
        qzero(&camera->unk_410);
        camera->unk_54 = 0;
        camera->unk_2A0 = 0;
        vec_set_length(&camera->unk_80, camera->unk_240 + 0xE0, 1.0f);
        { vu0_q pos = *(vu0_q *)&camera->unk_190;
        qzero(&camera->unk_B0);
        *(vu0_q *)&camera->unk_C0 = pos; }
        {
            u8 *used_flags = (u8 *)(player * 0x30 + camera_object_used);
            struct CameraSystemCameraObject2 *camera_object = (struct CameraSystemCameraObject2 *)(player * 0x2100 + camera_objects);
            *(vu0_q *)&camera->unk_A0 = *(vu0_q *)&camera->unk_90 = *(vu0_q *)&camera->unk_80;
            follow->unk_C4 = 0;
            follow->unk_E4 = 0;
            follow->unk_C0 = 0;
            follow->unk_CC = 0;
            follow->unk_E8 = 0;
            D_001D5FE8_sda[player] = BY_VERSION(0.85f, 0.7f, 0.85f);
            follow->unk_AC = follow->unk_B0 = follow->unk_B4 = follow->unk_B8 = follow->unk_BC = camera->unk_1A8;
            for (i = 47; i >= 0; i--) {
                camera_object->unk_8E = 0;
                camera_object->player = player;
                *used_flags++ = 0;
                camera_object = (struct CameraSystemCameraObject2 *)(camera_object->unk_B0);
            }
        }
        camera_volumes_clear(player);
        i = 0;
        if (camera_instance_total > 0) {
            u8 *used_flags = (u8 *)(player * 0x30 + camera_object_used);
            struct CameraSystemCameraObject2 *camera_object = (struct CameraSystemCameraObject2 *)(player * 0x2100 + camera_objects);
            do {
                struct CameraSystemRecord2 *record = (i * 0x20 + (s32)camera_instance_table);
                struct CameraSystemObject *object = record->unk_1C;
                camera_object->unk_84 = i;
                object->camera_object = camera_object;
                camera_object->unk_8E = 0;
                camera_object->unk_89 = 0;
                camera_object->unk_8A = 0;
                camera_object->unk_82 = -1;
                camera_object->unk_80 = -1;
                camera_object->unk_7D = 0;
                camera_object->unk_7E = 0;
                camera_object->unk_78 = -1.0f;
                camera_object->unk_7C = object->unk_1C;
                camera_object->unk_74 = object->unk_1F;
                {
                    u16 id = record->unk_0C;
                    *used_flags++ = 1;
                    camera_object->unk_86 = id;
                    camera_object->unk_8C = camera_mode_index((s16)id);
                }
                camera_object = (struct CameraSystemCameraObject2 *)(camera_object->unk_B0);
                i++;
            } while (i < camera_instance_total);
        }
        camera_reset_follow(player, 1);
        camera->unk_2A0 = 0;
        {
            struct CameraSystemCameraTail *camera_tail = &camera->camera_tail;
            camera_tail->unk_0C = 0;
            camera_tail->unk_04 = 0;
            camera->camera_tail = 0;
            camera_tail->unk_10 = 0;
        }
        D_L01_001DF800_003F5BE0[player] = 0;
        player++;
    } while (player <= 0);
}
/* localdecomp:end func_L01_003F5BE0 */

/* localdecomp:start func_L01_003F5E88 */
/* Puts the pointer in the first free slot of the 16-entry list at D_L01_001DF8C0; does nothing
   if the list is full. */
void camera_pointer_list_add(u8 *item) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_L01_001DF8C0[i] == 0) {
            D_L01_001DF8C0[i] = item;
            break;
        }
    }
}
/* localdecomp:end func_L01_003F5E88 */

/* localdecomp:start func_L01_003F5EE0 */
__asm__(".extern D_L01_001DF8C0, 64");

/* Clears every slot of the 16-entry list at D_L01_001DF8C0 that holds the pointer. */
void camera_pointer_list_remove(u8 *item) {
    u8 **slot = D_L01_001DF8C0;
    s32 i;

    for (i = 15; i >= 0; i--) {
        if (*slot == item) {
            *slot = 0;
        }
        slot++;
    }
}
/* localdecomp:end func_L01_003F5EE0 */

/* localdecomp:start func_L01_003F5F10 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Writes the position at the given yaw, pitch and distance (spherical[0..2]) from center. */
void spherical_to_position(f32 *out, f32 *spherical, void *center) {
    f32 cos_pitch = fast_cos(spherical[1]);
    out[0] = spherical[2] * cos_pitch * fast_cos(spherical[0]);
    cos_pitch = fast_cos(spherical[1]);
    out[1] = spherical[2] * cos_pitch * fast_sin(spherical[0]);
    out[2] = spherical[2] * fast_sin(spherical[1]);
    out[3] = 0.0f;
    vec_add_ba(out, out, center);
}
/* localdecomp:end func_L01_003F5F10 */

/* localdecomp:start func_L01_003F5FC0 */
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length(void *);

/* Writes the yaw, pitch and distance of point as seen from center into spherical[0..2] and
   returns 0. */
s32 position_to_spherical(f32 *spherical, struct CameraScriptedPoint *point, void *center) {
    vu0_v4 offset;
    f32 yaw;

    vec_sub_ab(&offset, point, center);
    spherical[1] = fast_atan2(vec_length_xy(&offset), offset.z);
    yaw = fast_atan2(offset.x, offset.y);
    angle_sub(yaw, spherical[0]);
    spherical[0] = yaw;
    spherical[2] = vec_length(&offset);
    return 0;
}
/* localdecomp:end func_L01_003F5FC0 */

/* localdecomp:start func_L01_003F6048 */
extern s32 camera_collision_mask[] __attribute__((section(".sdata")));
extern vu0_v4 coll_resolved_position;
/* Moves the player's camera to position, sweeping a sphere of the given radius there from the
   camera object's last position in steps of at most 0.9 radius and pushing it out of whatever it
   hits. If the object's +0x8A flag is set, jumps straight there instead. */
void camera_move_collide(s32 player,vu0_v4 *position,f32 radius) {
    extern f32 vec_length(void *);
    extern void divide_vector_xyz(void *,void *,f32);
    extern s32 coll_sphere_push(void *,s32,void *,f32);
    vu0_v4 step,origin;
    struct CameraMoveCollideRecord *camera=camera_transform+player*0x460;
    struct CameraMoveCollideUpdate *update=camera->update;
    f32 *previous=(f32 *)((u8 *)update+0x64);
    s32 steps,i,tries,next;
    origin.x=previous[0];origin.y=previous[1];origin.z=previous[2];origin.w=0;
    if(update->unk_8A) {
        camera->unk_00=*position;
        update->unk_8A=0;
    } else {
        vec_sub_ba(&step,position,&origin);
        steps=(s32)(vec_length(&step)/(radius*0.9f))+1;
        divide_vector_xyz(&step,&step,(f32)steps);
        *(vu0_q *)position=*(vu0_q *)&origin;
        for(i=0;i<steps;i++) {
            tries=0;
            vec_add_ab(position,position,&step);
            while(tries<6) {
                if(!coll_sphere_push(position,camera_collision_mask[player],camera->unk_240,radius)) break;
                *(vu0_q *)position=*(vu0_q *)&coll_resolved_position;
                /* +0x89 records that the camera hit something */
                update=camera->update;
                if(!update->unk_40[73]) update->unk_40[73]=1;
                tries++;
            }
        }
        camera->unk_00=*position;
    }
}
/* localdecomp:end func_L01_003F6048 */

LINKER_REMNANT("asm/levels", func_L01_003F6208);
