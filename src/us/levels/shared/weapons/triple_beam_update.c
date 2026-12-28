#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_weapons_records.h"
/* localdecomp:start func_L05_0035C3C0 */
extern void moby_joint_matrix_us(void *,int,void *),vec4_transform_us(void *,void *,void *);
extern float fast_atan2_us(float,float),angle_between_us(float,float),rand_angle_us(void),angle_add_us(float,float),fast_sin_us(float);
extern void math_lerp_vec4_us(void *,void *,void *,float),vec_set_length_us(void *,void *,float),vec3_lerp_us(void *,void *,void *,float);
extern int coll_line_us(void *,void *,int,void *,int);
extern void fx_billboard_us(void *,int,u32,int,float,float,float);
extern void triple_beam_ribbon_draw(void *,int,int,int,float,float);
extern vu0_v4 collision_hit_point_us;
extern vu0_v4 triple_beam_points_us[];
extern u8 D_001DD7B0_sda[8];
__asm__(".extern D_001DD7B0_sda, 8");
extern float D_001DD76C_sda,D_001DD768_sda,D_001DD7A4_sda,D_001DD790_sda,D_001DD79C_sda;
extern int D_001DD794_sda,D_001DD798_sda;
extern u8 D_L05_001D66B0_0035C3C0;
__asm__(".extern D_001DD76C_sda, 4");
__asm__(".extern D_001DD768_sda, 4");
__asm__(".extern D_001DD7A4_sda, 4");
__asm__(".extern D_001DD790_sda, 4");
__asm__(".extern D_001DD79C_sda, 4");
__asm__(".extern D_001DD794_sda, 4");
__asm__(".extern D_001DD798_sda, 4");
static __inline__ void add_to_second(void *dst,void *a,void *b) {
    vu0_q qa,qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(qb) : "j"(qa));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dst) : "j"(qb));
}

/* Fires three beams from the moby's joints, aimed at the hero when facing it or straight ahead
 * otherwise; each beam is collision-tested with coll_line, spawns hit billboards, and is drawn
 * through `triple_beam_ribbon_draw` as a wavy line. */
void triple_beam_update_us(struct Moby *o) {
    vu0_v4 m[4],v1,v2,v3,end,delta,start,offset,gravity,seed;
    struct TripleBeamVars *p=o->pvar;
    int i;
    p->hit_moby=0xffffffffU;
    for(i=0;i<3;i++) {
        float q;
        u8 *hit;
        moby_joint_matrix_us(o,i+1,m);
        start=m[3];
        vec4_transform_us(&offset,D_001DD7B0_sda+i*16,m);
        vec_add_ab(&start,&start,&offset);
        if((*(unsigned long *)&o->prev_key&0xffff0000UL)!=0x05050000UL)return;
        if(angle_between_us(o->rotation.z,fast_atan2_us(((struct TripleBeamRecord2 *)p->unk_230)->unk_10-o->position.x,((struct TripleBeamRecord2 *)p->unk_230)->unk_14-o->position.y))<DEG_TO_RAD(10.0f)) {
            q=((float)p->unk_2E0-D_001DD76C_sda)/D_001DD768_sda;
            if(q<0.0f)q=0.0f;
            seed=p->start_offset;
            math_lerp_vec4_us(&gravity,&D_L05_001D66B0_0035C3C0,&seed,q);
            vec_sub_ba(&delta,&p->unk_220,&start);
            vec_set_length_us(&delta,&delta,35.0f);
            vec_add_ba(&delta,&delta,&gravity);
            add_to_second(&end,&start,&delta);
        }else {
            start=m[3];
            vec_set_length_us(&delta,&m[1],-35.0f);
            vec_add_ab(&end,&delta,&start);
        }
        if(coll_line_us(&start,&end,16,o,0)) {
            end=collision_hit_point_us;
            hit=*(u8 **)((u8 *)&collision_hit_point_us-8);
            if(hit) {
                if(p->hit_moby==0xffffffffU || (u32)hit==p->hit_moby)p->hit_moby=(u32)hit;
                else p->hit_moby=0;
                fx_billboard_us(&collision_hit_point_us,57,0x4f2020ff,1,0.5f,0.24f,rand_angle_us());
                fx_billboard_us(&collision_hit_point_us,49,0x6f808080,1,0.25f,0.24f,rand_angle_us());
            }else {
                p->hit_moby=0;
                fx_billboard_us(&collision_hit_point_us,57,0x3f2020ff,1,0.3f,0.24f,rand_angle_us());
                fx_billboard_us(&collision_hit_point_us,49,0x4f808080,1,0.2f,0.24f,rand_angle_us());
            }
        }
        triple_beam_points_us[0]=start;
        fx_billboard_us(triple_beam_points_us,49,0x153064ff,1,0.17f,0.0f,D_001DD7A4_sda);
        vec3_lerp_us(&v1,&start,&end,0.05f);triple_beam_points_us[1]=v1;
        D_001DD7A4_sda=angle_add_us(D_001DD7A4_sda,DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME);
        q=fast_sin_us(D_001DD7A4_sda);
        vec3_lerp_us(&v2,&start,&end,((q*0.5f+0.5f)*0.4500000179f)+0.1f);triple_beam_points_us[2]=v2;
        vec3_lerp_us(&v3,&start,&end,0.66f);
        triple_beam_points_us[3]=v3;triple_beam_points_us[4]=end;
        triple_beam_ribbon_draw(triple_beam_points_us,4,D_001DD794_sda,D_001DD798_sda,D_001DD790_sda,D_001DD79C_sda);
    }
    if(p->hit_moby==0xffffffffU)p->hit_moby=0;
}
/* localdecomp:end func_L05_0035C3C0 */
