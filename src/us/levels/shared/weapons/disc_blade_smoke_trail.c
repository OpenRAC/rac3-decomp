#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"


#include "vu0.h"
#include "vu0.h"
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern struct DiscBladeSmokeParticle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern struct DiscBladeSmokeParticle *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void vec_set_length_us(void *dst, void *src, f32 s);
extern f32 vec_length_us(void *);
void disc_blade_smoke_trail_us(struct Moby *p, vu0_v4 *from_ptr, vu0_v4 *to_ptr);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_00371430 */
#include "vu0.h"
extern u8 *particle_type_textures_us[];
extern u8 *sparkle_textures_us[];
extern f32 hero_gravity_down_us[];
/* Disc Blade smoke trail below level 4: dark smoke spaced every 0.1 units along the disc's path
   this frame, and about every other frame a fire puff thrown back from it. */
void disc_blade_smoke_trail_us(struct Moby *p, vu0_v4 *from_ptr, vu0_v4 *to_ptr) {
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern s32 fe_func_00382498(s32, s32);
    extern s32 random_next_us(void);
    extern struct DiscBladeSmokeParticle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern s32 fe_func_00382468(s32);
    extern void vec_jitter_us(void *, f32);
    extern struct DiscBladeSmokeParticle *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
    s32 spin;
    s32 colour1=0x407FFF, colour2=0x4040FF;
    vu0_v4 from=*from_ptr;
    vu0_v4 to=*to_ptr;
    vu0_v4 velocity, position, step, tail;
    DiscSmokeVars *v=p->pvar;
    f32 length=vec_length_us(v);
    s32 count=length/0.1f;
    s32 i;
    position=to;
    vec_sub_ab(&step,&from,&to);
    vec_set_length_us(&step,&step,length/count);
    if ((u32)(v->level-2)<2) {colour1=0xFF7F40;colour2=0xFF4040;}
    if (v->level<4) {
        for(i=0;i<count;++i) {
            s32 life, alpha, colour;
            struct DiscBladeSmokeParticle *particle;
            spin=rand_range_signed_us(1.0f,3.0f);
            {f32 sp_=rand_range_us(0.1f,0.2f); fe_func_0038CE20(&velocity,hero_gravity_down_us,-(sp_*0.01666666753590107f));}
            life=fe_func_00382498(3,6);
            if (random_next_us()&2) {alpha=64;colour=colour1;}
            else {alpha=96;colour=colour2;}
            particle=particle_spawn_ember_us(&position,&velocity,life,alpha,colour,spin,63000.00390625f,10000.0f,1.0f,0.0f,0.0f);
            vec_add_ab(&position,&position,&step);
            if (particle) {
                particle->texture=*particle_type_textures_us[23];
                particle->unk_03=alpha==64?0x48:0x44;
            }
        }
    }
    {
        s32 colour1=0x7F407FFF,colour2=0x7F80DFFF,alpha=255;
        if ((u32)(v->level-2)<2) {colour1=0x7FFF7F40;colour2=0x7FFFDF80;alpha=0xFF0000;}
        if (v->level<4 && fe_func_00382468(2)) {
            s32 colour;
            struct DiscBladeSmokeParticle *particle;
            fe_func_0038CE20(&tail,v,-0.03333333507180214f);
            vec_jitter_us(&tail,0.10000000894069672f);
            tail.z+=0.05000000447034836f;
            colour=fe_func_00382468(2)?colour1:colour2;
            particle=particle_spawn_fire_puff_us((u8 *)p+0x10,&tail,colour,alpha,fe_func_00382498(10,20),0,-1,-1,0,94500.0f);
            if (particle) {
                particle->unk_2C=0.0016666667070239782f;
                particle->texture=*sparkle_textures_us[0];
            }
        }
    }
}
/* localdecomp:end func_L01_00371430 */
