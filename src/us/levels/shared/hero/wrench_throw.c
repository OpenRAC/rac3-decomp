#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_hero.h"
#include "common.h"

#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s32 count;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ vu0_v4 normal;
} WrenchThrowHit_3A8;
typedef struct {
    /* 0x0000 */ u8 unk_00[0xF0];
    /* 0x00F0 */ vu0_v4 velocity;
    /* 0x0100 */ u8 unk_100[0x290 - 0x100];
    /* 0x0290 */ s32 ground;
    /* 0x0294 */ u8 unk_294[0x25C0 - 0x294];
    /* 0x25C0 */ void *moby;
} Hero_004EF3A8;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void hero_offset_forward(void *, void *, f32);
extern struct Hero hero_us;
typedef struct {
    f32 v[4];
} HeroVelocityVec;
#include "vu0.h"
typedef struct {
    /* 0x0000 */ u8 unk_00[0xF0];
    /* 0x00F0 */ vu0_v4 velocity;
    /* 0x0100 */ u8 unk_100[0x140-0x100];
    /* 0x0140 */ vu0_q copied;
    /* 0x0150 */ u8 unk_150[0x174-0x150];
    /* 0x0174 */ f32 speed_a;
    /* 0x0178 */ f32 speed_b;
    /* 0x017C */ u8 p17c[0x190-0x17c];
    /* 0x0190 */ vu0_q target;
    /* 0x01A0 */ f32 angle;
    /* 0x01A4 */ u8 p1a4[0x1b0-0x1a4];
    /* 0x01B0 */ f32 target_speed;
    /* 0x01B4 */ f32 speed;
    /* 0x01B8 */ u8 p1b8[0x2a7-0x1b8];
    /* 0x02A7 */ u8 b2a7;
    /* 0x02A8 */ u8 p2a8[0x36a-0x2a8];
    /* 0x036A */ s16 h36a;
    /* 0x036C */ u8 p36c[0x4f4-0x36c];
    /* 0x04F4 */ s16 h4f4;
    /* 0x04F6 */ u8 p4f6[0x9e0-0x4f6];
    /* 0x09E0 */ vu0_q q9e0;
    /* 0x09F0 */ u8 p9f0[0x1434-0x9f0];
    /* 0x1434 */ s16 lock;
    /* 0x1436 */ u8 unk_1436[0x16b0-0x1436];
    /* 0x16B0 */ s32 camera;
    /* 0x16B4 */ u8 p16b4[0x25c4-0x16b4];
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 p25c8[4];
    /* 0x25CC */ s32 state_type;
    /* 0x25D0 */ u8 p25d0[0x25f4-0x25d0];
    /* 0x25F4 */ u8 mode;
} Hero_004F1220;
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 pad[0x1a0];
    /* 0x1A0 */ s32 mask;
} PadState;
typedef struct {
    /* 0x000 */ u8 unk_00[0x18];
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ u8 unk_1C[0x364];
    /* 0x380 */ vu0_q unk_380;
} S_1E22C0;
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xA4 - 0x6C];
    f32 gain;
    f32 damping;
    f32 one;
} HeroJointSpring;
typedef struct {
    HeroJointSpring root;
    HeroJointSpring waist;
    HeroJointSpring chest;
    HeroJointSpring neck;
    HeroJointSpring legs[4];
    HeroJointSpring other_clavicle;
    HeroJointSpring gun_clavicle;
    HeroJointSpring elbow;
    HeroJointSpring spring11;
    HeroJointSpring eyes;
    HeroJointSpring tail[4];
} WrenchThrowHeroJointSprings;
#include "vu0.h"
extern f32 angle_add_us(f32 a, f32 b);
#include "vu0.h"
typedef struct {
    /* 0x0000 */ u8 unk_00[0x10E0];
    /* 0x10E0 */ f32 unk_10E0;
    /* 0x10E4 */ u8 unk_10E4[4];
    /* 0x10E8 */ f32 unk_10E8;
    /* 0x10EC */ u8 unk_10EC[0x1190-0x10EC];
    /* 0x1190 */ f32 unk_1190;
    /* 0x1194 */ f32 unk_1194;
    /* 0x1198 */ f32 unk_1198;
    /* 0x119C */ u8 unk_119C[0x1240-0x119C];
    /* 0x1240 */ f32 unk_1240;
} WrenchThrowSprings;
extern u8 D_001D5464_004F3F40[16] __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
extern void matrix_to_angles_us(void *, void *);
#include "vu0.h"
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 pad[0x1d4];
    /* 0x1D4 */ s32 active;
} State;
typedef struct {
    u8 pad0[0x10];
    vu0_q unk_10;
} S_4F1068b;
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
    /* 0x68 */ u8 *unk_68;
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
        ((WrenchThrowHero *)&hero_us)->yaw=angle_add_us(-camera_transform_us.pitch,0.122173049f);
    }
    moby=((WrenchThrowHero *)&hero_us)->target;
    if(moby_is_wrench(moby)) {
        ((WrenchThrowHero *)&hero_us)->active=1;
        if(first_person && ((WrenchThrowHero *)&hero_us)->mode!=127)
            hero_play_sound(17,0);
        vars=((WrenchThrowMoby *)moby)->unk_68;
        moby[0x20]=10;
        if(hero_camera_allowed()!=2) {
            if(((WrenchThrowHero *)&hero_us)->unk_298<1.2f && ((WrenchThrowHero *)&hero_us)->unk_2A0>0.663225114f && ((WrenchThrowHero *)&hero_us)->unk_2A4==0)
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
        if(((WrenchThrowHero *)&hero_us)->unk_184<0.333333343f) {
            u8 *sound=((WrenchThrowHero *)&hero_us)->sound;
            initialize_moby_transform_history(moby,sound);
            moby_trail_add(sound,48,3,0.0f);
            moby_trail_add(sound,23,5,0.0f);
        }
        moby_anim_blend_us(moby,6,0,5);
    }
}
/* localdecomp:end func_L01_004F1A08 */
