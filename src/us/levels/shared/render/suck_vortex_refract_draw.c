#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/render_types.h"

/* localdecomp:start func_L01_003683D8 */
extern vu0_q camera_transform_us[];
/* Update of a red glowing object. In state 1 it turns and queues its glow while within 40 units
   of view; state 2 sets off an explosion if near, hides and disables the moby and moves to state
   3. */
void red_glow_update_us(RedGlowMoby *m) {
 extern void red_glow_draw_us(void *);
 extern s32 sphere_frustum_classify_us(void *,f32);
 extern f32 angle_add_us(f32,f32);
 extern void mat3_from_euler_vu0_us(void *,void *);
 extern void func_L01_004026A0_003683D8(void *,void *);
 extern f32 vec_distance_squared(void *,void *);
 extern void moby_sounds_stop(void *,s32);
 extern void func_L01_0032FE90_003683D8(void *,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,f32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
 vu0_v4 v;
 if(m->flags & 0x80) return;
 switch(m->state) {
 case 3: break;
 case 1:
  *(vu0_q *)&v=m->pos;
  v.w=m->scale/m->cls->scale/1.5f*1.4f;
  if(sphere_frustum_classify_us(&v,40.0f)==-1) return;
  m->angles[2]=angle_add_us(m->angles[2],DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
  mat3_from_euler_vu0_us(m->rot,m->angles);
  func_L01_004026A0_003683D8(red_glow_draw_us,m);
  break;
 case 2:
  if(vec_distance_squared(camera_transform_us,&m->pos)<1600.0f) {
   func_L01_0032FE90_003683D8(&m->pos,0,25,20,20,20,0,0,0.2f,0.0f,0.0f,2.0f,
    1,1,1,0,0,1,0,0,0xF78E38,0xF76300,0xFF7F40,0xFF2000,0xFF8F00,0xFF6430,0x7FFFA060,0x28FF0000,0xFF6430,0);
  }
  m->data=0;
  m->state=3;
  m->flags=(m->flags|0x41)&0xEFFF;
  moby_sounds_stop(m,1);
  break;
 }
}
/* localdecomp:end func_L01_003683D8 */
