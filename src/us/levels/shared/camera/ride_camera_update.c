#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D0D48 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"

/* localdecomp:start func_L01_003CF438 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct {u8 pad0[0x86]; s16 mode;} Camera_003D0D48;
typedef struct {u8 pad0[0x33C]; f32 speed; u8 pad340[0x35C-0x340]; s32 locked;} Hero_003D0D48;
typedef struct {u8 pad0[0x50]; s32 active; f32 distance,blend; u8 pad5C[0x140-0x5C]; vu0_v4 target,pad150,offset,rotation;} RideCameraVars;
extern Camera_003D0D48 *D_L01_001E2B10[];
extern vu0_v4 D_L01_001E2AC0_003CF438[2];
extern struct Hero hero_us;
extern u8 hero_position_us[];
extern f32 D_L01_001DF2C8_003CF438,ride_camera_fast_distance_us,ride_camera_fast_pitch_us,ride_camera_behind_shift_scale_us,ride_camera_ahead_shift_scale_us,ride_camera_right_shift_scale_us,ride_camera_left_shift_scale_us,ride_camera_fast_speed_us,ride_camera_slow_speed_us,ride_camera_slow_height_us,ride_camera_slow_distance_us,ride_camera_slow_pitch_us,ride_camera_blend_rate_us;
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
void ride_camera_update(u8 *obj,RideCameraVars *state,s32 enabled) {
    extern void camera_scripted_set(s32,void *,void *,s32,s32,s32);
    extern void camera_end_current(s32,s32);
    extern void ride_block_look(void *);
    extern f32 func_00388770(void *);
    extern void func_00388830(void *,void *,f32);
    extern f32 func_00388730(void *,void *);
    extern void func_003886E8(void *,void *,f32);
    extern void func_003886C0(void *,void *,void *,f32);
    extern f32 func_003893C8(f32,f32);
    extern f32 func_00389380(f32,f32);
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
            ride_block_look(obj);
        } else camera_end_current(0,1);
        state->active=enabled;
        return;
    }
    if((*(Hero_003D0D48 *)&hero_us).speed<ride_camera_slow_speed_us && !(*(Hero_003D0D48 *)&hero_us).locked) {
        blend=0;
        angle=ride_camera_slow_pitch_us*0.01745329238474369f;
        side=ride_camera_slow_distance_us;
        height=ride_camera_slow_height_us;
    } else if((*(Hero_003D0D48 *)&hero_us).speed<ride_camera_fast_speed_us && !(*(Hero_003D0D48 *)&hero_us).locked) {
        blend=((*(Hero_003D0D48 *)&hero_us).speed-ride_camera_slow_speed_us)/(ride_camera_fast_speed_us-ride_camera_slow_speed_us);
        angle=(ride_camera_slow_pitch_us+(ride_camera_fast_pitch_us-ride_camera_slow_pitch_us)*blend)*0.01745329238474369f;
        side=ride_camera_slow_distance_us+(ride_camera_fast_distance_us-ride_camera_slow_distance_us)*blend;
        height=ride_camera_slow_height_us+(D_L01_001DF2C8_003CF438-ride_camera_slow_height_us)*blend;
    } else {
        if(state->blend<1.0f) {
            f32 x,step;
            ride_block_look(obj);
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
            ride_block_look(obj);
            blend=1.0f;
            angle=ride_camera_fast_pitch_us*0.01745329238474369f;
            side=ride_camera_fast_distance_us;
            height=D_L01_001DF2C8_003CF438;
        }
    }
    vec_sub_ba(&diff,&state->target,hero_position_us);
    { f32 len=func_00388770(&diff);
    func_00388830(&diff,&diff,1.0f);
    distance=len/state->distance*blend; }
    { f32 forward_amount=func_00388730(&diff,obj+0xC0)*distance;
    if(forward_amount<0.0f) func_003886E8(&forward,obj+0xC0,side+forward_amount*ride_camera_behind_shift_scale_us);
    else func_003886E8(&forward,obj+0xC0,side+forward_amount*ride_camera_ahead_shift_scale_us); }
    { f32 right_amount=func_00388730(&diff,obj+0xD0)*distance;
    if(right_amount>=0.0f) func_003886E8(&right,obj+0xD0,right_amount*ride_camera_right_shift_scale_us);
    else func_003886E8(&right,obj+0xD0,right_amount*ride_camera_left_shift_scale_us); }
    func_003886E8(&up,obj+0xE0,height);
    vec_add_ba(&position,&forward,&right);
    vec_add_ab(&position,&position,&up);
    if(state->blend<1.0f) func_003886C0(&position,&state->offset,&position,state->blend);
    vec_add_ab(&position,&position,hero_position_us);
    qzero(&rotation);
    rotation.y=angle;
    rotation.z=*(f32 *)(obj+0xF8);
    if(state->blend<1.0f) {
        projection=func_003893C8(rotation.x,state->rotation.x);
        rotation.x=func_00389380(state->rotation.x,projection*state->blend);
        projection=func_003893C8(rotation.y,state->rotation.y);
        rotation.y=func_00389380(state->rotation.y,projection*state->blend);
        projection=func_003893C8(rotation.z,state->rotation.z);
        rotation.z=func_00389380(state->rotation.z,projection*state->blend);
    }
    camera_scripted_set_position(0,&position);
    camera_scripted_set_angles(0,&rotation);
}
/* localdecomp:end func_L01_003CF438 */
