#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 *flame_particle_allocate_us(void *, s32, f32, f32, void *);

/* localdecomp:start func_L01_00392AB0 */
#include "vu0.h"
typedef vu0_v4 V_00393EF8;
typedef vu0_q Q_00393EF8;
typedef struct {
    /* 0x00 */ V_00393EF8 axis;
    /* 0x10 */ V_00393EF8 dir;
    /* 0x20 */ V_00393EF8 pos;
    /* 0x30 */ char unk_30[8];
    /* 0x38 */ int active;
    /* 0x3C */ float size;
    /* 0x40 */ int timer;
    /* 0x44 */ int timer2;
} FlameEmitter;
typedef struct {
    /* 0x00 */ V_00393EF8 pos;
    /* 0x10 */ V_00393EF8 dir;
    /* 0x20 */ float unk_20;
    /* 0x24 */ float unk_24;
    /* 0x28 */ float unk_28;
    /* 0x2C */ float f2c;
    /* 0x30 */ float spin_end;
    /* 0x34 */ float angle;
    /* 0x38 */ float rise_start;
    /* 0x3C */ float f3c;
    /* 0x40 */ float rise_end;
    /* 0x44 */ float size_start;
    /* 0x48 */ float size;
    /* 0x4C */ float f4c;
    /* 0x50 */ int unk_50;
    /* 0x54 */ int timer;
    /* 0x58 */ int duration;
    /* 0x5C */ int f5c;
    /* 0x60 */ int alpha;
    /* 0x64 */ int color64;
    /* 0x68 */ int color68;
    /* 0x6C */ int color6c;
    /* 0x70 */ int mode;
    /* 0x74 */ int state;
    /* 0x78 */ int type;
    /* 0x7C */ FlameEmitter *owner;
} FlameParticle;
extern FlameParticle *D_L01_001E209C;
__asm__(".extern D_L01_001E209C, 16");
extern int rand_int_us(int,int);
extern float rand_angle_us(void),rand_range_us(float,float),rand_range_signed_us(float,float);
extern void vec_rotate_axis_us(void *,void *,void *,float),vec_set_length_us(void *,void *,float);

/* Takes the first free of 300 flame particles for an emitter and initializes it: kind 0 on a
   random point of the circle, kind 1 at the given point, kind 2 at the given angle on the circle.
   Returns it, or 0 when none is free or the emitter has 139 of that kind. */
u8 *flame_particle_allocate_us(void *source_,s32 type,f32 angle,f32 unused,void *point_) {
    FlameEmitter *source=source_;
    V_00393EF8 *point=point_;
    V_00393EF8 temp,temp2;
    int i,c0,c1,c2;
    FlameParticle *p;
    for(i=0;i<300;i++) {
        if(D_L01_001E209C[i].owner)continue;
        switch(type) {
        case 0:
            if(++source->timer==140) {source->timer--;return 0;}
            break;
        case 1:
            if(++source->timer2==140) {source->timer2--;return 0;}
            break;
        }
        p=&D_L01_001E209C[i];
        p->owner=source;
        source->active++;
        p->f5c=p->alpha=rand_int_us(95,127);p->type=type;
        if(type==0) {
            vec_rotate_axis_us(&p->dir,&source->dir,&source->axis,rand_angle_us());
            p->f3c=p->rise_start=source->size*rand_range_us(0,1.25f);
            p->rise_end=0;
            c0=rand_int_us(0,13);
            p->color6c=(c0<<16)+(c0<<8)+c0;
            p->size=p->size_start=rand_range_us(0.25f,0.35f);
            p->f4c=rand_range_us(0.75f,1);
            p->unk_24=0;
            p->duration=p->timer=rand_int_us(100,120);
            p->pos=p->owner->pos;
            vec_set_length_us(&temp,&p->dir,rand_range_us(0.15f,0.75f));
            vec_add_ab(&p->pos,&temp,&p->pos);
            p->mode=2;p->spin_end=0;
        } else if(type==1) {
            vec_rotate_axis_us(&p->dir,&source->dir,&source->axis,rand_angle_us());
            p->rise_end=p->f3c=p->rise_start=0.0f;
            c1=rand_int_us(0,13);
            p->color6c=(c1<<16)+(c1<<8)+c1;
            p->size=p->size_start=rand_range_us(0.25f,0.5f);
            p->f4c=rand_range_us(1,1.5f);
            p->unk_24=rand_range_us(0.0666666701f,0.0833333358f);
            p->duration=p->timer=rand_int_us(100,120);
            p->pos=*point;p->mode=2;p->spin_end=0;
        } else if(type==2) {
            vec_rotate_axis_us(&p->dir,&source->dir,&source->axis,angle);
            p->rise_end=p->f3c=p->rise_start=0.0f;
            c2=rand_int_us(1,10);
            p->color6c=(c2<<16)+(c2<<8)+c2;
            p->size=p->size_start=rand_range_us(0.15f,0.25f)*0.5f;
            p->f4c=rand_range_us(0.5f,0.8f)*1.15f;
            p->unk_24=0.0583333373f;
            p->duration=p->timer=90;
            vec_set_length_us(&temp,p->owner,0.2f);
            vec_add_ba(&p->pos,&p->owner->pos,&temp);
            vec_set_length_us(&temp2,&p->dir,0.75f);
            vec_add_ab(&p->pos,&temp2,&p->pos);
            p->spin_end=rand_range_signed_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
            p->mode=type;
        }
        p->color68=p->color64=0x103080;
        p->unk_20=0.000555555569f;
        p->f2c=p->unk_28=rand_range_signed_us(DEG_TO_RAD(18.0f),DEG_TO_RAD(1225.0f) * NTSC_FRAME_TIME);
        p->angle=rand_angle_us();
        p->state=0;
        return (u8 *)p;
    }
    return 0;
}
/* localdecomp:end func_L01_00392AB0 */
