#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L14_003537D8 */
extern int D_L14_001DF240_003537D8;
extern int D_L14_001D67B8_003537D8;
extern unsigned char D_L14_001D66B0_003537D8;
extern KorosBreakableConeBuildUpdateKorosConePointTable koros_cone_point_table_us;
extern char D_L14_002856A0_003537D8[];
extern void koros_breakable_cone_draw(void*);
extern void draw_callback_add(void*,void*);
extern void koros_cone_mesh_build(void*,int,int,int,float,float,float);
extern void moby_point_local(void*,void*,float,float,float);
extern void vec_scale_us(void*,void*,float);
extern void vec_rotate_by_matrix_us(void*,void*,void*);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void skill_point_award(s32);
extern void moby_remove_us(void *);


/* Updates a breakable moby: registers its draw callback with draw_callback_add and builds a trail
 * from stored points, and on a hit plays a sound, spawns debris and effects, drops bolts, counts it
 * and removes the moby. */
void koros_breakable_cone_build_update_us(struct Moby *a0) {
 vu0_v4 b,a,offset,temp;
 int i;
 if(!D_L14_001DF240_003537D8) {
  koros_cone_mesh_build(D_L14_002856A0_003537D8,0x90000000,20,1,0.4f,0.9f,1.5f);
 }
 if(a0->in_view) {
  for(i=1;i<koros_cone_point_table_us.count;i++) {
   moby_point_local(a0,&offset,0.0f,-4.0f,5.7f);
   vec_add_ba(&b,&koros_cone_point_table_us.v[i-1],&offset);
   vec_add_ba(&a,&koros_cone_point_table_us.v[i],&offset);
   if(i>=3) {
    __asm__("lqc2 vf1,%3\n\tlqc2 vf2,%4\n\tvadd.xyz vf2,vf2,vf1\n\t"
            "lqc2 vf1,%5\n\tsqc2 vf1,%2\n\tsqc2 vf2,%0\n\t"
            "lqc2 vf1,%0\n\tlqc2 vf2,%2\n\tvadd.xyz vf1,vf1,vf2\n\tsqc2 vf1,%1"
            : "=m"(b),"=m"(a),"=m"(temp)
            : "m"(offset),"m"(koros_cone_point_table_us.v[i+120]),"m"(koros_cone_point_table_us.v[i+60])
            : "vf1","vf2");
   }
  }
  draw_callback_add(koros_breakable_cone_draw,a0);
 }
 if(damage_queue_get(a0,-1,0)) {
  moby_play_sound_us(0,0,a0);
  crate_debris_spawn_us(a0,0x7f,&D_L14_001D66B0_003537D8,3.0f,6.0f,3.0f,6.0f,0xff,-1.0f,-1.0f,0xb4,0,0,0x23,1.0f,1.0f,0,3);
  *(vu0_q *)&b=0;
  b.y=-4.0f;
  b.z=5.4f;
  vec_scale_us(&b,&b,4.099873f);
  *(vu0_q *)&a=0;
  a.z=-0.116666675f;
  moby_particle_spray_us(a0,&b,0.1f,&a,20,0,0.15f,1.5f,20.0f,1.0f,0);
  vec_scale_us(&b,&b,a0->scale);
  vec_rotate_by_matrix_us(&b,&b,a0->matrix);
  vec_add_ab(&b,&b,&a0->position);
  explosion_spawn_us(&b,0,0,0,0,2,5,0,0.70000005f,0.0f,0.0f,0.0f,
    0,1,0,0,0,0,0x1000000,0,0x27B2F3,0xBDFFF,0,0,0,0,0x7F27B2F3,0x280BDFFF,0,0);
  D_L14_001D67B8_003537D8=D_L14_001D67B8_003537D8+1;
  if(D_L14_001D67B8_003537D8>=100)skill_point_award(17);
  bolts_drop_level(a0,1,0.0f);
  moby_remove_us(a0);
 }
}
/* localdecomp:end func_L14_003537D8 */
