#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_002FC3E8 (src/levels/shared/L01_002F7800.c). */
#include "common.h"
#include "vu0.h"
extern f32 func_0037E250(f32, f32);
extern s32 D_L01_001DFBC0_002FC3C0;
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);

/* localdecomp:start func_L01_002FC3C0 */
#include "vu0.h"
#include "structs/hero.h"
extern vu0_v4 hero_carried_us;
extern s32 D_L01_001DFBC0_002FC3C0;
__asm__(".extern D_L01_001DFBC0_002FC3C0, 16");
void thruster_pack_emit_smoke_us(u8 *obj) {
    extern f32 func_0037E2A8(void);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern f32 func_0037E250(f32,f32);
    extern void func_003888C8(void *,void *,void *);
    extern u8 *particle_spawn_trailing_spark(void *,void *,s32,s32,s32,s32,f32);
    extern f32 func_003887C8(void *,void *);
    extern void func_00388830(void *,void *,f32);
    extern s32 func_0037E1D8(s32);
    extern u8 *particle_spawn_smoke_us(void *,f32,f32,f32,f32,s32,void *,s32,s32);
    vu0_v4 velocity, pos, delta, step;
    u8 *vars=*(u8 **)(obj+0x68);
    struct Hero *hero;
    f32 distance, growth;
    s32 i,count,color;
    u8 *particle;
    velocity.x=func_00388960(func_0037E2A8())*0.05f;
    velocity.y=func_00388978(func_0037E2A8())*0.05f;
    velocity.z=0.0f;
    velocity.z=-func_0037E250(0.01f,0.03f);
    func_003888C8(&velocity,&velocity,obj+0xC0);
    vec_add_ba(&velocity,&velocity,&hero_carried_us);
    *(vu0_q *)&pos=*(vu0_q *)(obj+0x10);
    if(*(s32 *)((u8 *)&hero_carried_us+0x2474)==128) {
        if(D_L01_001DFBC0_002FC3C0%3==0)particle_spawn_trailing_spark(&pos,&velocity,0x4F007FFF,0x1FFFFFFF,10,1,10000.0f);
    } else {
        particle_spawn_trailing_spark(&pos,&velocity,0x4F007FFF,0x1FFFFFFF,10,1,10000.0f);
    }
    if(*(s32 *)(vars+0xC)) {
        distance=func_003887C8(vars+0x10,&pos)*0.5f;
        vec_sub_ab(&delta,vars+0x10,&pos);
        for(i=1;i<2;i++) {
            func_00388830(&step,&delta,distance*(f32)i);
            vec_add_ab(&step,&pos,&step);
            particle_spawn_trailing_spark(&step,&velocity,0x4F007FFF,0x1FFFFFFF,10,1,10000.0f);
        }
    }
    *(s32 *)vars=func_0037E1D8(10);
    velocity.x=0.0f;
    velocity.y=0.0f;
    velocity.z=-0.3f;
    velocity.w=1.0f;
    func_003888C8(&velocity,&velocity,obj+0xC0);
    vec_add_ab(&pos,obj+0x10,&velocity);
    velocity.z=-0.075f;
    velocity.w=1.0f;
    velocity.x=0.0f;
    velocity.y=0.0f;
    func_003888C8(&velocity,&velocity,obj+0xC0);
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
    if(*(s32 *)(vars+0xC)) {
        distance=func_003887C8(vars+0x10,&pos)*0.16667f;
        count=4;
        if(hero->state==8)count=2;
        if(hero->state==128)count=1;
        vec_sub_ab(&delta,vars+0x10,&pos);
        for(i=1;i<count;i++) {
            func_00388830(&step,&delta,distance*(f32)i);
            vec_add_ab(&step,&pos,&step);
            particle=particle_spawn_smoke_us(&step,0.05f,1.01f,growth,30000.0f,6,&velocity,color,0);
            if(particle)particle[3]=68;
        }
    }
    *(vu0_q *)(vars+0x10)=*(vu0_q *)&pos;
    *(s32 *)(vars+0xC)=1;
}
/* localdecomp:end func_L01_002FC3C0 */
