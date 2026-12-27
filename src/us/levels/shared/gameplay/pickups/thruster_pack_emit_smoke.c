#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern f32 rand_range_us(f32, f32);
extern s32 D_L01_001DFBC0_002FC3C0;
extern s32 rand_below_us(s32);

/* localdecomp:start func_L01_002FC3C0 */
#include "vu0.h"
#include "structs/hero.h"
extern vu0_v4 hero_carried_us;

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2474];
    /* 0x2474 */ s32 unk_2474;
} ThrusterPackEmitSmokeHeroCarried;

__asm__(".extern D_L01_001DFBC0_002FC3C0, 16");
/* Emits a thruster flame's smoke behind the nozzle, filling the gap since last frame's position
   with extra puffs. The amount, color and growth depend on the hero's state. */
void thruster_pack_emit_smoke_us(struct Moby *obj) {
    extern f32 rand_angle_us(void);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern f32 rand_range_us(f32,f32);
    extern void vec_rotate_by_matrix_us(void *,void *,void *);
    extern u8 *particle_spawn_trailing_spark(void *,void *,s32,s32,s32,s32,f32);
    extern f32 vec_distance_us(void *,void *);
    extern void vec_set_length_us(void *,void *,f32);
    extern s32 rand_below_us(s32);
    extern u8 *particle_spawn_smoke_us(void *,f32,f32,f32,f32,s32,void *,s32,s32);
    vu0_v4 velocity, pos, delta, step;
    struct ThrusterPackEmitSmokeVars *vars=obj->pvar;
    struct Hero *hero;
    f32 distance, growth;
    s32 i,count,color;
    u8 *particle;
    velocity.x=fast_cos_us(rand_angle_us())*0.05f;
    velocity.y=fast_sin_us(rand_angle_us())*0.05f;
    velocity.z=0.0f;
    velocity.z=-rand_range_us(0.01f,0.03f);
    vec_rotate_by_matrix_us(&velocity,&velocity,obj->matrix);
    vec_add_ba(&velocity,&velocity,&hero_carried_us);
    pos=obj->position;
    if(((ThrusterPackEmitSmokeHeroCarried *)(&hero_carried_us))->unk_2474==128) {
        if(D_L01_001DFBC0_002FC3C0%3==0)particle_spawn_trailing_spark(&pos,&velocity,0x4F007FFF,0x1FFFFFFF,10,1,10000.0f);
    } else {
        particle_spawn_trailing_spark(&pos,&velocity,0x4F007FFF,0x1FFFFFFF,10,1,10000.0f);
    }
    if(vars->active) {
        distance=vec_distance_us(&vars->pos,&pos)*0.5f;
        vec_sub_ab(&delta,&vars->pos,&pos);
        for(i=1;i<2;i++) {
            vec_set_length_us(&step,&delta,distance*(f32)i);
            vec_add_ab(&step,&pos,&step);
            particle_spawn_trailing_spark(&step,&velocity,0x4F007FFF,0x1FFFFFFF,10,1,10000.0f);
        }
    }
    vars->timer=rand_below_us(10);
    velocity.x=0.0f;
    velocity.y=0.0f;
    velocity.z=-0.3f;
    velocity.w=1.0f;
    vec_rotate_by_matrix_us(&velocity,&velocity,obj->matrix);
    vec_add_ab(&pos,&obj->position,&velocity);
    velocity.z=-0.075f;
    velocity.w=1.0f;
    velocity.x=0.0f;
    velocity.y=0.0f;
    vec_rotate_by_matrix_us(&velocity,&velocity,obj->matrix);
    velocity.z=0.025f;
    vec_add_ab(&velocity,&velocity,&hero_carried_us);
    hero=(struct Hero *)((u8 *)&hero_carried_us-0x150);
    color=0x808080;
    growth=1.075f;
    if(hero->state==8) {
        velocity.z-=0.0833333358168602f;
        color=0xA0A0A0;
        growth=1.0165f;
    }
    if(hero->state==128) {
        velocity.z-=0.05000000447034836f;
        color=0xA0A0A0;
        growth=1.037f;
    }
    {
        particle=particle_spawn_smoke_us(&pos,0.05f,1.01f,growth,30000.0f,6,&velocity,color,0);
        if(particle)particle[3]=68;
    }
    if(vars->active) {
        distance=vec_distance_us(&vars->pos,&pos)*0.16667f;
        count=4;
        if(hero->state==8)count=2;
        if(hero->state==128)count=1;
        vec_sub_ab(&delta,&vars->pos,&pos);
        for(i=1;i<count;i++) {
            vec_set_length_us(&step,&delta,distance*(f32)i);
            vec_add_ab(&step,&pos,&step);
            particle=particle_spawn_smoke_us(&step,0.05f,1.01f,growth,30000.0f,6,&velocity,color,0);
            if(particle)particle[3]=68;
        }
    }
    vars->pos=pos;
    vars->active=1;
}
/* localdecomp:end func_L01_002FC3C0 */
