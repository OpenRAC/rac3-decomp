#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "names/variants/levels/14_koros/gameplay/koros_breakable_cone_build_update.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L14_003542F0 */
extern u8 zero_vector;
extern s32 koros_breakables_broken_count;
__asm__(".extern D_L14_001DD610, 4");
__asm__(".extern D_L14_001DD614, 4");
__asm__(".extern D_L14_001DD618, 4");
extern f32 koros_breakable_burst_height;
extern f32 koros_breakable_explosion_scale;
extern f32 koros_breakable_reference_scale;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void skill_point_award(s32);
extern void moby_remove(void *);
/* Update of a breakable object: once hit it plays its first sound, throws pieces, sprays
   particles and sets off an explosion, drops the level's bolts and deletes itself. Each one
   counts towards skill point 17, awarded at 100. */
void koros_breakable_explode_update(struct Moby *moby) {
    vu0_v4 point;
    vu0_v4 velocity;
    f32 relative_scale;
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x7F, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        relative_scale = moby->scale / koros_breakable_reference_scale;
        *(vu0_q *)&velocity = 0;
        velocity.z = koros_breakable_burst_height * relative_scale;
        point = velocity;
        *(vu0_q *)&velocity = 0;
        velocity.z = 0.14000002f;
        moby_particle_spray(moby, &point, 0.1f, &velocity, 0x14, 3, 0.18f, 2.5f, 20.0f, 1.0f, 0);
        vec_add_ab(&point, &point, &moby->position);
        explosion_spawn(&point, 0, 0, 0, 0, 2, 5, 0, koros_breakable_explosion_scale * relative_scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        koros_breakables_broken_count = koros_breakables_broken_count + 1;
        if (koros_breakables_broken_count >= 100) {
            skill_point_award(0x11);
        }
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_003542F0 */

/* localdecomp:start func_L14_00354538 */
__asm__(".extern D_L14_001DD61C, 4");
__asm__(".extern D_L14_001DD620, 4");
__asm__(".extern D_L14_001DD624, 4");
__asm__(".extern D_L14_001DD628, 4");
__asm__(".extern D_L14_001DD62C, 4");
extern s32 frame_counter;
extern f32 koros_cone_burst_offset_x;
extern f32 koros_cone_burst_offset_y;
extern f32 koros_cone_burst_offset_z;
extern f32 koros_cone_explosion_scale;
extern f32 koros_cone_reference_scale;
extern void draw_callback_add(void *, void *);
extern void koros_breakable_cone_draw(struct Moby *);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
/* Update of a breakable object that can queue a cone mesh below itself: once hit it plays its
   first sound, throws pieces, sprays particles and explodes, drops the level's bolts and deletes
   itself. Its first frame resets the broken count. Each one counts towards skill point 17,
   awarded at 100. */
void koros_breakable_cone_queue_update(struct Moby *moby) {
    vu0_v4 point;
    vu0_v4 velocity;
    f32 inverse_scale;
    if (moby->in_view != 0 && frame_counter != 0) {
        draw_callback_add(koros_breakable_cone_draw, moby);
    }
    if (moby->state == 0) {
        koros_breakables_broken_count = 0;
        moby->state = 1;
    }
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x7F, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        inverse_scale = 1.0f / koros_cone_reference_scale;
        *(vu0_q *)&velocity = 0;
        velocity.x = koros_cone_burst_offset_x;
        velocity.y = koros_cone_burst_offset_y;
        velocity.z = koros_cone_burst_offset_z;
        point = velocity;
        vec_scale(&point, &point, inverse_scale);
        *(vu0_q *)&velocity = 0;
        velocity.z = -0.14000002f;
        moby_particle_spray(moby, &point, 0.1f, &velocity, 0x14, 0, 0.18f, 1.5f, 20.0f, 1.0f, 0);
        vec_scale(&point, &point, moby->scale);
        vec_rotate_by_matrix(&point, &point, moby->matrix);
        vec_add_ab(&point, &point, &moby->position);
        explosion_spawn(&point, 0, 0, 0, 0, 2, 5, 0, koros_cone_explosion_scale * inverse_scale * koros_cone_reference_scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        koros_breakables_broken_count = koros_breakables_broken_count + 1;
        if (koros_breakables_broken_count >= 100) {
            skill_point_award(0x11);
        }
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_00354538 */

/* localdecomp:start func_L14_003547F8 */
#include "vu0.h"

extern int frame_counter_003537D8;
extern int koros_breakables_broken_count_003537D8;
extern unsigned char zero_vector_003537D8;

extern KorosBreakableConeBuildUpdateKorosConePointTable koros_cone_point_table;
extern char koros_cone_mesh_003537D8[];
extern void draw_callback_add(void*,void*);
extern void koros_cone_mesh_build(void*,int,int,int,float,float,float);
extern void moby_point_local(void *, f32, f32, f32, void *);
extern void vec_scale(void*,void*,float);
extern void vec_rotate_by_matrix(void*,void*,void*);


/* Update of a breakable object with a cone mesh: builds the mesh while `frame_counter` is zero
   and queues it while drawn; once hit it plays its first sound, throws pieces, sprays particles
   and explodes, drops the level's bolts and deletes itself. Each one counts towards skill point
   17, awarded at 100. */
void koros_breakable_cone_build_update(struct Moby *moby) {
 vu0_v4 point,velocity,offset,temp;
 int i;
 if(!frame_counter_003537D8) {
  koros_cone_mesh_build(koros_cone_mesh_003537D8,0x90000000,20,1,0.4f,0.9f,1.5f);
 }
 if(moby->in_view) {
  /* Nothing computed in this loop is used afterwards. */
  for(i=1;i<koros_cone_point_table.count;i++) {
   moby_point_local(moby, 0.0f, -4.0f, 5.7f, &offset);
   vec_add_ba(&point,&koros_cone_point_table.v[i-1],&offset);
   vec_add_ba(&velocity,&koros_cone_point_table.v[i],&offset);
   if(i>=3) {
    __asm__("lqc2 vf1,%3\n\tlqc2 vf2,%4\n\tvadd.xyz vf2,vf2,vf1\n\t"
            "lqc2 vf1,%5\n\tsqc2 vf1,%2\n\tsqc2 vf2,%0\n\t"
            "lqc2 vf1,%0\n\tlqc2 vf2,%2\n\tvadd.xyz vf1,vf1,vf2\n\tsqc2 vf1,%1"
            : "=m"(point),"=m"(velocity),"=m"(temp)
            : "m"(offset),"m"(koros_cone_point_table.v[i+120]),"m"(koros_cone_point_table.v[i+60])
            : "vf1","vf2");
   }
  }
  draw_callback_add(koros_breakable_cone_draw,moby);
 }
 if(damage_queue_get(moby,-1,0)) {
  moby_play_sound(0,0,moby);
  crate_debris_spawn(moby,0x7f,&zero_vector_003537D8,3.0f,6.0f,3.0f,6.0f,0xff,-1.0f,-1.0f,0xb4,0,0,0x23,1.0f,1.0f,0,3);
  *(vu0_q *)&point=0;
  point.y=-4.0f;
  point.z=5.4f;
  vec_scale(&point,&point,4.099873f);
  *(vu0_q *)&velocity=0;
  velocity.z=-0.14000002f;
  moby_particle_spray(moby,&point,0.1f,&velocity,20,0,0.18f,1.5f,20.0f,1.0f,0);
  vec_scale(&point,&point,moby->scale);
  vec_rotate_by_matrix(&point,&point,moby->matrix);
  vec_add_ab(&point,&point,&moby->position);
  explosion_spawn(&point,0,0,0,0,2,5,0,0.70000005f,0.0f,0.0f,0.0f,
    0,1,0,0,0,0,0x1000000,0,0x27B2F3,0xBDFFF,0,0,0,0,0x7F27B2F3,0x280BDFFF,0,0);
  koros_breakables_broken_count_003537D8=koros_breakables_broken_count_003537D8+1;
  if(koros_breakables_broken_count_003537D8>=100)skill_point_award(17);
  bolts_drop_level(moby,1,0.0f);
  moby_remove(moby);
 }
}
/* localdecomp:end func_L14_003547F8 */

/* localdecomp:start func_L14_00354B90 */
extern s32 D_L14_001DBC20;
extern u8 koros_cone_mesh[];
extern void koros_cone_draw(void *, void *);

/* Draw callback: draws the cone mesh at `koros_cone_mesh` at a fixed point in the moby's frame,
   which differs for class 0x1690. */
void koros_breakable_cone_draw(struct Moby *moby) {
    u8 position[16];

    D_L14_001DBC20 |= 1;
    if (moby->oclass != 0x1690) {
        moby_point_local(moby, 0.0f, -4.0f, 5.7f, position);
    } else {
        moby_point_local(moby, 0.0f, 3.6f, 5.5f, position);
    }
    koros_cone_draw(koros_cone_mesh, position);
}
/* localdecomp:end func_L14_00354B90 */

/* localdecomp:start func_L14_00354C28 */
extern void moby_point_position(void *, s32, void *);
/* Update of a breakable object: once hit it plays its first sound, throws all its pieces and
   sprays particles from its first seven joints, drops the level's bolts and deletes itself. Each
   one counts towards skill point 17, awarded at 100. */
void koros_breakable_joint_spray_update(struct Moby *moby) {
    vu0_v4 velocity;
    vu0_v4 joint_pos;
    s32 i;
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0xFFF, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        qzero(&velocity);
        qzero(&joint_pos);
        for (i = 0; i < 7; i++) {
            moby_point_position(moby, i, &joint_pos);
            moby_particle_spray(moby, &joint_pos, 2.0f, &velocity, 10, 0, 0.040000003f, 1.5f, 3.0f, 2.0f, 0);
        }
        koros_breakables_broken_count = koros_breakables_broken_count + 1;
        if (koros_breakables_broken_count >= 100) {
            skill_point_award(0x11);
        }
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_00354C28 */
