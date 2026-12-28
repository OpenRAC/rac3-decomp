#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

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

/*
 * Spawns `count` pairs of sparkles at `position`, thrown within 60 degrees of the direction to the
 * camera (kept level with the ground, or around the level's center axis where gravity is curved).
 */
void plasma_coil_sparkles_us(vu0_v4 *position, s32 count, f32 scale) {
    extern void vec_set_length_us(f32 *,f32 *,f32);
    extern f32 vec3_dot_us(void *,void *);
    extern void vec_scale_us(f32 *,f32 *,f32);
    extern f32 rand_range_us(f32,f32);
    extern s32 rand_below_us(s32);
    extern void vec_rotate_axis_us(void *,void *,void *,f32);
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
        vec_set_length_us((f32 *)&axis,(f32 *)&temp,1.0f);
        vec_scale_us((f32 *)&temp,(f32 *)&axis,vec3_dot_us(&axis,&direction));
        vec_sub_ab(&direction,&direction,&temp);
    }
    for (i=0;i<count;i++) {
        size=rand_range_us(plasma_sparkle_size_min_us,D_L01_001DC818_003175C0);
        sign=rand_below_us(2);
        if (!sign) sign--;
        angle=rand_range_us(-DEG_TO_RAD(60.0f),DEG_TO_RAD(60.0f));
        vec_rotate_axis_us(&velocity,&direction,&axis,angle);
        vec_set_length_us((f32 *)&velocity,(f32 *)&velocity,rand_range_us(plasma_sparkle_speed_min_us,plasma_sparkle_speed_max_us)*NTSC_FRAME_TIME);
        velocity.z=rand_range_us(plasma_sparkle_rise_min_us,D_L01_001DC810_003175C0)*NTSC_FRAME_TIME;
        qzero(&velocity);
        brightness=scale;
        particle=particle_spawn_sparkle(position,60,size*0.1f,size,0x7F7F2020,0,sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
        particle=particle_spawn_sparkle(position,60,size*0.07f,size*0.7f,0x7FFF4040,1,-sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
    }
}
/* localdecomp:end func_L01_003175C0 */
