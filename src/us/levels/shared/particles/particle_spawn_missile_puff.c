#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "structs/particles_types.h"

/* localdecomp:start func_L01_0046FB00 */
#include "vu0.h"
extern u8 *rising_smoke_textures_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} ParticleSpawnMissilePuffPos;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ParticleSpawnMissilePuffObj;


/* Spawns a type 0x6E particle, a small gray puff that drifts along the level's up; returns it or
   0. A position w of -1 puts it 0.3 behind the object's local x axis instead. Lifetimes are in 60
   Hz frames, converted to 50 Hz. */
Particle *particle_spawn_rising_smoke_us(u8 *obj, ParticleSpawnMissilePuffPos *pos, s32 render, s32 minlife, s32 maxlife, f32 scale)
{
    extern s32 rand_below_us(s32);
    extern f32 rand_range_us(f32, f32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern void gravity_up(void *, void *);
    extern void vec_scale_us(void *, void *, f32);
    RisingSmokeVec v;
    Particle *particle=particle_alloc(110);
    RisingSmokeData *data;
    s32 n, c;
    if (particle != 0) {
        particle->blend=render;
        particle->shape=0;
        particle->draw_range=68;
        data=&particle->data.rising_smoke;
        particle->spin=rand_below_us(255);
        particle->texture=*rising_smoke_textures_us[0];
        particle->timer=rand_int_us(minlife,maxlife);
        data->total_life=particle->timer;
        particle->size=scale*3.0f*210000.0f;
        if (pos->unk_0C==-1.0f) {
            qzero(&v);
            v.f[3]=1.0f;
            v.f[0]=-0.3f;
            vec_rotate_by_matrix_us(&v,&v,obj+192);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(particle->position) : "m"(v), "m"(*(RisingSmokeVec *)&((ParticleSpawnMissilePuffObj *)obj)->unk_10) : "vf1", "vf2");
        } else {
            *(vu0_q *)&particle->position=*(vu0_q *)pos;
        }
        particle->position.x+=rand_range_us(-0.015f,0.015f);
        particle->position.y+=rand_range_us(-0.015f,0.015f);
        particle->position.z+=rand_range_us(-0.015f,0.015f);
        gravity_up(obj+16,&v);
        vec_scale_us(&data->velocity,&v,rand_range_us(0.01f,0.015f));
        data->alpha=rand_int_us(80,200);
        c=rand_int_us(96,128);
        n=c+(c<<8)+(c<<16);
        data->gray=n;
        particle->color=n|(data->alpha<<24);
    }
    return particle;
}
/* localdecomp:end func_L01_0046FB00 */
