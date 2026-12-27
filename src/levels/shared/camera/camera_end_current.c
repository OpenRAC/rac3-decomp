#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"


/* declared by functions of L01_003E3930.c, which this file was cut from */
extern struct CameraTransform camera_transform[];
extern void vec_set_length(f32 *, f32 *, f32);

/* localdecomp:start func_L01_003EB5E0 */
#include "vu0.h"
/* Ends the player's current camera in one of five ways. State 0 moves it just behind and above
   the hero, facing as he does, and flags it; states 1 to 4 set ending values 3, 2, 4 and 5, with
   2 and 5 also staging slow blend rates. */
void camera_end_current(s32 player, s32 state)
{
    extern void camera_current_end(s32);
    extern void matrix_from_angles(f32 *, f32 *);
    extern void copy_matrix_rows3(u8 *, f32 *);
    extern void vec_set_length(f32 *, f32 *, f32);
    f32 up_offset[4], back_offset[4], matrix[16];
    s32 flag;
    struct CameraTransform *camera = &camera_transform[player];
    struct CameraEndCurrentCameraObj *camera_obj = (struct CameraEndCurrentCameraObj *)camera->object;
    camera_current_end(player);
    switch(state) {
    case 0:
        matrix_from_angles(matrix,(f32 *)((u8 *)camera+0x1A0));
        copy_matrix_rows3((u8 *)camera_obj,matrix);
        vec_set_length(back_offset,matrix,-1.0f);
        vec_set_length(up_offset,matrix+8,1.2f);
        __asm__ volatile ("lqc2 vf1, %0" : : "m"(*(vu0_v4 *)up_offset) : "vf1");
        __asm__ volatile ("lqc2 vf2, %0" : : "m"(camera->position) : "vf2");
        __asm__ volatile ("vadd.xyz vf2, vf2, vf1" : : : "vf2");
        flag = 1;
        __asm__ volatile ("sqc2 vf2, %0" : "=m"(camera_obj->unk_30) : : "vf2");
        __asm__ volatile ("lqc2 vf1, %0" : : "m"(camera_obj->unk_30) : "vf1");
        __asm__ volatile ("lqc2 vf2, %0" : : "m"(*(vu0_v4 *)back_offset) : "vf2");
        __asm__ volatile ("vadd.xyz vf1, vf1, vf2" : : : "vf1");
        __asm__ volatile ("sqc2 vf1, %0" : "=m"(camera_obj->unk_30) : : "vf1");
        *(s16 *)&camera->object->unk_88[2]=flag;
        break;
    case 1:
        camera_obj->unk_7E=3;
        break;
    case 2:
        ((struct CameraTransform *)camera)->unk_2A3=0;
        camera_obj->unk_7E=2;
        ((struct CameraTransform *)camera_transform)[player].unk_2C8=0.018f;
        ((struct CameraTransform *)camera_transform)[player].unk_2B8=0.018f;
        break;
    case 3:
        camera_obj->unk_7E=4;
        break;
    case 4:
        ((struct CameraTransform *)camera)->unk_2A3=0;
        camera_obj->unk_7E=5;
        ((struct CameraTransform *)camera_transform)[player].unk_2C8=0.018f;
        ((struct CameraTransform *)camera_transform)[player].unk_2B8=0.018f;
        break;
    }
}
/* localdecomp:end func_L01_003EB5E0 */

LINKER_REMNANT("asm/levels", func_L01_003EB748);
