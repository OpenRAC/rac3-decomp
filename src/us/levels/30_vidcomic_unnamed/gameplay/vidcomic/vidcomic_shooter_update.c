#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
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
extern int vidcomic_shooter_take_hits(void *),moby_state_entered(void *),func_00388398(void *);
extern void moby_set_state(void *,int,int),func_00388BD0(void *,void *),func_00388830(void *,void *,float),vidcomic_shooter_init(void *),func_003BE4F0(void *,int,int,int),vidcomic_shooter_face_side(void *),vidcomic_shooter_fire(void *),moby_sounds_stop(void *,int);
extern float func_0037E250(float,float);
extern int anim_frame_reached_us(void *,float);

/* Per-frame update of a walking creature moby with states 0 to 6 and 66: it picks and blends
 * animations by state with moby_anim_blend, uses timer_tick timers, turns toward a side, calls
 * moby_set_state to advance, and stops its sounds at state 66. */
void vidcomic_shooter_update(u8 *m) {
 u8 *v=*(u8 **)(m+0x68);
 enemy_select_aim_target(m,-1,0,0,D_L30_001DD45C_00349F90,D_L30_001DD460_00349F90);
 if(vidcomic_shooter_take_hits(m)) moby_set_state(m,66,-1);
 *(float *)(m+0x48)=D_L30_001DD44C;
 func_00388BD0(m+0xc0,m+0xf0);
 func_00388830(m+0xd0,m+0xd0,D_L30_001DD474);
 switch(m[0x20]) {
 case 0: vidcomic_shooter_init(m); break;
 case 1: {
  int a,b,c;
  if(moby_state_entered(m)) {
   *(int *)(v+0x190)=D_L30_001DD470;
   if(*(int *)(v+0x194)) {if(m[0x43]!=2) func_003BE4F0(m,2,0,vidcomic_turret_recover_delay);}
   else if(m[0x43]!=0) func_003BE4F0(m,0,0,vidcomic_turret_recover_delay);
  }
  vidcomic_shooter_face_side(m);
  a=func_00388398(v+0x190)!=0; b=*(short *)(v+0x44)==1;
  if(*(float *)(m+0x10)<*(float *)(v+0x30)) c=fabs_asm(*(float *)(m+0xf8))<D_L30_001DD454;
  else c=fabs_asm(3.141592741f-*(float *)(m+0xf8))<D_L30_001DD454;
  if(a && b && c) moby_set_state(m,2,-1);
  break;
 }
 case 2:
  if(moby_state_entered(m)) {
   int old=*(int *)(v+0x194), b=*(float *)(v+0x198)<func_0037E250(0.0f,1.0f);
   *(int *)(v+0x194)=b;
   if(b!=old) {
    if(b) {if(m[0x43]!=1) func_003BE4F0(m,1,0,vidcomic_turret_recover_delay);}
    else if(m[0x43]!=3) func_003BE4F0(m,3,0,vidcomic_turret_recover_delay);
   } else moby_set_state(m,3,-1);
  }
  if(m[0x60]&2) moby_set_state(m,3,-1);
  break;
 case 3:
  if(moby_state_entered(m)) {
   if(*(int *)(v+0x194)) {if(m[0x43]!=8) func_003BE4F0(m,8,0,vidcomic_turret_recover_delay);}
   else if(m[0x43]!=4) func_003BE4F0(m,4,0,vidcomic_turret_recover_delay);
  }
  if(m[0x60]&2) moby_set_state(m,4,-1);
  break;
 case 4:
  if(moby_state_entered(m)) {
   if(*(int *)(v+0x194)) {if(m[0x43]!=9) func_003BE4F0(m,9,0,vidcomic_turret_recover_delay); *(int *)(v+0x190)=D_L30_001DD468;}
   else {if(m[0x43]!=5) func_003BE4F0(m,5,0,vidcomic_turret_recover_delay); *(int *)(v+0x190)=D_L30_001DD478_00349F90;}
  }
  if(func_00388398(v+0x190)) moby_set_state(m,5,-1);
  break;
 case 5:
  if(moby_state_entered(m)) {
   if(*(int *)(v+0x194)) {if(m[0x43]!=10) func_003BE4F0(m,10,0,vidcomic_turret_recover_delay);}
   else if(m[0x43]!=6) func_003BE4F0(m,6,0,vidcomic_turret_recover_delay);
  }
  if(anim_frame_reached_us(m,*(int *)(v+0x194)?D_L30_001DD46C:D_L30_001DD47C_00349F90)) vidcomic_shooter_fire(m);
  if(m[0x60]&2) moby_set_state(m,6,-1);
  break;
 case 6:
  if(moby_state_entered(m)) {
   if(*(int *)(v+0x194)) {if(m[0x43]!=11) func_003BE4F0(m,11,0,vidcomic_turret_recover_delay);}
   else if(m[0x43]!=7) func_003BE4F0(m,7,0,vidcomic_turret_recover_delay);
  }
  if(m[0x60]&2) moby_set_state(m,1,-1);
  break;
 case 66:
  if(moby_state_entered(m)) {*(int *)(m+0x98)=0; *(unsigned short *)(m+0x34)=(*(unsigned short *)(m+0x34)|0x41)&0xefff; moby_sounds_stop(m,1);}
  break;
 }
}
/* localdecomp:end func_L30_00349F90 */
