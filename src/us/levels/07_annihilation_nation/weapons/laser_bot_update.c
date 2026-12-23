#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L07_003C5AD8 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_3C5AD8;
typedef union {u8 b[0x500];s16 h[0x280];u16 uh[0x280];s32 i[0x140];u32 u[0x140];f32 f[0x140];void *p[0x140];V_3C5AD8 v[0x50];} LaserBotOverlay;
extern u8 *D_L07_001DF41C_003C5AD8, *cuboids_annihilation_us;
extern s32 *map_path_table_annihilation_us[];
extern u8 laser_bot_beam_draw_entry_us[],laser_bot_both_beams_draw_entry_us[];
extern void laser_bot_init(void *),laser_bot_common_update(void *);
extern s32 moby_state_entered(void *),laser_bot_can_engage(void *),func_003883C8(void *);
extern void laser_bot_set_state(void *,s32);
extern void teleport_fade_start(void *,void *,void *,s32,s32,s32,s32,s32,u32,u32);
extern void laser_bot_choose_start(void *),laser_bot_go_idle(void *),laser_bot_engage(void *),laser_bot_start_patrol(void *),laser_bot_go_return(void *),laser_bot_approach(void *),laser_bot_start_shot(void *),laser_bot_end_shot(void *);
extern void walker_l07_set_path(void *,s32,s32);
extern s32 walker_follow_path_by_index(void *,s32);
extern s32 walker_step_in_place(void *);
extern s32 enemy_knockback_update(void *,void *);
extern void walker_keep_distance(void *,f32),walker_face_movement(void *,void *,f32);
extern f32 func_00388A28(f32,f32),dist2_xy(void *,void *),func_00388800(void *,void *),func_00389468(f32,f32);
extern void laser_bot_look_at(void *,void *),walker_step_in_place_yaw(void *,f32);
extern s32 walker_step_facing_point(void *,void *),arena_enemy_queue_slot(void *);
extern s32 func_0039FE80(s32,s32,void *);
extern void laser_bot_aim_beam(void *),laser_bot_aim_joint(void *,void *),laser_bot_charge_effect(void *),laser_beam_advance(void *,void *,f32,f32),laser_bot_beam_trace(void *),laser_bot_beam_sparks(void *);
extern void draw_callback2_add(void *,void *),laser_bot_spin(void *);
extern f32 walker_path_fraction(void *);
extern void path_point_at(void *,void *,f32),func_003886C0(void *,void *,void *,f32),laser_bot_animate_motion(void *,void *);

/* Per-step state machine of a walker-style moby: sets up on state 0, then by its state at 0x20
 * checks timers, animation ends and targets, switching to the next state through `laser_bot_set_state`
 * and related helpers. */
void laser_bot_update(LaserBotOverlay *m) {
 LaserBotOverlay *p;V_3C5AD8 old,tmp;f32 radius,angle,dist,t;
 if(m->b[0x20]==1)return;
 if(!m->b[0x20])laser_bot_init(m);
 laser_bot_common_update(m);p=m->p[0x68/4];old=m->v[0x10/16];
 switch(m->b[0x20]) {
 case 2:
  if(moby_state_entered(m))p->uh[0x4C6/2]=p->uh[0x4C4/2];
  if(laser_bot_can_engage(m)&&func_003883C8(p->b+0x4C6))laser_bot_set_state(m,3);break;
 case 3:
  {u8 *r=D_L07_001DF41C_003C5AD8+(p->i[0x4C0/4]<<8);
  teleport_fade_start(m,r+0x10,r+0xF0,0,2,3,45,45,0x00FF8040,0x008F1010);}
  p->v[0x440/16]=m->v[0x10/16];laser_bot_choose_start(m);break;
 case 4:
  if(moby_state_entered(m))walker_l07_set_path(m,p->i[0x4A8/4],2);
  if(laser_bot_can_engage(m))laser_bot_engage(m);
  else if(walker_follow_path_by_index(m,p->i[0x4A8/4]))laser_bot_set_state(m,4);break;
 case 5:
  walker_step_in_place(m);if(laser_bot_can_engage(m))laser_bot_engage(m);break;
 case 6:
  if(moby_state_entered(m))walker_l07_set_path(m,p->i[0x4AC/4],1);
  if(laser_bot_can_engage(m))laser_bot_set_state(m,10);
  else if(walker_follow_path_by_index(m,p->i[0x4AC/4]))laser_bot_go_idle(m);break;
 case 7:
  if(laser_bot_can_engage(m))laser_bot_start_patrol(m);break;
 case 8:
  walker_step_in_place(m);
  if(enemy_knockback_update(m,p->b+0x70)&2) {
   if(p->i[0x4B8/4]==-1&&p->i[0x4B0/4]==-1)laser_bot_set_state(m,9);else laser_bot_start_patrol(m);
  }break;
 case 9:
  if(moby_state_entered(m))p->h[0x4C6/2]=300;
  if(laser_bot_can_engage(m))laser_bot_engage(m);
  else if(func_003883C8(p->b+0x4C6))laser_bot_go_return(m);break;
 case 10:
  if(moby_state_entered(m))walker_l07_set_path(m,p->i[0x4AC/4],0);
  if(!laser_bot_can_engage(m))laser_bot_set_state(m,9);
  else if(walker_follow_path_by_index(m,p->i[0x4AC/4]))laser_bot_approach(m);break;
 case 11:
  if(moby_state_entered(m)){LaserBotOverlay *sub=(LaserBotOverlay *)(p->b+0x150);sub->u[0x38/4]|=0x10;}
  radius=p->f[0x4CC/4]+(p->f[0x4D0/4]-p->f[0x4CC/4])*0.6000000238418579f;
  walker_keep_distance(m,p->f[0x4CC/4]+(p->f[0x4D0/4]-p->f[0x4CC/4])*0.5f);
  angle=func_00388A28(p->f[0x130/4]-m->f[0x10/4],p->f[0x134/4]-m->f[0x14/4]);
  walker_face_movement(m,&old,angle);laser_bot_look_at(m,p->b+0x130);
  if(!laser_bot_can_engage(m))laser_bot_set_state(m,9);
  else if(func_003883C8(p->b+0x4D4)) {
   if (!(dist2_xy(m->b+0x10,p->b+0x130)<radius*radius)) break;goto select;
  }break;
 case 12:
  if(!laser_bot_can_engage(m))laser_bot_set_state(m,9);
  else {
   if(p->i[0x1D0/4]>=11)p->b[0x4DD]=1;
   if(p->b[0x4DD]||(walker_step_facing_point(m,p->b+0x440)&0x80))laser_bot_set_state(m,13);
  }break;
 case 13:
  if(!laser_bot_can_engage(m)) {laser_bot_set_state(m,9);break;}
  angle=func_00388A28(p->f[0x130/4]-m->f[0x10/4],p->f[0x134/4]-m->f[0x14/4]);
  walker_step_in_place_yaw(m,angle);dist=func_00388800(m->b+0x10,p->b+0x130);
  if(func_003883C8(p->b+0x4D4)&&p->f[0x4CC/4]<dist&&dist<p->f[0x4D0/4]) {
   if(func_00389468(angle,m->f[0xF8/4])<0.4363323152065277f) {
select:
   p->h[0x460/2]=arena_enemy_queue_slot(m);if(p->h[0x460/2]<=0)laser_bot_start_shot(m);
   }
  }break;
 case 14:case 18:
  walker_step_in_place(m);if(m->b[0x60]&2)laser_bot_set_state(m,m->b[0x20]+1);break;
 case 15:case 19:
  if(moby_state_entered(m)){func_0039FE80(2,0,m);p->h[0x4C6/2]=30;}
  walker_step_in_place(m);laser_bot_aim_beam(m);laser_bot_aim_joint(m,p->b+0x470);laser_bot_charge_effect(m);
  if(func_003883C8(p->b+0x4C6))laser_bot_set_state(m,m->b[0x20]+1);break;
 case 16:case 20:
  if(moby_state_entered(m)){p->i[0x488/4]=0;p->h[0x4C6/2]=30;func_0039FE80(1,0,m);}
  walker_step_in_place(m);laser_bot_aim_joint(m,p->b+0x470);
  laser_beam_advance(p->b+0x488,p->b+0x48C,0.10000000149011612f,0.1599999964237213f);
  laser_bot_beam_trace(m);laser_bot_beam_sparks(m);draw_callback2_add(laser_bot_beam_draw_entry_us,m);
  if(func_003883C8(p->b+0x4C6))laser_bot_set_state(m,m->b[0x20]+1);break;
 case 17:case 21:
  walker_step_in_place(m);if(m->b[0x60]&2)laser_bot_end_shot(m);break;
 case 22:
  walker_step_in_place(m);if(m->b[0x60]&2)laser_bot_approach(m);break;
 case 23:
  if(!laser_bot_can_engage(m))goto fail7;
  else if(walker_step_facing_point(m,cuboids_annihilation_us+(p->i[0x4B8/4]<<7)+0x30)&0x80)laser_bot_set_state(m,24);break;
 case 24:
  if(moby_state_entered(m)){p->i[0x488/4]=0;p->f[0x4C8/4]=m->f[0xF8/4];}
  if(!laser_bot_can_engage(m))goto fail7;
  laser_beam_advance(p->b+0x488,p->b+0x48C,0.009999999776482582f,0.1599999964237213f);draw_callback2_add(laser_bot_both_beams_draw_entry_us,m);walker_step_in_place(m);
  goto velocity;
 case 25:
  if(moby_state_entered(m)) {
   {LaserBotOverlay *sub=(LaserBotOverlay *)(p->b+0x150);sub->u[0x38/4]|=0x10;}walker_l07_set_path(m,p->i[0x4B0/4],2);
   if(m->b[0x94]!=m->b[0x20]) {
    p->i[0x488/4]=0;p->f[0x4C8/4]=m->f[0xF8/4];
    if(m->b[0x94]!=m->b[0x20])func_0039FE80(1,0,m);
   }
  }
  if(!laser_bot_can_engage(m))goto fail7;
  laser_beam_advance(p->b+0x488,p->b+0x48C,0.009999999776482582f,0.1599999964237213f);draw_callback2_add(laser_bot_both_beams_draw_entry_us,m);
  if(walker_follow_path_by_index(m,p->i[0x4B0/4]))laser_bot_set_state(m,25);
  walker_face_movement(m,&old,m->f[0xF8/4]);
velocity:
  laser_bot_spin(m);t=p->f[0x4BC/4]*0.01745329238474369f;p->f[0x3A0/4]=t;p->f[0x320/4]=-t;break;
fail7:
  laser_bot_set_state(m,7);break;
 case 26:
  if(moby_state_entered(m)) {
   {LaserBotOverlay *sub=(LaserBotOverlay *)(p->b+0x150);sub->u[0x38/4]|=0x10;}walker_l07_set_path(m,p->i[0x4B0/4],2);
   if(m->b[0x94]!=m->b[0x20]) {
    p->i[0x488/4]=0;t=walker_path_fraction(m);path_point_at(map_path_table_annihilation_us[p->i[0x4B4/4]],p->b+0x470,t*(f32)*map_path_table_annihilation_us[p->i[0x4B4/4]]);
    if(m->b[0x94]!=m->b[0x20])func_0039FE80(1,0,m);
   }
  }
  if(laser_bot_can_engage(m)) {
  t=walker_path_fraction(m);path_point_at(map_path_table_annihilation_us[p->i[0x4B4/4]],&tmp,t*(f32)*map_path_table_annihilation_us[p->i[0x4B4/4]]);
  func_003886C0(p->b+0x470,p->b+0x470,&tmp,0.10000000149011612f);
  laser_beam_advance(p->b+0x488,p->b+0x48C,0.009999999776482582f,0.1599999964237213f);laser_bot_beam_trace(m);laser_bot_beam_sparks(m);draw_callback2_add(laser_bot_beam_draw_entry_us,m);
  if(walker_follow_path_by_index(m,p->i[0x4B0/4]))laser_bot_set_state(m,26);
  walker_face_movement(m,&old,m->f[0xF8/4]);laser_bot_look_at(m,p->b+0x470);laser_bot_aim_joint(m,p->b+0x470);
  } else laser_bot_set_state(m,7);break;
 }
 laser_bot_animate_motion(m,&old);
}
/* localdecomp:end func_L07_003C5AD8 */
