#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_hero.h"
#include "common.h"

#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void hero_offset_forward(void *, void *, f32);
extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern f32 angle_add_us(f32 a, f32 b);
#include "vu0.h"
extern u8 D_001D5464_004F3F40[16] __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
extern void matrix_to_angles_us(void *, void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void mat3_from_euler_vu0_us(void *, void *);
extern s32 moby_is_wrench(void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/hero.h"
#include "structs/globals_camera.h"
extern struct CameraTransform camera_transform_us;


/* localdecomp:start func_L01_004F1A08 */
extern s32 D_L01_001DBD3C_004F1A08 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBD3C_004F1A08, 4");
extern s32 hero_camera_allowed(void);
extern void matrix_multiply_us(void *, void *, void *);
extern void initialize_moby_transform_history(void *, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *pvar;
} WrenchThrowMoby;

/* Releases the thrown wrench from the hand, giving it its direction (the camera's aim in first
   person, otherwise the hero's facing) and orientation; also starts its trail when the hero is
   moving slowly. */
void wrench_throw_us(void)
{
    vu0_v4 rotation, matrix[3], camera[3];
    s32 first_person;
    u8 *moby;
    struct WrenchThrowVars *vars;
    u8 *vel;
    if(((WrenchThrowHero *)&hero_us)->active) return;
    D_L01_001DBD3C_004F1A08=0;
    first_person=0;
    if(((WrenchThrowHero *)&hero_us)->camera_mode==2) first_person=1;
    if(((WrenchThrowHero *)&hero_us)->state==1 || ((WrenchThrowHero *)&hero_us)->state==29) {
        first_person=0;
        if(((WrenchThrowHero *)&hero_us)->timer>=21) first_person=1;
    }

    if(first_person && !hero_aim_from_camera()) {
        ((WrenchThrowHero *)&hero_us)->pitch=camera_transform_us.yaw;
        ((WrenchThrowHero *)&hero_us)->yaw=angle_add_us(-camera_transform_us.pitch,DEG_TO_RAD(7.0f));
    }
    moby=((WrenchThrowHero *)&hero_us)->target;
    if(moby_is_wrench(moby)) {
        ((WrenchThrowHero *)&hero_us)->active=1;
        if(first_person && ((WrenchThrowHero *)&hero_us)->mode!=127)
            hero_play_sound(17,0);
        vars=((WrenchThrowMoby *)moby)->pvar;
        moby[0x20]=10;
        if(hero_camera_allowed()!=2) {
            if(((WrenchThrowHero *)&hero_us)->wall_height<1.2f && ((WrenchThrowHero *)&hero_us)->wall_normal_pitch>DEG_TO_RAD(38.0f) && ((WrenchThrowHero *)&hero_us)->unk_2A4==0)
                vars->unk_76=1;
        }
        vel=&vars->unk_00[64];
        qzero(vel);
        if(!first_person)
            hero_offset_forward(vel,vel,1.0f);
        else
            dir_from_angles_us(vel,1.0f,((WrenchThrowHero *)&hero_us)->pitch,((WrenchThrowHero *)&hero_us)->yaw);
        qzero(&rotation);
        mat3_from_euler_vu0_us(matrix,&rotation);
        if(first_person) {
            rotation.x=camera_transform_us.unk_10;
            rotation.y=camera_transform_us.pitch;
            rotation.z=camera_transform_us.yaw;
            mat3_from_euler_vu0_us(camera,&rotation);
            matrix_multiply_us(matrix,camera,matrix);
        } else {
            matrix_multiply_us(matrix,((WrenchThrowHero *)&hero_us)->moby+0xC0,matrix);
        }
        matrix_to_angles_us(matrix,moby+0xF0);
        vars->unk_64=0;
        vars->unk_60=0.383333355f;
        if(((WrenchThrowHero *)&hero_us)->carried_distance<0.333333343f) {
            u8 *sound=((WrenchThrowHero *)&hero_us)->sound;
            initialize_moby_transform_history(moby,sound);
            moby_trail_add(sound,48,3,0.0f);
            moby_trail_add(sound,23,5,0.0f);
        }
        moby_anim_blend_us(moby,6,0,5);
    }
}
/* localdecomp:end func_L01_004F1A08 */
