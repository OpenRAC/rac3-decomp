#include "common.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L35_003A42F8 (src/levels/35_vidcomic_5/L35_003A29A8.c) */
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
extern void vidcomic_shooter_set_state(u8 *,s32);
extern s32 moby_state_entered(u8 *);
extern f32 moby_anim_frame_number(u8 *);
extern s32 func_00388398(void *);
extern f32 func_003893C8(f32,f32);
extern f32 func_003BEB48(f32,f32,f32);
extern void func_003BDA38(u8 *,s32,void *);
extern void func_0039FE80(s32,s32,u8 *);
extern s32 vidcomic_rocket_spawn(f32 *,f32);
extern f32 func_0037E250(f32,f32);
extern void vidcomic_rocket_shooter_pick_attack_us(u8 *);
extern s32 vidcomic_is_facing_hero(u8 *,f32,f32,f32);
extern s32 point_in_shape_group(void *,s32);
typedef struct { u8 pad[0x1C]; s32 mode; } Row;
typedef struct { u8 pad[0x100]; Row rows[4]; } State;

/* Steps a patrol-like moby along its current table row: picks an angle (45 or 135 degrees) by
 * heading, eases speed, plays a sound and `vidcomic_rocket_spawn` on timers, and switches to state 2, 5,
 * 6, 7 or 8 when the row ends or a check fails. */
void vidcomic_shooter_attack_aimed(u8 *obj) {
 u8 *s=*(u8 **)(obj+0x68);
 u8 *row;
 f32 angle;
 f32 a,b;
 f32 vec[4];
 if (*(s32 *)(s+0x180)<0 || *(s32 *)(s+0x180)>=*(s32 *)(s+0x188)) {
  vidcomic_shooter_set_state(obj,5); return;
 }
 row=s+0x100+*(s32 *)(s+0x180)*32;
 if(moby_state_entered(obj)) *(s32 *)(s+0xF8)=*(s32 *)(row+0x10);
 if(D_L35_001DEA58<moby_anim_frame_number(obj)) *(s32 *)(obj+0x48)=0;
 if(!func_00388398(s+0x198)) return;
 if(!func_00388398(s+0x19C)) {
  a=fabs_asm(func_003893C8(vidcomic_rocket_shooter_left_yaw_us,*(f32 *)(obj+0xF8)));
  b=fabs_asm(func_003893C8(D_L35_001DEA2C_003A2A30,*(f32 *)(obj+0xF8)));
  { s32 closer = a < b;
  angle=0.7853982f;
  if(closer) angle=2.3561945f;
  }
  if(*(s32 *)(row+0x1C)==1)
   *(f32 *)(s+0x190)=func_003BEB48(*(f32 *)(row+8),*(f32 *)(row+12),1.0f-(f32)*(s32 *)(s+0x19C)/(f32)*(s32 *)(row+0x18));
  *(f32 *)(s+0xB0)=func_003893C8(*(f32 *)(s+0x190),angle);
  if(func_00388398(s+0xF8)) {
   func_003BDA38(obj,0,vec);
   vec[1]=*(f32 *)(hero_position_us+4);
   *(s32 *)(s+0xF8)=*(s32 *)(row+0x10);
   func_0039FE80(0,0,obj);
   vidcomic_rocket_spawn(vec,*(f32 *)(s+0x190));
   if(!((Row *)row)->mode) *(f32 *)(s+0x190)=func_0037E250(*(f32 *)(row+8),*(f32 *)(row+12));
  }
 } else {
  *(s32 *)(s+0x198)=*(s32 *)(row+0x14);
  vidcomic_rocket_shooter_pick_attack_us(obj);
  if(!vidcomic_is_facing_hero(obj,vidcomic_rocket_shooter_left_yaw_us,D_L35_001DEA2C_003A2A30,vidcomic_rocket_shooter_facing_tolerance_us)) {vidcomic_shooter_set_state(obj,8);return;}
  if(*(s32 *)(s+0x18C)!=-1 && !point_in_shape_group(hero_position_us,*(s32 *)(s+0x18C))) {vidcomic_shooter_set_state(obj,2);return;}
  if(((State *)s)->rows[*(s32 *)(s+0x180)].mode==2) vidcomic_shooter_set_state(obj,7);
  else vidcomic_shooter_set_state(obj,6);
 }
}
/* localdecomp:end func_L35_003A2A30 */
