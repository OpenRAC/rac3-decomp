#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
extern s32 pad_pressed_within(s32, s32, s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 pad_pressed_within(s32,s32,s32,s32);
extern void func_L01_004EAA78_004F09E8(s32,f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/hero.h"
#include "structs/pad.h"

/* localdecomp:start func_L01_004F09E8 */
#include "vu0.h"
extern struct Pad *hero_pad_us;
/* One frame of stick-driven movement on the ground: turns the hero, moves his intended velocity
   toward the stick direction at walking speed (with any push), adds a drift down slopes, slides
   along walls and snaps his height to the ground when close. */
void hero_ground_move_us(void) {
 extern void func_L01_004EAA78_004F09E8(s32,f32);
 extern s32 pad_pressed_within(s32,s32,s32,s32);
 extern void hero_strafe_walk(void);
 extern void hero_body_twist_us(void);
 extern void hero_turn_towards(s32,f32,f32,f32);
 extern f32 fast_cos_us(f32);
 extern f32 fast_sin_us(f32);
 extern void hero_push_decay(f32,f32);
 extern f32 vec_length_xy_us(void *);
 extern f32 vec3_dot_us(void *,void *);
 extern f32 vec_length_us(void *);
 extern void vec_set_length_us(void *,void *,f32);
 extern f32 fast_atan2_us(f32,f32);
 extern void vec_scale_us(HeroGroundMoveVec4f *,HeroGroundMoveVec4f *,f32);
 extern void func_L01_004EB5D0_004F09E8(s32);
 vu0_v4 desired,original,push,delta,other;
 f32 heading,amount,step,component,length,rate;
 func_L01_004EAA78_004F09E8(0,1.0f);
 if(((struct Hero *)&hero_us)->lockon_strafing ||
   (((struct Hero *)&hero_us)->look_cam_mode==1 && pad_pressed_within(40,2,0,0))) {
  hero_strafe_walk();
  hero_body_twist_us();
 } else {
  hero_turn_towards(0,0.0199999996f,0.200000003f,DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
 }
 if(((struct Hero *)&hero_us)->state==19) {
  if(((struct Hero *)&hero_us)->stick_mag<0.2f)
   ((struct Hero *)&hero_us)->move_angle=((struct Hero *)&hero_us)->rot.z;
  ((struct Hero *)&hero_us)->speed_target=0.4f;
 } else if(((struct Hero *)&hero_us)->state==21) {
  ((struct Hero *)&hero_us)->speed_target=0;
 }
 heading=((struct Hero *)&hero_us)->move_angle;
 if(((struct Hero *)&hero_us)->lockon_strafing ||
   (((struct Hero *)&hero_us)->look_cam_mode==1 && pad_pressed_within(40,2,0,0))) {
  heading=((struct Hero *)&hero_us)->lockon_strafe_heading;
 }
 desired.x=fast_cos_us(heading)*(((struct Hero *)&hero_us)->speed_target*0.0983333364f);
 desired.y=fast_sin_us(heading)*(((struct Hero *)&hero_us)->speed_target*0.0983333364f);
 desired.z=0;
 original=desired;
 if(((struct Hero *)&hero_us)->impulse_speed>0) {
  hero_push_decay(0.7f,0.0f);
  push=((struct Hero *)&hero_us)->move_impulse;
  vec_add_ba(&desired,&desired,&((struct Hero *)&hero_us)->move_impulse);
  qzero(&((struct Hero *)&hero_us)->move_impulse);
 }
 amount=-(((struct Hero *)&hero_us)->intended_vel.x*desired.x+
          ((struct Hero *)&hero_us)->intended_vel.y*desired.y);
 if(amount>0) {
  amount/=vec_length_xy_us(&desired);
  amount/=vec_length_xy_us(&((struct Hero *)&hero_us)->intended_vel);
 }
 if(amount>1) amount=1;
 if(amount<0) amount=0;
 step=((struct Hero *)&hero_us)->speed_target*0.000680555589f;
 step+=amount*0.000555555569f;
 if(hero_pad_us->hands_off_stick) step=0.000305555557f;
 if(((struct Hero *)&hero_us)->state==19 &&
    ((struct Hero *)&hero_us)->state_timer<15 &&
    ((struct Hero *)&hero_us)->speed_own_a<0.0500000045f) step=0.00305555575f;
 if(((struct Hero *)&hero_us)->speed_own_a>0.0983333364f) step=0.00361111108f;
 if(((struct Hero *)&hero_us)->impulse_speed>0) {
  component=-vec3_dot_us(&original,&push);
  length=vec_length_us(&original);
  if(length>0) component/=length;
  length=vec_length_xy_us(&push);
  rate=(length-component)/length*0.000833333354f;
  if(((struct Hero *)&hero_us)->stick_mag<0.3f && rate<0.000833333354f) rate=0.000833333354f;
  if(rate>step) step=rate;
 }
 vec_sub_ab(&delta,&desired,((u8 *)&hero_us+0x140));
 delta.z=0;
 if(vec_length_us(&delta)>step) vec_set_length_us(&delta,&delta,step);
 vec_add_ab(((u8 *)&hero_us+0xf0),((u8 *)&hero_us+0x140),&delta);
 if(((struct Hero *)&hero_us)->ground_slope>DEG_TO_RAD(5.0f)) {
  f32 slope_heading,slope_rate,slope_amount;
  slope_heading=fast_atan2_us(((struct Hero *)&hero_us)->ground_normal.x,((struct Hero *)&hero_us)->ground_normal.y);
#ifdef VERSION_KR
  slope_amount=((struct Hero *)&hero_us)->ground_slope*0.16976526f;
  slope_rate=((struct Hero *)&hero_us)->ground_slope*0.0030062597f;
#else
  slope_amount=((struct Hero *)&hero_us)->ground_slope*0.13333334f/0.7853981852531433f;
  slope_rate=((struct Hero *)&hero_us)->ground_slope*0.00236111111f/0.7853981852531433f;
#endif
  delta.x=fast_cos_us(slope_heading)*slope_amount;
  delta.y=fast_sin_us(slope_heading)*slope_amount;
  delta.z=0;
  vec_sub_ba(&other,&delta,((u8 *)&hero_us+0xf0));
  other.z=0;
  if(vec_length_us(&other)>slope_rate) vec_set_length_us(&other,&other,slope_rate);
  vec_add_ab(((u8 *)&hero_us+0xf0),((u8 *)&hero_us+0xf0),&other);
 }
 delta=*(vu0_v4 *)&hero_us.intended_vel;
 delta.z=0;
 ((struct Hero *)&hero_us)->unk_3E0=vec3_dot_us(&delta,&desired);
 { f32 length=vec_length_us(&desired);
 if(length>0) ((struct Hero *)&hero_us)->unk_3E0/=length*0.0983333364f; }
 func_L01_004EB5D0_004F09E8(0);
 if(((struct Hero *)&hero_us)->last_slope<DEG_TO_RAD(1.0f) &&
    ((struct Hero *)&hero_us)->ground_pitch>DEG_TO_RAD(5.0f)) {
  vec_scale_us((HeroGroundMoveVec4f *)((u8 *)&hero_us+0xf0),(HeroGroundMoveVec4f *)((u8 *)&hero_us+0xf0),
                fast_cos_us(((struct Hero *)&hero_us)->ground_pitch));
 }
 ((struct Hero *)&hero_us)->last_slope=((struct Hero *)&hero_us)->ground_pitch;
 if(fabs_asm(((struct Hero *)&hero_us)->pos.z-((struct Hero *)&hero_us)->ground_z)<0.15f)
  ((struct Hero *)&hero_us)->pos.z=((struct Hero *)&hero_us)->ground_z;
}
/* localdecomp:end func_L01_004F09E8 */
