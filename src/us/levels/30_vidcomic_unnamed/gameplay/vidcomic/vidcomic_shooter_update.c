#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"
#include "vu0.h"
__asm__(".extern D_L30_001DD44C, 4");
__asm__(".extern D_L30_001DD450, 4");
__asm__(".extern D_L30_001DD454, 4");
__asm__(".extern D_L30_001DD45C_00349F90, 4");
__asm__(".extern D_L30_001DD460_00349F90, 4");
__asm__(".extern D_L30_001DD468, 4");
__asm__(".extern D_L30_001DD46C, 4");
__asm__(".extern D_L30_001DD470, 4");
__asm__(".extern D_L30_001DD474, 4");
__asm__(".extern D_L30_001DD478_00349F90, 4");
__asm__(".extern D_L30_001DD47C_00349F90, 4");
/* localdecomp:start func_L30_00349F90 */
extern float D_L30_001DD45C_00349F90,D_L30_001DD460_00349F90,D_L30_001DD44C,D_L30_001DD474,D_L30_001DD454,D_L30_001DD46C,D_L30_001DD47C_00349F90;
extern int D_L30_001DD470,vidcomic_turret_recover_delay,D_L30_001DD468,D_L30_001DD478_00349F90;
extern void enemy_select_aim_target(void *,int,int,int,float,float);
extern int vidcomic_shooter_take_hits(void *),moby_state_entered(void *),timer_tick_us(void *);
extern void moby_set_state(void *,int,int),mat3_from_euler_vu0_us(void *,void *),vec_set_length_us(void *,void *,float),vidcomic_shooter_init_us(void *),moby_anim_blend_us(void *,int,int,int),vidcomic_shooter_face_side(void *),vidcomic_shooter_fire(void *),moby_sounds_stop(void *,int);
extern float rand_range_us(float,float);
extern int anim_frame_reached_us(void *,float);

/* Per-frame update of a walking creature moby with states 0 to 6 and 66: it picks and blends
 * animations by state with moby_anim_blend, uses timer_tick timers, turns toward a side, calls
 * moby_set_state to advance, and stops its sounds at state 66. */
void vidcomic_shooter_update_us(struct Moby *m) {
 struct VidcomicShooterVars *v=m->pvar;
 enemy_select_aim_target(m,-1,0,0,D_L30_001DD45C_00349F90,D_L30_001DD460_00349F90);
 if(vidcomic_shooter_take_hits(m)) moby_set_state(m,66,-1);
 m->anim_speed=D_L30_001DD44C;
 mat3_from_euler_vu0_us(m->matrix,&m->rotation);
 vec_set_length_us(&m->matrix[1],&m->matrix[1],D_L30_001DD474);
 switch(m->state) {
 case 0: vidcomic_shooter_init_us(m); break;
 case 1: {
  int a,b,c;
  if(moby_state_entered(m)) {
   v->timer=D_L30_001DD470;
   if(v->stance) {if(m->cur_seq!=2) moby_anim_blend_us(m,2,0,vidcomic_turret_recover_delay);}
   else if(m->cur_seq!=0) moby_anim_blend_us(m,0,0,vidcomic_turret_recover_delay);
  }
  vidcomic_shooter_face_side(m);
  a=timer_tick_us(&v->timer)!=0; b=v->target_info.valid==1;
  if(m->position.x<v->target_info.position.x) c=fabs_asm(m->rotation.z)<D_L30_001DD454;
  else c=fabs_asm(3.141592741f-m->rotation.z)<D_L30_001DD454;
  if(a && b && c) moby_set_state(m,2,-1);
  break;
 }
 case 2:
  if(moby_state_entered(m)) {
   int old=v->stance, b=v->stance_chance<rand_range_us(0.0f,1.0f);
   v->stance=b;
   if(b!=old) {
    if(b) {if(m->cur_seq!=1) moby_anim_blend_us(m,1,0,vidcomic_turret_recover_delay);}
    else if(m->cur_seq!=3) moby_anim_blend_us(m,3,0,vidcomic_turret_recover_delay);
   } else moby_set_state(m,3,-1);
  }
  if(m->anim_flags&2) moby_set_state(m,3,-1);
  break;
 case 3:
  if(moby_state_entered(m)) {
   if(v->stance) {if(m->cur_seq!=8) moby_anim_blend_us(m,8,0,vidcomic_turret_recover_delay);}
   else if(m->cur_seq!=4) moby_anim_blend_us(m,4,0,vidcomic_turret_recover_delay);
  }
  if(m->anim_flags&2) moby_set_state(m,4,-1);
  break;
 case 4:
  if(moby_state_entered(m)) {
   if(v->stance) {if(m->cur_seq!=9) moby_anim_blend_us(m,9,0,vidcomic_turret_recover_delay); v->timer=D_L30_001DD468;}
   else {if(m->cur_seq!=5) moby_anim_blend_us(m,5,0,vidcomic_turret_recover_delay); v->timer=D_L30_001DD478_00349F90;}
  }
  if(timer_tick_us(&v->timer)) moby_set_state(m,5,-1);
  break;
 case 5:
  if(moby_state_entered(m)) {
   if(v->stance) {if(m->cur_seq!=10) moby_anim_blend_us(m,10,0,vidcomic_turret_recover_delay);}
   else if(m->cur_seq!=6) moby_anim_blend_us(m,6,0,vidcomic_turret_recover_delay);
  }
  if(anim_frame_reached_us(m,v->stance?D_L30_001DD46C:D_L30_001DD47C_00349F90)) vidcomic_shooter_fire(m);
  if(m->anim_flags&2) moby_set_state(m,6,-1);
  break;
 case 6:
  if(moby_state_entered(m)) {
   if(v->stance) {if(m->cur_seq!=11) moby_anim_blend_us(m,11,0,vidcomic_turret_recover_delay);}
   else if(m->cur_seq!=7) moby_anim_blend_us(m,7,0,vidcomic_turret_recover_delay);
  }
  if(m->anim_flags&2) moby_set_state(m,1,-1);
  break;
 case 66:
  if(moby_state_entered(m)) {m->collision=0; m->mode_flags=(m->mode_flags|0x41)&0xefff; moby_sounds_stop(m,1);}
  break;
 }
}
/* localdecomp:end func_L30_00349F90 */
