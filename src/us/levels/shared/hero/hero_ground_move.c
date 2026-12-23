#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004F47F0 (src/levels/shared/L01_004EF3A8.c). */
#include "common.h"
#include "vu0.h"
extern u8 hero_intended_velocity_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef int s128_004ECCD8 __attribute__((mode(TI)));
typedef struct {
    u8 pad[128];
    s128_004ECCD8 out;
    u8 pad2[9972 - 144];
    s32 idx;
    s32 count;
} St_004ECCD8;
extern St_004ECCD8 hero_us;
typedef struct {
    f32 v[4];
} Vec4f;
#include "vu0.h"
extern s32 pad_pressed_within(s32, s32, s32, s32);
#include "vu0.h"
extern St_004ECCD8 hero_us;
#include "vu0.h"
#include "vu0.h"
extern s32 pad_pressed_within(s32,s32,s32,s32);
extern void func_L01_004EAA78_004F09E8(s32,f32);
#include "vu0.h"
extern s32 pad_pressed_within(s32, s32, s32, s32);
#include "vu0.h"
extern St_004ECCD8 hero_us;
#include "vu0.h"
#include "vu0.h"
extern St_004ECCD8 hero_us;
#include "vu0.h"

/* localdecomp:start func_L01_004F09E8 */
#include "vu0.h"
typedef struct {
 u8 pad0[0x88];
 f32 z;
 u8 pad8C[0xC];
 f32 yaw;
 u8 pad9C[0x54];
 vu0_v4 velocity;
 u8 pad100[0x70];
 f32 speed;
 u8 pad174[0x2C];
 f32 heading;
 u8 pad1A4[0xC];
 f32 magnitude;
 u8 pad1B4[0x4];
 s32 ticks;
 u8 pad1BC[0x104];
 vu0_v4 slope;
 u8 pad2D0[0x68];
 f32 floor;
 u8 pad33C[0x4];
 f32 slope_angle;
 f32 last_angle;
 u8 pad348[0x98];
 f32 alignment;
 f32 last_slope;
 u8 pad3E8[0x5F8];
 vu0_v4 push;
 f32 push_time;
 u8 pad9F4[0xA40];
 s16 lock;
 u8 pad1436[0x2];
 f32 lock_heading;
 u8 pad143C[0x274];
 s32 camera;
 u8 pad16B4[0xF10];
 s32 state;
 u8 pad25C8[0x270];
 f32 stick;
} Hero_004F47F0;
typedef struct { u8 pad[0x1d4]; s32 active; } State_004F47F0;
extern State_004F47F0 *hero_pad_us;
extern St_004ECCD8 hero_us;
extern u8 hero_intended_velocity_us[];
extern vu0_v4 hero_achieved_velocity_us;
void hero_ground_move(void) {
 extern void func_L01_004EAA78_004F09E8(s32,f32);
 extern s32 pad_pressed_within(s32,s32,s32,s32);
 extern void hero_strafe_walk(void);
 extern void hero_body_twist_us(void);
 extern void hero_turn_towards(s32,f32,f32,f32);
 extern f32 func_00388960(f32);
 extern f32 func_00388978(f32);
 extern void hero_push_decay(f32,f32);
 extern f32 func_003887A0(void *);
 extern f32 func_00388730(void *,void *);
 extern f32 func_00388770(void *);
 extern void func_00388830(void *,void *,f32);
 extern f32 func_00388A28(f32,f32);
 extern void func_003886E8(Vec4f *,Vec4f *,f32);
 extern void func_L01_004EB5D0_004F09E8(s32);
 vu0_v4 desired,original,push,delta,other;
 f32 heading,amount,step,component,length,rate;
 func_L01_004EAA78_004F09E8(0,1.0f);
 if((*(Hero_004F47F0 *)&hero_us).lock ||
   ((*(Hero_004F47F0 *)&hero_us).camera==1 && pad_pressed_within(40,2,0,0))) {
  hero_strafe_walk();
  hero_body_twist_us();
 } else {
  hero_turn_towards(0,0.0199999996f,0.200000003f,0.061086528f);
 }
 if((*(Hero_004F47F0 *)&hero_us).state==19) {
  if((*(Hero_004F47F0 *)&hero_us).stick<0.2f)
   (*(Hero_004F47F0 *)&hero_us).heading=(*(Hero_004F47F0 *)&hero_us).yaw;
  (*(Hero_004F47F0 *)&hero_us).magnitude=0.4f;
 } else if((*(Hero_004F47F0 *)&hero_us).state==21) {
  (*(Hero_004F47F0 *)&hero_us).magnitude=0;
 }
 heading=(*(Hero_004F47F0 *)&hero_us).heading;
 if((*(Hero_004F47F0 *)&hero_us).lock ||
   ((*(Hero_004F47F0 *)&hero_us).camera==1 && pad_pressed_within(40,2,0,0))) {
  heading=(*(Hero_004F47F0 *)&hero_us).lock_heading;
 }
 desired.x=func_00388960(heading)*((*(Hero_004F47F0 *)&hero_us).magnitude*0.0983333364f);
 desired.y=func_00388978(heading)*((*(Hero_004F47F0 *)&hero_us).magnitude*0.0983333364f);
 desired.z=0;
 original=desired;
 if((*(Hero_004F47F0 *)&hero_us).push_time>0) {
  hero_push_decay(0.7f,0.0f);
  push=(*(Hero_004F47F0 *)&hero_us).push;
  vec_add_ba(&desired,&desired,&(*(Hero_004F47F0 *)&hero_us).push);
  qzero(&(*(Hero_004F47F0 *)&hero_us).push);
 }
 amount=-((*(Hero_004F47F0 *)&hero_us).velocity.x*desired.x+
          (*(Hero_004F47F0 *)&hero_us).velocity.y*desired.y);
 if(amount>0) {
  amount/=func_003887A0(&desired);
  amount/=func_003887A0(&(*(Hero_004F47F0 *)&hero_us).velocity);
 }
 if(amount>1) amount=1;
 if(amount<0) amount=0;
 step=(*(Hero_004F47F0 *)&hero_us).magnitude*0.000680555589f;
 step+=amount*0.000555555569f;
 if(hero_pad_us->active) step=0.000305555557f;
 if((*(Hero_004F47F0 *)&hero_us).state==19 &&
    (*(Hero_004F47F0 *)&hero_us).ticks<15 &&
    (*(Hero_004F47F0 *)&hero_us).speed<0.0500000045f) step=0.00305555575f;
 if((*(Hero_004F47F0 *)&hero_us).speed>0.0983333364f) step=0.00361111108f;
 if((*(Hero_004F47F0 *)&hero_us).push_time>0) {
  component=-func_00388730(&original,&push);
  length=func_00388770(&original);
  if(length>0) component/=length;
  length=func_003887A0(&push);
  rate=(length-component)/length*0.000833333354f;
  if((*(Hero_004F47F0 *)&hero_us).stick<0.3f && rate<0.000833333354f) rate=0.000833333354f;
  if(rate>step) step=rate;
 }
 vec_sub_ab(&delta,&desired,((u8 *)&hero_us+0x140));
 delta.z=0;
 if(func_00388770(&delta)>step) func_00388830(&delta,&delta,step);
 vec_add_ab(((u8 *)&hero_us+0xf0),((u8 *)&hero_us+0x140),&delta);
 if((*(Hero_004F47F0 *)&hero_us).slope_angle>0.0872664600610733f) {
  f32 slope_heading,slope_rate,slope_amount;
  slope_heading=func_00388A28((*(Hero_004F47F0 *)&hero_us).slope.x,(*(Hero_004F47F0 *)&hero_us).slope.y);
  slope_amount=(*(Hero_004F47F0 *)&hero_us).slope_angle*0.13333334f/0.7853981852531433f;
  slope_rate=(*(Hero_004F47F0 *)&hero_us).slope_angle*0.00236111111f/0.7853981852531433f;
  delta.x=func_00388960(slope_heading)*slope_amount;
  delta.y=func_00388978(slope_heading)*slope_amount;
  delta.z=0;
  vec_sub_ba(&other,&delta,((u8 *)&hero_us+0xf0));
  other.z=0;
  if(func_00388770(&other)>slope_rate) func_00388830(&other,&other,slope_rate);
  vec_add_ab(((u8 *)&hero_us+0xf0),((u8 *)&hero_us+0xf0),&other);
 }
 delta=*(vu0_v4 *)((u8 *)&hero_us+0xf0);
 delta.z=0;
 (*(Hero_004F47F0 *)&hero_us).alignment=func_00388730(&delta,&desired);
 { f32 length=func_00388770(&desired);
 if(length>0) (*(Hero_004F47F0 *)&hero_us).alignment/=length*0.0983333364f; }
 func_L01_004EB5D0_004F09E8(0);
 if((*(Hero_004F47F0 *)&hero_us).last_slope<0.01745329238474369f &&
    (*(Hero_004F47F0 *)&hero_us).last_angle>0.0872664600610733f) {
  func_003886E8((Vec4f *)((u8 *)&hero_us+0xf0),(Vec4f *)((u8 *)&hero_us+0xf0),
                func_00388960((*(Hero_004F47F0 *)&hero_us).last_angle));
 }
 (*(Hero_004F47F0 *)&hero_us).last_slope=(*(Hero_004F47F0 *)&hero_us).last_angle;
 if(fabs_asm((*(Hero_004F47F0 *)&hero_us).z-(*(Hero_004F47F0 *)&hero_us).floor)<0.15f)
  (*(Hero_004F47F0 *)&hero_us).z=(*(Hero_004F47F0 *)&hero_us).floor;
}
/* localdecomp:end func_L01_004F09E8 */
