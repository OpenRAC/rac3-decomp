#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L01_003CF438 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 active;
    /* 0x054 */ f32 distance;
    /* 0x058 */ f32 blend;
    /* 0x05C */ u8 pad5C[0x140-0x5C];
    /* 0x140 */ vu0_v4 target;
    /* 0x150 */ vu0_v4 pad150;
    /* 0x160 */ vu0_v4 offset;
    /* 0x170 */ vu0_v4 rotation;
} RideCameraVars;
extern RideCameraUpdateCamera *D_L01_001E2B10[];
extern vu0_v4 D_L01_001E2AC0_003CF438[2];
extern struct Hero hero_us;
extern u8 hero_position_us[];
extern f32 D_L01_001DF2C8_003CF438,ride_camera_fast_distance_us,ride_camera_fast_pitch_us,ride_camera_behind_shift_scale_us,ride_camera_ahead_shift_scale_us,ride_camera_right_shift_scale_us,ride_camera_left_shift_scale_us,ride_camera_fast_speed_us,ride_camera_slow_speed_us,ride_camera_slow_height_us,ride_camera_slow_distance_us,ride_camera_slow_pitch_us,ride_camera_blend_rate_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 unk_F8;
} RideCameraUpdateObj;

__asm__(".extern D_L01_001DF2C8_003CF438, 4");
__asm__(".extern D_L01_001DF2CC, 4");
__asm__(".extern D_L01_001DF2D0, 4");
__asm__(".extern D_L01_001DF2D4, 4");
__asm__(".extern D_L01_001DF2D8, 4");
__asm__(".extern D_L01_001DF2DC, 4");
__asm__(".extern D_L01_001DF2E0, 4");
__asm__(".extern D_L01_001DF2E4, 4");
__asm__(".extern D_L01_001DF2E8, 4");
__asm__(".extern D_L01_001DF2EC, 4");
__asm__(".extern D_L01_001DF2F0, 4");
__asm__(".extern D_L01_001DF2F4, 4");
__asm__(".extern D_L01_001DF2F8, 4");
/* Runs the scripted camera for the ride. When `enabled` changes it takes over from (or hands
   back) the player's camera; otherwise it places the camera behind and above the hero, choosing
   distance, height and pitch by the hero's speed and easing in from the starting view. */
void ride_camera_update_us(u8 *obj,RideCameraVars *state,s32 enabled) {
    extern void camera_scripted_set(s32,void *,void *,s32,s32,s32);
    extern void camera_end_current(s32,s32);
    extern void ride_block_look_us(void *);
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *,void *,f32);
    extern f32 vec3_dot_us(void *,void *);
    extern void vec_scale_us(void *,void *,f32);
    extern void vec3_lerp_us(void *,void *,void *,f32);
    extern f32 angle_sub_us(f32,f32);
    extern f32 angle_add_us(f32,f32);
    extern void camera_scripted_set_position(s32,void *);
    extern void camera_scripted_set_angles(s32,void *);
    vu0_v4 diff,forward,right,up,position,rotation;
    f32 side,angle,blend,height,distance,projection;
    if(state->active && D_L01_001E2B10[0]->mode!=5) state->active=0;
    if(state->active!=enabled) {
        if(enabled) {
            camera_scripted_set(0,&D_L01_001E2AC0_003CF438[0],&D_L01_001E2AC0_003CF438[1],1,0,0);
            vec_sub_ab(&state->offset,&D_L01_001E2AC0_003CF438[0],hero_position_us);
            state->rotation= D_L01_001E2AC0_003CF438[1];
            state->blend=0;
            ride_block_look_us(obj);
        } else camera_end_current(0,1);
        state->active=enabled;
        return;
    }
    if(hero_us.ground_clearance<ride_camera_slow_speed_us && !hero_us.ground_moby) {
        blend=0;
        angle=ride_camera_slow_pitch_us*0.01745329238474369f;
        side=ride_camera_slow_distance_us;
        height=ride_camera_slow_height_us;
    } else if(hero_us.ground_clearance<ride_camera_fast_speed_us && !hero_us.ground_moby) {
        blend=(hero_us.ground_clearance-ride_camera_slow_speed_us)/(ride_camera_fast_speed_us-ride_camera_slow_speed_us);
        angle=(ride_camera_slow_pitch_us+(ride_camera_fast_pitch_us-ride_camera_slow_pitch_us)*blend)*0.01745329238474369f;
        side=ride_camera_slow_distance_us+(ride_camera_fast_distance_us-ride_camera_slow_distance_us)*blend;
        height=ride_camera_slow_height_us+(D_L01_001DF2C8_003CF438-ride_camera_slow_height_us)*blend;
    } else {
        if(state->blend<1.0f) {
            f32 x,step;
            ride_block_look_us(obj);
            x=ride_camera_blend_rate_us;
            step=(1.0f-state->blend)*x;
            if(step<0.002f) step=0.002f;
            state->blend+=step;
            if(state->blend>1.0f) state->blend=1.0f;
            angle=ride_camera_fast_pitch_us*0.01745329238474369f;
            blend=state->blend;
            side=ride_camera_fast_distance_us;
            height=D_L01_001DF2C8_003CF438;
        } else {
            ride_block_look_us(obj);
            blend=1.0f;
            angle=ride_camera_fast_pitch_us*0.01745329238474369f;
            side=ride_camera_fast_distance_us;
            height=D_L01_001DF2C8_003CF438;
        }
    }
    vec_sub_ba(&diff,&state->target,hero_position_us);
    { f32 len=vec_length_us(&diff);
    vec_set_length_us(&diff,&diff,1.0f);
    distance=len/state->distance*blend; }
    { f32 forward_amount=vec3_dot_us(&diff,obj+0xC0)*distance;
    if(forward_amount<0.0f) vec_scale_us(&forward,obj+0xC0,side+forward_amount*ride_camera_behind_shift_scale_us);
    else vec_scale_us(&forward,obj+0xC0,side+forward_amount*ride_camera_ahead_shift_scale_us); }
    { f32 right_amount=vec3_dot_us(&diff,obj+0xD0)*distance;
    if(right_amount>=0.0f) vec_scale_us(&right,obj+0xD0,right_amount*ride_camera_right_shift_scale_us);
    else vec_scale_us(&right,obj+0xD0,right_amount*ride_camera_left_shift_scale_us); }
    vec_scale_us(&up,obj+0xE0,height);
    vec_add_ba(&position,&forward,&right);
    vec_add_ab(&position,&position,&up);
    if(state->blend<1.0f) vec3_lerp_us(&position,&state->offset,&position,state->blend);
    vec_add_ab(&position,&position,hero_position_us);
    qzero(&rotation);
    rotation.y=angle;
    rotation.z=((RideCameraUpdateObj *)obj)->unk_F8;
    if(state->blend<1.0f) {
        projection=angle_sub_us(rotation.x,state->rotation.x);
        rotation.x=angle_add_us(state->rotation.x,projection*state->blend);
        projection=angle_sub_us(rotation.y,state->rotation.y);
        rotation.y=angle_add_us(state->rotation.y,projection*state->blend);
        projection=angle_sub_us(rotation.z,state->rotation.z);
        rotation.z=angle_add_us(state->rotation.z,projection*state->blend);
    }
    camera_scripted_set_position(0,&position);
    camera_scripted_set_angles(0,&rotation);
}
/* localdecomp:end func_L01_003CF438 */
