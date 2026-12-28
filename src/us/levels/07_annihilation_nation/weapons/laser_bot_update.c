#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"
/* localdecomp:start func_L07_003C5AD8 */
extern u8 *D_L07_001DF41C_003C5AD8, *cuboids_annihilation_us;
extern s32 *map_path_table_annihilation_us[];
extern u8 laser_bot_beam_draw_entry_us[],laser_bot_both_beams_draw_entry_us[];
extern void laser_bot_init_us(void *),laser_bot_common_update(void *);
extern s32 moby_state_entered(void *),laser_bot_can_engage(void *),timer_tick_short_us(void *);
extern void laser_bot_set_state_us(void *,s32);
extern void teleport_fade_start(void *,void *,void *,s32,s32,s32,s32,s32,u32,u32);
extern void laser_bot_choose_start(void *),laser_bot_go_idle(void *),laser_bot_engage(void *),laser_bot_start_patrol(void *),laser_bot_go_return(void *),laser_bot_approach(void *),laser_bot_start_shot(void *),laser_bot_end_shot_us(void *);
extern void walker_l07_set_path(void *,s32,s32);
extern s32 walker_follow_path_by_index(void *,s32);
extern s32 walker_step_in_place(void *);
extern s32 enemy_knockback_update(void *,void *);
extern void walker_keep_distance(void *,f32),walker_face_movement(void *,void *,f32);
extern f32 fast_atan2_us(f32,f32),dist2_xy(void *,void *),vec_distance_xy_us(void *,void *),angle_between_us(f32,f32);
extern void laser_bot_look_at(void *,void *),walker_step_in_place_yaw(void *,f32);
extern s32 walker_step_facing_point(void *,void *),arena_enemy_queue_slot(void *);
extern s32 moby_play_sound_us(s32,s32,void *);
extern void laser_bot_aim_beam(void *),laser_bot_aim_joint(void *,void *),laser_bot_charge_effect(void *),laser_beam_advance(void *,void *,f32,f32),laser_bot_beam_trace(void *),laser_bot_beam_sparks_us(void *);
extern void draw_callback2_add(void *,void *),laser_bot_spin_us(void *);
extern f32 walker_path_fraction(void *);
extern void path_point_at(void *,void *,f32),vec3_lerp_us(void *,void *,void *,f32),laser_bot_animate_motion_us(void *,void *);

/* Per-step state machine of a walker-style moby: sets up on state 0, then by its state at 0x20
 * checks timers, animation ends and targets, switching to the next state through `laser_bot_set_state_us`
 * and related helpers. */
void laser_bot_update_us(struct Moby *m) {
 LaserBotOverlayRec *p;vu0_v4 old,tmp;f32 radius,angle,dist,t;
 if(m->state==1)return;
 if(!m->state)laser_bot_init_us(m);
 laser_bot_common_update(m);p=m->pvar;old=m->position;
 switch(m->state) {
 case 2:
  if(moby_state_entered(m))p->timer=p->unk_4C4;
  if(laser_bot_can_engage(m)&&timer_tick_short_us(((u8 *)p)+0x4C6))laser_bot_set_state_us(m,3);break;
 case 3:
  {u8 *r=D_L07_001DF41C_003C5AD8+(p->moby_index<<8);
  teleport_fade_start(m,r+0x10,r+0xF0,0,2,3,45,45,0x00FF8040,0x008F1010);}
  p->unk_440=m->position;laser_bot_choose_start(m);break;
 case 4:
  if(moby_state_entered(m))walker_l07_set_path(m,p->path_index,2);
  if(laser_bot_can_engage(m))laser_bot_engage(m);
  else if(walker_follow_path_by_index(m,p->path_index))laser_bot_set_state_us(m,4);break;
 case 5:
  walker_step_in_place(m);if(laser_bot_can_engage(m))laser_bot_engage(m);break;
 case 6:
  if(moby_state_entered(m))walker_l07_set_path(m,p->path_index2,1);
  if(laser_bot_can_engage(m))laser_bot_set_state_us(m,10);
  else if(walker_follow_path_by_index(m,p->path_index2))laser_bot_go_idle(m);break;
 case 7:
  if(laser_bot_can_engage(m))laser_bot_start_patrol(m);break;
 case 8:
  walker_step_in_place(m);
  if(enemy_knockback_update(m,((u8 *)p)+0x70)&2) {
   if(p->cuboid_index==-1&&p->path_index3==-1)laser_bot_set_state_us(m,9);else laser_bot_start_patrol(m);
  }break;
 case 9:
  if(moby_state_entered(m))p->timer=300;
  if(laser_bot_can_engage(m))laser_bot_engage(m);
  else if(timer_tick_short_us(((u8 *)p)+0x4C6))laser_bot_go_return(m);break;
 case 10:
  if(moby_state_entered(m))walker_l07_set_path(m,p->path_index2,0);
  if(!laser_bot_can_engage(m))laser_bot_set_state_us(m,9);
  else if(walker_follow_path_by_index(m,p->path_index2))laser_bot_approach(m);break;
 case 11:
  if(moby_state_entered(m)){LaserBotOverlayRec *sub=(LaserBotOverlayRec *)(((u8 *)p)+0x150);sub->unk_38|=0x10;}
  radius=p->unk_4CC+(p->unk_4D0-p->unk_4CC)*0.6000000238418579f;
  walker_keep_distance(m,p->unk_4CC+(p->unk_4D0-p->unk_4CC)*0.5f);
  angle=fast_atan2_us(p->target_info.position.x-m->position.x,p->target_info.position.y-m->position.y);
  walker_face_movement(m,&old,angle);laser_bot_look_at(m,((u8 *)p)+0x130);
  if(!laser_bot_can_engage(m))laser_bot_set_state_us(m,9);
  else if(timer_tick_short_us(((u8 *)p)+0x4D4)) {
   if (dist2_xy(((u8 *)m)+0x10,((u8 *)p)+0x130)<radius*radius) {
   } else {
       break;
   }goto select;
  }break;
 case 12:
  if(!laser_bot_can_engage(m))laser_bot_set_state_us(m,9);
  else {
   if(p->walker.blocked_frames>=11)p->unk_4DD=1;
   if(p->unk_4DD||(walker_step_facing_point(m,((u8 *)p)+0x440)&0x80))laser_bot_set_state_us(m,13);
  }break;
 case 13:
  if(!laser_bot_can_engage(m)) {laser_bot_set_state_us(m,9);break;}
  angle=fast_atan2_us(p->target_info.position.x-m->position.x,p->target_info.position.y-m->position.y);
  walker_step_in_place_yaw(m,angle);dist=vec_distance_xy_us(((u8 *)m)+0x10,((u8 *)p)+0x130);
  if(timer_tick_short_us(((u8 *)p)+0x4D4)&&p->unk_4CC<dist&&dist<p->unk_4D0) {
   if(angle_between_us(angle,m->rotation.z)<DEG_TO_RAD(25.0f)) {
select:
   p->unk_460=arena_enemy_queue_slot(m);if(p->unk_460<=0)laser_bot_start_shot(m);
   }
  }break;
 case 14:case 18:
  walker_step_in_place(m);if(m->anim_flags&2)laser_bot_set_state_us(m,m->state+1);break;
 case 15:case 19:
  if(moby_state_entered(m)){moby_play_sound_us(2,0,m);p->timer=30;}
  walker_step_in_place(m);laser_bot_aim_beam(m);laser_bot_aim_joint(m,((u8 *)p)+0x470);laser_bot_charge_effect(m);
  if(timer_tick_short_us(((u8 *)p)+0x4C6))laser_bot_set_state_us(m,m->state+1);break;
 case 16:case 20:
  if(moby_state_entered(m)){p->unk_488=0;p->timer=30;moby_play_sound_us(1,0,m);}
  walker_step_in_place(m);laser_bot_aim_joint(m,((u8 *)p)+0x470);
  laser_beam_advance(((u8 *)p)+0x488,((u8 *)p)+0x48C,0.10000000149011612f,0.1599999964237213f);
  laser_bot_beam_trace(m);laser_bot_beam_sparks_us(m);draw_callback2_add(laser_bot_beam_draw_entry_us,m);
  if(timer_tick_short_us(((u8 *)p)+0x4C6))laser_bot_set_state_us(m,m->state+1);break;
 case 17:case 21:
  walker_step_in_place(m);if(m->anim_flags&2)laser_bot_end_shot_us(m);break;
 case 22:
  walker_step_in_place(m);if(m->anim_flags&2)laser_bot_approach(m);break;
 case 23:
  if(!laser_bot_can_engage(m))goto fail7;
  else if(walker_step_facing_point(m,cuboids_annihilation_us+(p->cuboid_index<<7)+0x30)&0x80)laser_bot_set_state_us(m,24);break;
 case 24:
  if(moby_state_entered(m)){p->unk_488=0;p->yaw2=m->rotation.z;}
  if(!laser_bot_can_engage(m))goto fail7;
  laser_beam_advance(((u8 *)p)+0x488,((u8 *)p)+0x48C,0.009999999776482582f,0.1599999964237213f);draw_callback2_add(laser_bot_both_beams_draw_entry_us,m);walker_step_in_place(m);
  goto velocity;
 case 25:
  if(moby_state_entered(m)) {
   {LaserBotOverlayRec *sub=(LaserBotOverlayRec *)(((u8 *)p)+0x150);sub->unk_38|=0x10;}walker_l07_set_path(m,p->path_index3,2);
   if(m->prev_state!=m->state) {
    p->unk_488=0;p->yaw2=m->rotation.z;
    if(m->prev_state!=m->state)moby_play_sound_us(1,0,m);
   }
  }
  if(!laser_bot_can_engage(m))goto fail7;
  laser_beam_advance(((u8 *)p)+0x488,((u8 *)p)+0x48C,0.009999999776482582f,0.1599999964237213f);draw_callback2_add(laser_bot_both_beams_draw_entry_us,m);
  if(walker_follow_path_by_index(m,p->path_index3))laser_bot_set_state_us(m,25);
  walker_face_movement(m,&old,m->rotation.z);
velocity:
  laser_bot_spin_us(m);t=p->unk_4BC*DEG_TO_RAD(1.0f);p->unk_3A0=t;p->unk_320=-t;break;
fail7:
  laser_bot_set_state_us(m,7);break;
 case 26:
  if(moby_state_entered(m)) {
   {LaserBotOverlayRec *sub=(LaserBotOverlayRec *)(((u8 *)p)+0x150);sub->unk_38|=0x10;}walker_l07_set_path(m,p->path_index3,2);
   if(m->prev_state!=m->state) {
    p->unk_488=0;t=walker_path_fraction(m);path_point_at(map_path_table_annihilation_us[p->path_index4],((u8 *)p)+0x470,t*(f32)*map_path_table_annihilation_us[p->path_index4]);
    if(m->prev_state!=m->state)moby_play_sound_us(1,0,m);
   }
  }
  if(laser_bot_can_engage(m)) {
  t=walker_path_fraction(m);path_point_at(map_path_table_annihilation_us[p->path_index4],&tmp,t*(f32)*map_path_table_annihilation_us[p->path_index4]);
  vec3_lerp_us(((u8 *)p)+0x470,((u8 *)p)+0x470,&tmp,0.10000000149011612f);
  laser_beam_advance(((u8 *)p)+0x488,((u8 *)p)+0x48C,0.009999999776482582f,0.1599999964237213f);laser_bot_beam_trace(m);laser_bot_beam_sparks_us(m);draw_callback2_add(laser_bot_beam_draw_entry_us,m);
  if(walker_follow_path_by_index(m,p->path_index3))laser_bot_set_state_us(m,26);
  walker_face_movement(m,&old,m->rotation.z);laser_bot_look_at(m,((u8 *)p)+0x470);laser_bot_aim_joint(m,((u8 *)p)+0x470);
  } else laser_bot_set_state_us(m,7);break;
 }
 laser_bot_animate_motion_us(m,&old);
}
/* localdecomp:end func_L07_003C5AD8 */
