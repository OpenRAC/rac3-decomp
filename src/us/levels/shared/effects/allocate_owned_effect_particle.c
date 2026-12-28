#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/globals_effects.h"

/* localdecomp:start func_L01_00312AE8 */
typedef vu0_v4 V;
typedef vu0_q Q;
extern struct ExplosionParticles *explosion_particles_us;
__asm__(".extern D_L01_001E17B4, 16");
extern int rand_int_us(int,int);
extern float rand_angle_us(void),rand_range_us(float,float),rand_range_signed_us(float,float);
extern void vec_rotate_axis_us(void *,void *,void *,float),vec_set_length_us(void *,void *,float);

/* Takes a free particle out of 320 for emitter `source` and returns it, or 0 if none is free or
   that type already has 149. Type 0 streams from the emitter, type 1 sits at `point` and type 2
   is the opening ring, thrown at `angle` around the axis. */
struct ExplosionParticles *allocate_owned_effect_particle_us(struct ExplosionParticlesOwner *source,int type,V *point,float angle) {
    V temp,temp2;
    int i,c0,c1,c2;
    struct ExplosionParticles *p;
    for(i=0;i<320;i++) {
        if(explosion_particles_us[i].owner)continue;
        switch(type) {
        case 0:
            if(++source->stream_count==150) {source->stream_count--;return 0;}
            break;
        case 1:
            if(++source->quad_count==150) {source->quad_count--;return 0;}
            break;
        }
        p=&explosion_particles_us[i];
        p->owner=source;
        source->active++;
        p->alpha_start=p->alpha=rand_int_us(95,127);p->type=type;
        if(type==0) {
            vec_rotate_axis_us(&p->dir,&source->dir,&source->axis,rand_angle_us());
            p->rise=p->rise_start=source->size*rand_range_us(0,1.25f);
            p->rise_end=0;
            c0=rand_int_us(0,13);
            p->color6c=(c0<<16)+(c0<<8)+c0;
            p->size=p->size_start=rand_range_us(0.25f,0.35f);
            p->size_end=rand_range_us(0.75f,1);
            p->unk_24=0;
            p->frames_total=p->frames_left=rand_int_us(100,120);
            p->pos=p->owner->pos;
            vec_set_length_us(&temp,&p->dir,rand_range_us(0.15f,0.75f));
            vec_add_ab(&p->pos,&temp,&p->pos);
            p->blend_mode=2;p->spin_end=0;
        } else if(type==1) {
            vec_rotate_axis_us(&p->dir,&source->dir,&source->axis,rand_angle_us());
            p->rise_end=p->rise=p->rise_start=0.0f;
            c1=rand_int_us(0,13);
            p->color6c=(c1<<16)+(c1<<8)+c1;
            p->size=p->size_start=rand_range_us(0.25f,0.5f);
            p->size_end=rand_range_us(1,1.5f);
            p->unk_24=rand_range_us(0.0666666701f,0.0833333358f);
            p->frames_total=p->frames_left=rand_int_us(100,120);
            p->pos=*point;p->blend_mode=2;p->spin_end=0;
        } else if(type==2) {
            vec_rotate_axis_us(&p->dir,&source->dir,&source->axis,angle);
            p->rise_end=p->rise=p->rise_start=0.0f;
            c2=rand_int_us(1,10);
            p->color6c=(c2<<16)+(c2<<8)+c2;
            p->size=p->size_start=rand_range_us(0.15f,0.25f)*0.5f;
            p->size_end=rand_range_us(0.5f,0.8f)*1.15f;
            p->unk_24=0.0583333373f;
            p->frames_total=p->frames_left=90;
            vec_set_length_us(&temp,p->owner,0.2f);
            vec_add_ba(&p->pos,&p->owner->pos,&temp);
            vec_set_length_us(&temp2,&p->dir,0.75f);
            vec_add_ab(&p->pos,&temp2,&p->pos);
            p->spin_end=rand_range_signed_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
            p->blend_mode=type;
        }
        p->color=p->color64=0x103080;
        p->unk_20=0.000555555569f;
        p->spin=p->spin_start=rand_range_signed_us(DEG_TO_RAD(18.0f),DEG_TO_RAD(1225.0f) * NTSC_FRAME_TIME);
        p->roll=rand_angle_us();
        p->phase=0;
        return p;
    }
    return 0;
}
/* localdecomp:end func_L01_00312AE8 */
