#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D1A50 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"


/* localdecomp:start func_L01_003D0100 */
#include "vu0.h"
typedef struct { u8 pad[0x14]; f32 life; } Particle_003D1A50;
extern s32 ride_particle_batch_count_us;
extern f32 D_L01_001DF340;
extern s32 D_L01_001DFBC0_003D0100;
__asm__(".extern D_L01_001DF31C, 4");
__asm__(".extern D_L01_001DF340, 4");
void ride_particles_emit(u8 *obj,u8 *state) {
    extern void func_003886E8(void *,void *,f32);
    extern f32 func_0037E250(f32,f32);
    extern f32 func_00389380(f32,f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern u8 *ride_particle_spawn(u8 *,u8 *,f32 *,f32);
    vu0_v4 point,offset;
    f32 r,angle;
    s32 i;
    Particle_003D1A50 *p;
    s32 delay;
    if(*(s32 *)(state+0x10)<0) return;
    if(*(f32 *)(state+0x30)<1.0f) {
        qzero(&offset);
        func_003886E8(&offset,obj+0xC0,-5.0f);
        offset.z-=5.0f;
    }
    for(i=0;i<ride_particle_batch_count_us;) {
        r=func_0037E250(0.0f,1.0f);
        r=(1.0f-r*r*r)* *(f32 *)(state+0x54)*2.0f+5.0f;
        angle=func_00389380(*(f32 *)(obj+0xF8),func_0037E250(-0.9599310756f,0.9599310756f));
        point.x=func_00388960(angle)*r;
        point.y=func_00388978(angle)*r;
        point.z=0.0f;
        vec_add_ba(&point,&point,state+0x140);
        point.z+=func_0037E250(-12.0f,2.0f);
        if(*(f32 *)(state+0x30)<1.0f) vec_add_ab(&point,&point,&offset);
        p=(Particle_003D1A50 *)ride_particle_spawn(obj,state,(f32 *)&point,1.0f);
        if(!p) break;
        i++;
        p->life=1.0f;
    }
    delay=D_L01_001DFBC0_003D0100+((s32)D_L01_001DF340);
    *(f32 *)(state+0x20)=12.0f;
    *(s32 *)(state+0x1C)=delay;
}
/* localdecomp:end func_L01_003D0100 */
