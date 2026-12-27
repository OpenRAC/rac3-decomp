#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_effects.h"



/* localdecomp:start func_L01_00312DD8 */
typedef vu0_v4 V;
typedef vu0_q Q;
extern struct ExplosionParticles *explosion_particles;
__asm__(".extern D_L01_001E1734, 16");
extern int rand_int(int,int);
extern float rand_angle(void),rand_range(float,float),rand_range_signed(float,float);
extern void vec_rotate_axis(void *,void *,void *,float),vec_set_length(void *,void *,float);

/* Takes a free particle out of 320 for emitter `source` and returns it, or 0 if none is free or
   that type already has 149. Type 0 streams from the emitter, type 1 sits at `point` and type 2
   is the opening ring, thrown at `angle` around the axis. */
struct ExplosionParticles *allocate_owned_effect_particle(struct ExplosionParticlesOwner *source,int type,V *point,float angle) {
    V offset,ring_offset;
    int i,shade0,shade1,shade2;
    struct ExplosionParticles *particle;
    for(i=0;i<320;i++) {
        if(explosion_particles[i].owner)continue;
        switch(type) {
        case 0:
            if(++source->stream_count==150) {source->stream_count--;return 0;}
            break;
        case 1:
            if(++source->quad_count==150) {source->quad_count--;return 0;}
            break;
        }
        particle=&explosion_particles[i];
        particle->owner=source;
        source->active++;
        particle->alpha_start=particle->alpha=rand_int(95,127);particle->type=type;
        if(type==0) {
            vec_rotate_axis(&particle->dir,&source->dir,&source->axis,rand_angle());
            particle->rise=particle->rise_start=source->size*rand_range(0,1.25f);
            particle->rise_end=0;
            shade0=rand_int(0,13);
            particle->color6c=(shade0<<16)+(shade0<<8)+shade0;
            particle->size=particle->size_start=rand_range(0.25f,0.35f);
            particle->size_end=rand_range(0.75f,1);
            particle->unk_24=0;
            particle->frames_total=particle->frames_left=rand_int(83,100);
            particle->pos=particle->owner->pos;
            vec_set_length(&offset,&particle->dir,rand_range(0.15f,0.75f));
            vec_add_ab(&particle->pos,&offset,&particle->pos);
            particle->blend_mode=2;particle->spin_end=0;
        } else if(type==1) {
            vec_rotate_axis(&particle->dir,&source->dir,&source->axis,rand_angle());
            particle->rise_end=particle->rise=particle->rise_start=0.0f;
            shade1=rand_int(0,13);
            particle->color6c=(shade1<<16)+(shade1<<8)+shade1;
            particle->size=particle->size_start=rand_range(0.25f,0.5f);
            particle->size_end=rand_range(1,1.5f);
            particle->unk_24=rand_range(0.080000006f,0.10000001f);
            particle->frames_total=particle->frames_left=rand_int(83,100);
            particle->pos=*point;particle->blend_mode=2;particle->spin_end=0;
        } else if(type==2) {
            vec_rotate_axis(&particle->dir,&source->dir,&source->axis,angle);
            particle->rise_end=particle->rise=particle->rise_start=0.0f;
            shade2=rand_int(1,10);
            particle->color6c=(shade2<<16)+(shade2<<8)+shade2;
            particle->size=particle->size_start=rand_range(0.15f,0.25f)*0.5f;
            particle->size_end=rand_range(0.5f,0.8f)*1.15f;
            particle->unk_24=0.07000001f;
            particle->frames_total=particle->frames_left=75;
            vec_set_length(&offset,particle->owner,0.2f);
            vec_add_ba(&particle->pos,&particle->owner->pos,&offset);
            vec_set_length(&ring_offset,&particle->dir,0.75f);
            vec_add_ab(&particle->pos,&ring_offset,&particle->pos);
            particle->spin_end=rand_range_signed(0.06283186f,0.12566371f);
            particle->blend_mode=type;
        }
        particle->color=particle->color64=0x103080;
        particle->unk_20=0.00080000004f;
        particle->spin=particle->spin_start=rand_range_signed(0.37699115f,0.4276057f);
        particle->roll=rand_angle();
        particle->phase=0;
        return particle;
    }
    return 0;
}
/* localdecomp:end func_L01_00312DD8 */

/* localdecomp:start func_L01_00313270 */
typedef struct {
    u8 unk_00[0x14];
    s32 timer;
} ExplosionOwnerVars;


extern f32 float_squared(f32);
extern f32 quad_ease_out(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void gravity_direction(void *, void *, s32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);

/* Moves and animates every particle of emitter `owner`: blends color, spin, rise speed and size
   over its life, then fades it out and frees it. Once the explosion is fading out, its particles
   other than the opening ring start fading early. */
void explosion_particles_update(struct ExplosionParticlesOwner *owner) {
    f32 drift[4];
    f32 up[4];
    f32 rise_step[4];
    struct ExplosionParticles *particle;
    f32 progress;
    f32 r;
    s32 i;
    struct Moby *moby;
    ExplosionOwnerVars *pvars;
    s32 frames;

    qzero(drift);
    for (i = 0; i < 0x140; i++) {
        particle = (struct ExplosionParticles *)(i * 0x80 + (s32)explosion_particles);
        if (particle->owner != owner) {
            continue;
        }
        progress = 1.0f - (f32)particle->frames_left / (f32)particle->frames_total;
        if (particle->phase != 0) {
            if (particle->phase != 1) {
                goto common;
            }
            r = float_squared(progress);
            particle->alpha = (s32)((f32)particle->alpha_start - (f32)particle->alpha_start * r);
            if (particle->type == 2) {
                goto special;
            }
        }
        particle->color = colour_lerp(particle->color64, particle->color6c, progress);
        particle->spin = particle->spin_start + (particle->spin_end - particle->spin_start) * progress;
        particle->rise = particle->rise_start + (particle->rise_end - particle->rise_start) * progress;
        particle->size = particle->size_start + (particle->size_end - particle->size_start) * progress;
        vec_set_length(drift, &particle->dir, particle->unk_24 * quad_ease_out(progress));
        goto common;
    special:
        vec_set_length(drift, &particle->dir, particle->unk_24);
    common:
        gravity_direction((u8 *)*(struct Moby **)owner->unk_30 + 0x10, up, 1);
        vec_set_length(rise_step, up, particle->rise);
        vec_add_ab(&particle->pos, &particle->pos, rise_step);
        if (particle->type != 1) {
            vec_add_ab(&particle->pos, drift, &particle->pos);
        }
        moby = *(struct Moby **)particle->owner->unk_30;
        pvars = moby->pvar;
        particle->roll = angle_add(particle->roll, particle->spin);
        if (moby->state == 2 && pvars->timer < 0x20 && particle->type != 2) {
            particle->phase = 1;
            frames = (rand_int(0x1E, 0x2D) * 5 + 2) / 6;
            particle->frames_left = frames;
            particle->size_start = particle->size;
            particle->color64 = particle->color;
            particle->rise_start = particle->rise;
            particle->alpha_start = particle->alpha;
            particle->spin_start = particle->spin;
            particle->frames_total = frames;
        }
        if (timer_tick(&particle->frames_left) != 0) {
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
                particle->owner->active--;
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
