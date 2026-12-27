#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/veldin_records.h"
#include "structs/vidcomic_5_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L35_003A2A30 */
#include "vu0.h"
extern f32 D_L35_001DEA58;
__asm__(".extern D_L35_001DEA58, 4");
extern f32 vidcomic_rocket_shooter_left_yaw_us;
__asm__(".extern D_L35_001DEA28, 4");
extern f32 D_L35_001DEA2C_003A2A30;
__asm__(".extern D_L35_001DEA2C_003A2A30, 4");
extern f32 vidcomic_rocket_shooter_facing_tolerance_us;
__asm__(".extern D_L35_001DEA48, 4");

extern u8 hero_position_us[];
extern void vidcomic_shooter_set_state(struct Moby *,s32);
extern s32 moby_state_entered(struct Moby *);
extern f32 moby_anim_frame_number(struct Moby *);
extern s32 timer_tick_us(void *);
extern f32 angle_sub_us(f32,f32);
extern f32 lerp_us(f32,f32,f32);
extern void moby_point_position_us(struct Moby *,s32,void *);
extern void moby_play_sound_us(s32,s32,struct Moby *);
extern s32 vidcomic_rocket_spawn(f32 *,f32);
extern f32 rand_range_us(f32,f32);
extern void vidcomic_rocket_shooter_pick_attack_us(struct Moby *);
extern s32 vidcomic_is_facing_hero(struct Moby *,f32,f32,f32);
extern s32 point_in_shape_group(void *,s32);

/* Steps a patrol-like moby along its current table row: picks an angle (45 or 135 degrees) by
 * heading, eases speed, plays a sound and `vidcomic_rocket_spawn` on timers, and switches to state 2, 5,
 * 6, 7 or 8 when the row ends or a check fails. */
void vidcomic_shooter_attack_aimed_us(struct Moby *obj) {
 struct VidcomicShooterAttackAimedRecord *s=obj->pvar;
 struct VidcomicShooterAttackAimedRow *row;
 f32 angle;
 f32 a,b;
 f32 vec[4];
 if (s->row_index<0 || s->row_index>=s->unk_188) {
  vidcomic_shooter_set_state(obj,5); return;
 }
 row=(struct VidcomicShooterAttackAimedRow *)((u8 *)s+0x100+s->row_index*32);
 if(moby_state_entered(obj)) s->unk_F8=row->unk_10;
 if(D_L35_001DEA58<moby_anim_frame_number(obj)) *(s32 *)&obj->anim_speed=0;
 if(!timer_tick_us((u8 *)s+0x198)) return;
 if(!timer_tick_us((u8 *)s+0x19C)) {
  a=fabs_asm(angle_sub_us(vidcomic_rocket_shooter_left_yaw_us,obj->rotation.z));
  b=fabs_asm(angle_sub_us(D_L35_001DEA2C_003A2A30,obj->rotation.z));
  { s32 closer = a < b;
  angle=0.7853982f;
  if(closer) angle=2.3561945f;
  }
  if(row->unk_1C==1)
   s->angle2=lerp_us(row->unk_08,row->unk_0C,1.0f-(f32)s->unk_19C/(f32)row->unk_18);
  s->angle=angle_sub_us(s->angle2,angle);
  if(timer_tick_us((u8 *)s+0xF8)) {
   moby_point_position_us(obj,0,vec);
   vec[1]=((struct VeldinEventsHeroPosition *)hero_position_us)->position_y;
   s->unk_F8=row->unk_10;
   moby_play_sound_us(0,0,obj);
   vidcomic_rocket_spawn(vec,s->angle2);
   if(!((VidcomicShooterAttackAimedView *)row)->mode) s->angle2=rand_range_us(row->unk_08,row->unk_0C);
  }
 } else {
  s->unk_198=row->unk_14;
  vidcomic_rocket_shooter_pick_attack_us(obj);
  if(!vidcomic_is_facing_hero(obj,vidcomic_rocket_shooter_left_yaw_us,D_L35_001DEA2C_003A2A30,vidcomic_rocket_shooter_facing_tolerance_us)) {vidcomic_shooter_set_state(obj,8);return;}
  if(s->zone!=-1 && !point_in_shape_group(hero_position_us,s->zone)) {vidcomic_shooter_set_state(obj,2);return;}
  if(((VidcomicShooterAttackAimedState *)s)->rows[s->row_index].mode==2) vidcomic_shooter_set_state(obj,7);
  else vidcomic_shooter_set_state(obj,6);
 }
}
/* localdecomp:end func_L35_003A2A30 */
