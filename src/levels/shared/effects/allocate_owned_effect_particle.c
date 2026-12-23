#include "common.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x28];
    s32 w28;
} S_311A18m;
typedef struct {
    u8 pad0[0x10];
    s128 q10;
    u8 b20;
    u8 pad21[0x68 - 0x21];
    S_311A18m *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} S_311A18;


/* localdecomp:start func_L01_00312DD8 */
typedef vu0_v4 V;
typedef vu0_q Q;
typedef struct { V axis,dir,pos; char p30[8]; int live_count; float size; int stream_count,quad_count; } Source;
typedef struct { V pos,dir; float f20,speed,spin_start,spin,spin_end,roll,rise_start,rise,rise_end,size_start,size,size_end; int f50,frames_left,frames_total,alpha_start,alpha,color_start,color,color_end,blend_mode,phase,type; Source *owner; } Particle;
extern Particle *D_L01_001E1734;
__asm__(".extern D_L01_001E1734, 16");
extern int func_00382498(int,int);
extern float func_00382538(void),func_003824E0(float,float),func_L01_00443A18(float,float);
extern void func_0038D890(void *,void *,void *,float),func_0038CF68(void *,void *,float);

/* Takes a free particle out of 320 for emitter `source` and returns it, or 0 if none is free or
   that type already has 149. Type 0 streams from the emitter, type 1 sits at `point` and type 2
   is the opening ring, thrown at `angle` around the axis. */
Particle *func_L01_00312DD8(Source *source,int type,V *point,float angle) {
    V offset,ring_offset;
    int i,shade0,shade1,shade2;
    Particle *particle;
    for(i=0;i<320;i++) {
        if(D_L01_001E1734[i].owner)continue;
        switch(type) {
        case 0:
            if(++source->stream_count==150) {source->stream_count--;return 0;}
            break;
        case 1:
            if(++source->quad_count==150) {source->quad_count--;return 0;}
            break;
        }
        particle=&D_L01_001E1734[i];
        particle->owner=source;
        source->live_count++;
        particle->alpha_start=particle->alpha=func_00382498(95,127);particle->type=type;
        if(type==0) {
            func_0038D890(&particle->dir,&source->dir,&source->axis,func_00382538());
            particle->rise=particle->rise_start=source->size*func_003824E0(0,1.25f);
            particle->rise_end=0;
            shade0=func_00382498(0,13);
            particle->color_end=(shade0<<16)+(shade0<<8)+shade0;
            particle->size=particle->size_start=func_003824E0(0.25f,0.35f);
            particle->size_end=func_003824E0(0.75f,1);
            particle->speed=0;
            particle->frames_total=particle->frames_left=func_00382498(83,100);
            *(Q*)&particle->pos=*(Q*)&particle->owner->pos;
            func_0038CF68(&offset,&particle->dir,func_003824E0(0.15f,0.75f));
            vec_add_ab(&particle->pos,&offset,&particle->pos);
            particle->blend_mode=2;particle->spin_end=0;
        } else if(type==1) {
            func_0038D890(&particle->dir,&source->dir,&source->axis,func_00382538());
            particle->rise_end=particle->rise=particle->rise_start=0.0f;
            shade1=func_00382498(0,13);
            particle->color_end=(shade1<<16)+(shade1<<8)+shade1;
            particle->size=particle->size_start=func_003824E0(0.25f,0.5f);
            particle->size_end=func_003824E0(1,1.5f);
            particle->speed=func_003824E0(0.080000006f,0.10000001f);
            particle->frames_total=particle->frames_left=func_00382498(83,100);
            *(Q*)&particle->pos=*(Q*)point;particle->blend_mode=2;particle->spin_end=0;
        } else if(type==2) {
            func_0038D890(&particle->dir,&source->dir,&source->axis,angle);
            particle->rise_end=particle->rise=particle->rise_start=0.0f;
            shade2=func_00382498(1,10);
            particle->color_end=(shade2<<16)+(shade2<<8)+shade2;
            particle->size=particle->size_start=func_003824E0(0.15f,0.25f)*0.5f;
            particle->size_end=func_003824E0(0.5f,0.8f)*1.15f;
            particle->speed=0.07000001f;
            particle->frames_total=particle->frames_left=75;
            func_0038CF68(&offset,particle->owner,0.2f);
            vec_add_ba(&particle->pos,&particle->owner->pos,&offset);
            func_0038CF68(&ring_offset,&particle->dir,0.75f);
            vec_add_ab(&particle->pos,&ring_offset,&particle->pos);
            particle->spin_end=func_L01_00443A18(0.06283186f,0.12566371f);
            particle->blend_mode=type;
        }
        particle->color=particle->color_start=0x103080;
        particle->f20=0.00080000004f;
        particle->spin=particle->spin_start=func_L01_00443A18(0.37699115f,0.4276057f);
        particle->roll=func_00382538();
        particle->phase=0;
        return particle;
    }
    return 0;
}
/* localdecomp:end func_L01_00312DD8 */

/* localdecomp:start func_L01_00313270 */
typedef struct {
    u8 p0[0x14];
    s32 timer;
} T_313270;

typedef struct {
    u8 p0[0x10];
    f32 pos[4];
    u8 state;
    u8 p21[0x47];
    T_313270 *pvars;
} H_313270;

extern f32 func_L01_004451A0(f32);
extern f32 func_L01_004451A8(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003C5180(void *, void *, s32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CAD0(void *);

/* Moves and animates every particle of emitter `owner`: blends color, spin, rise speed and size
   over its life, then fades it out and frees it. Once the explosion is fading out, its particles
   other than the opening ring start fading early. */
void func_L01_00313270(Source *owner) {
    f32 drift[4];
    f32 up[4];
    f32 rise_step[4];
    Particle *particle;
    f32 progress;
    f32 r;
    s32 i;
    H_313270 *moby;
    T_313270 *pvars;
    s32 frames;

    qzero(drift);
    for (i = 0; i < 0x140; i++) {
        particle = (Particle *)(i * 0x80 + (s32)D_L01_001E1734);
        if (particle->owner != owner) {
            continue;
        }
        progress = 1.0f - (f32)particle->frames_left / (f32)particle->frames_total;
        if (particle->phase != 0) {
            if (particle->phase != 1) {
                goto common;
            }
            r = func_L01_004451A0(progress);
            particle->alpha = (s32)((f32)particle->alpha_start - (f32)particle->alpha_start * r);
            if (particle->type == 2) {
                goto special;
            }
        }
        particle->color = func_0038DBD8(particle->color_start, particle->color_end, progress);
        particle->spin = particle->spin_start + (particle->spin_end - particle->spin_start) * progress;
        particle->rise = particle->rise_start + (particle->rise_end - particle->rise_start) * progress;
        particle->size = particle->size_start + (particle->size_end - particle->size_start) * progress;
        func_0038CF68(drift, &particle->dir, particle->speed * func_L01_004451A8(progress));
        goto common;
    special:
        func_0038CF68(drift, &particle->dir, particle->speed);
    common:
        func_003C5180((u8 *)*(H_313270 **)owner->p30 + 0x10, up, 1);
        func_0038CF68(rise_step, up, particle->rise);
        vec_add_ab(&particle->pos, &particle->pos, rise_step);
        if (particle->type != 1) {
            vec_add_ab(&particle->pos, drift, &particle->pos);
        }
        moby = *(H_313270 **)particle->owner->p30;
        pvars = moby->pvars;
        particle->roll = func_0038DAB8(particle->roll, particle->spin);
        if (moby->state == 2 && pvars->timer < 0x20 && particle->type != 2) {
            particle->phase = 1;
            frames = (func_00382498(0x1E, 0x2D) * 5 + 2) / 6;
            particle->frames_left = frames;
            particle->size_start = particle->size;
            particle->color_start = particle->color;
            particle->rise_start = particle->rise;
            particle->alpha_start = particle->alpha;
            particle->spin_start = particle->spin;
            particle->frames_total = frames;
        }
        if (func_0038CAD0(&particle->frames_left) != 0) {
            if (particle->phase == 0) {
                particle->phase = 1;
                if (particle->type == 1) {
                    particle->frames_total = 0x19;
                    particle->frames_left = 0x19;
                } else {
                    particle->frames_total = 0x2E;
                    particle->frames_left = 0x2E;
                }
            } else if (particle->alpha > 0) {
                particle->phase = 2;
                particle->alpha = particle->alpha - 1;
            } else {
                particle->owner->live_count--;
                switch (particle->type) {
                case 0:
                    particle->owner->stream_count--;
                    break;
                case 1:
                    particle->owner->quad_count--;
                    break;
                }
                particle->owner = 0;
            }
        }
    }
}
/* localdecomp:end func_L01_00313270 */
