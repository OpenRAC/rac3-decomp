#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"


/* localdecomp:start func_L01_003D8B38 */
extern u8 *particle_type_textures_us[];
/* Emits the duck's particles for this frame: eight small sparks around model point 13, a falling
   puff and, while attacking, a feather trail. */
void blitzer_duck_particles_us(struct Moby *obj) {
    extern s32 rand_int_us(s32,s32);
    extern s32 rand_below_us(s32);
    extern f32 rand_range_us(f32,f32);
    extern void moby_point_position_us(void *,s32,vu0_q *);
    extern void gravity_up(void *,void *);
    extern void vec_scale_us(void *,void *,f32);
    extern void vec_set_length_us(void *,void *,f32);
    extern struct BlitzerDuckParticlesParticle *particle_spawn_sprite_us(void *,void *,s32,s32,s32,s32,s32,f32,f32,f32,s32);
    extern struct BlitzerDuckParticlesParticle *particle_spawn_smoke_us(void *,s32,void *,s32,s32,f32,f32,f32,f32);
    extern void blitzer_duck_trail_us(void *,void *);
    extern s32 random_next_us(void);
    extern void particle_spawn_spark_us(void *,void *,s32,f32,f32);
    union {vu0_q q; f32 v[4];} pos;
    vu0_q vel,point;
    s32 i,color,kind;
    f32 scale;
    struct BlitzerDuckParticlesParticle *particle;
    for(i=0;i<8;i++) {
        struct BlitzerDuckParticlesParticle *particle;
        moby_point_position_us(obj,rand_int_us(1,13),&pos.q);
        pos.v[0]+=rand_range_us(-0.02f,0.02f);
        pos.v[1]+=rand_range_us(-0.02f,0.02f);
        pos.v[2]+=rand_range_us(-0.02f,0.02f);
        gravity_up(&obj->position,&vel);
        vec_scale_us(&vel,&vel,rand_range_us(0.4f,1.0f)*0.0166666675f);
        if(rand_below_us(4)) color=rand_int_us(64,100)|0x5F404000;
        /* BUG: the limits are the wrong way round, so this gives 150 to 198. */
        else color=(rand_int_us(150,100)<<16)|0x5F002C2C;
        particle=particle_spawn_sprite_us(&pos,&vel,(rand_int_us(10,15)),color,1,79,0,58800.0f,27299.998046875f,0.0f,0);
        if(particle)particle->unk_02=particle_type_textures_us[0x5B][0];
    }
    gravity_up(&obj->position,&vel);
    vec_scale_us(&vel,&vel,rand_range_us(0.4f,1.0f)*0.0166666675f);
    pos.v[0]+=rand_range_us(-0.02f,0.02f);
    pos.v[1]+=rand_range_us(-0.02f,0.02f);
    pos.v[2]+=rand_range_us(-0.02f,0.02f);
    kind=rand_below_us(5)+1;
    scale=rand_range_us(0.25f,0.4f)*210000.0f;
    color=rand_int_us(64,80)|0x404000;
    particle=particle_spawn_smoke_us(&pos,kind,&vel,color,0,0.0f,0.99f,0.995f,scale);
    if(particle) {
        particle->unk_03=rand_below_us(2)?68:72;
        particle->unk_0A=3;
    }
    if(obj->state==2) {
        moby_point_position_us(obj,0,&point);
        blitzer_duck_trail_us(obj,&point);
    }
    moby_point_position_us(obj,17,&point);
    vec_set_length_us(&vel,&vel,rand_range_us(0.0025f,0.01f));
    if(random_next_us()%15==0)particle_spawn_spark_us(&point,&vel,0,-1.0f,0.0f);
}
/* localdecomp:end func_L01_003D8B38 */
