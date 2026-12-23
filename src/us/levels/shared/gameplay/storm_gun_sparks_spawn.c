#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00308E88 (src/levels/shared/L01_003068B8.c). */
#include "common.h"

/* localdecomp:start func_L01_00308C20 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00308C20;
extern vu0_v4 hero_gravity_center;
extern s32 level_custom_gravity_us;
extern f32 storm_gun_spark_speed_min_us,storm_gun_spark_speed_max_us,storm_gun_spark_rise_min_us,storm_gun_spark_rise_max_us,storm_gun_spark_size_min_us,storm_gun_spark_size_max_us;
__asm__(".extern D_L01_001DC654, 4");
__asm__(".extern D_L01_001DC658, 4");
__asm__(".extern D_L01_001DC65C, 4");
__asm__(".extern D_L01_001DC660, 4");
__asm__(".extern D_L01_001DC664, 4");
__asm__(".extern D_L01_001DC668, 4");
void storm_gun_sparks_spawn(vu0_v4 *position, s32 count, f32 scale) {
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
    vec_sub_ab(&direction,&D_L01_001E2A40_00308C20,position);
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
        size=func_0037E250(storm_gun_spark_size_min_us,storm_gun_spark_size_max_us);
        sign=func_0037E1D8(2);
        if (!sign) sign--;
        angle=func_0037E250(-1.0471976f,1.0471976f);
        func_00389158(&velocity,&direction,&axis,angle);
        func_00388830((f32 *)&velocity,(f32 *)&velocity,func_0037E250(storm_gun_spark_speed_min_us,storm_gun_spark_speed_max_us)*0.0166666675f);
        velocity.z=func_0037E250(storm_gun_spark_rise_min_us,storm_gun_spark_rise_max_us)*0.0166666675f;
        qzero(&velocity);
        brightness=scale;
        particle=particle_spawn_sparkle(position,60,size*0.1f,size,0x7F7F2020,0,sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
        particle=particle_spawn_sparkle(position,60,size*0.07f,size*0.7f,0x7FFF4040,1,-sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
    }
}
/* localdecomp:end func_L01_00308C20 */
