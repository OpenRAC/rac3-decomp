#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003179F0 (src/levels/shared/L01_00314158.c). */
#include "common.h"

/* localdecomp:start func_L01_003175C0 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_003175C0;
extern vu0_v4 hero_gravity_center;
extern s32 level_custom_gravity_us;
extern f32 plasma_sparkle_speed_min_us,plasma_sparkle_speed_max_us,plasma_sparkle_rise_min_us,D_L01_001DC810_003175C0,plasma_sparkle_size_min_us,D_L01_001DC818_003175C0;
__asm__(".extern D_L01_001DC804, 4");
__asm__(".extern D_L01_001DC808, 4");
__asm__(".extern D_L01_001DC80C, 4");
__asm__(".extern D_L01_001DC810_003175C0, 4");
__asm__(".extern D_L01_001DC814, 4");
__asm__(".extern D_L01_001DC818_003175C0, 4");
void plasma_coil_sparkles_us(vu0_v4 *position, s32 count, f32 scale) {
    extern void func_00388830(f32 *,f32 *,f32);
    extern f32 func_00388730(void *,void *);
    extern void func_003886E8(f32 *,f32 *,f32);
    extern f32 func_0037E250(f32,f32);
    extern s32 func_0037E1D8(s32);
    extern void func_00389158(void *,void *,void *,f32);
    extern u8 *particle_spawn_sparkle(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    vu0_v4 velocity, direction, axis, temp;
    f32 size, angle, brightness;
    s32 sign;
    s32 i;
    u8 *particle;
    vec_sub_ab(&direction,&D_L01_001E2A40_003175C0,position);
    if (!level_custom_gravity_us) {
        direction.z=0;
        axis.x=0;
        axis.y=0;
        axis.z=1;
        axis.w=1;
    } else {
        vec_sub_ab(&temp,position,&hero_gravity_center);
        func_00388830((f32 *)&axis,(f32 *)&temp,1.0f);
        func_003886E8((f32 *)&temp,(f32 *)&axis,func_00388730(&axis,&direction));
        vec_sub_ab(&direction,&direction,&temp);
    }
    for (i=0;i<count;i++) {
        size=func_0037E250(plasma_sparkle_size_min_us,D_L01_001DC818_003175C0);
        sign=func_0037E1D8(2);
        if (!sign) sign--;
        angle=func_0037E250(-1.0471976f,1.0471976f);
        func_00389158(&velocity,&direction,&axis,angle);
        func_00388830((f32 *)&velocity,(f32 *)&velocity,func_0037E250(plasma_sparkle_speed_min_us,plasma_sparkle_speed_max_us)*0.0166666675f);
        velocity.z=func_0037E250(plasma_sparkle_rise_min_us,D_L01_001DC810_003175C0)*0.0166666675f;
        qzero(&velocity);
        brightness=scale;
        particle=particle_spawn_sparkle(position,60,size*0.1f,size,0x7F7F2020,0,sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
        particle=particle_spawn_sparkle(position,60,size*0.07f,size*0.7f,0x7FFF4040,1,-sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
    }
}
/* localdecomp:end func_L01_003175C0 */
